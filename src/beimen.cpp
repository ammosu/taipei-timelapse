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
constexpr Col fracture=33u<<24,weathered=34u<<24,trail=35u<<24;
void chip(Mesh&m,V p,V u,V w,V n,Col c,Rng&r,bool large){
 // Spalled edges: roughly parallel planar skins, split and aggregate faces.
 V lo[7],hi[7];
 int count=large?7:4;
 for(int k=0;k<count;k++){
  float a=tau*k/count+.29f;
  float x=cosf(a),y=sinf(a);
  float scale=1.f/max(abs(x),abs(y));
  V b=u*x*scale*r(.58,1.06)+w*y*scale*r(.68,1.04);
  hi[k]=p+b+n*r(.52,1.02);
  lo[k]=p+b*r(.747,1.132)-n*r(.746,1.16);
 }
 for(int j=0;j<count;j++){
  int k=(j+1)%count;
  Col side=tint(c,r(.62,.95));
  m.tri(hi[j],hi[k],p+n,c);
  if(large){
   m.tri(lo[j],lo[k],p-n,tint(c,.694));
   m.tri(hi[j],lo[j],lo[k],side);m.tri(hi[j],lo[k],hi[k],tint(side,r(.83,1.137)));
  }else m.quad(hi[j],lo[j],lo[k],hi[k],side);
 }
}
void cage(Mesh&m,V start,V u,V v,int key,float size,int bars){
 Rng r{(unsigned)key*7963+8318};
 for(int j=0;j<bars;j++){
  float extent=r(.619,1.268),wave=r(.16,.47),bend=r(-.43,.48),phase=r(0,tau);
  V a=start+v*r(-.43,.43)*size;
  V prev=a;
  Col rod=Steel|tint(r()<.31?0x604236:0x443933,r(.758,1.31));
  for(int k=1;k<=6;k++){
   float t=k/6.f;
   V p=a+(u*(t*extent+wave*t*sinf(t*5.3f+phase))+v*(t*bend+.16f*t*sinf(7*t+phase))+Z*(.42f*sinf(pi*t)+r(-.09,.11)))*size;
   m.tube(prev,p,.0118,rod,4);prev=p;
  }
 }
}
void broken(Scene&m,V p,V side,V out,int seed,float width=16){
 Rng r{(unsigned)seed};int n=int(width*5.1);
 auto f=[&](float y,float z,float x=0){return p+side*y+Z*z+out*x;};
 for(int j=0;j<n;j++){
  float a=(float(j)/n-.5f)*width,b=a+width/n;
  float depth=abs(a)<width*.316?1.93f:.51f;
  float l=r(.02,.713);
  V A=f(a,-.01,l),B=f(b,-.04,r(0,.52)),C=f(b,-depth,r(0,.23)),D=f(a,-depth,r(0,.37));
  Col c=fracture|tint(0x8a8781,r(.699,1.247));
  m.quad(A,B,C,D,c);m.quad(A,B,f(b,0,-.25),f(a,0,-.25),Concrete|0x646056);
  m.tri(A,C,f(a,-depth*.42f,.36f+l),tint(c,.826));
  if(j%4==0)chip(m,f(a,-depth*.52,.267),out*.31,side*.281,Z*(depth*.382),c,r,true);
  for(int k=0;k<4;k++){
   float h=-r(.077,depth*.89);
   V prev=f(a,h,-.184);
   float ln=r(.86,3.674),s=r(-.657,.657),bend=r(.36,1.46),sway=r(.12,.737),phase=r(0,tau);
   Col rod=Steel|tint(k?0x4f4942:0x654839,r(.791,1.26));
   for(int u=1;u<=8;u++){
    float t=u*.125f;
    V pt=f(a+s*t+.235f*t*sinf(7*t+phase)+r(-.046,.046),
      h-bend*ln*t*t+.23f*t*sinf(8*t+phase)+r(-.081,.081),
      ln*.593f*(1-(1-t)*(1-t))+sway*t*sinf(5*t+phase)+r(-.084,.094));
    m.tube(prev,pt,k==2?.022f:.014f,rod,4);
    if(u==5&&j%7==1&&k==0)chip(m,pt,out*.139,side*.182,Z*.137,fracture|0x88857f,r,true);
    prev=pt;
   }
  }
 }
 // Uneven torn transverse distribution steel interlaces the longitudinal bars.
 for(int line=0;line<6;line++){
  V last{};
  for(int k=0;k<=n;k++){
   float x=(float(k)/n-.5f)*width;
   V b=f(x,-.17-line*.139f-.35f*(1+cosf(x*1.49+line))-.085f*r(0,1),.511+.13f*line+.238f*sinf(2*x+.6*line));
   if(k%11)m.tube(last,b,.014,Steel|0x56423a,4);
   last=b;
  }
 }
}
float spoilHeight(float x,float y){
 float bank=.61f+.28f*sinf(x*.389f+y*.142f)+.147f*cosf(.94f*x-.571f*y);
 float side=sat(1.16f-abs(y*.138f));
 return (.183f+.925f*side*bank+.129f*cosf(y*3.21f+x)+.098f*sinf(x*4.91f+y*2.27f))*sat(1.49f-abs(y)*.172f);
}
float cleared(float day,int i){
 float x=-110+i*4;
 float start=clamp(max(removal(x)+.62f,3.06f+2.25f*hash01(i+87)+abs(x-5)*.009f),3.2f,6.63f);
 return 1-step(day,start-.59,min(7.f,start+1.1f));
}
void spoil(Scene&m,int i,float x,float pile,float day){

 V t=unit(cross(Z,path(x+1)-path(x))),a=cross(t,Z);
 auto ground=[&](float s,float y){
  float t=clamp((s-x)*.25f+.093f*sinf(y*1.768f),.0f,1.f);
  t=t*t*(3.f-2.f*t);
  float leftover=mix(.5f*(cleared(day,i-1)+pile),.5f*(cleared(day,i+1)+pile),t);
  V q=edge(s,y);q.z=.135f+max(.0f,spoilHeight(s,y))*leftover;
  return q;
 };
 // Continuous low windrow of crushed concrete and powder, not a field of individual stones.
 for(int j=0;j<4;j++)for(int k=-10;k<10;k++){
  float u=k*.801f,w=u+.801f;
  V p0=ground(x+j,u),p1=ground(x+j+1,u),p2=ground(x+j+1,w),p3=ground(x+j,w);
  m.tri(p0,p1,p2,trail|0x918675);m.tri(p2,p3,p0,trail|0x8f8273);
 }
 int count=abs(x)<48?212:74;
 for(int j=0;j<count;j++){
  Rng r{uint32_t(451701*i+34583*j+41193)};
  float y=r(-8.51,8.51),s=x+r(0,4);
  V b=ground(s,y);
  float amount=step(pile,hash01(r.i)*.5,1);
  bool slab=j<12,large=slab||j%6==0;
  float size=(slab?r(.478,1.329):large?r(.229,.511):r(.042,.216))*amount;
  if(size<.018)continue;
  float tilt=r(-.87,.87),yaw=r(-1.15,1.15);
  V u=unit(a*cosf(yaw)+t*sinf(yaw)+Z*tilt),w=unit(cross(u,Z)+Z*r(-.36,.36)),n=unit(cross(w,u));
  float thick=slab?r(.102,.247):r(.294,.71);
  Col c=fracture|tint(slab?0x9e9b93:0xa7a298,r(.589,1.174));
  chip(m,b+n*(size*thick*.35),u*size,w*size*r(.267,.844),n*size*thick,c,r,large);
  if(j%29==0&&abs(x)<67)cage(m,b,u,w,i*777+j,r(.72,2.076)*pile,slab?9:4);
 }
 // Rubble is separated from tangled reinforcement along the edge of the site.
 if(i%4==0&&abs(x)<79&&pile>.005){
  for(int k=0;k<6;k++){
   float side=i%8?-6.32f:6.43f;
   V b=ground(x+.57f*k,side);
   cage(m,b+Z*.088f,unit(a+t*(.44f*sinf(i+k))),t,i*8113+k,1.189f*pile,10);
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
 for(float s:{-1.f,1.f}){
  float y=.78+s*.656;
  for(float x:{-.226f,.457f,1.401f})B(x,y,2.744,.061,.046,1.412,dark);
  for(float z:{2.222f,2.624f,3.43f})B(.587,y,z,1.784,.056,.052,0x232625);
  for(int k=0;k<9;k++)B(-1.56,1.441*s,1.822+k*.065,.83,.033,.029,0x49423c);
  B(-.27,1.456*s,1.356,3.91,.032,.081,0x453f36);
  B(-.334,1.457*s,1.74,.055,.037,.708,0x60462f);
  B(.665,1.453*s,1.74,.036,.037,.719,0x60462f);
  for(float x:{.085f,1.12f})B(x,s*1.466,1.831,.187,.03,.044,0x4f483c);
  B(.985,y,2.478,.193,.103,.051,iron);
 }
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
 for(int j=0;j<4;j++){
  V offset=v*(-.214f+j*.139f);
  V old=b+offset;
  for(int k=1;k<=22;k++){
   float t=k/22.f;
   V pt=t<.52f?mix(b,c,t/.52f):mix(c,d,(t-.52f)/.48f);
   pt+=offset+Z*(.456+.31*sinf(t*tau*1.23f))+(t>.53?u*.32:V{});
   m.tube(old,pt,.034,0x302b25,6);old=pt;
  }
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
  ribbon(-4.1,-.029,4.1,-.029,road);ribbon(-3.04,-1.42,3.04,-1.42,(56u<<24)|0x707669);
  if((i==8||i==14||i==20)&&i>0&&i<23){
   V a=f(t,0,-1.18);V b=a;b.z=.02;
   m.beam(a,b,2.72,cement,2.91);m.beam(f(t,-3.89,-1.25),f(t,3.89,-1.25),3.16,cement,1.01);
  }
  for(int s:{-1,1}){
   ribbon(s*3.04,-1.42,s*4.1,-.37,(56u<<24)|0x707669);ribbon(s*4.1,-.37,s*4.1,.035,cement);
   if(i>4){
    m.beam(f(t,s*4.1,.19),f(w,s*4.1,.19),.45,cement,.565);
    m.tube(f(t,s*4.1,.78),f(w,s*4.1,.78),.074,iron,6);m.beam(f(t,s*4.1,.34),f(t,s*4.1,.79),.12,iron);
    ribbon(s*3.58,-.009,s*3.71,-.009,white);
   }
  }
  if(day>=gone-4.35/26)broken(m,point(t),unit(f(t,1,0)-point(t)),unit(point(t)-point(w)),i,8.17);
 }
}
void mobileCrane(Scene&m,V p,float angle,float day){
 V axis=unit(V{.994,.118}),u=dir(angle),v=cross(Z,u);
 auto block=[&](V a,float x,float y,float z,float w,float d,float h,Col col){
  V b=cross(Z,a);
  m.obox(p+a*x+b*y+Z*z,a*w,b*d,Z*h,col);
 };
 constexpr Col yellow=Steel|0xda9333,truss=Steel|0x963928;
 block(axis,0,0,1.02,2.846,8.73,.658,Steel|0x243331);
 block(axis,0,0,1.395,3.026,8.67,.284,Steel|0x56685f);
 V across=cross(Z,axis);
 for(float s:{-1.f,1.f}){
  for(float y:{-3.47f,-2.112f,1.94f,3.523f}){
   V q=p+axis*(1.263f*s)+across*y+Z*.583f;
   m.tube(q-axis*.281,q+axis*.281,.585,0x232627,16,-1,true);
   m.tube(q+axis*(s*.282),q+axis*(s*.319),.348,iron,12,-1,true);
   m.tube(q+axis*(s*.32),q+axis*(s*.34),.183,0x374241,9,-1,true);
  }
  for(float k:{-4.03f,4.03f}){
   V q=p+axis*(s*2.91)+across*k;
   m.beam(q+Z*1.19,q-axis*(s*1.473)+Z*1.19,.334,yellow,.348);
   m.tube(q+Z*.091,q+Z*1.52,.119,Steel|0x50585b,9);
   m.tube(q,q+Z*.16,.367,0x2d3032,10,-1,true);
   m.tube(q+Z*.86,q+Z*1.51,.165,yellow,10,-1,true);
   for(int k=0;k<4;k++)block(axis,s*(1.81+.263*k),dot(q-p,across),1.18,.117,.348,.351,0x37342b);
  }
  block(axis,s*1.483,0,1.065,.221,2.27,.729,Steel|0x566658);
  for(int j=0;j<6;j++)block(axis,s*1.61,-.817+j*.326,1.096,.028,.194,.052,0xccae4c);
 }
 m.tube(p+Z*1.531,p+Z*1.857,1.386,0x373d3e,18,-1,true);
 block(u,-.72,0,2.331,3.86,2.67,1.043,yellow);
 block(u,-2.287,0,2.667,1.17,2.768,1.26,truss);
 for(int j=0;j<6;j++)block(u,-2.892,0,2.29+.152*j,.035,2.183,.061,0x432c29);
 block(u,.327,-1.11,2.879,1.756,1.153,2.122,yellow);
 block(u,.327,-1.141,3.241,1.823,1.19,1.207,Glass|0x1d2f36);
 for(float t:{-.541f,.511f,1.187f})block(u,t,-1.719,3.246,.072,.105,1.302,0x353a38);
 block(u,.327,-1.14,3.934,1.972,1.236,.171,iron);
 V b=p-u*1.687+Z*3.357;
 V tip=b+u*15+Z*(22+3*sinf(day*2));
 V d=unit(tip-b),n=unit(cross(d,v));
 V piston=p+u*.428+Z*2.45,arm=mix(b,tip,.282f)-n*.436;
 m.tube(piston,arm,.241,Metal|0xadaca2,10);
 m.tube(piston,mix(piston,arm,.71f),.318,yellow,10);
 for(int k=0;k<4;k++){
  V a=mix(b,tip,k/4.f),end=mix(b,tip,(k+1)/4.f);
  float span=.958-.157*k;
  m.beam(a,end,span,k<2?truss:Steel|0x495051,span*1.142f);
  m.beam(end-d*.27,end,span+.132,k<2?yellow:iron,span*1.31f);
  m.tube(a+n*.77,end+n*.77,.027,0x373638,5);
  m.beam(end,end+n*.794,.083,iron);
 }
 V hook=tip-Z*(13+3*cosf(day));
 for(float s:{-1.f,1.f}){
  m.tube(tip+v*(s*.178f),hook+v*(s*.095f),.021,0x373332,5);
  m.tube(tip-v*.283,tip+v*.283,.323,yellow,12,-1,true);
 }
 m.obox(hook,u*.331,v*.42,Z*.657,yellow);
 m.tube(hook-Z*.261,hook-Z*.913,.062,0x313338,6);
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
   m.fence(a,b,.735,Hoar|0xc3c4c2);
   for(int k=0;k<7;k++){
    V p=mix(a,b,k/7.f),q=mix(a,b,(k+1)/7.f);
    m.beam(p,p+Z*1.91,.073,Steel|0x848987);
    m.beam(p+Z*1.89,q+Z*1.89,.077,Steel|0x9b9d9c);
    m.quad(p+Z*.73,q+Z*.73,q+Z*1.87,p+Z*1.87,(36u<<24)|0x988f82,len(q-p)*12,13);
    if(k%2==1)m.tube(p+Z*1.92,p+Z*2.083,.068,0xb72017,8,.059,true);
   }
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

  V g=path(x),q=path(x+4);g.z=q.z=.122;
  m.rect((g+q)*.5f,unit(q-g)*5.15f,unit(cross(Z,q-g))*17,Dirt|0x807970);
  // Work outward from the gate, shifting debris to stockpiles before hauling it away.
  float pile=cleared(day,i);
  spoil(m,i,x,pile,day);
  if(pile<.31)for(float side:{-1.f,1.f}){
   V f=unit(q-g),w=cross(Z,f);
   for(int j=0;j<18;j++){
    V at=g+f*(j*.25f)+w*(side*1.27f)+Z*.022;
    m.rect(at,f*.121,w*.657,Dirt|0x726654);
   }
  }
 }
 if(day>1.67&&day<6.72){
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
   V p{-43.f+76*j,23.f-9*j,.054};
   mobileCrane(m,p,(j?4.15f:-.89f)+.078f*sinf(day*3.13f+j),day);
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
  if(i%5==1&&t>=arrive-.24&&day<min(6.83f,gone+(i==26?1.85f:1.18f))&&path(x).z>2.5){
   V a=edge(x== -6?-2.f:x,0,-1.3),b=a;b.z=.03;
   V u=unit(cross(Z,edge(xx,0)-edge(x,0)));
   m.obox((a+b)*.5,u*4.54,cross(u,Z)*1.67,a-b,cement);
   m.obox(a,u*11.5,cross(u,Z)*2.1,Z*.92,cement);
   for(int j:{-1,1})m.beam(a+u*(5.4*j),a+u*(2.45*j)-Z*1.84,1.72,cement,.84);
  }
  if(i==26&&day>gone&&day<gone+1.85f){
   V d=unit(path(1)-path(-5)),s=cross(d,Z),c=path(-2);
   m.obox(c-Z*.441,d*3.31,s*12.033,Z*.78,Concrete|0x969089);
   m.obox(c-Z*.089,d*3.36,s*12.114,Z*.18,road);
   for(int k:{1,-1})broken(m,c+d*(k*1.52),s,d*k,536+k,11.94);
   V q=c-Z*1.105-s*4.186;
   for(float k:{1.f,-1.f}){
    V a=q+d*k;a.z=.11;
    for(int t=0;t<4;t++){
     m.beam(a+Z*(1.83*t),a+Z*(1.83*(t+1)),.211,Steel|0x603126);
     m.beam(a+Z*(1.83*t),a-d*(2*k)+Z*(1.83*(t+1)),.091,Steel|0x754536);
    }
   }
  }
  if(t<arrive||day>gone)continue;
  for(int s:{-1,1})if(day>removal(x+4*s)){
   float e=s<0?x:xx;broken(m,path(e),unit(edge(e,1)-path(e)),unit(path(xx)-path(x))*s,i+44);
  }
  auto ribbon=[&](float a,float b,float h,float k,Col c){
   m.quad(edge(x,a,h),edge(xx,a,h),edge(xx,b,k),edge(x,b,k),c);
  };
  for(int side:{-1,1}){
   ribbon(0,side*4.94,-1.94,-1.94,(56u<<24)|0x707669);ribbon(side*4.94,side*6.2,-1.94,-.61,(56u<<24)|0x707669);ribbon(side*6.2,side*8,-.61,-.37,(56u<<24)|0x707669);
   ribbon(side*8,side*8,-.38,.48,cement);ribbon(side*8,side*7.53,.48,.48,(44u<<24)|0xb4b3a8);
   ribbon(side*7.53,side*7.53,.48,0,(44u<<24)|0x97958d);
   if(t>arrive+.21){m.tube(edge(x,side*7.75,.82),edge(xx,side*7.75,.82),.075,iron,7);
    m.beam(edge(x,side*7.75,.45),edge(x,side*7.75,.84),.11,iron);
    m.beam(edge(x-.17,side*7.75,.503),edge(x+.171,side*7.75,.503),.326,0x665f53,.066);
    for(int j=0;j<2;j++){
     float at=x+j*2;
     m.beam(edge(at,side*7.53,.04),edge(at,side*7.53,.493),.031,0x605e58);
     m.beam(edge(at,side*7.51,.317),edge(at+.196,side*7.51,.317),.053,i%3?0xd2bf91:0xad7542,.089);
    }
   }
   if(t>1977.76){
    ribbon(side*.13,side*.22,.012,.012,0xe9bd57);
    ribbon(side*7.16,side*7.27,.012,.012,white);
    if(i%2)ribbon(side*3.55,side*3.67,.012,.012,white);
    if(i==25||i==33||i==41){
     for(float offset:{1.82f,5.41f}){
      V f=path(x+1)-path(x),u=unit(f)*side,v=unit(cross(Z,u));
      V q=edge(x+2,side*offset,.023);
      Col stripe=(45u<<24)|0xdbd7c6;
      m.rect(q-u*.37,u*2.34,v*.227,stripe);
      m.tri(q+u*1.55,q+u*.597-v*.543,q+u*.597+v*.543,stripe);
     }
    }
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
// Telephone and distribution lines visible in the late 1930s views.
// Distances and the handover to concrete posts are estimates.
void utility(Scene&m,V origin,V axis,int count,int first,float height){
 V lateral=cross(Z,axis);
 for(int i=0;i<count;i++){
  bool concrete=m.year>1956.1+hash01(i+first)*13;
  float h=height+.59f*hash01(i*112+first);
  V p=origin+axis*(i*22.5f),top=p+Z*h;
  Col wood=concrete?Concrete|0x958d7d:Bark|0x493e30;
  m.tube(p,top,concrete?.164:.142,wood,10,.093,true);
  if(!concrete){
   for(float z:{.63f,.80f,h-1.12f,h-.33f})m.tube(p+Z*z,p+Z*(z+.071),z>1?.116:.151,0x343331,9);
   m.tube(p+Z*1.09,p+Z*2.789,.15,Plaster|0xbeb09b,10,.136);
  }
  for(int layer=0;layer<2;layer++){
   float wid=layer?.748f:.953f;
   V crossbar=top-Z*(.412+layer*.865);
   m.beam(crossbar-lateral*wid,crossbar+lateral*wid,.095,wood,.107);
   for(float s:{-1.f,1.f})m.beam(crossbar-Z*.477,crossbar+lateral*(s*wid*.65),.037,iron);
   for(int k=0;k<(layer?2:4);k++){
    float w=layer?k*1.06f-.53f:k*.56f-.84f;
    V a=crossbar+lateral*w;
    m.tube(a,a+Z*.181,.025,iron,5);
    m.tube(a+Z*.103,a+Z*.164,.072,0xb1a78d,7,.051,true);
    if(i+1==count||m.year<1911+layer*7)continue;
    float dh=.59f*(hash01((i+1)*112+first)-hash01(i*112+first));
    V last=a+Z*.165;
    for(int j=1;j<=12;j++){
     float f=float(j)/12;
     V b=a+axis*(22.5*f)+Z*(.165+dh*f-(1.91+.159*k)*f*(1-f));
     m.tube(last,b,.0088,0x292825,4);last=b;
    }
   }
  }
  if(m.year>1935.4&&i%2==0){
   V q=p+Z*4.76;
   m.beam(q,q+lateral*1.019,.085,wood);
   m.beam(q-Z*.573,q+lateral*.83,.046,wood);
   V tip=q+lateral*.94-Z*.145;
   m.tube(tip,tip+Z*.124,.238,0x454a46,11,.056,true);
   m.ball(tip-Z*.062,{.097,.097,.128},0xd8ceac,8,5);
  }
 }
}
void palm(Scene&m,V p,float h,int id){
 Rng r{uint32_t(id*797)};
 V top=p+Z*h+X*r(-.285,.26);
 m.tube(p,top,.159,Bark|0x75634f,9,.125);
 for(float z=.22;z<h;z+=.218){
  V q=mix(p,top,z/h);
  m.tube(q,q+Z*.033,.158f-.029f*(z/h),Bark|0x574936,8);
 }
 for(int j=0;j<22;j++){
  V u=dir(2.399f*j),v=cross(Z,u),last=top;
  float tilt=r(.413,2.14),extent=r(.93,1.827);
  Col c=Leaf|tint(j<6?0x715e35:0x526029,r(.674,1.187));
  for(int k=1;k<=6;k++){
   float f=k/6.f;
   V q=top+u*(extent*f)+Z*((tilt-1.41f*f)*f);
   m.tube(last,q,.025,Bark|0x696441,4,.012);
   for(float s:{1.f,-1.f}){
    V edge=v*(s*(.1+.36*sinf(pi*f)))-Z*.183+u*.189;
    if(k>=2)m.quad(last,q,q+edge,last+edge*.79,c);
   }
   last=q;
  }
 }
}
void bicycle(Scene&m,V p,float angle,bool parked){
 V x=dir(angle),y=cross(Z,x);
 auto P=[&](float u,float z){return p+x*u+Z*z;};
 Col frame=Steel|0x403c35;
 for(float s:{-.533f,.533f}){
  V a=P(s,.331);
  for(int j=0;j<22;j++){
   auto ring=[&](int i){return a+x*(.332f*cosf(tau*i/22))+Z*(.332f*sinf(tau*i/22));};
   m.tube(ring(j),ring(j+1),.021,0x24211e,5);
   m.beam(a,ring(j),.007,iron);
  }
  m.tube(a,P(s>0?.372:-.1,.871),.021,frame,6);
  m.tube(a,P(-.017,.282),.022,frame,6);
 }
 m.beam(P(-.09,.82),P(.365,.811),.036,frame);
 m.beam(P(-.1,.874),P(-.017,.282),.036,frame);
 m.beam(P(.365,.81),P(-.017,.282),.036,frame);
 m.beam(P(.372,.811),P(.341,1.054),.032,iron);
 m.beam(P(.341,1.054)-y*.224,P(.341,1.054)+y*.224,.024,frame);
 m.obox(P(-.095,.919),x*.241,y*.156,Z*.074,0x413024);
 m.obox(P(-.514,.709),x*.383,y*.165,Z*.04,frame);
 if(parked)m.tube(P(0,.293),P(-.041,.0)+y*.22,.014,frame,5);
}
void oldStreets(Scene&m,double t){
 Rng r{23001};
 if(t>=1905){
  // Streets radiated from the traffic island.  A thin stone edge is visible
  // around the north path, with a gap for the rickshaws.
  for(int j=0;j<4;j++){
   V u=dir(j*pi*.5f);
   float width=9.7f+2.54f*step(t,1947.2+j*1.73,1962.9+j);
   m.street(u*14.42+Z*.026,u*181+Z*.026,width,2,t>1962.76+j*1.94);
  }
  for(int j=0;j<72;j++){
   V a=dir(j*tau/72),b=dir((j+1)*tau/72);
   m.street(a*18.031+Z*.029,b*18.031+Z*.029,9.063,2,false);
   if(t>1919&&abs(a.x)>.18&&abs(a.y)>.18){
    m.beam(a*13.57+Z*.082,b*13.57+Z*.082,.231,Concrete|0x9e9483,.147);
    if(t>1953.12+j*.131)m.beam(a*13.89+Z*.051,b*13.89+Z*.051,.073,0xdbcd9a,.025);
   }
  }
  for(float s:{-1.f,1.f}){
   for(float end:{-1.f,1.f}){
    V a{s*2.51f,end*6.17f,.05},b{s*2.51f,end*13.21f,.05};
    m.beam(a,b,.113,Stone|0x948571,.087);
   }
  }
  if(t>1911.1)utility(m,{-12.5,-91,0},Y,10,10,8.65);
  if(t>1917.8)utility(m,{-98.9,26.85,0},X,10,31,9.9);
  if(t>1926.2)utility(m,{23.2,-88.4,0},Y,9,41,8.12);
  if(t>1922&&t<1957.4){
   for(int i=0;i<2;i++){
    V a{i==0?-3.15f:4.29f,12.74,.06};float h=i?4.11f:6.52f;
    m.tube(a,a+Z*h,.103,Bark|0x4e4331,8,.079,true);
    m.tube(a+Z*(h-.177),a+Z*(h-.102),.101,0x332926,9);
    m.tube(a+Z*2.14,a+Z*4.09,.104,Plaster|0xc9bc9e,9,.098);
    if(!i)for(float s:{-1.f,1.f}){
     m.tube(a+Z*(h-.34),a+X*(s*.245)+Z*(h-.34),.025,iron,6);
     m.ball(a+X*(s*.245)+Z*(h-.276),{.047,.057,.083},0xae9a83,6,4);
    }
   }
  }
  if(t>1953){
   for(int j=0;j<8;j++){
    if(t<1954.19+j*1.966)continue;
    V u=dir(j*pi*.25+.376),a=u*13.318;
    if(t>1967.33+j*.931)m.lamp(a,j*pi*.25+.376,6.91);
    else{
     m.tube(a,a+Z*5.42,.088,iron,7,.047);
     V b=a+Z*5.42;
     m.tube(b,b+u*.671+Z*.37,.043,iron,6);
     m.tube(b+u*.671+Z*.37,b+u*.914+Z*.292,.043,iron,6);
     m.ball(b+u*.927+Z*.199,{.135,.135,.19},0xd7d6c7,8,5);
    }
   }
  }
 }
 // A sparse scatter of small stones, washed-out wheel tracks and patches of soil.
 if(t<1957.86)for(int j=0;j<887;j++){
  V p={r(-22,22),r(6.1,39),.029};
  float z=r(.007,.046);
  if(t>1941.7+hash01(j)*16.1)continue;
  m.ball(p,{z*1.52f,z,z*.44f},Dirt|tint(0x867964,r(.71,1.37)),4,3,.437,r.i);
 }
 if(t>=1910.2&&t<1956.41){
  for(int j=0;j<4;j++){
   if(j==3&&t<1929)continue;
   bicycle(m,{-6.f+j*.616f,10.08f+j*.295f,.048},1.1f+j*.194f,true);
  }
 }
 for(int j=0;j<(t<1905?5:t<1936?10:18);j++){
  V p{r(-21.42,19.06),r(6.51,17.88),.064};
  if(j==0)p={2.06,9.421,.068};
  if(len(p)>12&&j%2&&t<1937)continue;
  if(j>0&&abs(p.x)<7&&t<1937)continue;
  m.person(p,r(0,tau),837+j);
 }
 if(t<1960.21)m.retain(10,t<1944.1?m.period({1906}):-1,[&]{
  Rng far{8316};
  // Low tiled dwellings and windbreaks seen beyond the portal. Keep clear of
  // the former wall, main streets and new post office.
  for(int i=0;i<149;i++){
   float a=far(0,tau),distance=far(77,219);
   V p=dir(a)*distance;
   float h=far(3.1,8.3),d=far(3.31,6.996);
   if(abs(p.y)<12||abs(p.x)<7.8||(abs(p.y)<57&&abs(p.x)<116&&t<1906)||t>1944.1+hash01(i+463)*15.68)continue;
   if(i%4==1&&len(p)>134)continue;
   Col wall=Plaster|tint(i%2?0xaa8a6b:0x887361,.793+.34*hash01(i));
   m.box(p+Z*(h*.5),{d*2,8,h},wall);
   for(float s:{1.f,-1.f}){
    m.quad(p+V{-d-.36f,0,h+1.619f},p+V{d+.36f,0,h+1.619f},p+V{d+.36f,s*4.51f,h},p+V{-d-.36f,s*4.51f,h},Tile|0x594d41,35,15);
    m.rect(p+V{0,s*4.09f,2.1},X*2.1,Z*2.9,0x453634);
   }
   if(i%3==1)m.tree(p+V{-d,-5.82f},h*1.469,8500+i);
  }
  for(int i=0;i<19;i++){
   float x=(i%2?1.f:-1.f)*(7.6f+hash01(25+i)*6.9f);
   if((t>1906||i>5)&&t<1948+hash01(52+i)*8)m.tree({x,-24.f-6.83f*i,0},6.66+hash01(i+8)*4.2,9051+i);
  }
  for(int j=0;j<9;j++)m.tree({-51.f+j*10.9f,-157.f+8.6f*sinf(float(j)),0},9.21f+hash01(j+38)*4.76f,11674+j);
  m.box({0,-177,3.01},{21,13,6.02},Plaster|0xab8863);
  for(float s:{-1.f,1.f})m.quad({-11,-177,9.3},{11,-177,9.3},{11,-177.f+s*7.7f,6},{-11,-177.f+s*7.7f,6},Tile|0x4d413b,53,17);
  // Narrow wheelways converge in the middle of the approach.
  for(int i:{-1,1})for(int j=0;j<62;j++){
   V a{i*.754f+.094f*sinf(j*.41f),-9.41f-j*2.32f,.041f};
   if(t>=1906)m.rect(a,X*.159,Y*2.369,Dirt|0x988569);
  }
 });
 if(t>1937.6&&t<1969.8){
  for(float s:{-1.f,1.f})for(int i=0;i<4;i++){
   if(t<1937.6+hash01(i)*.932||t>1963+i*2.21)continue;
   palm(m,{s*(5.71f+i*3.45f),9.511f-.81f*i,.075},3.85f+step(t,1938.,1964.)*3.1f+hash01(i+32),122+i);
  }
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
  }
 }
 // Group the pre-demolition houses in modest rows facing a narrow lane.
 // The grain of the clay roof and simple plank shutters carry down to
 // street level, without borrowing a present-day parcel or road marking.
 if(t<1906)m.retain(15,0,[&]{
  Rng g{84649};
  auto hut=[&](V p,float width,float depth,int key,float sign){
   float h=g(2.67,3.61),ridge=h+g(1.31,1.831);
   Col wall=Plaster|tint(key%4?0xad9171:0x885439,g(.764,1.144));
   Col tile=Tile|tint(key%4?0x514a43:0x76493b,g(.81,1.13));
   Col wood=Bark|tint(0x59382a,g(.823,1.19));
   m.box(p+Z*(h*.5),{width,depth,h},wall);
   m.box(p+Z*.164,{width+.056f,depth+.077f,.367},Stone|0x6b6051);
   for(float k:{-1.f,1.f}){
    V a=p+X*(k*.497f*width);
    m.tri(a-Y*(depth*.5)+Z*h,a+Y*(depth*.5)+Z*h,a+Z*ridge,wall);
    V end=Y*(k*(depth*.5+.463));
    V u=X*(width*.5+.09);
    m.quad(p-u+end+Z*(h-.11),p+u+end+Z*(h-.11),p+u+Z*ridge,p-u+Z*ridge,tile,width*5.51,depth*1.58);
    m.beam(p-u+end+Z*(h-.13),p+u+end+Z*(h-.13),.147,wood);
    V q=p+Y*(k*(depth*.5+.052f));
    m.rect(q+Z*1.241,X*1.37,Z*2.42,wood);
    for(float j:{1.f,-1.f}){
     V win=q+Z*1.71+X*(j*width*.296);
     m.rect(win,X*.979,Z*1.283,0x2e2925);
     for(int l=-3;l<=3;l++)m.rect(win+Y*(k*.025)+X*(l*.134),X*.046,Z*1.278,wood);
     m.box(win-Z*.665,{1.07,.232,.09},wood);
    }
   }
   m.beam(p-X*(width*.5)+Z*ridge,p+X*(width*.5)+Z*ridge,.243,tile);
   if(key%4!=2){
    V edge=p+Y*(sign*(depth*.5f+.12))+Z*(h-.43);
    m.quad(edge-X*(width*.49),edge+X*(width*.49),edge+X*(width*.49)+Y*(sign*1.61)-Z*.43,
      edge-X*(width*.49)+Y*(sign*1.61)-Z*.43,tile,width*6.1,6);
    for(float j:{-1.f,1.f}){
     V a=edge+X*(j*width*.449)+Y*(sign*1.5);
     m.tube({a.x,a.y,0},a-Z*.431,.079,wood,6);
    }
   }
  };
  for(int side:{-1,1})for(int row=-3;row<3;row++){
   float y=row<0?row*15.3f-4.4f:row*13.41f+15.43f;
   float sign=row<0?1:-1;
   float x=row<0?8.64f+g(0,7.84):24.84f+g(0,4.68);
   for(int group=0;group<3;group++){
    int n=2+int(g(0,4));
    float d=g(6.2,9.31),h=y+g(-1.15,1.82);
    for(int i=0;i<n;i++){
     float w=g(4.31,6.87);
     hut({side*(x+w*.5f),h,.001},w,d,i+row*19+side*40,sign);
     x+=w+.129;
    }
    if(x<85)m.tree({side*(x+1.48f),h+sign*4,.01f},g(4.8,8.74),1450+int(x)*21+row);
    x+=g(3.24,7.71);
   }
  }
  for(float side:{-1.f,1.f}){
   for(int j=0;j<37;j++){
    float x=g(8.51,23.14)*side,y=g(14,39);
    V p{x,y,.0};
    if(j%7==0)m.tree(p,g(3.73,6.32),1807+j+int(side)*443);
    for(int k=0;k<9;k++){
     V a=p+dir(g(0,tau))*g(.2,2.);
     m.spray(a,Z,g(.31,.79),g(.22,.53),Spray|0x7a743a,g,7);
    }
   }
   for(int k=0;k<5;k++){
    V p{side*(6.7f+2.64f*k),23.28,.009};
    m.tube(p,p+Z*.94,.052,Bark|0x655639,5);
    for(int j=0;j<2;j++)m.beam(p+Z*(.322+j*.43),p+Z*(.322+j*.43)+X*(2.65*side),.06,Bark|0x8d795a);
   }
  }
 });
 oldStreets(m,t);
 if(t<1948){
  for(int j=0;j<22;j++){
   float x=r(-70,70),y=r(-67,-20);if(abs(x)<10)continue;
   if(t>=1906||y<-57)m.tree({x,y,0},r(4.2,8.6),j+871);
  }
  if(t>=1905)m.rect({0,0,.012},X*5.6,Y*166,Dirt|0x9f876a);
  else for(int j=-30;j<30;j++){
   float wobble=.247f*sinf(j*.26f);
   for(float sign:{-1.f,1.f}){
    V p{sign*.717f+wobble,3.f*j,-.061};
    V q{sign*.717f+.247f*sinf((j+1)*.26f),3.f*(j+1),-.061};
    m.quad(p-X*.102,q-X*.102,q+X*.102,p+X*.102,Dirt|0x846957);
   }
  }
  if(t>=1905)for(int j=0;j<2;j++)m.rect({j*1.48f-.74f,0,.017},X*.23,Y*120,Dirt|0x857056);
  if(t<1905){rickshaw(m,{-3.4,14,0},1.2);rickshaw(m,{5.5,9,0},.84);}
  else{
   rickshaw(m,{5.221,14.57,.051},1.482);
   rickshaw(m,{6.941,14.33,.051},1.264);
   if(t>1918)rickshaw(m,{8.676,13.444,.052},1.183);
   if(t>1938)m.person({6.998,16.23,.067},1.27,879);
  }
  // The 1934 view shows a low stack closing off the passage.
  if(t>=1933.75&&t<1936.25)for(int j=0;j<11;j++)for(int i=0;i<7;i++){
   V p{-2.04f+i*.652f+.291f*(j%2),5.75f,.094f+j*.153f};
   m.ball(p,{.411,.364,.123},tint(0x796e59,.79f+.28f*hash01(i*33+j)),7,4,.169,30+j);
  }
 }
 if(t>=1905&&t<1976){
  float h=3+step(t,1905,1935)*5.69;
  for(float s:{-1.f,1.f}){
   for(int i=0;i<8;i++)m.tree({s*(10.f+i*5.3f),r(-7,7),0},h*r(.72,1.24),i*156+15*s);
   if(t<1937.2 || t>1951.84)m.tree({s*7.299f,8.2f,0},h*.948,73+int(s)*2);
   if(t<1938.11)m.tree({s*8.99f,9.841f,0},h*.959,3713+int(s)*3);
  }

 }
 m.local();
}
void traffic(Scene&m){
 double t=m.year;
 if(t<1977){
  if(t>=1975.95){
   for(int j=0;j<6;j++)m.car({-4.f,-45.f-9.1f*j,.058},pi*.5f,0x333e49);
  }
  if(t>=1937.8&&t<1975.95){
   m.local(center,angle);
   for(int i=0;i<10;i++){
    if(t<1937.82+3.71*i)break;
    float a=i*2.407f-.35f,rr=16.08f+3.21f*(i%2);
    m.car(dir(a)*rr+Z*.046,a+(i%2?1:-1)*pi*.5f,i%3==0?0x3f4745:0x26282b);
   }
   m.local();
  }
  return;
 }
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
 // The two southern approaches diverge around the post office.
 // Follow the measured centrelines instead of sending cars across the island.
 for(int i=0;i<6;i++){
  float y=-45.f-i*7.76f;
  m.car({(i%2?1.28f:-2.12f)+.57f*sinf(i+1),y,.049f},pi*.5f-.085f,paint[i]);
  if(i<5)m.car({-11.09f-.092f*i*i*4,y,.046f},-1.71f,paint[(i+4)%8]);
 }
 for(int i=0;i<12;i++){
  float x=31+i*9.56f;
  float y=x<46.7f?-21.34f:-21.7f-.274f*(min(x,102.2f)-46.7f)-.153f*max(0.f,x-102.2f);
  m.car({x,y+(i%2?-1.56f:1.56f),.041f},x<45?0.f:x<102?-.267f:-.15f,paint[(i*5)%8]);
 }
 if(t>=1977){
  for(int i=0;i<11;i++){
   float x=-58+i*9.54f;
   float y=x<-13?35.7f-(x+13)*.059f:x<10?33.2f-.203f*x:x<17?31.f-(x-10)*.386f:28.2f-.53f*(x-17);
   float a=x<-13?-.059f:x<10?-.2f:x<17?-.37f:-.49f;
   if(abs(x+22)>5&&(t<2016.21||x<4||x>25))m.car({x,y+(i%3-1)*3.5f,.069},a,paint[(i*5)%8],i==8?1:0);
   float xx=x+2.11f;
   float north=xx<-9?51.2f-(xx+9)*.048f:xx<15?49.3f-.227f*xx:45.7f-(xx-14.5f)*.451f;
   m.car({xx,north+(i%2?1.71f:-1.71f),.056},pi-(xx<-9?.048f:xx<15?.217f:.423f),paint[(i+5)%8],i==4?1:0);
  }
  if(t<demolition-.001||t>2016.27){
   bool plaza=t>2016.27;
   Rng g{unsigned(t<2013?681:t<2017.6?55:t<2020?724:951)};
   for(int k=0;k<(plaza?8:5);k++){
    float x=(plaza?-11.82f:1.81f)+k*2.771f;
    float lane=(k%3==0?2.3f:.96f)+g(-.23,.23);
    float y=plaza?30.1f-.228f*(x+11.82f)+lane:31.1f-.218f*x+lane;
    if(plaza&&x>-8.71&&x<-5.09)continue;
    if(plaza&&abs(x)<2.89f)continue;
    m.car({x,y,.084f},g(-.316,-.148),paint[(k+1)%8],2);
   }
  }
  if(t>2016.27){
   if(t<2017.6){
    m.car({-15,35.89,.07},-.068,0x20242b);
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
void boulder(Scene&m,V p,V size,int key){
 // Weathered sedimentary blocks. Correlated, low-frequency displacement
 // retains a common silhouette across the longitude seam and both poles.
 float a=hash01(key+94)*tau,phase=hash01(key+437)*tau;
 V u=dir(a),v=cross(Z,u);
 auto shape=[&](float az,float el){
  V d=dir(az)*cosf(el)+Z*sinf(el);
  auto soften=[](float f){return f*powf(f*f+.021f,-.185f);};
  float k=.976f+.083f*sinf(3*d.x+phase+2.4f*d.y)*cosf(4.31f*d.z+a)
   +.041f*sinf(5.9f*d.x-3*d.z+phase)*sinf(6*d.y+.63f*a)
   +.022f*cosf(12*d.x+9*d.z+phase)*sinf(7*d.y+2*a);
  return p+(u*(soften(d.x)+.121f*d.z)*size.x+v*soften(d.y)*size.y+
       Z*(soften(d.z)-.131f*d.x+.072f*d.y)*size.z)*k;
 };
 auto normal=[&](float a,float b){
  if(b<=-1.552)return -Z;
  if(b>=1.552)return Z;
  return unit(cross(shape(a+.022,b)-shape(a-.022,b),shape(a,b+.02)-shape(a,b-.02)));
 };
 Col c=weathered|tint(key%3?0x514840:0x47463e,.763+.391*hash01(4*key+31));
 int n=size.x>.55?22:14,k=n/2+2;
 V points[24][16],normals[24][16];
 for(int i=0;i<=n;i++)for(int j=0;j<=k;j++){
  float a=tau*(i%n)/n,b=pi*(float(j)/k-.5f);
  points[i][j]=shape(a,b);normals[i][j]=normal(a,b);
  if(i&&j)m.face(points[i-1][j-1],points[i][j-1],points[i][j],points[i-1][j],c,
                 normals[i-1][j-1],normals[i][j-1],normals[i][j],normals[i-1][j]);
 }
}
void landscape(Scene&m){
 double t=m.year;
 if(t<1976){historical(m);return;}
 Rng r{748};
 float day=(t-demolition)*366;
 int park=(t>2016.8&&t<2017.6)||(t>2022.11&&t<2022.31)?-1:m.period({demolition,demolition+55./366,2016.,2016.8,2017.6,2020,2022.11,2022.31});
 m.retain(1,park,[&]{
 m.local(center,angle);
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
  m.rect({0,0,-.046},X*90,Y*44,Paving|0x928c81);
  m.rect({0,0,.004},X*38,Y*28,lawn);
  for(int i=0;i<23;i++)if(p>i/24.f){
   float x=i*1.28f-14.08f;
   m.rect({x,0,.017},X*1.28,Y*19.04,Paving|0x716f6b);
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
   for(float s:{-1.f,1.f}){
    for(int j=-4;j<=4;j++){
     V joint{j*3.142f,s*5.514f,.021f};
     if(j)m.rect(joint,X*.037,Y*7.99,0x474644);
    }
    for(int j=0;j<2;j++){
     m.beam({-19.28f,s*(11.826f+j*1.89f),.026},{19.28f,s*(11.826f+j*1.89f),.026},.117f,Stone|0x5c594f,.092f);
     m.beam({s*(1.71f+.113f*j),14,.036},{s*(1.71f+.113f*j),21.81,.036},.089f,Stone|0x817668,.049f);
    }
    m.cover({s*10.56f,-12.76,.028},.294);
   }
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
  // A low line of sedimentary stones, leaving a turf strip along the
  // north edge. Offset each course so the stone is partially buried.
  for(int i=0;i<43;i++){
   r.i=28549+419*i;float x=r(-39,-9.72),y=r(18.56,24.88);
   if(t<2017.04+.5*hash01(i))continue;
   float s=r(.212,.83);
   if(i%4!=3)boulder(m,{x,y,.073},{s,s*r(.48,.88),s*r(.288,.498)},i+502);
  }
  for(int i=0;i<12;i++){
   V p{-34.5f+i*2.097f,21.95f-1.42f*sinf(i*.93f),.079};
   if(t>2017.46)boulder(m,p,{1.109f,.653f,.193f+hash01(i)*.269f},383+i);
  }
  if(t>2017.46){
   for(int i=0;i<6;i++)boulder(m,{-12.7f-.72f*i,23.12f+.374f*i,.085},
       {.761f,.417f,.394f+.246f*hash01(i)},114+i);
   boulder(m,{-18.91f,25.57f,.073},{.927,.677,.513},1160);
  }
  // Several overlapping drifts of Formosa azaleas. Keep the older
  // rounded shrubs behind the much smaller terminal flower clusters.
  float bloom=step(t,2022.11,2022.18)*step(t,2022.31,2022.245);
  for(int i=0;i<195;i++){
   r.i=52331+593*i;float x=r(-40,-9),y=22.82f-2.15f*sinf(x*.29)+r(-1.49,1.51);
   if(i<112){x=r(-30.64,-18.31);y=19.64f+.51f*(x+24)+.74f*sinf(x*1.63)+r(-1.62,1.59);}
   if(i>=112&&i<121){x=r(-13.14,-11.67);y=r(25.49,26.25);}
   if(t<2017.22+.35*hash01(i))continue;
   if(i>=121&&x>-19.5f&&x<-12.1f)continue;
   float h=r(.247,.539);V p{x,y,.065f+h*.477f};
   m.ball(p,{h*1.242f,h*1.16f,h*.657f},Leaf|tint(i%3?0x46572b:0x59672a,r(.591,1.211)),7,5,.467,r.i);
   Rng sprig{r.i+219};
   for(int k=0;k<3;k++){
    V branch=dir(k*2.09f+hash01(i))*h*.572;
    m.spray(p+branch+Z*(h*.287f),Z+branch,h*.621,h*.488,Spray|tint(0x5b692e,sprig(.76,1.11)),sprig,10);
   }
   int heads=(t>=2020?4:i%5==0?3:0)+int(16.7f*bloom+hash01(i*137));
   for(int j=0;j<heads;j++){
    V o=dir(r(0,tau))*r(.038,h*1.13);
    V q=p+o+Z*(.707*h-.27*len(o)+r(.013,.119));
    Col col=i%6<2?0xf9ebe6:i%3==2?0xf6739a:i%3==1?0xc32557:0xf99cae;
    float s=r(.042,.087);
    for(int k=0;k<3;k++){
     V d=dir(k*2.094f+j);
     V centre=q+d*(s*.41f);
     V a=d*(s*.46),b=cross(Z,d)*(s*.404)+Z*(k==1?s*.48f:-s*.297f);
     V top=centre+Z*(s*k*.086);
     Col petal=tint(col,r(.747,1.096));
     m.tri(top-a*1.16,top+b,top+a,petal);
     m.tri(top-a*1.16,top+a,top-b,petal);
    }
   }
  }
  for(int j=0;j<558;j++){
   r.i=9385+j*1564;
   V a{r(-37,-11.73),r(19.77,27.59),.064};
   if(t<2017.22+.35*hash01(j))continue;
   for(int l=0;l<5;l++){
    V off=dir(r(0,tau)),p=a+off*r(.01,.18);
    m.tri(p+X*.017,p+Y*.018,p+Z*r(.051,.117)+off*.042,tint(0x656c31,r(.563,1.211)));
   }
  }
 }
 if(day<0||day>55){
  for(int i=0;i<7;i++){
   m.tree({-48.5f+i*5.67f,-15.2f-i*1.12f,0},4.52f+2.15f*hash01(i+6),57+i);
   if(t<2016)m.tree({-19.02f+i*.65f,13.24f+i*.24f,.1},1.66f,17+i);
  }
 }
 });
 m.retain(11,0,[&]{
 r.i=976142;
 for(int i=0;i<18;i++)m.tree({-86.f+9.71f*i,62.3f+2.4f*sinf(i),0},5.71f+r(0,3.12),315+i);
 for(int i=0;i<9;i++){
  m.tree({6.89f,-52.f-7.7f*i,.06},5.6f+hash01(i)*3.1f,875+i);
  m.tree({55.f+i*8.7f,25.f-3.27f*i,.06},5+hash01(i+68)*3,342+i);
 }
 for(int i=0;i<7;i++){
  m.lamp({-75.f+25*i,58.f-1.3f*i,.05},-pi*.5);
  m.lamp({3.98f,-43.f-21*i,.07},pi);
 }
 });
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
   m.beam(a,b,.36,cement,.214);
   m.beam(a-normal*.368-Z*.084,b-normal*.368-Z*.084,.564,Concrete|0x89867c,.124);
   m.beam(a-normal*.241,b-normal*.241,.101,(45u<<24)|0xc05345,.02);
   for(float k=0;k<len(b-a);k+=1.04){
    V p=a+tangent*k;
    m.rect(p+Z*.115,tangent*.023,normal*.37,0x595958);
    if(int(k)%5==3)m.drain(p-normal*.461-Z*.014,tangent);
   }
  }
  m.cover({-19.56,32.17,.046},.43);
  m.cover({-8.63,31.19,.046},.355);
  m.cover({5.8,35.18,.047},.416);
  // Approach markings, signal mast, and lighting along the opposite verge.
  for(int j=0;j<12;j++){
   V a{-13.83f+.064f*j,29.6f+j*.868f,.1};
   m.rect(a,X*2.98,Y*.374,(45u<<24)|0xcfcfc6);
  }
  for(int j=0;j<4;j++){
   V foot{-11.f+18.3f*j,48.7f-2.743f*j,.086};
   m.tube(foot,foot+Z*8.312,.118,iron,9,.073);
   for(int k=0;k<4;k++){
    V q=foot+Z*(6.22+.62*k);
    m.beam(q,q-Y*(1.32+k*.261)+Z*.428,.068,iron);
    m.box(q-Y*(1.41+k*.261)+Z*.433,{.301,.678,.149},0x43464a);
   }
   if(j%2==0){
    m.beam(foot+Z*5.46,foot-Y*8+Z*5.46,.124,iron);
    for(int k=0;k<4;k++){
     V q=foot-Y*(6.1+k*.449)+Z*5.46;
     m.box(q,{.484,.44,.401},0x18392a);
     m.tube(q-X*.26,q-X*.358,.153,k==3?0x52b78b:0x183032,8,-1,true);
    }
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

void Scene::digger(V p,float angle,float phase){excavator(*this,p,angle,phase);}

void Scene::beimen(){
 if(year>2017.58)retain(12,period({2020}),[&]{
  // The two footpaths sit just above the lawn. Couples share a heading,
  // clusters stopping to take a picture face back towards the gate.
  local(center,angle);
  Rng r{year>=2020?7129u:6193u};
  for(int side:{-1,1})for(int j=0;j<8;j++){
   if((side>0&&(j==2||j==4||j==5))||(side<0&&j==1))continue;
   float x=-17.8f+j*4.91f+r(-1.03,1.15);
   V a{x,side*12.76f+r(-.391,.295),.079};
   float angle=j%3==1?atan2f(-a.y,-a.x):(j%2?pi:0);
   int base=(side<0?546:406)+j*3;
   person(a,angle+r(-.21,.21),base);
   if(j%4!=0)person(a+V{-.82f,r(-.347,.39),.0},angle+r(-.39,.42),base+1);
   if(j%3==1)person(a+V{.77f,.32f,.0},angle+.56f,base+2);
  }
  for(int j=0;j<5;j++){
   V a{-25.8f+j*2.74f,r(-.81,.75),.09};
   person(a,r(-.32,.45),211+j);
   if(j%2==0)person(a+V{.76,.39},.34,270+j);
  }
  local();
 });
 if(year>demolition&&year<demolition+7./366.)retain(13,period({2016.19}),[&]{
  Rng r{1357};
  for(int j=0;j<5;j++)person({-21.8f+r(-2,2),12.5f+r(-2,1.5),.075f},r(-.35,2.75),633+j,true);
  for(int j=0;j<4;j++)person({r(-11,6),r(-12,-10),.061f},r(.74,2.34),677+j,true);
  for(int j=0;j<6;j++)person({r(13,18),r(12.2,13.9),.071f},r(0,pi),753+j,true);
 });


 landscape(*this);
 retain(2,period({1939,1960}),[&]{gate(*this,year);});
 retain(3,year>=1978&&year<demolition?0:-1,[&]{bridge(*this);});
 int fleet=year<1977?-1:streetPeriod({1977.96,demolition-.001,2016.21,2016.27,2017.6,2020});
 retain(4,fleet,[&]{traffic(*this);});
 siteworks(*this);
}
