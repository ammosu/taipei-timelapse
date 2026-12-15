#include "scene.h"
#include <fstream>
struct Feature{char kind;int index,n;vector<V> points;};
static const vector<Feature>& plan(int site){
 static vector<Feature> plans[3];
 auto& result=plans[site];if(!result.empty())return result;
 const char* file[]={"beimen.plan","dome.plan","tpac.plan"};
 ifstream input(fs::canonical("/proc/self/exe").parent_path().parent_path()/"data"/file[site]);
 if(!input)throw runtime_error(string("missing plan ")+file[site]);
 Feature f;int count;
 while(input>>f.kind>>f.index>>f.n>>count){
  f.points.resize(count);for(auto&p:f.points)input>>p.x>>p.y;result.push_back(f);
 }return result;
}
const vector<V>& Scene::footprint(int index)const{
 auto& p=plan(site);for(auto& b:p)if(b.kind=='b'&&b.index==index)return b.points;
 throw runtime_error("missing plan feature");
}
void Scene::building(vector<V>const&points,float h,int floors,Col c){
 if(h<.1||points.size()<3)return;
 V center{};for(auto p:points)center+=p;center=center*(1.f/points.size());
 int type=c>>24;V top=Z*h;
 bool near=len(center)<(site?215:120);
 for(size_t i=0;i<points.size();i++){
  V a=points[i],b=points[(i+1)%points.size()],d=b-a;
  float w=len(d);if(w<.01)continue;
  int n=max(1,int(round(w/(type==17?3.35f:type==11?2.1f:2.9f))));
  quad(a,b,b+top,a+top,c,n,floors);
  tri(center+top,a+top,b+top,Concrete|0x888681);
  if(near&&w>.52){
   beam(a+top,b+top,.3,cement,.5);
   if(type==17){
    for(float z:{.7f,5.1f,10.3f,15.3f,h-.71f,h-.35f})if(z<h)beam(a+Z*z,b+Z*z,.61,tint(cement,.83),.34);
    for(int j=0;j<n;j++){
     V p=a+d*(float(j)/n);beam(p,p+top,.41,Concrete|0xb9a081);
     box(p+Z*10.37,{.77,.72,.46},Concrete|0xa18d74);
    }
   }else if(floors>4&&w>1.3){
    for(int j=1;j<floors;j++){
     V p=Z*(h*j/floors);
     beam(a+p,b+p,.23,(c&0xffffff)|Concrete,.22);
    }
   }
  }
 }
 if(floors>3&&near){
  box(center+top+Z*1.18,{4.5,5.3,2.36},cement);
  tube(center+top+X*3,center+top+X*3+Z*2.2,1.12,iron,12,-1,true);
 }
}
void Scene::street(V a,V b,float w,int lanes,bool mark){
 V d=b-a;float l=len(d);if(l<.05)return;
 V u=unit(d),s=unit(cross(u,Z)),mid=(a+b)*.5f;
 rect(mid,u*(l+.55),s*w,road);
 if(!mark)return;
 for(int i=0;i<=lanes;i++){
  V p=a+s*((float(i)/lanes-.5f)*(w-.43f))+Z*.018;
  if(!i||i==lanes)rect(p+d*.5,d,s*.124,0xd6d2bc);
  else for(float x=0;x<l-1;x+=7)rect(p+u*(x+1.23),u*2.46,s*.136,0xdbd9ce);
 }
}
void Scene::context(){
 local();Rng rand{73};
 auto block=[&](V p,float w,float l,float h,Col c){
  V a=X*(w*.5f),b=Y*(l*.5f);building({p-a-b,p+a-b,p+a+b,p-a+b},h,max(1,int(h/3.6f)),c);
 };
 for(const auto&f:plan(site)){
  int i=f.index;auto &poly=f.points;
  if(f.kind=='r'){
   if(site==2&&(i==62||i==64))continue;
   if(site==1&&(i==0||i==1||i==10||i==11||i==32))continue;
   if(!site&&(year<1920||i==44||i==52||i==48))continue;
   for(size_t j=1;j<poly.size();j++){
    auto p=poly[j-1],q=poly[j];p.z=q.z=.025f+.00031f*i;
    street(p,q,f.n?f.n*3.25f+1.1f:6.6f,max(1,f.n),year>=1960);
   }continue;
  }
  if(f.kind!='b')continue;
  int levels=f.n?f.n:3+int(hash01(i)*6);
  float h=levels*3.42;Col c=Facade|tint(0xc4b6a7,.71+.35*hash01(i*375));
  if(site==2){
   if(i==10||i==5||i==3)continue;
   if(i==4){levels=14;h=51.8;c=Facade|0xc3b6a2;}
   if(i==2||i==25){levels=4;h=14.7;}
  }
  if(site==1){
   if((i>=21&&i<=26)||i==34||i==35)continue;
   if(i<8||i==12||i==13){h=i==2?10.6:8.4;levels=2;c=Facade|0xa09787;}
   if(i==11){if(year<2011.5)continue;h=54.5;levels=13;c=Curtain|0x526773;}
   if(i==10){h=51;levels=12;c=Facade|0xd3c9be;}
   if(i==8){h=30;levels=7;}
  }
  if(site==0){
   if(i==1||i==23||i>=115)continue;
   if(i==4&&year<2015.14){h=13.61f;levels=4;}
   if(i==19&&year>1973){
    V p{118.6,-49.01,10.3},d=unit(V{1,-.261});
    Col signs[]={0x5d2920,0x455774,0x1b5965,0x91554b,0xc59b55,0x52555f};
    for(int j=0;j<11;j++){
     V a=p+Z*(3.76*j);obox(a,d*15.1,cross(d,Z)*.77,Z*2.451,signs[(j*5+2)%6]);
     for(int k=0;k<5;k++)obox(a+d*(-6.76+k*3.01),d*.073,cross(d,Z)*.96,Z*2.62,iron);
    }
   }
   if(i==13){if(year<1928)continue;h=20.6*step(year,1928,1930);levels=4;c=Post|0xbea384;}
   else if(i==20){
    if(year<2015.15)continue;
    h=80*step(year,2015.15,2016.48);c=year<2017.63?Net|0x9b9181:Facade|0x33343a;
    if(year>=2017.63){
     for(size_t j=0;j<poly.size();j++){
      V a=poly[j],b=poly[(j+1)%poly.size()],d=b-a;
      if(len(d)<3)continue;
      int n=roundf(len(d)/3.71);
      for(int k=0;k<n;k++)beam(a+d*(float(k)/n),a+d*(float(k)/n)+Z*h,.58,0x6b6e75);
      for(int k=2;k<25;k++)beam(a+Z*(3.07*k),b+Z*(3.07*k),.657,0x73747c,.47);
     }
    }
   }else if(i==39){
    if(year<1968)continue;
    h=36.65;levels=10;c=Facade|0xa69983;
    for(int j=0;j<13;j++){
     V a=poly[j],b=poly[j+1],u=unit(b-a),s=cross(Z,u);
     if(len(b-a)<.71)continue;
     for(int k=1;k<10;k++){
      V z=Z*(h*k/10);
      if(hash01(i*33+k+114*j)>.6){
       V p=(a+b)*.5+z+s*.39+Z*.48;
       obox(p,u*.998,s*.57,Z*.62,0xc0bbae);
       tube(p+s*.272,p+s*.308,.241,0x47453e,9,-1,true);
      }
     }
     obox((a+b)*.5+Z*3.36,u*len(b-a),s*1.78,Z*.54,0x524e44);
     beam(a+s*.15,a+s*.15+Z*h,.14,0x796d5c);
    }
   }else if(i==19){if(year<1973)continue;h=56;c=Facade|0xb9aba0;}
   else if(i==21){if(year<1918)continue;h=13;c=Post|0xab8264;}
   else if(year<1955+hash01(44*i)*32){
    if(year<1906+hash01(i)*20)continue;
    h=6;levels=2;c=Facade|0x987e65;
   }
  }
  building(poly,h,levels,c);
 }
 if(!site&&year>1975){
  block({190,-82},34,35,74,Curtain|0x587083);
  for(int i=0;i<21;i++)box({190,-82,3.65f*i},{34.43,35.41,.76},Concrete|0xd2caca);
  block({-98,-60},27,23,42,Facade|0x8e8374);
  block({-58,-108},27,31,33,Facade|0xb49282);
  block({-78,-118},28,22,46,Facade|0x867f76);
  for(int j=0;j<17;j++){
   V p{-7.4f-j*1.06f,-82.1f-j*6.71f,4.42};
   box(p,{1.03,2.61,5.64},j%4==0?0xae5441:j%4==1?0x376373:j%4==2?0xdeae6a:0xa06560);
  }
  block({250,-92},40,39,114,Curtain|0x354150);
  for(int i=0;i<32;i++)box({250,-92,3.66f*i},{40.71,39.65,.64},Concrete|0x847b75);
  box({250,-92,139},{3.77,3.74,10.5},cement);tube({250,-92,144},{250,-92,152},.34,iron);
  block({250,-92},33,31,127,Curtain|0x596779);
  block({250,-92},19,17,135,Facade|0x8d8581);
  block({87,-111},30,41,47,Curtain|0x695957);
  block({15,-295},31,29,76,Curtain|0x626b78);
  if(year>1978){
   for(int i=0;i<14;i++){
    V a=V{89,45,0}+X*(i*5);tree(a,4+hash01(i)*3.1,4000+i);
   }
   if(year<2017){
    block({67,22},24,8,6,Facade|0x8a6956);
    for(int i=0;i<12;i++)tree({64.f+i*2.81f,26.87f+i*.26f,.024},5.4f+hash01(i)*2.7f,1341+i);
   }
  }
  if(year<2016.5){
   V p{62,8,11},d=unit(V{.34,.94,0}),n=cross(d,Z);
   for(float a:{-1.f,1.f}){
    tube(p+d*(a*9)-Z*12,p+d*(a*9)+Z*9.35,.237,iron);
    for(int j=0;j<4;j++)beam(p+d*(a*9)+Z*(-11+j*4),p+Z*(-7+j*4),.13,iron);
   }
   for(int j=0;j<3;j++)obox(p+Z*(3.4*j),d*21,n*.44,Z*3.26,j==0?0x246352:j==1?0xc3b99a:0x2b3856);
   V b{-25,-33,39.6};d=unit(V{.82,-.57});n=cross(Z,d);
   obox(b,d*15,n*.35,Z*5.7,year>2011?0xbf8b48:0x4a4543);
   for(int k=0;k<8;k++){
    V q=b+d*(-6.98f+k*1.983f);beam(q-Z*5,q+Z*3.43,.123,iron);beam(q+Z*3.42,q+Z*3.42+n*1.31,.067,iron);
    beam(q-Z*5-n*3.41,q+Z*2.43,.106,iron);
   }
   for(float z:{5.f,8.f,12.f,16.f,21.f}){
    V a=b+Z*(z-39.6f)+n*.47;
    obox(a,d*15,n*.34,Z*2.1,z==16?0xd29a9c:0x4c6f70);
    for(int i=-3;i<4;i++)obox(a+d*(2.1f*i)+n*.188,d*.148,n*.12,Z*2.17,iron);
   }
  }
 }
 if(site||year>1945){
  for(int i=0;i<235;i++){
   float a=rand(0,tau),r=rand(site?338:268,640);
   V p=dir(a)*r;float h=rand(18,64)*(site||year>1972?1:.26);
   if(i%11==1&&year>1985)h*=1.66;
   if(!site&&p.x>0&&p.y>0)h*=.31f;
   if(!site&&p.x>0&&p.y>-p.x*.53)h*=.43f;
   if(site==1&&p.x>226&&p.y>-139&&p.y<118)h*=.55f;
   block(p,rand(16,44),rand(19,47),h,i%5==1?Curtain|0x485e6b:Facade|tint(0xb1a79c,rand(.7,1.14)));
  }
 }
 // Low- and mid-rise infill outside the surveyed block. Keep the main road corridors open.
 if(site||year>=1964){
  Rng urban{26446};
  for(int j=-16;j<=34;j++)for(int i=-29;i<=25;i++){
   float x=i*37+urban(-3,3),y=j*37+urban(-3,3);
   float radius=sqrtf(x*x+y*y);
   if(radius<(site==1?332.f:site==2?258.f:259.f)||radius>1290)continue;
   if(site==1&&((x>0&&abs(y+123+x*.038)<34)||(x>0&&y< -120&&x<347)))continue;
   if(site==2&&x>142&&y>0)continue;
   if(!site&&y>-.39f*x&&x>0)continue;
   if(y< -328&&x< -75)continue;
   if(urban()<.18)continue;
   float h=urban(13,54)*(year<1975?.43f:1.f);if(urban()>.923f)h*=1.87;
   float w=urban(19,32),d=urban(19,33);
   Col c=tint(urban()<.093?Curtain|0x466071:Facade|0xb1a295,urban(.65,1.18));
   block({x,y},w,d,h,c);
   if(radius<740){
    box({x+4,y-2,h+1.67f},{w*.41f,d*.44f,3.34},Concrete|0x88857d);
    if(urban()<.37)box({x+4,y-2,h+3.64f},{w*.45f,d*.46f,.52},urban()<.5?0x536977:0x92614e);
   }
  }
 }
 // Two irregular ridgelines give street views a distant horizon and conceal the mesh boundary.
 for(int layer=0;layer<2;layer++){
  auto point=[&](int i){
   float a=tau*i/268;
   float h0=site==2?106:69;
   float h=h0+layer*52.f+23*sinf(3*a+layer)+27*sinf(7*a+1.37*layer)+17*sinf(17*a)+hash01(i%268+layer*512)*17;
   if(site==2&&cosf(a)>.25)h*=1.35f;
   return dir(a)*(layer?1681.f:1211.f)+Z*h;
  };
  for(int i=0;i<268;i++){
   V a=point(i),b=point(i+1);Col c=layer?0x71858d:0x5a7372;
   V l=a*.79f,r=b*.79f;l.z=r.z=-2;
   quad(l,r,b,a,tint(c,.913f+.146f*hash01(i)));
  }
 }
}
