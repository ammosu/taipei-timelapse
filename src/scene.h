#pragma once
#include <cmath>
#include <cstdlib>
#include <type_traits>
#include <cstdint>
#include <array>
#include <algorithm>
#include <vector>
#include <string>
#include <filesystem>
#include <cstdio>
#include <stdexcept>
using namespace std;
namespace fs=std::filesystem;
constexpr float pi=3.14159265f,tau=2*pi,rad=pi/180;
struct V{
 float x=0,y=0,z=0;
 constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 constexpr V operator*(float s)const{return {x*s,y*s,z*s};}
 constexpr V operator-()const{return {-x,-y,-z};}
 V &operator+=(V b){return *this=*this+b;}
};
inline constexpr V X{1},Y{0,1},Z{0,0,1};
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1/max(len(a),.000001f));}
inline V dir(float a){return {cosf(a),sinf(a)};}
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float step(double t,double a,double b){return sat((t-a)/(b-a));}
template<typename T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float hash01(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return (x>>8)*(1.f/16777216.f);}
struct Rng{uint32_t i; float operator()(float a=0,float b=1){return mix(a,b,hash01(++i));}};
using Col=uint32_t;
inline Col tint(Col c,float t){
 auto u=[&](int k){return min(255,int(((c>>k)&255)*t))<<k;};return u(0)|u(8)|u(16)|(c&0xff000000);
}
enum Material:Col{Plain=0,Stone=1<<24,Plaster=2<<24,Concrete=3<<24,Asphalt=4<<24,Grass=5<<24,Paving=6<<24,Glass=7<<24,Steel=8<<24,Metal=9<<24,Facade=10<<24,Curtain=11<<24,Leaf=12<<24,Net=13<<24,Dirt=14<<24,Tile=15<<24,Clad=16<<24,Post=17<<24,Bark=18<<24,Film=19<<24,Titanium=20<<24,Mall=21<<24,Veil=22<<24,Hoar=23<<24,Spray=28<<24};
constexpr Col cement=Concrete|0xb4b1a7,road=Asphalt|0x575559,lawn=Grass|0x859551,pave=Paving|0xb6b4ac,iron=Steel|0x84898e,glass=Glass|0x294352,white=0xe8e6df,orange=Steel|0xb54929;
struct Vert{V p;Col c;V n;float u,v;};
// Stream POD vertices into reusable storage. Reserve once per primitive
// instead of checking capacity / updating the vector cursor at each corner.
struct Vertices {
 static_assert(is_trivially_copyable_v<Vert> && is_trivially_destructible_v<Vert>);
 Vert *storage=nullptr;
 size_t count=0,cap=0;
 Vertices()=default;
 Vertices(const Vertices&)=delete;
 Vertices& operator=(const Vertices&)=delete;
 ~Vertices(){free(storage);}
 friend void swap(Vertices& a,Vertices& b)noexcept{
  swap(a.storage,b.storage);swap(a.count,b.count);swap(a.cap,b.cap);
 }
 bool empty()const{return !count;}
 void clear(){count=0;}
 size_t size()const{return count;}
 size_t capacity()const{return cap;}
 Vert* data(){return storage;}
 const Vert* data()const{return storage;}
 Vert* begin(){return storage;}
 Vert* end(){return count?storage+count:storage;}
 void reserve(size_t size){
  if(size<=cap)return;
  if(size>SIZE_MAX/sizeof(Vert))throw bad_alloc();
  auto* result=static_cast<Vert*>(realloc(storage,size*sizeof(Vert)));
  if(!result)throw bad_alloc();
  storage=result;cap=size;
 }
 Vert* append(size_t n){
  if(count+n>cap)reserve(max<size_t>(4096,max(count+n,cap+cap/2)));
  Vert* base=storage+count;count+=n;return base;
 }
 void push_back(Vert p){*append(1)=p;}
 void quad(Vert a,Vert b,Vert c,Vert d){
  auto dst=append(6);
  dst[0]=a;dst[1]=b;dst[2]=c;dst[3]=a;dst[4]=c;dst[5]=d;
 }
};
inline V ringPoint(int i,int sides){
 if(sides>64)return dir(i*tau/sides);
 static const auto ring=[]{
  array<array<V,65>,65> table{};
  for(int n=1;n<=64;n++)for(int i=0;i<=n;i++)table[n][i]=dir(i*tau/n);
  return table;
 }();
 return ring[sides][i];
}
struct Mesh{
 Vertices v;V origin{},ex=X,ey=Y;
 V pos(V a)const{return origin+ex*a.x+ey*a.y+Z*a.z;}
 V rot(V a)const{return ex*a.x+ey*a.y+Z*a.z;}
 void local(V o={},float a=0){origin=o;ex=dir(a);ey=cross(Z,ex);}
 void tri(V a,V b,V c,Col m){
  V n=unit(rot(cross(b-a,c-a)));
  auto dst=v.append(3);dst[0]={pos(a),m,n,0,0};dst[1]={pos(b),m,n,1,0};dst[2]={pos(c),m,n,1,1};
 }
 void face(V a,V b,V c,V d,Col m,V na,V nb,V nc,V nd,float w=1,float h=1,float u=0,float t=0){
  Vert A{pos(a),m,rot(na),u,t},B{pos(b),m,rot(nb),w+u,t},C{pos(c),m,rot(nc),w+u,h+t},D{pos(d),m,rot(nd),u,h+t};
  v.quad(A,B,C,D);
 }
 void quad(V a,V b,V c,V d,Col m,float w=1,float h=1,float u=0,float t=0){
  V n=unit(cross(b-a,d-a));face(a,b,c,d,m,n,n,n,n,w,h,u,t);
 }
 void rect(V p,V x,V y,Col m,float w=1,float h=1){x=x*.5;y=y*.5;quad(p-x-y,p+x-y,p+x+y,p-x+y,m,w,h);}
 void obox(V p,V x,V y,V z,Col m){
  rect(p+z*.5,x,y,m);rect(p-z*.5,y,x,m);
  rect(p+x*.5,y,z,m);rect(p-x*.5,-y,z,m);
  rect(p+y*.5,-x,z,m);rect(p-y*.5,x,z,m);
 }
 void box(V p,V size,Col m){obox(p,X*size.x,Y*size.y,Z*size.z,m);}
 void beam(V a,V b,float w,Col m,float h=0){
  V d=b-a,x=unit(cross(d,abs(d.z)<len(d)*.98f?Z:Y)),y=cross(unit(d),x);
  obox((a+b)*.5,x*w,y*(h?h:w),d,m);
 }
 void tube(V a,V b,float r,Col m,int n=8,float r2=-1,bool caps=false){
  V d=unit(b-a),x=unit(cross(d,abs(d.z)<.93f?Z:Y)),y=cross(d,x),s=x;
  if(r2<0)r2=r;
  for(int i=1;i<=n;i++){V turn=ringPoint(i,n),t=x*turn.x+y*turn.y;
   face(a+s*r,a+t*r,b+t*r2,b+s*r2,m,s,t,t,s);
   if(caps){tri(a,a+t*r,a+s*r,m);tri(b,b+s*r2,b+t*r2,m);}s=t;}
 }
 void ball(V p,V s,Col m,int n=10,int k=6,float rough=0,uint32_t seed=0){
  auto f=[&](int i,int j){
   V turn=ringPoint(j,k*2);
   return ringPoint(i,n)*turn.y-Z*turn.x;
  };
  auto g=[&](V a,int i,int j){return p+V{a.x*s.x,a.y*s.y,a.z*s.z}*(1+rough*(hash01(seed+i%n+j*n)-.5f));};
  for(int j=0;j<k;j++)for(int i=0;i<n;i++){
   V a=f(i,j),b=f(i+1,j),c=f(i+1,j+1),d=f(i,j+1);
   face(g(a,i,j),g(b,i+1,j),g(c,i+1,j+1),g(d,i,j+1),m,a,b,c,d);
  }
 }
};
struct Camera{V p;float yaw,pitch,fov;
 V forward()const{return V{sinf(yaw),cosf(yaw)}*cosf(pitch)+Z*sinf(pitch);}
 V right()const{return {cosf(yaw),-sinf(yaw)};}
};
inline Camera aim(V p,V target,float fov){V d=target-p;return {p,atan2f(d.x,d.y),asinf(unit(d).z),fov};}
struct Scene:Mesh{
 int site=0;double year=2014.3;float shadowRange=90;V sun{-.55,.36,.88};float cloud=.28;
 const vector<V>& footprint(int)const;
 // Retain complete work packages only between changes to their geometry.
 // Deforming pieces stay in v. Record intervening ranges in their original
 // order, so a cached frame and a cold seek have identical depth ties.
 struct Package{
  int site=-1,key=-1;
  uint64_t revision=0;
  Vertices mesh;
  V origin,ex,ey;
 };
 struct Span{int slot;uint32_t first,count;};
 static constexpr int slots=64;
 array<Package,slots> packages;
 vector<Span> draws;
 bool caching=false;
 size_t cursor=0,reused=0;
 size_t vertexCount()const{
  size_t n=0;for(auto s:draws)n+=s.count;return n;
 }
 void flush(){
  if(v.size()>cursor)draws.push_back({-1,uint32_t(cursor),uint32_t(v.size()-cursor)});
  cursor=v.size();
 }
 // Distinguish both open intervals and exact instants (>, >=, <, <=).
 int period(initializer_list<double> dates)const{
  int k=0;
  for(double t:dates)k+=(year>=t)+(year>t);
  return k;
 }
 // Tree detail is selected relative to the surveyed camera for the date.
 // Include lane changes, seasonal foliage and fleet turnover in street keys.
 int streetPeriod(initializer_list<double> dates)const{
  int props=period({1977,1977.97,1978,1991,1995,1998,2011,2013,2013.5,2014.9,2016,2016.1,2017.7,2019.2,2021.1});
  if(site==0)props+=period({2016.08,2016.19,2017.41});
  if(site==1)props+=period({2014.86,2014.865,2015.23,2015.31,2016.61,2018.35});
  if(site==2)props+=period({2017.81,2020.43,2020.81,2021.03});
  return props+period(dates);
 }
 template<class F> void retain(int slot,int key,F generate){
  if(!caching||key<0){generate();return;}
  flush();
  Package& p=packages.at(slot);
  if(p.site!=site||p.key!=key){
   swap(p.mesh,v);
   v.clear();
   generate();
   swap(p.mesh,v);
   p.origin=origin;p.ex=ex;p.ey=ey;
   p.site=site;p.key=key;
   p.revision=++nextRevision;
  }else{
   origin=p.origin;ex=p.ex;ey=p.ey;reused+=p.mesh.size();
  }
  if(!p.mesh.empty())draws.push_back({slot,0,uint32_t(p.mesh.size())});
 }
 inline static uint64_t nextRevision=0;
 void build(bool useCache=false);void northTower();void beimen();void dome();void tpac();void context();void district();
 void person(V,float,int,bool=false);void digger(V,float,float);
 void tree(V,float,int);void spray(V,V,float,float,Col,Rng&,int);void car(V,float,Col,int type=0);void lamp(V,float,float=8);
 void drain(V,V);void cover(V,float=.38f);
 void street(V,V,float,int,bool=true);void fence(V,V,float,Col);void crane(V,float,float,float,Col);
 void board(V,V,V,float,Col);
 void building(vector<V>const&,float,int,Col);void scaffold(V,V,float,float,Col);
 Camera camera(int,float=-1)const;
};
struct Frame{int width,height;unsigned char* pixels;};
struct Renderer{
 Renderer(int,int); ~Renderer();Frame draw(const Scene&,Camera,bool);
 struct Impl;Impl* o;
};
