#include "scene.h"
#include <ft2build.h>
#include FT_FREETYPE_H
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
 
 int lower=(y>2015.49&&y<2020.62)?0:y>=2021.81?1:y>2014.513&&y<2015.15?2:-1;
 m.retain(1,lower,[&]{
 // Enabling works, excavation and perimeter piles.
 for(int i=0;i<bays;i++){
  float a=angleAt(i);
  double phase=.5-.5*cosf(a+2.1);
  if(y<start+phase*.54)continue;
  V p=rim(i),q=rim(i+1);
  if(y<2013.74){
   // Piling rigs move around the boundary while the cut crosses it in
   // strips. Tie each pile back to the next one as the work advances.
   if(y>start+phase*.54+.04){
    m.beam(p+Z*.54,q+Z*.54,.46,Concrete|0x706957,1.03);
    for(int k=1;k<6;k++){
     V pile=mix(p,q,k/6.f);
     m.tube(pile,pile+Z*1.31,.45,Concrete|0x8f8576,7,-1,true);
    }
   }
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
 });
 if(y<2013.53)return;
 // Completed roof lattice can stay in its own GPU buffer even while the
 // temporary supports around it are changing.
 m.retain(2,y>2015.46?0:-1,[&]{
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
 });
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
// Raised place name above the south entrance. Generate local glyph spans once
// from the installed serif font, then mount on spacers in front of the fascia.
void gateOne(Scene& m){
 struct Run{float a,b,y;};
 static const auto outline=[]{
  vector<Run> spans;
  FT_Library lib{};
  FT_Face face{};
  if(FT_Init_FreeType(&lib))return spans;
  if(!FT_New_Face(lib,"/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc",3,&face)){
   FT_Set_Pixel_Sizes(face,0,48);
   int pen=0;
   for(unsigned char ch:string("TAIPEI DOME")){
    if(FT_Load_Char(face,ch,FT_LOAD_RENDER))continue;
    auto g=face->glyph;auto& b=g->bitmap;
    for(int j=0;j<int(b.rows);j++){
     auto row=b.buffer+j*b.pitch;
     for(int i=0;i<int(b.width);){
      if(row[i]<97){i++;continue;}
      int first=i;
      while(i<int(b.width)&&row[i]>=97)i++;
      float left=pen+g->bitmap_left;
      spans.push_back({left+first,left+i,float(g->bitmap_top-j)});
     }
    }
    pen+=(g->advance.x>>6)+3;
   }
   for(auto&t:spans){t.a-=pen*.5f;t.b-=pen*.5f;}
   FT_Done_Face(face);
  }
  FT_Done_FreeType(lib);
  return spans;
 }();
 constexpr float centre=54.81f;
 V u=unit(rim(centre+.1)-rim(centre-.1)),n=cross(u,Z);
 V base=rim(centre,-1.353);
 for(float off:{-11.5f,-7.39f,7.39f,11.5f}){
  V p=base+u*off-n*.45;
  m.tube(p,p+Z*15.88,.496,Clad|0xc8c7bd,18);
  for(int j=1;j<=8;j++)m.tube(p+Z*(j*1.82),p+Z*(j*1.82+.039),.506,iron,15);
 }
 m.obox(base+Z*11.8,u*24.2,n*3.4,Z*2.91,Metal|0x474744);
 for(int i=0;i<14;i++){
  V p=base+Z*10.417+u*((i-7)*1.76)+n*1.754;
  m.quad(p,p+u*1.753,p+u*1.753+Z*2.816,p+Z*2.816,Clad|0x635f5b,1,3);
  for(float z:{7.1f,13.36f}){
   V a=p-n*1.62+Z*(z-10.417f);
   m.quad(a,a+u*1.76,a+u*1.76+Z*3.03,a+Z*3.03,Glass|0x26343a);
   m.beam(a,a+Z*3.12,.067,iron);
  }
 }
 m.obox(base+Z*10.33,u*24.9,n*3.83,Z*.22,Clad|0xb8b7b3);
 // Recessed doors and the projecting drop-off canopy under the sign.
 m.obox(base+Z*6.93,u*24.34,n*5.96,Z*.32,Metal|0xa5a39e);
 m.obox(base+n*2.94+Z*6.742,u*24.5,n*.15,Z*.214,Steel|0x363733);
 for(int j=-5;j<5;j++){
  V a=base+u*(j*1.441)+n*.83;
  m.quad(a,a+u*1.441,a+u*1.441+Z*6.72,a+Z*6.72,Glass|0x1d2020);
  m.beam(a,a+Z*6.75,.112,Metal|0xb6b5ab);
  m.beam(a+Z*3.63,a+u*1.44+Z*3.63,.12,iron);
  m.beam(a+n*.12+Z*.917,a+n*.12+Z*2.28,.047,white);
  m.beam(a+n*2+Z*6.739,a+u*1.097+n*2+Z*6.739,.062,0xffebc3);
 }
 if(m.year<2023.78)return;
 for(int layer=0;layer<2;layer++){
  V start=base+n*(1.82f+layer*.261f)+Z*(10.702f+layer*.093f)+u*(layer*.118f);
  for(auto r:outline){
   V p=start+Z*(r.y*.055f)+u*(r.a*.056f),q=p+u*((r.b-r.a)*.056f);
   m.quad(p-Z*.0553,q-Z*.0553,q,p,layer?0xf9f6ec:0x23242a);
  }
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
 int roof=year>2019.91?1:year>=2015.39&&year<2017.645?0:-1;
 m.retain(3,roof,[&]{
 for(int i=0;i<N;i++){
  for(int j=0;j<R;j++){
   V center=(pt(i,j)+pt(i+1,j+1))*.5f;
   float x=(center.x+4.f)/119.f,y=(center.y+3.8f)/84.f;

   float noise=hash01(i*117+j*9651);
   float patch=max(abs(x*.94f+y*.29f)*.87f,abs(y*.94f-x*.29f)*1.32f);
   float order=patch+.033f*hash01(139*(i/4))+.008f*noise;
   double under=order<.315f?2015.14+order*.722:2017.645+.308*clamp((order-.315)/.817,.0,1.)+.012*noise;
   double clad=2018.048+1.746*(1.-sinf(float(j)*pi*.5f/R))+.072f*noise+.035f*sinf(tau*i/N*3);
   if(year<under)continue;
   V a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1);
   Col mat=year<clad?tint(0xe1e2e1,.95f+.073f*noise):tint(silver,.976f+.044f*noise);
   // Integral bay subdivision, continuous round a ring, with stepped widths
   // as the meridians converge. Standing seams run up the roof.
   float span=max(1.f,roundf(4.08f*cosf((j+.5f)*pi*.5f/R)));
   float rise=j<6?1.f:j<16?1.5f:2.f;
   float v0=j<6?float(j):j<16?6+(j-6)*1.5f:21+(j-16)*2.f;
   float u0=float(i)*span;
   if(year>=clad&&j<4)mat=tint(mat,j==3?.799f:.863f);
   m.face(a,b,c,d,mat,mesh[i][j].normal,mesh[i+1][j].normal,mesh[i+1][j+1].normal,mesh[i][j+1].normal,span,rise,u0,v0);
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
 });
 auto delayAt=[](int i){return .51f*(1+sinf(angleAt(i*.5f)+.43f))*.83f+.095f*hash01(i);};
 m.retain(17,year>2022.52?1:-1,[&]{
 if(year<2019.12)return;
 for(int i=0;i<N;i++){
  float delay=.51f*(1+sinf(angleAt(i*.5f)+.43f))*.83f+.095f*hash01(i);
  if(year<2015.12+delay*.21f)continue;
  auto f=[&](float n,float k,float inset){return drum(n*.5f,k,-inset);};
  for(int j=0;j<12;j++){
   double complete=2019.13f+.72f*delay+.127f*(11-j);
   if(j<4)complete=2020.8f+1.55f*delay+.057f*(4-j);
   float lo=j/12.f,hi=(j+1)/12.f;
   if(year>=complete){
    bool window=j<4||j==5||j==6||j==8||j==9;
    V a=f(i,lo,.54),b=f(i+1,lo,.54),c=f(i+1,hi,.54),d=f(i,hi,.54);
    V na=unit(cross(b-a,d-a)),nb=unit(cross(c-b,c-d));
    if(dot(na,nb)<0)nb=-nb;
    if(window){
     V set=unit(cross(Z,b-a))*(j>3?.375f:.03f);
     m.quad(a+set,b+set,c+set,d+set,j<4?Glass|0x29444a:Glass|0x182125);
     if(j==6||j==9){
      m.quad(c+set,d+set,d,c,Metal|0x747275);
      m.beam(c,d,.322,Clad|0xc6c4c2,.126);
     }
     if(j==5||j==8){
      m.quad(a+set,b+set,b,a,Metal|0x474747);
      m.beam(a,b,.388,Metal|0x838483,.238);
      m.beam(a+Z*.648,b+Z*.648,.047,iron);
     }
     for(int k=0;k<3;k++)m.beam(mix(a,b,k/3.f),mix(d,c,k/3.f),.107,iron);
     m.beam(a,b,.136,iron);
    }else{
     m.face(a,b,c,d,tint(silver,.97f+.057f*hash01(i+j*83)),na,na,nb,nb,4,2);
     if(j==4||j==9)m.beam(a,b,.135,iron);
    }
   }
  }
 }
 });
 int towers=year>=2015.4&&year<2016.13?0:year>=2017.11&&year<2019.51?1:-1;
 if(year<2021.7)m.retain(18,towers,[&]{
 for(int i=0;i<N;i+=2){
  float delay=delayAt(i);
  auto f=[&](float n,float k,float inset){return drum(n*.5f,k,-inset);};
  V a=f(i,0,7.07);
  {
   V q=f(i+2,0,7.07);
   float end=2020.24+delay*1.3;
   if(year<end){
    float h=(15.8f+6*delay)*(1-step(year,end-.6,end));
    bool wrap=year>2016.13+delay*.96&&year<2019.51+delay*.41;
    if(year>=2015.18+delay*.215)m.scaffold(a,q,.14,h,wrap?Net|0x575f64:0);
   }
  }
 }
 });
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
   // Red oxide primer remains visible on the west return and new bays.
   // Exposed road-facing braces already have their light protective coat.
   bool west=a.y>-44.f && a.x<-110;
   bool primer=west?y<2015.45+.27*hash01(i+j):y<date+.116&&j>=3;
   Col steel=primer?Steel|0x8c4729:tint(Steel|0xb3b4ae,.866f+.188f*hash01(i*184+j));
   int bays=max(1,int(roundf(width/7.3f)));
   for(int n=0;n<bays;n++){
    V p=mix(a,b,float(n)/bays);
    if(width<1&&i%2)continue;
    V set=inside*(j<2?3.8f:1.12f);
    m.beam(p+set+lower,p+set+top,j<2?.78:.435,steel);
    if(y>=date+.02&&y<2018.55)m.beam(p+set+top,p+set+top+inside*6.12f,.351,y<2015.3&&j>1?Steel|0x89513a:steel,.46);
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
    if(j>=2&&past&&j<6)facade=(47u<<24)|tint(frost,.866f+.182f*hash01(i*41+t));
    m.quad(p+l,q+l,q+top,p+top,facade,1,1);
    if(j<2){
     V rail=out*.114;
     m.beam(p+rail+lower+Z*3.49,q+rail+lower+Z*3.49,.09,Steel|0x424342,.11);
     if(j==0&&i%4==1){
      V grip=p+out*.29+Z*.88+u*.17;
      m.beam(grip,grip+Z*1.153,.047,iron);
     }
    }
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
  m.box(c+Z*(height+2.4f),{w*.64f,l*.61f,4.8},(53u<<24)|0x8b8a86);
  m.rect(c+Z*(height+4.844),X*(w*.64),Y*(l*.61),(49u<<24)|0x858580);
  for(int side:{-1,1}){
   V a=c+Z*(height+4.937)+X*(w*.273*side);
   for(int j=-1;j<2;j++){
    V p=a+Y*(j*l*.153f)-X*side;
    m.box(p+Z*.663,{2.73,3.61,1.31},Concrete|0xa3a4a0);
    m.tube(p+Z*1.316,p+Z*1.413,1.113,0x31373a,14,-1,true);
    for(int k=0;k<5;k++)m.rect(p+Y*(k*.399-.796)+Z*1.427,X*1.79,Y*.044,iron);
    m.tube(p+X*side,p+X*(side*3.25),.103,Steel|0xc7c5bc,5);
   }
   for(int j=0;j<3;j++)m.box(c+Z*(height+4.99)+X*(j*1.411f)+Y*(l*.19f*side),{.71,l*.187f,.32},Steel|0x5e6263);
   for(int j=0;j<5;j++)m.box(c+Z*(height+1.23+.479*j)+Y*(l*.307*side),{w*.603f,.29,.208},0x494b4b);
  }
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
 bool young=m.year>2021.55;
 bool winter=m.year>2014.862&&m.year<2015.242;
 bool sparse=m.year<2011.6&&(seed==223||seed==225);
 bool near=seed<=226||(seed>=325&&seed<334);
 float stem=young?.0094f:.0134f;
 V tip=p+V{r(-.036,.036),r(-.027,.027),young?.75f:.682f}*h;
 Col wood=tint(Bark|(young?0xa39274:0x695e51),r(.886,1.181));
 V notch=mix(p,tip,.558f)+dir(seed)*.068;
 m.tube(p,notch,h*stem,wood,9,h*stem*.936);
 m.tube(notch,tip,h*stem*.845,wood,8,h*stem*.443);
 m.tube(p,mix(p,notch,.369f),h*stem*1.31,wood,8,h*stem);
 m.rect(p+Z*.014,X*1.63,Y*1.34,Dirt|0x6f6147);
 V tie=mix(p,notch,young?.821f:winter?.745f:.634f);
 m.tube(tie-Z*.123,tie+Z*.123,h*stem*1.27,0x393a36,8);
 for(int j=0;j<3;j++){
  V u=dir(.45+j*2.0944f);
  V stake=p+u*(young?.833f:1.03f);
  m.tube(stake,tie+u*.029+Z*.069,young?.036:.043,Bark|0x7a6549,6);
  m.tube(mix(stake,tie,.91f),mix(stake,tie,.981f),.052,0x383936,5);
 }
 // The old camphor nearest the January panorama had spreading lateral
 // boughs well below its crown. Leave open patches between the outer sprays.
 if(winter&&seed==223){
  Rng branch{74961};
  for(int i=0;i<5;i++){
   V fork=mix(notch,tip,.079f+.141f*i);
   V u=dir(1.97f+branch(-.54,.93)+.13f*i);
   V axis=cross(u,Z);
   V elbow=fork+u*1.063+Z*branch(.51,1.17);
   V tip=elbow+u*branch(1.07,1.74)+Z*branch(.36,.919);
   m.tube(fork,elbow,.082,wood,8,.047);
   m.tube(elbow,tip,.046,wood,6,.018);
   for(int j=0;j<7;j++){
    V a=mix(elbow,tip,branch(.14,1));
    V b=a+axis*branch(-1.26,1.26)+Z*branch(.15,.62);
    m.tube(a,b,.021,wood,4,.0077);
    m.spray(b,unit(b-a),.491,.41,Spray|tint(i%2?0x846634:0x63582c,branch(.784,1.293)),branch,6);
   }
  }
 }
 float a=r(0,tau);
 int count=young?8:12;
 for(int i=0;i<count;i++){
  a+=2.4f+r(-.194,.194);
  float k=(i+.23f)/count;
  V base=mix(notch,tip,k*.949f),u=dir(a),v=cross(u,Z);
  float spread=young?r(.063,.128):r(.155,.283);
  if(sparse)spread*=1.55f-.848f*k;
  V elbow=base+Z*(h*r(.075,.145))+u*(h*spread*.639)+v*h*r(-.047,.047);
  V top=elbow+Z*(h*r(.096,.227))+u*(h*spread*.317);
  m.tube(base,elbow,h*stem*.463,wood,6,h*stem*.281);
  m.tube(elbow,top,h*stem*.311,wood,5,h*.00116);
  for(int j=0;j<(near?6:4);j++){
   V q=mix(elbow,top,r(.11,.96))+v*(r(-.88,.91)*spread*h*.57)+Z*(r(.015,.129)*h)+u*r(-.3,.3)*spread*h;
   V e=mix(elbow,q,.645f)+u*r(-.046,.058)*h;
   m.tube(elbow,e,h*.00216,wood,4,h*.00131);
   m.tube(e,q,h*.00142,wood,4,.0044);
   float radius=h*r(.059,.104)*density;
   if(young)radius*=.627;
   if(winter)radius*=seed==223?1.031f:.882f;
   if(sparse)radius*=.943;
   Col c=Spray|(winter?(j%3==0?0x674634:i%3==1?0x95632c:0x78632e):young?0x4f652e:0x526929);
   c=tint(c,r(.742,1.279));
   if((!winter||i%4!=1||j<2)&&(!sparse||(i<10&&j<5)))
    m.spray(q,unit(q-elbow),radius*(young?.82f:1.12f),radius*(young?1.695f:1.034f),c,r,near?(sparse?6:winter?9:11):5);
   if((winter||sparse)&&near){
    // Keep a few empty branch tips high above the last leaves.
    Rng twig{r.i+821};
    for(int k=0;k<4;k++){
     V split=mix(elbow,q,twig(.33,.93)),tail=split+dir(twig(-pi,pi))*twig(.19,.613)+Z*twig(.192,.625);
     m.tube(split,tail,.0082,wood,3,.0031);
     for(int l=0;l<2;l++){
      V t=tail+dir(twig(-pi,pi))*twig(.075,.21)+Z*twig(.065,.198);
      m.tube(mix(split,tail,.72),t,.0039,wood,3,.0014);
     }
    }
   }
   if(near)for(int m1=0;m1<(winter?5:3);m1++){
    V l=q+dir(a+m1*2.4f)*radius*.776+Z*r(.251,.893)*radius;
    V bend=mix(e,l,.58f)+v*(.136f*sinf(a+3*m1));
    m.tube(e,bend,.00871,wood,3,.0057);m.tube(bend,l,.0058,wood,3,.0029);
   }
  }
 }
}
void hoardings(Scene&m){
 double year=m.year;
 if(year>2023.83)return;
 bool red=year<2011.97,green=!red&&year<2016.07,blue=year>2021.65;
 Col color=red?Hoar|0xd33433:green?Col(24u<<24)|0x374732:blue?Hoar|0x367699:Hoar|0xd5d8d8;
 float k=red?12.5f:green?11.3f:blue?9.6f:4.52f;
 for(int i=0;i<77;i++){
  float x=-150+i*5.04f;
  if(year>2023.39+.424*hash01(i))continue;
  V a=avenue(x,k,.147),b=avenue(x+5.04f,k,.147);
  bool gate=x>=-85&&x<=-73;
  Col finish=gate&&green?Hoar|0xcaced1:color;
  float h=green?3.74f:blue?1.11f:red?2.42f:2.48f;
  if(blue){
   m.quad(a,b,b+Z*.82,a+Z*.82,(46u<<24)|0x28517e,3,1);
   if(i%6==3){
    m.board(a-Y*.104+Z*1.102,X*.945,Y*.131,.507,0x225657);
   }
   // Service trolleys and temporary cabinets still behind the railing.
   if(i%4==2){
    V cart=a+Y*4.312+Z*.459;
    m.box(cart,{1.329,.828,.892},Steel|0xbebbac);
    for(int j=0;j<6;j++)m.box(cart-Y*.426+Z*(.375-j*.052),{1.071,.029,.027},0x434944);
    m.box(cart+X*.789+Z*.439,{.093,.079,1.816},iron);
    m.tube(cart+X*.782+Z*1.287,cart+X*.782+Z*1.417,.057,0xd99b36,6,-1,true);
   }
   m.quad(a+Z*.82,b+Z*.82,b+Z*1.42,a+Z*1.42,(36u<<24)|0x267776,62,8);
   m.beam(a+Z*1.78,b+Z*1.78,.061,0x22605f);
   m.beam(a,a+Z*1.81,.072,0x235653);
   m.beam(a+Z*.54,b+Z*.54,.091,0x449773);
  }else{
   m.fence(a,b,h,finish);
   if(red){
    if(i%6==3) m.board((a+b)*.5-Y*.087+Z*1.32,X*4.71,Y*.057,1.4,0xc63832);
    V off=-Y*.065f;
    m.quad(a+off+Z*.213,b+off+Z*.213,b+off+Z*.294,a+off+Z*.294,0xe26748);
    if(i%6==1){
     m.tri(a+off+Z*.21,a+off+Z*2.32,b+off+Z*2.32,0xa63035);
     m.tri(b+off+Z*.21,b+off+Z*2.32,a+off+Z*.21,0xe65e48);
    }
   }
   if(green&&!gate){
    V f=a-Y*2.427,g=b-Y*2.427;
    if(x>-128&&x<-75){
     Rng vine{73751u+475u*i};
     for(int j=0;j<49;j++){
      V p=mix(a,b,vine(.019,.974))+Z*vine(.674,3.523)-Y*.168;
      Col c=Spray|tint(p.z>2.1?0x324e23:0x485d2d,vine(.734,1.194));
      float size=vine(.093,.281);
      // These small flattened sprays are rooted in the vertical garden.
      for(int k=0;k<3;k++){
       V d=X*vine(-.143,.143)+Z*vine(-.19,.18);
       m.rect(p+d-Y*(k*.014),X*size+Z*vine(-.19,.19),Z*size-Y*.053,c);
      }
     }
    }
    m.beam(f,f+Z*4.16,.077,0xd5d5cc);
    m.beam(f+Z*4.17,g+Z*4.17,.136,cement);
    m.beam(a+Z*4.13,f+Z*4.13,.128,cement);
    m.quad(f+Z*4.24,g+Z*4.24,b+Z*4.35,a+Z*4.35,Hoar|0xbfc1ba);
    for(int r=0;r<6;r++){
     V u=mix(f,g,r/6.f);
     m.beam(u+Z*4.208,u+Y*2.426+Z*4.32,.042,iron,.118);
    }
    if(year<2014.86)m.beam(a-Y*.15+Z*.86,b-Y*.15+Z*.86,.079,0xb39c37);
    for(int j=0;j<2;j++){
     V q=a+X*(1.03f+2.51f*j)-Y*1.25+Z*4.061;
     m.box(q,{1.38,.171,.059},Steel|0x77766e);
     m.box(q-Z*.032,{1.27,.119,.038},0xe6e3d8);
    }
    m.beam(a-Y*.132+Z*.341,b-Y*.132+Z*.341,.29,Concrete|0x58554d,.66);
    m.beam(a-Y*.171+Z*.69,b-Y*.171+Z*.69,.26,Concrete|0x928875,.058);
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
 // Pavement, vegetation, passing traffic and temporary works have separate
 // change calendars. Do not retessellate the whole avenue to reveal one tree.
 m.retain(6,m.period({2016.2}),[&]{
 m.street(avenue(-620,0,.044),avenue(655,0,.044),14.57,4);
 m.street(avenue(-620,-15,.044),avenue(655,-15,.044),14.67,4);
 m.street({-172,-350,.075},{-164,337,.075},29.04,8);
 m.beam(avenue(-147,-7.51,.172),avenue(320,-7.51,.172),.785,Concrete|0x847e70,.31);
 m.beam(avenue(-151,7.38,.112),avenue(236,7.38,.112),.294,cement,.23);
 m.beam(avenue(-151,7.21,.149),avenue(236,7.21,.149),.083,0xbb533e,.128);
 m.quad(avenue(-154,7.49,.145),avenue(232,7.49,.145),avenue(232,16.93,.145),avenue(-154,16.93,.145),Paving|0x99998c,373,8);
 for(int j=0;j<37;j++){
  float x=-139.14f+j*9.7f;
  m.drain(avenue(x,6.925,.051),{1,-.038});
  if(j%3==1)m.cover(avenue(x+4.28f,4.43,.05));
  if(j%2==0)m.cover(avenue(x+2.81f,11.63,.149),.327);
  for(int k=0;k<8;k++)m.rect(avenue(x+k*1.21f,7.371,.229),X*.018,Y*.295,0x69685b);
 }
 if(y<2016.2)for(int i=0;i<9;i++){
  V p=avenue(-84.8,7.7f+i*.6f,.166f);
  m.rect(p,X*4.54,Y*.32,0xe5e1cf);
 }
 for(float x:{-191.f,-154.f,249.f}){
  for(int i=0;i<31;i++)m.rect(avenue(x,6.42-i*.889,.11),X*5.3,Y*.467,(45u<<24)|white);
 }
 for(int j=0;j<16;j++){
  V p=avenue(-121+j*28.1f+(j==2?6.82f:0.f),-7.51,.32);
  for(float s:{1.f,-1.f})m.lamp(p,pi*.5f*s,10.43);
 }
 });
 if(y<2018.81){
  m.retain(10,m.period({2011.6,2013.,2014.86,2014.862,2015.23,2015.242}),[&]{
  float h=y<2011.6?7.25f:8.51f;
  for(int j=0;j<23;j++){
   float x=-105.2f+j*8.63f;
   if(y<2011.6&&j==0)continue;
   if(j<5){
    if(j==0)sapling(m,avenue(-102.44,8.2,.177),h*1.17f,220,1.12);
    else sapling(m,avenue(x,8.01,.18),h*(1.01f+.26f*hash01(j)),222+j,y<2011.6?.77:y<2013?1.12:1.04);
   }else if(j%3!=2)m.tree(avenue(x,8.32,.15),h*(.82f+.21f*hash01(j)),230+j);
  }
  });
 }else if(y>2021.56){
  m.quad(avenue(-151,7.491,.162),avenue(216,7.491,.162),avenue(216,9.41,.162),avenue(-151,9.41,.162),lawn);
  for(int row=0;row<18;row++){
   int planted=0;
   for(int i=row*4;i<min(71,row*4+4);i++)planted+=y>=2021.56+.949*hash01(i*431);
   m.retain(20+row,planted,[&]{
   for(int i=row*4;i<min(71,row*4+4);i++){
   if(y<2021.56+.949*hash01(i*431))continue;
   float x=-132.61f+i*4.642f;
   V p=avenue(x,8.38,.191);
   if(i>5&&i<29)sapling(m,p,6.131f+1.07*hash01(i),319+i,.776f);
   else if(i%2==1)m.tree(p,6.83,411+i);
   }
   });
  }
 }
 m.retain(11,m.period({2011.6,2014.86,2015.23}),[&]{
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
 });
 m.retain(12,m.streetPeriod({2011.8,2013.24,2014.83,2016.45,2021.38}),[&]{
 Col colors[]={0xdddcd9,0x23252a,0xf4ac22,0xd2d5d1,0x9fa5a7,0x3b4549,0x97413d};
 // Westbound traffic on the north carriageway, eastbound across the median.
 for(int j=0;j<32;j++){
  float x=-143+j*11.76f;
  if(j!=8&&j!=3&&j!=31)m.car(avenue(x,-14.9f+(j%4-1.5f)*3.49f),-.038,colors[(j*5)%7],j%14==0?1:0);
  if(j>8||x<-121)m.car(avenue(x+5,(j%4-1.5f)*3.5f),pi-.038,colors[(j*3)%7],j%19==0?1:0);
 }
 if(y>=2013.24&&y<2016.45){
  if(y>2014.865&&y<2015.31)m.car(avenue(-89.64,3.06),pi-.038,0xf4ac22);
  else m.car(avenue(-98.52,4.22),pi-.038,0xf4ac22);
  m.car(avenue(-79,y>2014.83?.49:1.89),pi-.038,0xc1c4c1,y>2014.83?1:0);
  for(int j=0;j<3;j++)m.car(avenue(-91+j*3.61,y>2014.865&&y<2015.31?-1.27f:2.36f-(j%2)*1.71f),pi-.038,0x424653,2);
  m.car(avenue(-82.82,4.92),pi-.038,0xf4ac22);
  for(int j=0;j<4;j++)m.car(avenue(-94.6f+j*3.3f,-5.44f+hash01(732+j)*1.04f),pi-.056f+.019f*j,colors[(j+4)%7],2);
 }else if(y>2021.38){
  m.car(avenue(-99.23,4.87),pi-.038,white,5);
  m.car(avenue(-89.11,1.86),pi-.038,0xe4e2db,5);
  m.car(avenue(-86.5,5.07),pi-.038,white,5);
  m.car(avenue(-91.42,-4.83),pi-.038,0xc4c9c7,3);
 }else{
  if(y>2016.61&&y<2018.35){
   m.car(avenue(-91.86f,1.88f),pi-.038,0x202836);
   m.car(avenue(-86.13f,-1.98f),pi-.038,0xdde1dd);
   m.car(avenue(-73.8f,-4.97f),pi-.038,0xf4ac22);
   m.car(avenue(-82.09f,2.53f),pi-.038,0xf4ac22);
  }else m.car(avenue(y<2011.8?-46.2:-84.21,y>2016?1.6:2.69),pi-.038,0x2d3840,y<2011.8?1:0);
  if(y<2016.61||y>2018.35)for(int i=0;i<4;i++)if(i!=1||y<2016)m.car(avenue(-91+i*4.74,-.91f+(i%2)*(y>2016?2.93f:3.67f)),pi-.038,0x182421,2);
 }
 for(int j=0;j<7;j++){
  V p=avenue(234.2f+(j/4)*(-2.64f)+.5f*hash01(117+j),-20.45f+j%4*1.276f);
  m.car(p,-.038f+.137f*(hash01(j)-.5f),colors[(j+1)%7],2);
 }
 for(int j=0;j<6;j++){
  V p=avenue(-119.f+j*4.55f,-19.1f+hash01(112+j)*1.84f);
  if(j!=0&&j!=3)m.car(p,-.038f+.108f*(hash01(j)-.5f),colors[(j+3)%7],2);
 }
 if(y>2021.38){
  m.car(avenue(-70.61,3.51),pi-.038,0x202634,3);
  m.car(avenue(-81.32,-3.03),pi-.038,0xe2e3e2);
  m.car(avenue(-66,1.34),pi-.041,0x58452d,2);
  m.car(avenue(-65.1,2.74),pi-.023,0xf6eaea,2);
  m.car(avenue(-53.35,-.45),pi-.038,0x983e32,4);
 }
 m.car(avenue(-73.3,-1.43),pi-.038,0x434645,5);m.car(avenue(-68,-5.3),pi-.038,0x813433);
 });
 m.retain(13,y>2023.39&&y<2023.83?-1:m.period({2011.97,2014.04,2014.86,2016.07,2021.65,2023.83}),[&]{hoardings(m);});
 if(y<2016.07||y>2021.65)m.retain(14,m.period({2014.865,2015.31}),[&]{
  Rng walk{3259};
  for(int j=0;j<15;j++){
   V a=avenue(-100+j*12.83f+walk(-3.3,3.5),walk(8.71,9.34),.146);
   float heading=j%2?3.1f:-.038f;
   m.person(a,heading,871+2*j);
   if(j%3)m.person(a+V{-.71f,.649f},heading+walk(-.53,.19),872+2*j);
  }
 });
}
void horizon(Scene&m){
 auto block=[&](V p,float w,float d,float h,Col c){
  V a=X*(w*.5f),b=Y*(d*.5f);m.building({p-a-b,p+a-b,p+a+b,p-a+b},h,max(1,int(h/4.2f)),c);
 };
 m.retain(7,m.period({2011.24}),[&]{
 // The long lenses of the avenue are anchored by three quite different
 // silhouettes. Their positions are estimated from the street panoramas.
 const Col limestone=(53u<<24)|0xe1d9c8;
 V hotel{310,-268};
 block({352,-188},35,37,86,Curtain|0x55747c);
 for(int side:{-1,1}){
  m.box({352,-188+side*16.5f,42.94},{36,5.6,85.91},Clad|0xe9e7e2);
  m.box({335,-188+side*6.7f,43.1},{1.41,4.14,86.16},limestone);
 }
 m.box({352,-188,86.32},{36.7,37.47,1.8},Clad|0xefefea);
 block({352,-188},21.7,22,102,Curtain|0x778692);
 for(float y:{-199.f,-193.f,-188.f,-183.f,-177.f})m.box({340.7,y,94.1},{.76,.88,16.3},white);
 for(int j=0;j<3;j++)m.box({352,-188,90.1f+j*5.73f},{22.8,22.8,.868},white);
 block({304,-226},40,37,78,(40u<<24)|0xe1d1bd);
 for(int j=0;j<5;j++)m.box({284,-209.65f-j*2.76f,39.1},{1.21,1.49,78.2},limestone);
 m.box({304,-226,78.3},{41.7,38.6,1.46},limestone);
 block({304,-226},25,21,86,Curtain|0x54717b);
 for(int j=0;j<8;j++)m.box({291.3,-235.8f+j*2.83f,82.5},{1.31,1.09,9.21},limestone);
 block({281,-175},29,56,29,Facade|0xd7cabd);
 m.box({281,-175,29.28},{29.43,56.7,1.61},Steel|0x88372b);
 block({255,-184},21,32,35,(41u<<24)|0x9c6757);
 if(m.year>2011.24){
  block(hotel,36.4,36.4,87.5,(40u<<24)|0xb09073);
  m.box(hotel+Z*87.71,{37.38,37.38,1.86},limestone);
  for(int j=0;j<4;j++){
   V n=dir(pi*.5f*j),u=cross(Z,n);
   for(int s:{-1,1}){
    V a=hotel+n*17.98+u*(16.622f*s);
    m.obox(a+Z*47,u*2.55,n*1.42,Z*94,Glass|0x42636b);
    for(int k=1;k<=22;k++)m.rect(a+n*.752+Z*(4.14*k),u*2.62,Z*.491,limestone);
   }
   for(int k=-4;k<=4;k++){
    float h=13.2f+.987f*(4-abs(k));
    V a=hotel+n*17.72+u*(3.63*k)+Z*(87.5f+.5f*h);
    m.obox(a,u*3.57,n*1.54,Z*h,limestone);
    m.rect(a+n*.81,u*1.411,Z*(h*.795),Glass|0x61777b);
    m.obox(a+n*.905,u*.373,n*.32,Z*h,limestone);
   }
  }
  V drum=hotel+Z*101.73;
  m.box(hotel+Z*95,{34,34,14.1},limestone);
  m.tube(drum-Z*.517,drum+Z*1.89,16.5,limestone,28,15.9,true);
  auto domeEnd=[&](int k){return drum+Z*(1.89+17.88*sinf(k*pi/18));};
  auto radius=[](int k){return 1.694f+14.26f*cosf(k*pi/18);};
  for(int k=0;k<9;k++){
   m.tube(domeEnd(k),domeEnd(k+1),radius(k),Metal|0x544d43,28,radius(k+1));
   for(int i=0;i<8;i++){
    V d=dir(i*pi*.25);
    m.beam(domeEnd(k)+d*radius(k),domeEnd(k+1)+d*radius(k+1),.781,limestone);
   }
  }
  m.tube(drum+Z*19.51,drum+Z*21.78,3.23,limestone,16,1.83,true);
  m.tube(drum+Z*20,drum+Z*33.1,.68,iron,8,.32);
  m.ball(drum+Z*24.18,{3.4,3.4,2.23},Steel|0x7f807c,16,8);
 }
 });
 if(m.year>2015.1){
  float h=102*step(m.year,2015.1,2018.06);
  block({304,-88},31,27,h,Curtain|0x6e7b82);
  for(int j=0;j<23;j++)if(j*4.34<h)m.box({304,-88,j*4.34f},{32,28,.63},cement);
  if(m.year<2018.19)m.crane({303,-87},h+13,34,2.41,0xae3928);
 }
 m.retain(15,m.period({2014.86,2015.23}),[&]{
 for(int i=0;i<7;i++){
  V p{11.2f+i*9.81f,173.5f,0};m.tree(p,8.1+hash01(i)*4.83,1581+i);
 }
 // Tree-lined lanes separating the factory sheds and the park to the south.
 m.street({-132,188,.032},{215,181,.032},11.8,3);
 m.street({-38,182,.037},{-32,293,.037},9.4,2);
 m.street({-144,286,.043},{224,282,.043},9.1,2);
 m.street({106,182,.049},{109,284,.049},8.97,2);
 });
 m.retain(41,m.period({2011.6}),[&]{
 auto grove=[&](V a,V b,int num,int seed,float height){
  Rng r{uint32_t(seed)};
  V d=unit(b-a),across=cross(Z,d);
  for(int j=0;j<num;j++){
   float h=height*r(.52,1.11);
   V p=mix(a,b,(j+r(.07,.891))/num)+across*r(-2.07,2.07);
   m.tube(p,p+Z*(h*.79),.226,Bark|0x40382d,4);
   for(int l=0;l<10;l++){
    V c=p+Z*(h*r(.53,.847))+dir(l*2.403f+j)*(h*r(.039,.269));
    float w=h*r(.151,.245);
    Col leaf=(51u<<24)|tint(l%2?0x26462a:0x415d27,r(.693,1.27));
    m.ball(c,{w,w*1.176f,w*.895f},leaf,6,4,.531,r.i++);
    m.tube(p+Z*(h*.36),c,.107,Bark|0x53432f,4,.039);
    if(p.y<0)for(int k=0;k<6;k++){
     V off=dir(k*2.41f+l)*w;
     m.spray(c+off*.76+Z*(w*.296),off+Z,w*.926,w*.734,tint(Spray|0x3c5928,r(.734,1.316)),r,5);
    }
   }
  }
 };
 m.rect({-70,139,.006},X*116,Y*76,Grass|0x61733f);
 for(int j=-2;j<=2;j++)m.rect({-69.f+j*23.02f,138,.018},X*3.14+Y*.17,Y*74-X*7.64,Paving|0x8e8272);
 m.rect({-67,134,.024},X*136-Y*3,Y*3.47,Paving|0x8b806d);
 grove({-137,111},{-23,107},23,4152,11.1);
 grove({-109,166},{-36,162},15,9224,8.62);
 grove({-83,139},{-24,138},11,8885,7.3);
 m.rect({-15,236,.003},X*23,Y*85,Grass|0x60703f);
 m.rect({52,198,.008},X*167,Y*11,Grass|0x627347);
 m.rect({-68,236,.003},X*43,Y*88,Grass|0x576c39);
 grove({-17,207},{-14,277},12,9277,11);
 grove({-61,197},{-61,279},20,3117,11);
 grove({-79,191},{129,193},31,877,8);
 grove({114,187},{121,273},17,8771,12);
 grove({221,-168},{-95,-157},55,6178,13.7);
 grove({240,-184},{102,-181},25,617,15.1);
 for(int i=0;i<7;i++){
  V a{-147.f+i*51.f,-155.f-1.95f*i,.046};
  m.rect(a+V{4,-31},X*4+Y*.218,Y*62-X*8,Paving|0xb1a18b,4,59);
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
 });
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
  for(int i=0;i<39;i++){
   V p{r(-140,203),r(-75,86),.022f};
   float s=r(.5,1.5);
   m.ball(p,{s*5,s*3,s*.658f},Dirt|0x88795e,9,4,.48,r.i);
  }
  for(int j=0;j<24;j++)m.tree({r(-140,190),r(54,94),0},r(4.1,8.9),204+j);
  for(int j=0;j<8;j++){
   V p{-137.f,58.f-j*7.67f,.027};
   m.box(p+Z*1.63,{8.57,6.8,3.26},Concrete|0x908579);
   m.rect(p+Z*3.37,X*8.99,Y*7.02,(50u<<24)|(j%2?0x4b797e:0x677f8f),9,7);
   m.box(p+V{4.331,0,1.46},{.087,3.7,2.91},0x4f4a44);
  }
 }else if(y<2021.81){
  // Temporary hardstands leave the haul lanes and tower bases free.
  for(int i=0;i<9;i++){
   V p{-67.f+i*26.1f,86.12f+.94f*sinf(i),.066};
   m.rect(p,X*24.8,Y*13.57,Concrete|0x8d8174);
   if(i%2==1){
    m.box(p+Z*1.66,{21.32,7.81,3.31},Concrete|0xa9a69a);
    m.rect(p+Z*3.39,X*22.2,Y*8.54,(50u<<24)|0x43647b,22.2,8.54);
    for(int j=-4;j<=4;j++)m.box(p+X*(j*2.31)-Y*3.95+Z*1.78,{1.39,.13,1.32},glass);
   }else for(int k=-2;k<=2;k++){
    V q=p+Y*(k*2.21);
    m.box(q+Z*.722,{15.65,1.91,1.43},k%3?Steel|0x6c4936:Concrete|0x838582);
    for(int j=-4;j<=4;j++)m.box(q+Z*1.451+X*(j*1.71),{.068,2,.054},0x342d29);
   }
  }
  // Staging areas, temporary portable offices and stacks of steel.
  for(int i=0;i<33;i++){
   r.i=1882+63*i;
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
  // Forecourt paths and beds flank the open space at the entrances.
  // Keep the egress corridor along the east side clear.
  Rng landscape{41097};
  for(int i=0;i<15;i++){
   V u=dir((i*.835f-6)*.046f),n=cross(Z,u);
   V a{i<10?74.f+i*8.85f:-142.f+(i-10)*7.44f,i<10?-82.f+11.61f*cosf(i*.569f):-78.f,.111};
   if(i<10){
    float w=landscape(6.1,8.15),l=landscape(5.6,9.26);
    m.obox(a+Z*.173,u*w,n*l,Z*.382,Concrete|0x817e75);
    m.rect(a+Z*.366,u*(w-.49),n*(l-.51),lawn);
    for(int j=0;j<6;j++){
     V p=a+u*landscape(-1.95,1.95)+n*landscape(-1.83,1.83)+Z*.632;
     m.ball(p,{1.367,1.27,.618},Leaf|tint(0x4d652a,landscape(.79,1.074)),7,4,.395,1522+j+i*83);
    }
    if(i%3!=2)m.tree(a+Z*.38,landscape(5.2,9.15),4818+i);
   }
   if(i%2==1)m.obox(a+n*5.16+Z*.329,u*5.117,n*.69,Z*.516,Concrete|0xb5afa1);
  }
  for(int i=0;i<19;i++){
   V a{93.f+i*3.92f,-93.7f,.123};
   m.rect(a,X*.237,Y*13.28,Concrete|0x635f56);
  }
  for(int i=0;i<16;i++){
   V a{133.3f+2.67f*sinf(i*.593),39.f+i*3.43f,.112};
   m.rect(a,X*21,Y*3.17,i%3?Grass|0x697b38:Paving|0x858177);
   if(i%3==1){
    for(int j=-1;j<=1;j++)m.tree(a+X*(6.5*j),landscape(6.78,10.92),5123+i*3+j);
   }
  }
  for(int i=0;i<14;i++){
   V a=avenue(24.58f+i*9.31f,20.41f,.179);
   m.rect(a,X*6.71,Y*2.98,lawn);
   m.box(a+Y*1.469+Z*.194,{6.731,.319,.382},Concrete|0x847e76);
   for(int j=0;j<5;j++)m.ball(a+X*(1.253*j-2.471)+Z*.42,{.875,1.097,.588},Leaf|0x4a5d26,7,4,.416,41831+i*5+j);
  }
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
 r.i=873242;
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
 sun={-.72,-.58,.88};
 if(year<2021.72)rect({45,0,.01},X*386,Y*202,(59u<<24)|0x978467);
 else rect({45,0,.01},X*386,Y*202,Paving|0xa3a198);
 if(year>=start&&year<2013.75){
  // Two successive gangs clearing and forming the bowl.
  float f=step(year,start,2013.42);
  for(int i=0;i<5;i++){
   float t=step(f,i*.076f+.13f*hash01(i+815),.594f+i*.061f+.126f*hash01(i+783));
   if(t<=0||t>=1)continue;
   V p{-45.f+i*27.f+9.f*sinf(5.3f*t+i),-61.f+t*115+7.f*cosf(t*11+1.4f*i),.083};
   digger(p,1.47+1.26*sinf(t*11+i*2.1),t*44+i);
   for(int j=0;j<7;j++){
    V a=V{-38.f+i*27.f,-39.f+i*12.83f,.063}+V{hash01(i*73+j)*7.41f,4.11f-j*2.43f,0};
    ball(a,{3.51f,2.43f,1.81f+.72f*hash01(j)},Dirt|0x69513b,9,4,.363,86+i*187+j);
   }
  }
 }
 stadium(*this);
 panels(*this);
 retain(4,year>2022.29?1:year>2015.88&&year<2018.1?0:-1,[&]{shopping(*this);});
 if(year>2022.72)retain(16,period({2023.78}),[&]{gateOne(*this);});
 if(year>=2023.+335./365.)retain(42,0,[&]{
  Rng crowd{9237};
  for(int j=0;j<45;j++){
   float x=-84.f+3.11f*j+crowd(-.62,.61);
   V a=avenue(x,crowd(22.34,25.98),.024);
   if(abs(x+29.4f)<7.5f)continue;
   if(x<21.f)a.y-=3.26;
   else a.y+=1.729f;
   if(x>-12&&x<14)a.y-=2.1;
   a.z=a.y<avenue(x,16.93).y?.146f:.014f;
   float head=atan2f(9.37f,-x);
   person(a,head,2501+j*2);
   if(j%3==1)person(a+V{.833,.389},head+.283,2502+j*2);
  }
 });
 retain(5,year>2016.1?1:-1,[&]{
 tower(*this,{204.71,-41.66},48.2,43.8,21,100,2012.77,2015.247);
 tower(*this,{192.5,33.04},23.52,50.41,20,96,2013.09,2015.35);
 tower(*this,{216.4,31.62},25.48,21.52,20,95.95,2013.24,2015.365);
 if(year>2013.44)tower(*this,{-97,219},52.4,98.6,8,38.52,2013.44,2015.29);
 });
 cranes(*this);
 avenues(*this);
 horizon(*this);
 bool staging=(year>=2019.06&&year<2019.89)||(year>2020.41&&year<2021.81);
 retain(8,staging?-1:streetPeriod({2012.29,2012.45,2019.06,2021.81}),[&]{siteDetails(*this);});
}
