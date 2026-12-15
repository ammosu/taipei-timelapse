#include "scene.h"
namespace {
constexpr int bays=76, rows=16;
constexpr V pivot{18.22f,-3.73f,0};
constexpr Col tubeWhite=Steel|0xdadad6,tubeGrey=Steel|0xb3b7ba,deck=Concrete|0x99958e;
constexpr Col silver=Titanium|0xa7b1bb;
constexpr double start=2012.+107./366.,pauseDate=2015.385;
float angleAt(float i){return tau*i/bays;}
// The plan flattens slightly along both long sides. The high point is west of centre.
V rim(float i,float inset=0){
 float a=angleAt(i),c=cosf(a),s=sinf(a);
 float f=1+.052f*(4*c*c*s*s);
 return pivot+V{(113.45f-inset)*c*f,(84.21f-inset)*s*f};
}
V drum(float i,float t,float inset=0){
 return rim(i,inset+5.85f*(1-t)*(1-t))+Z*(t*(22.83f-6.1f*cosf(angleAt(i))));
}
V shell(float i,float row){
 float f=row*(pi*.5f/rows),s=sinf(f),c=cosf(f);
 V e=rim(i)-pivot;
 return pivot+e*c-X*(24*s*s)+Z*(22.83f+41.17f*s-6.1f*cosf(angleAt(i))*c*c);
}
V normal(float i,float row){
 if(row>=rows-.001f)return Z;
 return unit(cross(shell(i+.01f,row)-shell(i-.01f,row),shell(i,row+.01f)-shell(i,row-.01f)));
}
V inner(float i,float row){
 float a=angleAt(i),k=cosf(row*pi*.5f/rows);
 return shell(i,row)-V{cosf(a),sinf(a),0}*(k*4.3f)-Z*(3.65f-.67f*k);
}
void stadium(Scene&m){
 double y=m.year;
 if(y<start)return;
 
 // Enabling works, excavation and perimeter piles.
 for(int i=0;i<bays;i++){
  float a=angleAt(i);
  double phase=.5-.5*cosf(a+2.1);
  if(y<start+phase*.54)continue;
  V p=rim(i),q=rim(i+1);
  if(y<2013.74){
   m.tri(p+Z*.077,q+Z*.077,pivot+Z*.077,Dirt|0x6f5844);
   m.tube(p,p+Z*1.04,.82,cement,7,-1,true);
   m.tube(p,p+Z*2.06,.11,0x5e4437,5);
   if(y>start+.25+phase*.65){
    m.beam(p+Z*.21,q+Z*.21,3.16,cement,.41);
    for(float u:{.64f,.82f})m.beam(mix(pivot,p,u)+Z*.32,mix(pivot,q,u)+Z*.32,1.51,deck,.58);
   }
  }
  double footing=2012.86+.37*phase+.048*hash01(i);
  if(y<footing)continue;
  V base=drum(i,0),next=drum(i+1,0);
  m.beam(base+Z*.335,next+Z*.335,2.13,cement,.67);
  for(int k=0;k<4;k++){
   float t=k*.25f;
   double erected=footing+.145*k;
   if(y<erected)continue;
   V p0=drum(i,t),p1=drum(i+1,t),p2=drum(i+1,t+.25f),p3=drum(i,t+.25f);
   V i0=drum(i,t,10),i1=drum(i+1,t,10),i2=drum(i+1,t+.25f,10),i3=drum(i,t+.25f,10);
   m.tube(p0,p3,.411,tubeWhite,8);m.tube(i0,i3,.48,cement,7);
   if(y>=erected+.046){
    m.tube(p3,p2,.235,tubeWhite,7);m.beam(i3,i2,.683,deck,.893);
    m.tube(p3,i3,.265,tubeWhite,7);
    if(y<2021.57||k<1){
     m.tube(p0,p2,.175,tubeWhite,6);m.tube(p1,p3,.175,tubeWhite,6);
     m.tube(p0,i3,.18,tubeGrey,6);
    }
   }
   if(y>=erected+.113){
    m.quad(p3,p2,i2,i3,deck);m.quad(p3,p2,p2-Z*.319f,p3-Z*.319f,cement);
    V l=mix(pivot,rim(i),.745f)+Z*(k*5.67+5.42),w=mix(pivot,rim(i+1),.745f)+Z*(k*5.67+5.42);
    m.quad(i3,i2,w,l,deck);
    m.beam(l-Z*5.6,l,.737,cement);m.tube(p3+Z*1.1,p2+Z*1.1,.062,iron,4);
   }
   if(y>=2015.15+phase*.21&&y<2020.62+phase*1.18&&k<=2&&i%3==0){
    m.beam(i0,i2,.116,iron);
    m.beam(i1,i3,.116,iron);
   }
  }
  // Concrete seating bowl inside the ring.
  if(y>2013.11+phase*.39){
   for(int j=0;j<23;j++){
    if(y<2013.15+j*.046+phase*.35)break;
    float k=.532f+j*.0098f,h=1.f+.75f*j+(j>=12?3.f:0.f);
    auto pt=[&](int n,float t){return mix(pivot,rim(n),t)+Z*h;};
    V a=pt(i,k),b=pt(i+1,k),c=pt(i+1,k+.00985),d=pt(i,k+.00985);
    m.quad(a,b,c,d,j%4==0?deck:Concrete|0x736c64);
    m.quad(a,b,b-Z*(j==12?3.75f:.77f),a-Z*(j==12?3.75f:.77f),Concrete|0x655d54);
   }
  }
 }
 if(y>2013.38)m.rect(pivot+Z*.125,X*94,Y*63,Dirt|0x756354);
 if(y<2013.53)return;
 // The completed space frame remains inside the cladding. Reuse its vertices
 // when scrubbing among later dates without rebuilding the same 14,000 tubes.
 static vector<Vert> frame;
 if(y>2015.46&&!frame.empty())m.v.insert(m.v.end(),frame.begin(),frame.end());
 else{
 size_t first=m.v.size();
 // Individual outer and inner chords, radial tubes and alternating diagonal web members.
 for(int i=0;i<bays;i++){
  float a=angleAt(i);double delay=.205*(1.-cosf(a+2.19))+.04*hash01(949+i);
  for(int j=0;j<rows;j++){
   double erected=2013.622+delay+1.255*j/rows;
   if(y<erected)continue;
   V A=shell(i,j),B=shell(i+1,j),C=shell(i+1,j+1),D=shell(i,j+1);
   V E=inner(i+.5f,j+.5f),F=inner(i-.5f,j+.5f),G=inner(i+.5f,min(j+1.5f,float(rows)));
   {
    if(j<14||i%2==0)m.tube(A,D,j<5?.337f:.257f,tubeWhite,7);
    if(j<15)m.tube(D,C,j<7?.244f:.17f,tubeWhite,6);
    if(y>=erected+.028){
     if(j<14||i%2==0)m.tube(E,G,.196,tubeGrey,6);
     if(j<15)m.tube(E,F,.178,tubeGrey,6);
     for(auto p:{A,B,C,D})m.tube(p,E,.158,tubeWhite,6);
     if(j<13)m.tube((i+j)%2?A:B,(i+j)%2?C:D,.14,tubeWhite,6);
    }
    if(y>=erected+.083){
     for(int k=1;k<=2;k++)m.tube(mix(A,D,k/3.f),mix(B,C,k/3.f),.069,tubeGrey,5);
     if(j<12)m.tube(mix(A,B,.5f),mix(D,C,.5f),.078,tubeGrey,5);
    }
   }
  }
 }
 if(y>2015.46)frame.assign(m.v.begin()+first,m.v.end());
 }
 // Lifting towers for the crown and temporary horizontal transfer girders.
 if(y>2014.09&&y<2015.49)for(int i=0;i<10;i++){
  float k=i*bays/10.f;V p=mix(pivot,rim(k),.535f);
  float h=67*min(step(y,2014.1+i*.021,2014.5+i*.014),step(y,2015.475-i*.011,2015.316-i*.01));
  if(h<2)continue;
  V d=dir(angleAt(k)),e=cross(Z,d);
  for(int j=0;j<4;j++){
   V a=dir((j+.5f)*pi*.5f)*1.73f,b=dir((j+1.5f)*pi*.5f)*1.73f;
   m.beam(p+a,p+a+Z*h,.31,iron);
   for(float z=0;z<h-3.8f;z+=4.18f){
    m.beam(p+a+Z*z,p+b+Z*(z+4.18),.142,iron);
    m.beam(p+a+Z*z,p+b+Z*z,.15,iron);
   }
  }
  m.obox(p+Z*h,d*12.7,e*2.76,Z*1.38,iron);
 }
}
void panels(Scene&m){
 double year=m.year;if(year<2015.1)return;
 // Each patch gets its own date. The crown remained exposed at its perimeter during the stoppage.
 constexpr int N=2*bays,R=rows*2;
 struct Patch{V position,normal;};
 static const auto mesh=[]{
  array<array<Patch,R+1>,N+1> world{};
  for(int i=0;i<=N;i++)for(int j=0;j<=R;j++){
   V n=normal(i*.5f,j*.5f);world[i][j]={shell(i*.5f,j*.5f)+n*.54f,n};
  }return world;
 }();
 auto pt=[](int i,int j){return mesh[i][j].position;};
 for(int i=0;i<N;i++){
  for(int j=0;j<R;j++){
   V center=(pt(i,j)+pt(i+1,j+1))*.5f;
   float x=(center.x+4.f)/119.f,y=(center.y+3.8f)/84.f;
   float dist=sqrtf(x*x+y*y);
   float noise=hash01(i*117+j*9651);
   float patch=max(abs(x*.94f+y*.29f)*.87f,abs(y*.94f-x*.29f)*1.32f);
   float order=patch+.033f*hash01(139*(i/4))+.008f*noise;
   double under=order<.315f?2015.14+order*.722:2017.645+.308*clamp((order-.315)/.817,.0,1.)+.012*noise;
   double clad=2018.048+1.746*(1.-sinf(float(j)*pi*.5f/R))+.072f*noise+.035f*sinf(tau*i/N*3);
   if(year<under)continue;
   V a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1);
   Col mat=year<clad?tint(0xe1e2e1,.95f+.073f*noise):tint(silver,.976f+.044f*noise);
   float u0=1.0f*i;float span=max(.48f,3.52f*dist);
   m.face(a,b,c,d,mat,mesh[i][j].normal,mesh[i+1][j].normal,mesh[i+1][j+1].normal,mesh[i][j+1].normal,span,1.51f,u0*span,j*1.51f);
   if(year>clad&&(j==4||j==15||j==24)){
    V e=mesh[i][j].normal*.118f;
    m.tube(a+e,b+e,.14,Steel|0x858883,6);
    if(i%3==0){
     V f=mix(a,b,.5f)+e*2;
     m.obox(f,unit(b-a)*.8,unit(d-a)*.534,Z*.13,iron);
     m.tube(f,f+Z*.361,.039,white,5);
    }
   }
  }
 }
 for(int i=0;i<N;i++){
  float delay=.51f*(1+sinf(angleAt(i*.5f)+.43f))*.83f+.095f*hash01(i);
  if(year<2015.12+delay*.21f)continue;
  auto f=[&](float n,float k,float inset){return drum(n*.5f,k,-inset);};
  for(int j=0;j<12;j++){
   double complete=2019.13f+.72f*delay+.127f*(11-j);
   if(j<4)complete=2020.8f+1.55f*delay+.057f*(4-j);
   float lo=j/12.f,hi=(j+1)/12.f;
   if(year>=complete){
    bool window=j<4||j==5||j==8;
    V a=f(i,lo,.54),b=f(i+1,lo,.54),c=f(i+1,hi,.54),d=f(i,hi,.54);
    V na=unit(cross(b-a,d-a)),nb=unit(cross(c-b,c-d));
    if(dot(na,nb)<0)nb=-nb;
    if(window){
     m.quad(a,b,c,d,j<4?Glass|0x2d474c:Glass|0x33424b);
     for(int k=0;k<3;k++)m.beam(mix(a,b,k/3.f),mix(d,c,k/3.f),.107,iron);
     m.beam(a,b,.136,iron);
    }else{
     m.face(a,b,c,d,tint(silver,.97f+.057f*hash01(i+j*83)),na,na,nb,nb,4,2);
     if(j==4||j==9)m.beam(a,b,.135,iron);
    }
   }
  }
  V a=f(i,0,7.07);
  if(year<2021.7&&i%2==0){
   V q=f(i+2,0,7.07);
   float end=2020.24+delay*1.3;
   if(year<end){
    float h=(15.8f+6*delay)*(1-step(year,end-.6,end));
    bool wrap=year>2016.13+delay*.96&&year<2019.51+delay*.41;
    if(year>=2015.18+delay*.215)m.scaffold(a,q,.14,h,wrap?Net|0x575f64:0);
   }
  }
 }
}
}
namespace {
constexpr float levels[]={0,6.15,12.12,17.71,23.37,28.96,34.78,41.46};
void shopping(Scene&m){
 double y=m.year;
 if(y<2013.29)return;
 auto& outline=m.footprint(21);
 auto point=[&](int i){return outline[i%outline.size()];};
 // The concave podium is split into narrow strips back to the stadium's western wall.
 for(int i=1;i<55;i++){
  V a=point(i),b=point(i+1),u=unit(b-a),out=cross(Z,u);
  float width=len(b-a);
  int strips=max(1,int(roundf(width/1.503f)));
  int floors=i<11?4:i<13?6:7;
  float along=sat((a.y+69.f)/192.f);
  double delay=.31f*(1-along)+hash01(i)*.114;
  V axis=a.y< -38?V{-76,-34,0}:V{-80,clamp(a.y,-28.f,90.f),0};
  if(i>=34)axis={-95,91,0};
  V inside=-out;
  for(int j=0;j<floors;j++){
   float h=levels[j],k=levels[j+1];
   double date=2013.53+delay+.163*j+(i<13?.307:0);
   if(y<date)continue;
   V lower=Z*h,top=Z*k;
   Col steel=y<2015.25?Steel|0x984123:Steel|0x8f8b80;
   int bays=max(1,int(roundf(width/7.3f)));
   for(int n=0;n<bays;n++){
    V p=mix(a,b,float(n)/bays);
    if(width<1&&i%2)continue;
    V set=inside*(j<2?3.8f:1.12f);
    m.beam(p+set+lower,p+set+top,j<2?.78:.435,steel);
    if(y>=date+.02&&y<2018.55)m.beam(p+set+top,p+set+top+inside*6.12f,.351,steel,.46);
   }
   if(y>=date+.03){
    m.beam(a+top,b+top,.436,steel,.522);
    if(y<2020.65&&width>3){
     m.beam(a+lower+inside*.627,b+top+inside*.627,.196,steel);
     m.beam(b+lower+inside*.627,a+top+inside*.627,.196,steel);
    }
   }
   if(y>=date+.152){
    V p=a+top,q=b+top,back=axis+top;
    m.tri(p,q,back,deck);
    m.quad(p,q,q-Z*.343,p-Z*.343,cement);
    if(i<32&&a.y>=-38)m.tri(q,back,V{axis.x,clamp(b.y,-28.f,90.f),k},deck);
   }
   double close=j<=1?2021.086+.715*delay+.34*(1-j):2018.13+(1.-along)*.47+(i<14?.737:.0)+.162*(floors-j);
   for(int t=0;t<strips;t++){
    double install=close+.19*hash01(i*978+t*5+155*j);
    if(y<install)continue;
    V back=j<2?inside*3.25f:out*.128f;
    V p=mix(a,b,float(t)/strips)+back,q=mix(a,b,(t+1.f)/strips)+back;
    float gap=j==0?.08f:0.f;
    V l=lower+Z*gap;
    Col facade=j<2?Glass|0x294644:Mall|0x2c4b5c;
    bool past=y>2021.57+.635*hash01(i*13+t*17);
    bool pink=hash01(i*17+t+411*j)<.178;
    Col frost=pink?0xcd919c:(hash01(i*171+t+8*j)<.42?0xa4bdb7:0xe2e3db);
    if(j>=2&&past&&j<6)facade=Steel|tint(frost,.908f+.135f*hash01(i*41+t));
    m.quad(p+l,q+l,q+top,p+top,facade,1,1);
    if(j>=2&&j!=6&&!past){
     V o=out*.068;
     m.quad(p+o+l,q+o+l,q+o+l+Z*.918,p+o+l+Z*.918,frost);
     m.quad(p+o+top,q+o+top,q+o+top-Z*.476,p+o+top-Z*.476,frost);
    }
    V e=out*.125;
    m.beam(p+e+l,p+e+top,j<2?.088:.128,j<2?iron:0x818b89,.223);
    m.beam(p+e+top,q+e+top,.214,0x677372,.141);
    if(j>=2){
     m.beam(p+e+top-Z*1.377,q+e+top-Z*1.377,.12,iron,.058);
     if(past&&j<6)m.beam(p+e+lower+Z*.74,q+e+lower+Z*.74,.122,iron,.059);
    }
   }
  }
  if(y>2015.14+delay*.6&&y<2022.07){
   float top=levels[floors]+1.71f;
   double off=2018.42+(.936-along)*.45+(i<14?1.12:0);
   if(y>=off)top=12.47;
   if(y>2020.87+delay*2.1)top*=1-step(y,2021.+delay*2,2021.52+delay);
   if(top>2){
    V o=out*.79f;
    m.scaffold(a+o,b+o,.5,min(top,12.17f),0);
    if(top>12.17)m.scaffold(a+o,b+o,12.17,top,(y>=2015.86&&y<off)?Net|0x77746c:0);
   }
  }
  if(y>2021.16+delay){
   V o=out*1.47f,back=inside*3.56f;
   m.quad(a+back+Z*11.55,b+back+Z*11.55,b+o+Z*11.16,a+o+Z*11.16,Glass|0x728173);
   for(int j=0;j<strips;j++){V p=mix(a,b,float(j)/strips);m.beam(p+back+Z*11.44,p+o+Z*11.18,.153,0x676c6b,.25);}
   m.beam(a+o+Z*11.15,b+o+Z*11.15,.23,0x686f6b,.272);
  }
 }
 // Solid cores and service rooms are erected behind the façade.
 for(int j=0;j<14;j++){
  V c{-109.1f, -39.f+j*11.2f,0};
  float t=step(y,2013.72+.018*j,2015.2+.011*j);
  if(t>0){
   float h=41.27f*t;
   m.box(c+Z*(h*.5),{29.38,11.234,h},deck);
   if(y>2015.29+j*.009)m.box(c+Z*(h+.81f),{8.3,6.43,1.71},cement);
   if(y>2020.58+j*.072){
    for(float k:{-1.f,1.f}){
     V base=c+Y*(k*2.2f)+X*8+Z*h;m.box(base+Z*.74,{3.4,2.9,1.48},iron);
     m.tube(base+Z*1.47,base+Z*1.6,1.04,0x454847,9,-1,true);
    }
   }
  }
 }
 // Close the cut ends of the steps with aluminium fins.
 for(int j:{1,11,13}){
  V p=point(j);float lo=j==1?0:j==11?levels[4]:levels[6],hi=j==1?levels[4]:j==11?levels[6]:levels[7];
  if(y>2019.89){
   V q=p+V{6,16,0};
   m.quad(p+V{-3,0,lo},p+V{.3f,0,lo},p+V{.3f,0,hi},p+V{-3,0,hi},Glass|0x46535d);
   m.quad(p+Z*lo,q+Z*lo,q+Z*hi,p+Z*hi,Clad|0x8a949a,6,3);
   if(j==13)m.tri(p+Z*hi,q+Z*hi,V{-85,-50,hi},0x859094);
  }
 }
}
void tower(Scene&m,V c,float w,float l,int floors,float height,double from,double until){
 double y=m.year;if(y<from)return;
 V A=c-V{w*.5f,l*.5f},B=A+X*w,C=B+Y*l,D=C-X*w;
 V pts[]={A,B,C,D,A};
 float h=height/floors;
 float progress=step(y,from,until);
 float top=min(height,progress*height+6.41f);
 m.box(c+Z*(top*.5),{w*.32f,l*.46f,top},Concrete|0x7e7e7a);
 for(int j=0;j<floors;j++){
  double date=from+(until-from)*j/floors;
  if(y<date)break;
  float z=j*h;bool glassed=y>date+.62;
  for(int i=0;i<4;i++){
   V a=pts[i],b=pts[i+1],u=b-a,s=unit(cross(u,Z));
   int n=max(1,int(roundf(len(u)/7.1f)));
   V bottom=Z*z,roof=Z*(z+h);
   for(int k=0;k<n;k++){
    V p=a+u*(float(k)/n);
    m.beam(p+bottom,p+roof,.526,glassed?cement:Steel|0x863e2d);
    if(!glassed&&k%2==0)m.beam(p+bottom,p+u*(1.f/n)+roof,.262,Steel|0x8b4436);
   }
   if(y>date+.026)m.beam(a+roof,b+roof,.652,glassed?iron:Steel|0x963d26,.82);
   if(glassed&&j>0){
    V o=s*.321;
    Col mat=i==1&&c.y<0?Clad|0xc8cac9:Curtain|0x305361;
    m.quad(a+bottom+o,b+bottom+o,b+roof+o,a+roof+o,mat,roundf(len(u)/1.82),1);
    if(i==0||i==3){
     for(int k=0;k<n*4;k++){V p=a+u*(float(k)/(n*4))+s*.454;m.beam(p+bottom,p+roof,.204,0xa4b3b4);}
     m.beam(a+roof+o-Z*.74,b+roof+o-Z*.74,.43,0x789395,.71);
     m.beam(a+roof+o,b+roof+o,.47,0xa2a9ab,.46);
    }
   }else if(y>date+.44&&j>0){
    m.quad(a+bottom,b+bottom,b+roof,a+roof,Net|0x6d716f);
   }
  }
  if(y>date+.053)m.box(c+Z*(z+h-.15),{w,l,.33},deck);
 }
 if(y>until+.11){
  m.box(c+Z*(height+2.4f),{w*.64f,l*.61f,4.8},Concrete|0xb5b4af);
  for(int j=0;j<4;j++){
   V a=pts[j]+Z*height,b=pts[j+1]+Z*height;
   m.beam(a+Z*5,b+Z*5,.32,iron);
   for(int k=0;k<10;k++){V p=mix(a,b,k*.1f);m.beam(p,p+Z*5,.32,iron);m.beam(p,p+(b-a)*.1+Z*5,.166,iron);}
  }
 }
 if(y>from+.05&&y<until+.32)m.crane(c+V{w*.29f,l*.248f},min(height+17,top+26),41,2.62f+sin((y-from)*3.2),0xbb4327);
}
void cranes(Scene&m){
 double y=m.year;
 if(y<start||y>2015.51)return;
 V points[]={{-75,-35},{-33,18},{70,-16},{81,43},{-117,46},{-31,-45}};
 for(int i=0;i<6;i++){
  double from=start+.153*i,end=2015.487-.062*i;
  float growth=step(y,from,from+.941)*step(y,end,end-.063);
  if(growth<=0)continue;
  float angle=i*1.83f+1.24f*sinf((y-from)*3.1);
  m.crane(points[i],(56+hash01(36+i)*28)*growth,38+i*2,angle,i%2?0xc45027:0xd58e2c);
 }
 if(y>2013.62&&y<2015.212){
  m.crane({-5,-87,.17},79,-26,1.79+.27*sinf(y*4.91),0x3d4246);
  m.crane({103,-78,.17},72,-35,2.89+.46*sinf(y*5.07),0xd59342);
  m.crane({152,39,.17},65,-44,3.36+.38*cosf(y*7.4),0xca4528);
 }
}
}
namespace {
V avenue(float x,float offset=0,float z=.055f){return {x,-116.24f-.0381f*x+offset,z};}
void sapling(Scene&m,V p,float h,int seed,float density){
 Rng r{(unsigned)seed+8723};
 V tip=p+V{r(-.036,.036),r(-.05,.05),.64}*h;
 Col wood=Bark|0x81725e;
 m.tube(p,tip,h*.014,wood,8,h*.008);
 m.tube(p,mix(p,tip,.152f),h*.019,Concrete|0x988b79,8,h*.0142);
 m.rect(p+Z*.014,X*1.75,Y*1.42,Dirt|0x6f6147);
 for(int j=0;j<3;j++){
  V u=dir(.45+j*2.0944f);
  m.tube(p+u*(h*.134f),mix(p,tip,.57f),.039,0x665140,5);
  m.tube(mix(p,tip,.553f),mix(p,tip,.613f),h*.017,0x333435,7);
 }
 float a=r(0,tau);
 for(int i=0;i<9;i++){
  a+=2.4f;
  V base=mix(p,tip,r(.52,.93)),u=dir(a),v=cross(u,Z);
  V elbow=base+Z*(h*.13)+u*(h*r(.044,.121));
  V point=elbow+Z*(h*r(.115,.277))+u*(h*r(.015,.084));
  m.tube(base,elbow,h*.0078,wood,6,h*.0048);
  m.tube(elbow,point,h*.005,wood,5,h*.001);
  for(float s:{-1.f,1.f}){
   V q=mix(elbow,point,r(.36,.77))+v*(s*h*.083)+Z*(.062*h);
   m.tube(elbow,q,h*.0039,wood,5,.007);
   float radius=h*r(.081,.151)*density;
   Col c=m.year>2014.86&&m.year<2015.2?Leaf|0x786936:Leaf|0x495e2c;
   c=tint(c,r(.72,1.375));
   m.ball(q,{radius*.538f,radius*.572f,radius*.83f},c,6,4,.42,r.i);
   for(int j=0;j<23;j++){
    V n=unit(V{r(-1,1),r(-1,1),r(-1,1)});
    V l=q+n*(r(.54,1.23)*radius);
    V d=dir(r(0,tau))*radius*.48,e=unit(cross(d,n)+Z*.07)*radius*.56;
    m.face(l-d-e,l+d-e,l+d+e,l-d+e,tint(c,r(.74,1.39)),n,n,n,n,2,2,3,3);
   }
  }
 }
}
void hoardings(Scene&m){
 double year=m.year;
 if(year>2023.83)return;
 bool red=year<2011.97,green=!red&&year<2016.07,blue=year>2021.65;
 Col color=red?Hoar|0xd33433:green?Col(24u<<24)|0x283a25:blue?Hoar|0x367699:Hoar|0xd5d8d8;
 float k=red?12.5f:green?11.3f:blue?9.6f:4.52f;
 for(int i=0;i<77;i++){
  float x=-150+i*5.04f;
  if(year>2023.39+.424*hash01(i))continue;
  V a=avenue(x,k,.147),b=avenue(x+5.04f,k,.147);
  bool gate=x>=-85&&x<=-73;
  Col finish=gate&&green?Hoar|0xcaced1:color;
  float h=green?3.74f:blue?1.11f:red?2.42f:2.48f;
  if(blue){
   m.quad(a,b,b+Z*.82,a+Z*.82,0x28517e);
   m.quad(a+Z*.82,b+Z*.82,b+Z*1.42,a+Z*1.42,Veil|0x267776);
   m.beam(a+Z*1.78,b+Z*1.78,.061,0x22605f);
   m.beam(a,a+Z*1.81,.072,0x235653);
   m.beam(a+Z*.54,b+Z*.54,.091,0x449773);
  }else{
   m.fence(a,b,h,finish);
   if(red){
    V off=-Y*.065f;
    m.quad(a+off+Z*.213,b+off+Z*.213,b+off+Z*.294,a+off+Z*.294,0xe26748);
    if(i%6==1){
     m.tri(a+off+Z*.21,a+off+Z*2.32,b+off+Z*2.32,0xa63035);
     m.tri(b+off+Z*.21,b+off+Z*2.32,a+off+Z*.21,0xe65e48);
    }
   }
   if(green&&!gate){
    V f=a-Y*3.477,g=b-Y*3.477;
    m.beam(f,f+Z*4.16,.077,0xd5d5cc);
    m.beam(f+Z*4.17,g+Z*4.17,.136,cement);
    m.beam(a+Z*4.13,f+Z*4.13,.128,cement);
    m.quad(f+Z*4.24,g+Z*4.24,b+Z*4.35,a+Z*4.35,Hoar|0xbfc1ba);
    m.beam(a-Y*.15+Z*.86,b-Y*.15+Z*.86,.079,0xb39c37);
    m.beam(a-Y*.132+Z*.341,b-Y*.132+Z*.341,.29,0x58554d,.66);
   }
   if(!red&&!green){
    m.beam(a-Y*.213+Z*.415,b-Y*.213+Z*.415,.162,white,.235);
    m.beam(a-Y*.23+Z*.223,a-Y*.23+Z*.746,.09,iron);
    m.box(a-Y*.24+Z*.768,{.135,.16,.16},0xc3543b);
    if(i%4==1)m.beam(a+X*1.4-Y*.072+Z*2.07,a+X*2.4-Y*.072+Z*2.07,.087,0x999b95,.182);
    for(int z=0;z<6;z++){
     V u=a+X*(z*.82f)-Y*.336;
     m.quad(u,u+X*.28,u+X*.42+Z*.323,u+X*.145+Z*.323,0x443e35);
    }
   }
  }
  if(gate&&green){
   for(int j=0;j<3;j++){V q=mix(a,b,j*.3333f);m.tube(q+Z*3.65,q+Z*7.8,.038,iron,6);}
  }
 }
 for(float x:{-151.f,243.f})m.fence(avenue(x,k),{x,95,.09},2.72,red?color:Hoar|0xc9d0ce);
 if(year<=2014.04)m.fence({-151,93,.09},{242,93,.09},2.8,color);
}
void avenues(Scene&m){
 double y=m.year;
 m.street(avenue(-620,0,.044),avenue(655,0,.044),14.57,4);
 m.street(avenue(-620,-15,.044),avenue(655,-15,.044),14.67,4);
 m.street({-172,-350,.075},{-164,337,.075},29.04,8);
 m.beam(avenue(-147,-7.51,.172),avenue(320,-7.51,.172),.785,Concrete|0x847e70,.31);
 m.beam(avenue(-151,7.38,.112),avenue(236,7.38,.112),.294,cement,.23);
 m.beam(avenue(-151,7.21,.149),avenue(236,7.21,.149),.083,0xbb533e,.128);
 m.quad(avenue(-154,7.49,.145),avenue(232,7.49,.145),avenue(232,16.93,.145),avenue(-154,16.93,.145),Paving|0x99998c,373,8);
 if(y<2016.2)for(int i=0;i<9;i++){
  V p=avenue(-84.8,7.7f+i*.6f,.166f);
  m.rect(p,X*4.54,Y*.32,0xe5e1cf);
 }
 for(float x:{-191.f,-154.f,249.f}){
  for(int i=0;i<31;i++)m.rect(avenue(x,6.42-i*.889,.11),X*5.3,Y*.467,white);
 }
 for(int j=0;j<16;j++){
  V p=avenue(-121+j*28.1f,-7.51,.32);
  for(float s:{1.f,-1.f})m.lamp(p,pi*.5f*s,10.43);
 }
 if(y<2018.81){
  float h=y<2011.6?7.25f:8.51f;
  for(int j=0;j<23;j++){
   float x=-105.2f+j*8.63f;
   if(y<2011.6&&j==0)continue;
   if(j<5){
    if(j==0)sapling(m,avenue(-102.44,8.2,.177),h*1.17f,220,1.12);
    else sapling(m,avenue(x,8.01,.18),h*(1.01f+.26f*hash01(j)),222+j,y<2011.6?.77:y<2013?1.12:1.04);
   }else if(j%3!=2)m.tree(avenue(x,8.32,.15),h*(.82f+.21f*hash01(j)),230+j);
  }
 }else if(y>2021.56){
  m.quad(avenue(-151,7.491,.162),avenue(216,7.491,.162),avenue(216,9.41,.162),avenue(-151,9.41,.162),lawn);
  for(int i=0;i<71;i++){
   if(y<2021.56+.949*hash01(i*431))continue;
   float x=-132.61f+i*4.642f;
   V p=avenue(x,8.38,.191);
   if(i>5&&i<29)sapling(m,p,6.131f+1.07*hash01(i),319+i,.776f);
   else if(i%2==1)m.tree(p,6.83,411+i);
  }
 }
 Rng r{6771};
 m.quad(avenue(-151,-31,.011),avenue(253,-31,.011),avenue(253,-120,.011),avenue(-151,-120,.011),Grass|0x637443);
 for(int j=0;j<32;j++){
  float x=-150+j*12.6f;
  m.tree(avenue(x,-28-r(0,3),.095),r(7.5,11.6),3309+j);
  if(j%2==0)m.tree(avenue(x+4,-41,.064),r(9.41,13.09),330+j);
 }
 for(int j=0;j<27;j++){
  float x=j*14.23f-121;
  m.tree({x,r(102,131),.09},r(8.82,12.39),7913+j);
 }
 Col colors[]={0xdddcd9,0x23252a,0xf4ac22,0xd2d5d1,0x9fa5a7,0x3b4549,0x97413d};
 for(int j=0;j<32;j++){
  float x=-143+j*11.76f;
  if(j!=8)m.car(avenue(x,-14.9f+(j%4-1.5f)*3.49f),-.038,colors[(j*5)%7],j%14==0?1:0);
  if(j>7||x<-121)m.car(avenue(x+5,(j%4-1.5f)*3.5f),pi-.038,colors[(j*3)%7],j%19==0?1:0);
 }
 if(y>=2013.24&&y<2016.45){
  if(y>2014.865&&y<2015.31)m.car(avenue(-89.64,3.06),pi-.038,0xf4ac22);
  else m.car(avenue(-98.52,4.22),pi-.038,0xf4ac22);
  m.car(avenue(-79,1.89),pi-.038,0xc1c4c1,y>2014.83?1:0);
  for(int j=0;j<3;j++)m.car(avenue(-91+j*3.61,y>2014.865&&y<2015.31?-1.27f:2.36f-(j%2)*1.71f),pi-.038,0x424653,2);
  m.car(avenue(-82.82,4.92),pi-.038,0xf4ac22);
 }else if(y>2021.38){
  m.car(avenue(-99.23,4.87),pi-.038,white);
  m.car(avenue(-89.11,1.86),pi-.038,0xdadbd8);
  m.car(avenue(-86.5,5.07),pi-.038,white);
  m.car(avenue(-91.42,-4.83),pi-.038,0xc4c9c7);
 }else{
  if(y>2016.61&&y<2018.35){
   m.car(avenue(-91.86f,1.88f),pi-.038,0x202836);
   m.car(avenue(-86.13f,-1.98f),pi-.038,0xdde1dd);
   m.car(avenue(-73.8f,-4.97f),pi-.038,0xf4ac22);
   m.car(avenue(-82.09f,2.53f),pi-.038,0xf4ac22);
  }else m.car(avenue(y<2011.8?-46.2:-84.21,y>2016?1.6:2.69),pi-.038,0x2d3840,y<2011.8?1:0);
  if(y<2016.61||y>2018.35)for(int i=0;i<4;i++)if(i!=1||y<2016)m.car(avenue(-91+i*4.74,-.91f+(i%2)*(y>2016?2.93f:3.67f)),pi-.038,0x182421,2);
 }
 m.car(avenue(-73.3,-1.43),pi-.038,0x434645);m.car(avenue(-68,-5.3),pi-.038,0x813433);
 hoardings(m);
 if(y<2016.07||y>2021.65){
  Rng walk{3259};
  for(int j=0;j<22;j++){
   V a=avenue(walk(-94,87),walk(8.76,9.31),.191);
   m.person(a,j%2?3.1f:-.038f,871+j);
  }
 }
}
void horizon(Scene&m){
 auto block=[&](V p,float w,float d,float h,Col c){
  V a=X*(w*.5f),b=Y*(d*.5f);m.building({p-a-b,p+a-b,p+a+b,p-a+b},h,max(1,int(h/4.2f)),c);
 };
 block({237,-163},32,39,86,Curtain|0x54717b);
 m.box({237,-178,42.5},{34,7,85},Clad|0xe0dfdc);m.box({237,-148,42.5},{34,7,85},Clad|0xe0dfdc);
 block({242,-190},40,31,98,Facade|0xb6a698);
 if(m.year>2011.24){
  block({263,-213},37,40,129,Facade|0xbdb1a4);
  m.tube({263,-213,129},{263,-213,142},17.5,Metal|0x635d57,8,4,true);
  m.tube({263,-213,142},{263,-213,150},1,iron);
  m.ball({263,-213,151},{2.4,2.4,2.4},iron);
 }
 if(m.year>2015.1){
  float h=102*step(m.year,2015.1,2018.06);
  block({304,-88},31,27,h,Curtain|0x6e7b82);
  for(int j=0;j<23;j++)if(j*4.34<h)m.box({304,-88,j*4.34f},{32,28,.63},cement);
  if(m.year<2018.19)m.crane({303,-87},h+13,34,2.41,0xae3928);
 }
 for(int i=0;i<7;i++){
  V p{11.2f+i*9.81f,173.5f,0};m.tree(p,8.1+hash01(i)*4.83,1581+i);
 }
 // Shallow industrial roofs of the old tobacco plant and the viaduct beyond.
 for(int i:{1,3,5,6,7}){
  auto& outline=m.footprint(i);V a=outline[0],b=outline[1],c=outline[2],d=outline[3];
  V l=(a+d)*.5+Z*11.72,r=(b+c)*.5+Z*11.72;
  m.quad(a+Z*8.53,b+Z*8.53,r,l,Concrete|0x424345);
  m.quad(d+Z*8.53,c+Z*8.53,r,l,Concrete|0x49494c);
 }
 for(int j=0;j<31;j++){
  V a{-370+j*24.f,298.f-j*.31f,16.36},b=a+V{24,-.31,0};
  m.beam(a,b,17.8,cement,1.76);m.beam(a-Z*16,a,2.64,cement,3.5);
  m.beam(a+Z*.914,b+Z*.914,17.3,road,.162);
  for(float k:{1.f,-1.f})m.beam(a+Y*(8.74*k)+Z*1.32,b+Y*(8.74*k)+Z*1.32,.36,cement,.93);
 }
}
}

