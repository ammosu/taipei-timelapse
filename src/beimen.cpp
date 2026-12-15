#include "scene.h"
#include <ft2build.h>
#include FT_FREETYPE_H
namespace {
constexpr V center{1.35,1,.05};
constexpr float angle=-14.8f*rad;
constexpr double demolition=2016.+37./366.;
constexpr Col stone=Stone|0x7e786f,trim=Concrete|0x867665,coal=Concrete|0x3c3936;
void plaque(Mesh&m,float y){
 m.box({0,y,6.04},{2.79,.14,1.09},Concrete|0x5d574b);
 m.box({0,y+.078f,6.04},{2.5,.04,.85},0x352e26);
 for(int s:{-1,1}){
  m.box({0,y+.125f,6.04f+s*.45f},{2.65,.05,.038},0xc1ac82);
  m.box({s*1.29f,y+.125f,6.04},{.04,.05,.93},0xc1ac82);
 }
 static vector<array<float,4>> strokes;
 if(strokes.empty()){
  FT_Library library;FT_Face face;
  if(!FT_Init_FreeType(&library)&&!FT_New_Face(library,"/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc",3,&face)){
   FT_Set_Pixel_Sizes(face,0,48);
   for(int i=0;i<3;i++){
    FT_Load_Char(face,L"承恩門"[i],FT_LOAD_RENDER);auto b=face->glyph->bitmap;
    for(unsigned j=0;j<b.rows;j++)for(unsigned x=0;x<b.width;){
     if(b.buffer[j*b.pitch+x]<96){x++;continue;}
     unsigned a=x++;while(x<b.width&&b.buffer[j*b.pitch+x]>=96)x++;
     strokes.push_back({(i-1)*.713f-((a+x)*.5f-b.width*.5f)*.014f,6.04f+(b.rows*.5f-j)*.014f,(x-a)*.014f,.015f});
    }
   }FT_Done_Face(face);FT_Done_FreeType(library);
  }
 }
 for(auto a:strokes)m.rect({a[0],y+.12f,a[1]},X*a[2],Z*a[3],0xfbd78e);
}
void gate(Mesh&m,double year){
 constexpr float w=7.5f,d=5.66f,H=5.53f,R=1.94f,spring=2.68f;
 Col red=year<1939?(27u<<24)|0x948d82:Plaster|0xa43a32;
 m.local(center,angle);
 for(int s:{-1,1}){
  m.box({s*(w+R)*.5f,0,H*.5f},{w-R,d*2,H},stone);
  m.box({s*(w+R)*.5f,0,.14},{w-R+.06f,d*2+.15f,.28},Concrete|0x77736a);
  for(float end:{-1.f,1.f})m.box({s*(R+.178f),end*(d-.31f),spring*.5f},{.365,.67,spring},trim);
 }
 for(int i=0;i<32;i++){
  auto arc=[&](int j,float r){return V{cosf(pi*j/32)*r,0,spring+sinf(pi*j/32)*r};};
  V a=arc(i,R),b=arc(i+1,R),c=arc(i,R+.37),e=arc(i+1,R+.37);
  m.quad(a-Y*d,b-Y*d,b+Y*d,a+Y*d,tint(stone,.68));
  for(int s:{-1,1}){
   auto p=Y*(d*s),off=p+Y*(.022f*s);
   m.quad(a+p,b+p,{b.x,p.y,H},{a.x,p.y,H},stone);
   m.quad(a+off,b+off,e+off,c+off,tint(trim,.84+.22*hash01(i)));
   m.quad(c+off,e+off,e+p,c+p,coal);
  }
 }
 m.rect({0,0,H},X*(w*2),Y*(2*d),stone);
 m.rect({0,0,.017},X*4.1,Y*(2*d),Paving|0x68655f);
 // Square lights and the two aligned circular openings are hollow.
 for(float s:{-1.f,1.f}){
  auto wall=[&](float l,float r,float z,float top){
   if(r>l&&top>z)m.box({(l+r)*.5f,s*(d-.28f),(top+z)*.5f},{r-l,.56f,top-z},red);
  };
  constexpr float z=7.58f,rr=.656f;
  wall(-w,w,H,6.87);wall(-w,w,8.29,9.87);
  for(float q:{-1.f,1.f}){
   float x=3.76f*q;
   wall(min(w*q,x+.53f*q),max(w*q,x+.53f*q),6.87,8.29);
   wall(min(x-.53f*q,rr*q),max(x-.53f*q,rr*q),6.87,8.29);
   for(float a:{-1.f,1.f}){
    m.box({x,d*s,z+.677f*a},{1.23,.153,.134},trim);
    m.box({x+.539f*a,d*s,z},{.112,.13,1.28},Concrete|0x754839);
   }
  }
  wall(-rr,rr,6.87,z-rr);wall(-rr,rr,z+rr,8.29);
  for(int j=0;j<40;j++){
   auto pt=[&](int i){return V{rr*cosf(i*tau/40),d*s,z+rr*sinf(i*tau/40)};};
   V a=pt(j),b=pt(j+1);float top=j<20?z+rr:z-rr;
   m.quad(a,b,{b.x,b.y,top},{a.x,a.y,top},red);
   m.quad(a,b,b-Y*(s*.56),a-Y*(s*.56),tint(red,.46));
   m.tube(a,b,.044,tint(red,.83),5);
  }
  // Brick-lined doorway on each short wall.
  float x=w*s;
  for(float side:{-1.f,1.f}){
   m.box({x-s*.28f,side*(d+.68f)*.5f,7.70},{.56,d-.68f,4.34},red);
   m.box({x,side*.828f,6.69},{.075,.31,2.32},Stone|0xa5623c);
  }
  for(int j=0;j<20;j++){
   auto pt=[&](int i,float r){return V{x,r*cosf(i*pi/20),7.85f+r*sinf(i*pi/20)};};
   V a=pt(j,.68),b=pt(j+1,.68);
   m.quad(a,b,{x,b.y,9.87},{x,a.y,9.87},red);
   m.quad(a,b,b-X*(s*.56f),a-X*(s*.56f),tint(red,.46));
   V e=X*(s*.042f);m.quad(a+e,b+e,pt(j+1,.98)+e,pt(j,.98)+e,Stone|0xa5623c);
  }
  m.box({x-s*.24f,0,5.63},{.79,1.82,.18},trim);
 }
 if(year>1939)plaque(m,d+.063);
 else {
  m.box({0,d+.059f,6.05},{2.73,.16,1.04},Concrete|0x9a8b77);
  m.box({0,d+.149f,6.05},{2.52,.028,.84},Concrete|0x827967);
  m.box({0,d+.172f,6.05},{2.43,.029,.75},Concrete|0x9b9282);
 }
 for(float side:{-1.f,1.f}){
  m.rect({side*(w-.655f),0,7.18},Y*2.1,Z*3.29,0x1f1915);
  for(float j:{-1.f,1.f})m.rect({j*3.77f,side*(d-.711f),7.575},X*1.461,Z*1.74,0x191715);
 }
 // Deep, dark reveal, with a line of sight through the two circular apertures.
 for(float side:{-1.f,1.f}){
  m.rect({0,side*4.982f,8.87},X*12.34,Z*1.19,0x29231f);
  m.rect({0,side*4.982f,6.224},X*12.34,Z*1.336,0x2d231b);
 }
 if(year>1960){
  m.rect({-7.513,3.11,7.62},Y*2.03,Z*.96,Concrete|0xd9cdc0);
  for(int k=0;k<5;k++)m.rect({-7.522,3.11f,7.44f+.093f*k},Y*1.74,Z*.009,0x9c9385);
 }
 m.rect({0,0,9.71},X*14.4,Y*10.78,0x1b1715);
 m.rect({0,0,5.555},X*14.4,Y*10.78,0x211811);
 // The hips lift toward each corner, with three separately swept swallowtail ridges.
 auto roof=[](float x,float y){
  float a=abs(x)/7.87f,b=abs(y)/6.03f;
  float k=1-max(b,max(0.f,(abs(x)-4.32f)/3.55f));
  return V{x,y,10.08f+(2.27f-.69f*step(abs(x),1.94,2.85))*powf(max(0.f,k),1.26f)+.62f*powf(a*b,3.4f)+.067f*a*a};
 };
 m.box({0,0,9.86},{15,11.32,.31},tint(red,.8));
 for(int side:{-1,1}){
  for(int i=0;i<60;i++)for(int j=0;j<15;j++){
   float x=-7.87f+15.74f*i/60,xx=x+15.74f/60,y=side*6.03f*j/15,yy=side*6.03f*(j+1)/15;
   V a=roof(x,y),b=roof(xx,y),c=roof(xx,yy),e=roof(x,yy);
   m.quad(a,b,c,e,Tile|0xa64f32,1,1.6);
   if(i<60&&abs(x)<4.24f+3.58f*j/15)m.tube(a,e,.079f,Concrete|tint(0xd17751,.871+.21*hash01(i)),8,-1,j==14);
   if(j==14){
    m.beam(e-Z*.084,c-Z*.084,.19,coal,.18);m.beam(e-Z*.208,c-Z*.208,.15,trim,.08);
    m.quad(e-Z*.17,c-Z*.17,V{xx,yy,9.844f},V{x,yy,9.844f},coal);
    m.quad({x,yy,9.844f},{xx,yy,9.844f},{xx,side*5.63f,9.78},{x,side*5.63f,9.78},coal);
   }
  }
  for(int i=0;i<46;i++){
   float x=side*7.87f,y=-6.03f+12.06f*i/46,yy=y+12.06f/46;
   V a=roof(x,y),b=roof(x,yy);m.beam(a-Z*.085,b-Z*.085,.18,coal,.17);m.beam(a-Z*.2,b-Z*.2,.14,trim,.072);
   m.quad(a-Z*.17,b-Z*.17,{x,yy,9.844},{x,y,9.844},coal);
   m.quad({x,yy,9.844},{x,y,9.844},{side*7.47f,y,9.77},{side*7.47f,yy,9.77},coal);
   V last=a;for(int j=1;j<=8;j++){
    V next=roof(x-side*3.55f*j/8,y*(1.f-j/8.f));m.tube(last,next,.061,Concrete|0xbf623b,6);last=next;
   }
  }
  for(int q:{-1,1}){
   V a=roof(q*4.32,0);
   for(int j=1;j<=24;j++){
    float f=j/24.f;V b=roof(q*(4.32+f*3.55),side*f*6.03)+Z*(.12+.62*powf(f,12));
    m.beam(a,b,.176,coal,.21);m.tube(a+Z*.105,b+Z*.105,.046,trim,6);a=b;
   }
  }
 }
 for(int k=-1;k<=1;k++){
  float axis=k*3.58f,extent=k?1.41f:2.21f;
  auto ridge=[&](float t){float x=axis+extent*t;
   return V{x,0,12.56f-.59f*abs(k)+.36f*t*t+.68f*powf(abs(t),8)};};
  for(int j=0;j<36;j++){
   float f=-1+j/18.f;V a=ridge(f),b=ridge(f+1.f/18);
   V l=roof(a.x,0),r=roof(b.x,0);
   m.quad(a,b,r,l,cement);m.beam(a,b,.19,coal,.19);m.tube(a+Z*.107,b+Z*.107,.046,trim,7);
   m.beam(a-Z*.18,b-Z*.18,.15,trim,.11);
  }
  for(float q:{-1.f,1.f})for(float side:{-1.f,1.f}){
   float x=axis+q*extent*.96f;V a=ridge(q*.96);
   for(int j=1;j<=14;j++){
    float t=j/14.f;V b=roof(x,side*t*5.57f)+Z*(.22f+.24f*powf(t,8));
    m.beam(a,b,.185,coal,.265);m.tube(a+Z*.14,b+Z*.14,.04,trim,6);a=b;
   }
  }
 }
 m.local();
}
V path(float x){
 float y=x< -21?30.5f-.48f*(x+21)-.0037f*(x+21)*(x+21):
  x<47?30.5f-.48f*(x+21)-.0012f*(x+21)*(x+21):
  -7.68f-.57f*(x-47)+.00293f*(x-47)*(x-47);
 return {x,y,8.92f*min(1.f,sat((175-x)/112))};
}
V edge(float x,float r,float h=0){V u=path(x+.1)-path(x-.1);return path(x)+unit(cross(u,Z))*r+Z*h;}
float removal(float x){return .9f+abs(x-6)*.03f;}
void broken(Scene&m,V p,V side,V out,int seed,float width=16){
 Rng r{(unsigned)seed};int n=int(width*3.6);
 auto f=[&](float y,float z,float x=0){return p+side*y+Z*z+out*x;};
 for(int j=0;j<n;j++){
  float a=(float(j)/n-.5f)*width,b=a+width/n;
  float depth=abs(a)<width*.32?1.93f:.53f;
  float l=r(0,.7);
  V A=f(a,-.01,l),B=f(b,-.04,r(0,.52)),C=f(b,-depth,r(0,.23)),D=f(a,-depth,r(0,.37));
  Col c=Concrete|tint(0x847f77,r(.69,1.3));
  m.quad(A,B,C,D,c);m.quad(A,B,f(b,0,-.25),f(a,0,-.25),c);
  m.tri(A,C,f(a,-depth*.42f,.36f+l),tint(c,.86));
  for(int k=0;k<3;k++){
   V prev=f(a,-r(.065,depth*.9),-.12);float ln=r(.54,2.82),s=r(-.6,.6),bend=r(.2,1.5);
   for(int u=1;u<=5;u++){
    float t=u*.2f;
    V pt=f(a+s*t+r(-.08,.08),-.17f-bend*ln*t*t+r(-.14,.14),ln*.46f*t+r(-.09,.09));
    m.tube(prev,pt,.016f,Steel|0x524c44,4);prev=pt;
   }
  }
 }
}
void excavator(Scene&m,V p,float angle,float phase,Col yellow=0xe5a023){
 V u=dir(angle),v=cross(Z,u);
 auto at=[&](float x,float y,float z){return p+u*x+v*y+Z*z;};
 auto B=[&](float x,float y,float z,float l,float w,float h,Col c){m.obox(at(x,y,z),u*l,v*w,Z*h,c);};
 auto side=[&](V a,V b,float w,float h,Col c){m.obox((a+b)*.5,b-a,v*w,unit(cross(b-a,v))*h,c);};
 Col dark=0x333535,chrom=Steel|0xc1c3ba;
 for(float s:{1.f,-1.f}){
  B(0,s*1.21,.53,3.56,.59,.93,dark);
  for(int i=0;i<6;i++){
   float x=i*.718f-1.795f;
   m.tube(at(x,s*.91,.53),at(x,s*1.53,.53),.46,0x363737,12,-1,true);
   m.tube(at(x,s*1.529,.53),at(x,s*1.546,.53),.287,0x686157,9,-1,true);
  }
  for(int i=0;i<21;i++)B(-2.07f+i*.21f,s*1.22,1.005,.152,.636,.073,0x4a4946);
 }
 m.tube(at(0,0,.47),at(0,0,1.39),1.13,0x2e3231,15,-1,true);
 B(-.39,0,1.71,4.05,2.85,.83,yellow);B(-1.55,0,2.314,1.68,2.64,.65,yellow);
 B(.58,.78,2.66,1.68,1.23,1.77,dark);B(.58,.78,2.83,1.74,1.28,1.24,Glass|0x203842);
 B(.602,.78,3.54,1.87,1.36,.136,yellow);B(-2.431,0,1.762,.112,2.49,.345,dark);
 for(int k=0;k<6;k++)B(-1.34,-1.335,2.13+k*.072,.72,.038,.037,dark);
 float sway=cosf(phase);
 V a=at(.75,-.34,1.97),b=at(2.42,-.34,4.68f+.41f*sway),c=at(5.07,-.34,6.12f+.91f*sway),d=at(6.53+.63f*sinf(phase),-.34,2.52f+1.3f*sway);
 side(a,b,.62,.76,yellow);side(b,c,.63,.67,yellow);side(c,d,.51,.62,yellow);
 for(float s:{-1.f,1.f}){
  V t=v*(s*.385);
  auto cylinder=[&](V x,V y){m.tube(x,mix(x,y,.67f),.124,dark,8);m.tube(mix(x,y,.65f),y,.074,chrom,7);};
  cylinder(a+t+u*.69,b+t+u*.66);
  cylinder(b+t+Z*.51,c+t+Z*.64+u*.19);
  cylinder(c+t-u*.34,d+t-u*.42);
 }
 for(V t:{a,b,c,d})m.tube(t-v*.41,t+v*.41,.172,dark,9,-1,true);
 side(d,d+u*.25-Z*1.41,.513,.715,0x494a48);
 m.tube(d+u*.25-Z*1.38,d+u*.392-Z*2.22,.169,iron,7,.047,true);
}
void branch(Scene&m,float day){
 if(m.year<1976.47||day>5.8)return;
 auto point=[](float t){
  return V{-20.6f-68*t*t,30.2f-51*t+2*t*t,8.92f*min(1.f,1.79f*(1-t))};
 };
 auto f=[&](float t,float k,float h){V a=point(t);return a+unit(cross(point(t+.001)-point(t-.001),Z))*k+Z*h;};
 for(int i=0;i<26;i++){
  float t=i/26.f,w=(i+1)/26.f;float gone=.62f+4.35f*t;
  if(m.year<1976.58+t*.62||day>gone)continue;
  auto ribbon=[&](float y,float h,float yy,float hh,Col c){m.quad(f(t,y,h),f(w,y,h),f(w,yy,hh),f(t,yy,hh),c);};
  ribbon(-4.1,-.029,4.1,-.029,road);ribbon(-3.04,-1.42,3.04,-1.42,cement);
  if((i==8||i==14||i==20)&&i>0&&i<23){
   V a=f(t,0,-1.18);V b=a;b.z=.02;
   m.beam(a,b,2.72,cement,2.91);m.beam(f(t,-3.89,-1.25),f(t,3.89,-1.25),3.16,cement,1.01);
  }
  for(int s:{-1,1}){
   ribbon(s*3.04,-1.42,s*4.1,-.37,cement);ribbon(s*4.1,-.37,s*4.1,.035,cement);
   if(i>4){
    m.beam(f(t,s*4.1,.19),f(w,s*4.1,.19),.45,cement,.565);
    m.tube(f(t,s*4.1,.78),f(w,s*4.1,.78),.074,iron,6);m.beam(f(t,s*4.1,.34),f(t,s*4.1,.79),.12,iron);
    ribbon(s*3.58,-.009,s*3.71,-.009,white);
   }
  }
  if(day>=gone-4.35/26)broken(m,point(t),unit(f(t,1,0)-point(t)),unit(point(t)-point(w)),i,8.17);
 }
}
void siteworks(Scene&m){
 float day=(m.year-demolition)*366.;
 bool restore=m.year>2024.918;
 if(restore||(day>-4&&day<11)){
  m.local(center,angle);
  for(int i=0;i<4;i++){
   V corners[]={{-8.51,6.53},{8.51,6.53},{8.51,-6.53},{-8.51,-6.53}};
   V a=corners[i],b=corners[(i+1)%4],u=b-a;
   float h=restore?13.45f*step(m.year,2024.918,2025.05):9.75f*min(step(day,-4,-.15),step(day,11,7));
   if(h<.1)continue;
   if(restore){m.scaffold(a,b,.05,h,Net|0x5a736d);continue;}
   Col frame=Steel|0x754536;
   int n=(i%2)?4:6;
   for(int j=0;j<n;j++){
    V p=a+u*(float(j)/n),q=p+u*(1.f/n);
    m.beam(p,p+Z*h,.17,frame);
    for(float z=0;z<h;z+=3.3){
     V k=Z*min(h,z+3.3f);
     m.beam(p+k,q+k,.16,frame);
     m.beam(p+Z*z,q+k,.067,iron);
     if((i==0||i==3)&&z<=4)m.quad(p+Z*z,q+Z*z,q+k,p+k,Net|0x47645c);
    }
   }
  }
  m.local();
 }
 if(day< -3||day>=11)return;
 for(int j=0;j<2;j++){
  float s=j==0?1:-1;
  for(int i=0;i<13;i++){
   if(day>7.2+hash01(i+j*31)*3.78)continue;
   float x=-87+14*i;V a=edge(x,10*s),b=edge(x+14,10*s);a.z=b.z=.075;
   if(j&&x<20&&x>-46)continue;
   m.fence(a,b,1.87,Concrete|0xe1e0d9);
   for(int k=0;k<5;k++){
    V p=mix(a,b,float(k)/5)+V{.4f*s,.85f*s,0};
    m.box(p+Z*.034,{.49,.49,.074},0x454343);
    m.tube(p,p+Z*.84,.224,0xe65722,9,.038);
    m.tube(p+Z*.42,p+Z*.55,.143,white,9,.111);
   }
  }
 }
 if(day<0)return;
 for(int i=0;i<70;i++){
  float x=-110+4*i;
  float brokenAt=removal(x);
  if(day<brokenAt||day>6.78+.221*hash01(i))continue;
  Rng r{uint32_t(i*701)};
  V g=path(x),q=path(x+4);g.z=q.z=.122;
  m.rect((g+q)*.5f,unit(q-g)*5.15f,unit(cross(Z,q-g))*17,Dirt|0x807970);
  // Work outward from the gate, shifting debris to stockpiles before hauling it away.
  double clear=clamp(max(double(brokenAt)+.62,3.06+2.25*hash01(i+87)+abs(x-5)*.009),3.2,6.63);
  float pile=1-step(day,clear-.59,min(7.,clear+1.1));
  for(int j=0;j<73;j++){
   float u=r(-7.53,7.53),h=(1-abs(u/8.f))*pile;
   V p=edge(x+r(-1.41,2.51),u);p.z=.127f+.25f*h;
   float d=r(.14,.781)*pile;
   if(d<.024)continue;
   Col debris=Concrete|tint(0x948c80,r(.61,1.26));
   if(j%4==0){
    V l=dir(hash01(517*i+j)*tau)+Z*(hash01(347*i+j)-.5f);
    V w=unit(cross(l,Z));
    m.obox(p,l*(d*2.24f),w*(d*1.14f),cross(w,l)*(d*.42f),debris);
   }else m.ball(p,{d*1.52f,d,d*(.39f+h*.62f)},debris,6,4,.63,r.i);
   if(j%7==0){
    V last=p;for(int k=1;k<5;k++){
     V q=p+V{r(-.21,.21)+.29f*k,r(-.15,.15)+.13f*k,sinf(float(k)*.64f)*r(.56f,.81f)}*pile;
     m.tube(last,q,.022,0x534a41,4);last=q;
    }
   }
  }
 }
 if(day>3.5&&day<6.72){
  float f=step(day,3.5,6.72);
  for(int j=0;j<2;j++){
   V p=path((j?-58:82)+(j?22:-22)*f);p.z=.21;
   V u=unit(V{1,-.45})*(j?1:-1),w=cross(Z,u);
   auto body=[&](float l,float a,float z,float length,float width,float h,Col c){
    m.obox(p+u*l+w*a+Z*z,u*length,w*width,Z*h,c);
   };
   body(0,0,1.12,8.2,2.51,.53,0x353636);body(2.91,0,1.99,2.39,2.59,2.68,0xe6b345);
   body(2.97,0,2.65,2.38,2.62,.97,glass);body(4.136,0,1.44,.14,2.17,.43,0x3a3532);
   body(-1.42,0,1.74,5.83,2.59,.75,0x4e615b);
   for(float e:{-1.f,1.f}){
    body(-1.41,1.232*e,2.4,5.89,.17,1.21,0x536960);
    for(int k=0;k<7;k++)body(-4.17+k*.884,1.32*e,2.4,.086,.14,1.23,0x415249);
    for(float x:{-3.f,-1.88f,2.91f}){
     V q=p+u*x+w*(1.25f*e)+Z*.61;
     m.tube(q-w*.31f,q+w*.31f,.595,0x202124,10,-1,true);
    }
   }
   body(-4.22,0,2.39,.23,2.52,1.21,0x526660);
   for(int i=0;i<17;i++){
    V loc=p+u*(-3.87f+i%6*.78f)+w*((i%3-1)*.56f)+Z*2.51;
    m.ball(loc,{.93f,.59f,.71f},Concrete|0x9e9687,6,4,.56,918+i);
   }
  }
 }
 if(day<6.97){
  float u=sat((day-1.1f)*.19f);
  excavator(m,{-12.5f-u*34,18.5f+u*6.2f,.091},-.58f+u*1.8f,day*6.55f);
  excavator(m,{6+u*39,21.7f-23*u,.092},-1.87f+.48f*sinf(day*3),day*10.45f,0x197976);
  excavator(m,{-28-21*u,5.12f-14*u,.05},1.54f+day*.41f,day*9.44f);
  for(int j=0;j<2;j++){
   V p{-43.f+76*j,23.f-9*j,.054};V b=p+Z*3.33;
   V u=dir(j?4.15f:-.89f);
   m.box(p+Z*.93,{3.1,7.72,1.76},0x354947);m.box(p+Z*2.03,{2.74,3.3,1.45},0xe89636);
   V tip=b+u*15+Z*(22+3*sinf(day*2));
   m.beam(b,mix(b,tip,.64f),.8,0xa62d22);m.beam(mix(b,tip,.6f),tip,.56,0x4b4947);
   m.tube(tip,tip-Z*(11+3*cosf(day)),.039,0x3d3833,5);
  }
 }
}

void bridge(Scene&m){
 double t=m.year;if(t<1976||t>demolition+7./366)return;
 float day=(t-demolition)*366;
 branch(m,day);
 for(int i=0;i<71;i++){
  float x=-110+4*i,xx=x+4;
  float arrive=1976.25f+.93f*abs(x-30)/145;
  float gone=removal(x);
  if(i%5==1&&t>=arrive-.24&&day<min(6.83f,gone+.88f)&&path(x).z>2.5){
   V a=edge(x== -6?-2.f:x,0,-1.3),b=a;b.z=.03;
   V u=unit(cross(Z,edge(xx,0)-edge(x,0)));
   m.obox((a+b)*.5,u*4.54,cross(u,Z)*1.67,a-b,cement);
   m.obox(a,u*11.5,cross(u,Z)*2.1,Z*.92,cement);
   for(int j:{-1,1})m.beam(a+u*(5.4*j),a+u*(2.45*j)-Z*1.84,1.72,cement,.84);
  }
  if(t<arrive||day>gone)continue;
  for(int s:{-1,1})if(day>removal(x+4*s)){
   float e=s<0?x:xx;broken(m,path(e),unit(edge(e,1)-path(e)),unit(path(xx)-path(x))*s,i+44);
  }
  auto ribbon=[&](float a,float b,float h,float k,Col c){
   m.quad(edge(x,a,h),edge(xx,a,h),edge(xx,b,k),edge(x,b,k),c);
  };
  for(int side:{-1,1}){
   ribbon(0,side*4.94,-1.94,-1.94,cement);ribbon(side*4.94,side*6.2,-1.94,-.61,cement);ribbon(side*6.2,side*8,-.61,-.37,cement);
   ribbon(side*8,side*8,-.38,.48,cement);ribbon(side*8,side*7.53,.48,.48,cement);ribbon(side*7.53,side*7.53,.48,0,cement);
   if(t>arrive+.21){m.tube(edge(x,side*7.75,.82),edge(xx,side*7.75,.82),.075,iron,7);
    m.beam(edge(x,side*7.75,.45),edge(x,side*7.75,.84),.11,iron);}
   if(t>1977.76){
    ribbon(side*.13,side*.22,.012,.012,0xe9bd57);
    ribbon(side*7.16,side*7.27,.012,.012,white);
    if(i%2)ribbon(side*3.55,side*3.67,.012,.012,white);
   }
  }
  ribbon(-7.69,7.69,0,0,t>arrive+.14?road:cement);
  m.beam(edge(x,0,-1.957),edge(xx,0,-1.957),.157,0x79756b,.182);
  if(x==-10&&t>1977.65&&day<.54)m.lamp(edge(-6,-7.79,.42),-1.44f,7.18f);
  if(i%6==0&&t>1977.67&&day<.6f&&i!=24){
   int s=(i%12)?-1:1;V p=edge(x,7.79*s,.4),q=p+Z*7.2,b=edge(x,5.05*s,7.92);
   m.tube(p,q,.102,iron,9,.068);m.tube(q,b,.067,iron);m.box(b,{.76,.48,.17},0x56575b);
  }
 }
}
}
namespace {
void rickshaw(Mesh&m,V p,float a){
 V u=dir(a),v=cross(Z,u);
 auto P=[&](float x,float y,float z){return p+u*x+v*y+Z*z;};
 Col wood=Bark|0x593c29,fabric=0xc1ab86;
 m.obox(P(0,0,.75),u*.735,v*.934,Z*.162,0x463126);
 m.obox(P(-.321,0,1.02),u*.1,v*.91,Z*.5,wood);
 m.obox(P(.515,0,.364),u*.432,v*.925,Z*.082,wood);
 for(float j:{-1.f,1.f}){
  V center=P(.023,.58*j,.595);
  for(int i=0;i<26;i++){
   auto w=[&](int n){return center+u*(.584f*cosf(tau*n/26))+Z*(.584f*sinf(tau*n/26));};
   m.tube(w(i),w(i+1),.029,0x29231d,5);m.beam(center,w(i),.012,0x837158);
  }
  m.tube(P(.05,j*.39,.56),P(2.34,j*.38,.72),.036,wood,7);
  m.tube(P(.36,j*.441,.77),P(.37,j*.49,1.71),.026,wood,6);
  m.tube(P(-.34,j*.441,.77),P(-.4,j*.49,1.71),.026,wood,6);
 }
 for(int i=0;i<8;i++){
  auto hood=[&](int j){return P(.61f*cosf(j*pi/8),0,1.58f+.34f*sinf(j*pi/8));};
  m.quad(hood(i)-v*.568,hood(i)+v*.568,hood(i+1)+v*.568,hood(i+1)-v*.568,fabric);
 }
}
void historical(Scene&m){
 double t=m.year;Rng r{142};m.local(center,angle);
 for(float s:{-1.f,1.f}){
  for(int i=0;i<103;i++){
   if(t>1901.32+2.63*(1.-float(i)/103)+.074*hash01(22*i))continue;
   float x=(7.45f+(i+.5f)*2.55f)*s;
   m.box({x,0,2.07},{2.555,5.2,4.21},Stone|0x756f66);
   m.box({x,2.24,4.44},{2.55,.68,.62},Concrete|0xb5a58c);
   m.box({x,-2.39,4.39},{2.55,.38,.55},Concrete|0x958978);
   m.box({x,2.24,5.08},{1.98,.665,.776},Concrete|0xb9a88d);
   m.box({x,2.24,5.508},{2.04,.719,.139},Concrete|0x978c7c);
   m.box({x,2.582,5.067},{.22,.025,.218},0x29251f);
  }
  if(t<1906){
   for(float x:{-3.76f,0.f,3.76f})for(int j=0;j<7;j++)m.box({x+float(j-3)*.183f,5.021f*s,7.58},{.179,.07,1.46},tint(Bark|0x695340,r(.72,1.17)));
   for(int j=0;j<22;j++){
    float x=r(27,120)*s,y=r(11,42);
    m.box({x,y,1.7},{6,7,3.4},Concrete|0xbca98c);
    for(float k:{-1.f,1.f})m.quad({x-3.5f,y,5},{x+3.5f,y,5},{x+3.5f,y+3.93f*k,3.23},{x-3.5f,y+3.93f*k,3.23},Tile|0x655f54,24,12);
   }
  }
 }
 if(t<1948){
  for(int j=0;j<22;j++){
   float x=r(-70,70),y=r(-67,-20);if(abs(x)<10)continue;
   m.tree({x,y,0},r(4.2,8.6),j+871);
   if(j%2==1&&t<1906)for(int q=0;q<3;q++){
    V p{x+q*5.31f,y-4.2f,0};m.box(p+Z*1.761,{5.2,6.7,3.52},Plaster|0xb6a27f);
    for(float k:{-1.f,1.f})m.quad(p+V{-2.77,0,5},p+V{2.77,0,5},p+V{2.77f,k*3.76f,3.43},p+V{-2.77f,k*3.76f,3.43},Tile|0x4f4a3d,21,13);
   }
  }
  m.rect({0,0,.012},X*5.6,Y*166,Dirt|0xbca98d);
  for(int j=0;j<2;j++)m.rect({j*1.48f-.74f,0,.017},X*.23,Y*120,Dirt|0xa69075);
  rickshaw(m,{-2,14,0},1.2);rickshaw(m,{5.5,9,0},.84);
  if(t>1902)rickshaw(m,{7.1,11,0},.9);
  // The 1934 view shows a low stack closing off the passage.
  if(t>=1933.75&&t<1936.25)for(int j=0;j<9;j++)for(int i=0;i<7;i++){
   V p{-2.04f+i*.652f+.291f*(j%2),5.75f,.094f+j*.155f};
   m.ball(p,{.392,.362,.104},tint(0x796e59,.79f+.28f*hash01(i*33+j)),7,4,.169,30+j);
  }
 }
 if(t>=1905&&t<1976){
  float h=3+step(t,1905,1935)*5;
  for(float s:{-1.f,1.f}){
   for(int i=0;i<8;i++)m.tree({s*(10.f+i*5.3f),r(-7,7),0},h*r(.72,1.24),i*156+15*s);
   m.tree({s*6.8f,8.2f,0},h*.88,73+int(s)*2);
  }
  for(int j=0;j<4;j++){
   float a=j*pi*.5f;
   V u=dir(a);m.street(u*19+Z*.068,u*88+Z*.068,11,2,t>1959);
  }
  for(int j=0;j<56;j++)m.street(dir(j*tau/56)*18+Z*.064,dir((j+1)*tau/56)*18+Z*.064,9,2,false);
  if(t>1918)for(float s:{-1.f,1.f})m.lamp({s*5.51f,11.13f,0},s>0?0:pi,4.38);
 }
 m.local();
}
void traffic(Scene&m){
 double t=m.year;
 if(t<1950)return;
 Col paint[]={0xf4ac22,0xd5d8d9,0x324054,0xa6a7a6,0x8a3532,0xd8d8cc,0x1f252a,0x547a91};
 if(t>1977.96&&t<demolition-.001){
  auto car=[&](float x,float r,Col c,int type=0){
   V f=path(x+2)-path(x-2);
   m.car(edge(x,r,.032),atan2f(f.y,f.x)+(r<0?pi:0),c,type);
  };
  if(t>=2013){
   car(-9.21,5.59,0xc74920,1);car(-20.83,5.13,paint[0]);
   car(.76,-1.73,0xb8b2a7);car(24,-5.42,paint[6]);
  }else{
   car(-4.4,5.43,0x83acb8);car(-7.45,-1.77,paint[1]);car(-2,-5.36,paint[3]);car(2.78,1.78,paint[5]);
  }
  for(int j=0;j<13;j++)car(35+j*7.8,((j%4)*2-3)*1.79,paint[j%8]);
  for(int j=0;j<8;j++)car(-46-j*8,((j%4)*2-3)*1.79,paint[j%8]);
 }
 for(int i=0;i<16;i++){
  float a=hash01(815+i);
  m.car({-6.6f+(i%2)*3.5f,-52.f-i*7.6f,.059},pi*.5f,paint[int(a*8)]);
  if(i<11)m.car({40+i*10.f,-20.61f-i*2.75f,.071},-.26,paint[(i*5)%8]);
 }
 if(t>=1977){
  for(int i=0;i<11;i++){
   float x=-58+i*9.54f,y=36-.091f*x-.0041f*(x+14)*(x+14);
   float a=atanf(-.091f-.0082f*(x+14));
   if(abs(x+22)>5&&(t<2016.21||x<4||x>25))m.car({x,y+(i%3-1)*3.5f,.069},a,paint[(i*5)%8],i==8?1:0);
   m.car({x+2.11f,y+13+(i%2)*3.6f,.059},a+pi,paint[(i+5)%8],i==4?1:0);
  }
  if(t>2016.27){
   if(t<2017.6){
    m.car({-15,35.89,.07},3.074,0x20242b);
    m.car({-8.5f,39.77f,.06},-.123,0xebe7db);
   }else if(t<2020.){
    m.car({-9.36,40.2,.073},-.104,0x579551,1);
    m.car({8.16,34.13,.077},-.155,0x9dab4f,1);
   }
   m.car({.14,28.61,.065},-.231,0x25323b,2);m.car({-7.40,30.18,.064},-.186,paint[6]);
   m.car({1.72,33.03,.06},-.265,0xedece3,2);
  }
 }
}
void landscape(Scene&m){
 double t=m.year;
 if(t<1976){historical(m);return;}
 m.local(center,angle);
 Rng r{748};
 float day=(t-demolition)*366;
 if(t<2016.82){
  m.rect({0,0,-.025},X*62,Y*47,lawn);
  m.rect({0,0,.023},X*4.8,Y*47,Paving|0x77786e);
  m.rect({0,0,.028},X*54,Y*3.67,Paving|0x818179);
  if(day<0){
   m.rect({0,0,.02},X*15,Y*32,Paving|0x807e72);
   for(int i=0;i<6;i++)m.tree({10.3f+2*i,8.55f,.06},1.65f,153+i);
   m.lamp({-9,9.53,.08},pi,4.38);
  }
 }else{
  float p=step(t,2016.82,2017.585);
  m.rect({0,0,-.046},X*90,Y*44,Paving|0xb3afa6);
  m.rect({0,0,.004},X*38,Y*28,lawn);
  for(int i=0;i<23;i++)if(p>i/24.f){
   float x=i*1.28f-14.08f;
   m.rect({x,0,.017},X*1.28,Y*19.04,Paving|0x88898a);
  }
  m.rect({0,0,.035},X*3.37,Y*45,Paving|0xd0ba96);
  m.rect({0,0,.039},X*58,Y*2.74,Paving|0xa09f99);
  if(p>.53){
   for(int i:{-1,1}){
    m.box({0,i*9.56f,.041},{29.48,.168,.138},Concrete|0x474b4b);
    m.box({i*14.74f,0,.041},{.172,19.13,.136},Concrete|0x444749);
    m.rect({0,i*12.77f,.028},X*41,Y*1.75,Paving|0xa1a09d);
   }
   for(int i=0;i<14;i++)m.rect({-21.8f-i*2,0,.006},X*.25,Y*25,Concrete|0x6d7071);
  }
 }
 m.local();
 if(t>2016.8){
  // Crescent of boulders, turf and flowering shrubs inside the new curb.
  V a{-58,27.75,.058},b{-12,27.75,.058},c{4,24.57,.058};
  m.quad(a,b,{-6,18,.058},{-57,14,.058},lawn);
  m.quad(b,c,{21,12,.058},{-6,18,.058},lawn);
  m.quad({-58,14,.058},{-27,22,.058},{-9,14,.058},{-51,-3,.058},lawn);
  m.beam(a,b,.26,cement,.18);m.beam(b,c,.26,cement,.18);
  for(int i=0;i<53;i++){
   r.i=28549+419*i;float x=r(-39,-7.6),y=r(17.3,26.86);
   if(t<2017.04+.5*hash01(i))continue;
   float s=r(.17,.917);
   m.ball({x,y,.132},{s,s*r(.44,1),s*r(.38,.93)},Dirt|tint(0x655d50,r(.7,1.42)),8,5,.7f,r.i);
  }
  for(int i=0;i<11;i++){
   V p{-32.4f+i*2.63f,23.49f-1.75f*sinf(i*.98f),.091};
   if(t>2017.46)m.ball(p,{1.15f,.853f,.48f+hash01(i)*.642f},Dirt|0x61594b,9,6,.52,383+i);
  }
  for(int i=0;i<176;i++){
   r.i=52331+593*i;float x=r(-40,-9),y=23.06f-2.7f*sinf(x*.29)+r(-1.73,1.62);
   if(t<2017.22+.35*hash01(i))continue;
   float h=r(.24,.651);V p{x,y,.085f+h*.42f};
   m.ball(p,{h*1.27f,h,h*.65f},Leaf|tint(0x536632,r(.61,1.16)),7,5,.66,r.i);
   if(t>=2020||i%4==0)for(int j=0;j<22;j++){
    V o=dir(r(0,tau))*r(.024,h);float s=r(.032,.083);
    m.ball(p+o+Z*(.58*h-.31*len(o)+r(0,.132)),{s,s,s*.78f},i%5?i%2?0xc74269:0xed8d94:0xf8e9df,4,3,.51,r.i);
   }
  }
 }
 if(day<0||day>55){
  for(int i=0;i<7;i++){
   m.tree({-48.5f+i*5.67f,-15.2f-i*1.12f,0},4.52f+2.15f*hash01(i+6),57+i);
   if(t<2016)m.tree({-19.02f+i*.65f,13.24f+i*.24f,.1},1.66f,17+i);
  }
 }
 for(int i=0;i<18;i++)m.tree({-86.f+9.71f*i,62.3f+2.4f*sinf(i),0},5.71f+r(0,3.12),315+i);
 for(int i=0;i<9;i++){
  m.tree({6.89f,-52.f-7.7f*i,.06},5.6f+hash01(i)*3.1f,875+i);
  m.tree({55.f+i*8.7f,25.f-3.27f*i,.06},5+hash01(i+68)*3,342+i);
 }
 for(int i=0;i<7;i++){
  m.lamp({-75.f+25*i,58.f-1.3f*i,.05},-pi*.5);
  m.lamp({-9.f,-43.f-21*i,.07},.07);
 }
 if(day<0){
  V p{-10.39,25.7,.046};
  m.tube(p,p+Z*4.36,.079,0x323235,9,.052);
  for(int i=0;i<6;i++){
   V d=dir(tau*i/6);
   m.beam(p+d*.16+Z*4.03,p+d*.292+Z*4.529,.022,0x2c2727);
  }
  m.tube(p+Z*4.04,p+Z*4.53,.17,0xb7b5a5,5,.29,true);
  m.tube(p+Z*4.53,p+Z*4.72,.36,0x323235,6,.04,true);
  m.tube(p,p+Z*.65,.175,0x353536,8,.084,true);
  m.rect({-14,26,.123},unit(V{1,-.5})*29,unit(V{.5,1})*4.93,Paving|0x77756b);
 }
 if(t>2016.21){
  V A{-47.57,30.4,.09},B{-12.5,28.63,.09},C{.12,26.04,.09},D{9,23.91,.09},E{17,21.01,.09};
  for(auto seg:{pair{A,B},pair{B,C},pair{C,D},pair{D,E}}){
   auto [a,b]=seg;V tangent=unit(b-a),normal=cross(tangent,Z);
   m.beam(a,b,.36,cement,.214);m.beam(a-normal*.29,b-normal*.29,.085,0xb54e3c,.02);
   for(float k=0;k<len(b-a);k+=1.04){
    V p=a+tangent*k;
    m.rect(p+Z*.115,tangent*.023,normal*.37,0x595958);
    if(int(k)%6==4) m.rect(p-normal*.5,tangent*.47,normal*.254,0x33353a);
   }
  }
  for(int j=0;j<9;j++)m.tree({36.23f+j*5,35.4f-j*3.29f,0},4.76f+j*.23f,132+j);
  m.rect({-36.4,8.6,.069},X*28,Y*9,Paving|0xb2b0a6);
 }
 if(t>2016.17&&t<2017.586){
  m.lamp({-14.6,23,.06},1.43,7.42);
  m.beam({-14.6,23,6.6},{-13.8,30,6.6},.109,iron);
  for(int k=0;k<4;k++)m.box({-13.94f,27.8f+k*.39f,6.31},{.47,.355,.49},0x2f5650);
  m.person({-10,21,.151},.71f,912,true);m.box({-13.6,23.4,.858},{.76,.61,1.68},cement);
  m.fence({-31,4,.1},{-22,5,.1},1.51,0xdcdcd6);
 }
}
}

void Scene::beimen(){
 if(year>2017.58){
  Rng r{7129};
  for(int j=0;j<19;j++){
   V a{r(-25,27),r(-15,-10),.15};
   person(a,r(0,tau),546+j);
  }
  for(int j=0;j<11;j++){
   V a{r(-16,15),r(10,14),.13};
   person(a,r(0,tau),406+j);
  }
  for(int j=0;j<7;j++)person({r(-42,-26),r(5,10),.115},r(0,tau),211+j);
 }
 if(year>demolition&&year<demolition+7./366.){
  for(int j=0;j<8;j++)person({-23.f+3.2f*j,14.f-1.68f*j,.19f},.45f,633+j,true);
 }
 landscape(*this);gate(*this,year);bridge(*this);traffic(*this);siteworks(*this);
}