namespace {
void siteDetails(Scene&m){
 double y=m.year;Rng r{1882};
 const V oblique=unit(V{1,-.038});
 // The south entrance core and the ventilation plenum on the sidewalk.
 V p{-29.4,-95.8,.15};
 if(y<2012.45||y>=2019.06){
  float h=y<2012.45?7.5f:7.5f*step(y,2019.06,2019.885);
  if(h>.42){
   for(float k:{-1.f,1.f})m.tube(p+X*(k*5.2f),p+X*(k*5.2f)+Z*h,1.96,Clad|0xd4d3cd,24,-1,true);
   m.box(p+Z*(h*.5f),{10.4,3.94,h},Clad|0xb4b2ab);
   for(int j=0;j<10;j++)m.box(p-Y*1.999f+Z*(h-.135f*j-.217f),{10.13,.074,.06},0x727270);
   for(int j=0;j<6;j++)m.box(p+X*(j*1.68f-4.2f)-Y*2.04+Z*(h*.35f),{1.41,.11,h*.67f},Concrete|0x66665f);
  }
 }
 if(y<2012.29){
  for(int i=0;i<44;i++){
   V p{r(-140,203),r(-75,86),.022f};
   float s=r(.5,1.5);
   m.ball(p,{s*5,s*3,s*.25f},Dirt|0x88795e,9,4,.48,r.i);
  }
  for(int j=0;j<24;j++)m.tree({r(-140,190),r(54,94),0},r(4.1,8.9),204+j);
 }else if(y<2021.81){
  // Staging areas, temporary portable offices and stacks of steel.
  for(int i=0;i<33;i++){
   V c=i<21?V{r(141,173),r(-83,81),.12}:V{r(-138,-99),r(-89,-58),.12};
   if(y>2020.41+hash01(63+i)*1.39)continue;
   if(i%4==0){
    m.box(c+Z*1.45,{4.21,10.13,2.88},Hoar|0xc6c0b0);
    m.box(c+Z*2.94,{4.53,10.55,.18},0x477387);
    for(float side:{-1.f,1.f})for(int j=0;j<4;j++){
     m.box(c+V{side*2.13f,j*2.13f-3.33f,1.62},{.08,1.47,1.13},Glass|0x314553);
    }
   }else if(i%3==0){
    for(int k=0;k<8;k++){
     V a=c+Y*(k*.467)+Z*.24f;
     m.tube(a-X*4,a+X*4,.229,tubeGrey,6);
    }
   }else{
    for(int j=0;j<4;j++)m.box(c+Z*(.095+j*.206),{r(3.13,6.54),2.35,.174},i%2?cement:0x784e37);
   }
  }
  for(int i=0;i<12;i++){
   V p{r(-140,155),r(-100,-94),.02f};
   m.car(p,pi,0xaea598);
  }
 }else{
  // Broad forecourt, ticket vestibules, steps, tree pits and promenade.
  m.rect({152,1,.126},X*47,Y*202,Paving|0xababab);
  for(int i=0;i<26;i++){
   V p{136.88f,-91+i*7.15f,.15};m.rect(p,X*39.5,Y*.23,0x777a77);
   if(i%2==0){
    m.box(p+X*29.71+Z*.35,{3.82,4.83,.62},cement);
    m.rect(p+X*29.71+Z*.69,X*3.47,Y*4.56,lawn);
    m.tree(p+X*29.71+Z*.55,r(4.6,7.2),4414+i);
    m.lamp(p+X*21.71,pi,6.53);
   }
  }
  for(int i=0;i<52;i++){
   V p=avenue(-146+i*6.83f,17.8f,.159);
   m.rect(p,oblique*.267,Y*9.91,0x727375);
   if(i%3==0)m.box(p+Z*.234,{3.41,.61,.41},Concrete|0xb1aaa4);
  }
  for(int i=0;i<7;i++){
   V p=V{-140.f+i*5.25f,-74.73f,.078};
   m.tree(p,5.91f+hash01(i)*2.19f,821+i);
  }
  for(int i=0;i<14;i++){
   V a=rim(i*5.13,-1.344),b=rim(i*5.13+1.85,-1.344);
   V u=unit(b-a),n=cross(u,Z),p=(a+b)*.5;
   m.obox(p-n*1.74f+Z*3.51,u*12.68,n*6.5,Z*6.87,Glass|0x334843);
   for(int j=0;j<7;j++){
    V c=p+u*(j*1.974f-5.97f)+n*1.618;
    m.beam(c,c+Z*6.8,.207,0xa6a39b);
    m.beam(c+Z*3.87,c+Z*3.87+u*1.97,.103,0xb5b5b0);
   }
   m.obox(p+Z*7.04,u*14.9,n*9.43,Z*.41,Metal|0xbebebb);
   m.obox(p+Z*6.73+n*4.57,u*14.74,n*.21,Z*.52,0x616162);
  }
 }
 // Historic factory grounds and the pond behind the stadium.
 m.rect({107,147,.054},X*148,Y*94,Grass|0x536439);
 m.ball({101,149,-.79},{42,28,1.04},Glass|0x354e45,42,12,.098);
 for(int k=0;k<24;k++){
  V a=dir(k*tau/24);
  V q={101+45*a.x,149+31*a.y,.071};
  m.tree(q,r(6.3,11.53),972+k);
 }
 for(int k=0;k<18;k++){
  V a={-153.4f+3.8f*hash01(k),-54.f+16.69f*k,.061};
  m.tree(a,r(7.23,11.84),820+k);
 }
}
}

void Scene::dome(){
 local();
 cloud=year<2012.83?.44f:year<2014.88?.822f:year<2015.21?.932f:year<2018.6?.735f:year<2021.16?.32f:.086f;
 sun={-.72,-.58,.88};
 if(year<2012.29)rect({35,4,.01},X*350,Y*204,Dirt|0xaa997b);
 else rect({44,0,.01},X*366,Y*204,year<2021.72?Dirt|0xa79984:Paving|0xb8b7b0);
 stadium(*this);panels(*this);shopping(*this);
 tower(*this,{204.71,-41.66},48.2,43.8,21,100,2012.77,2015.247);
 tower(*this,{192.5,33.04},23.52,50.41,20,96,2013.09,2015.35);
 tower(*this,{216.4,31.62},25.48,21.52,20,95.95,2013.24,2015.365);
 if(year>2013.44)tower(*this,{-97,219},52.4,98.6,8,38.52,2013.44,2015.29);
 cranes(*this);
 avenues(*this);horizon(*this);siteDetails(*this);
}
