#include "scene.h"

namespace {
constexpr Col red=Steel|0x9e402b, gray=Steel|0x51545a, silver=Clad|0xe1dfda;
constexpr Col globe=25u<<24, flute=26u<<24;
constexpr float height=56.4, width=37.22, depth=29.53;
void central(Scene&m,double y){
 // Floors are subdivided into bays. Columns precede perimeter trusses and decking.
 float H=height/12;
 V corners[]={{-width,-depth},{width,-depth},{width,depth},{-width,depth}};
 for(int j=0;j<12;j++){
  float z=j*H;double date=2013.16+.111*j;
  // Shuttered glass is fixed between installation and the blue-film phase.
  // Only the storeys in the current work window need fresh geometry.
  double glassStart=2016.07+(11-j)*.24/12;
  bool steel=y>=date-.16&&y<=date+.123;
  bool glazed=(y>=glassStart&&y<=glassStart+.2)||
              (y>=glassStart+1.67&&y<=glassStart+1.87);
  bool covering=(y>=2019.502+j*.004&&y<=2019.564+j*.004)||
                (y>=2020.046+j*.041&&y<=2020.229+j*.041);
  int key=steel||glazed||covering?-1:m.period({date,2015.,2015.43,2018.,2018.94,glassStart,glassStart+1.67,2019.502+j*.004,2020.046+j*.041});
  m.retain(20+j,key,[&]{
  for(int k=0;k<2;k++){
   V p{k?16.f:-17.f,4.f};
   float h=H*step(y,date-.16,date-.08);
   if(h>0)m.box(p+Z*(z+h*.5f),{13,18,h},Concrete|0x847c70);
  }
  for(int side=0;side<4;side++){
   V a=corners[side],b=corners[(side+1)%4],d=unit(b-a),n=cross(d,Z);
   int count=side%2?7:9;V bay=(b-a)*(1.f/count);
   for(int i=0;i<count;i++){
    V p=a+bay*i+Z*z,q=p+bay;
    double start=date+.044*i/count+.019*hash01(j*51+side*14+i);
    if(y<start||y>2018.94)continue;
    m.beam(p,p+Z*(H*step(y,start,start+.022)),1.03,y<2015?red:gray);
    if(y<start+.021)continue;
    m.beam(p+Z*H,mix(p,q,step(y,start+.021,start+.05))+Z*H,.58,red,.86);
    if((i+j)%4==0)m.beam(p,q+Z*H,.47,red);
    if(y>start+.05){
     m.obox((p+q)*.5f+Z*(H-.16f)-n*2.63f,bay,n*5.35,Z*.26,cement);
     if(y<2015.43)for(float z1:{.46f,.96f})m.beam(p+Z*(z1+H),q+Z*(z1+H),.085,Steel|0x92a56a);
    }
   }
   if(y<2016.05)continue;
   int pieces=int(len(b-a)/1.24f);V delta=(b-a)*(1.f/pieces);
   for(int i=0;i<pieces;i++){
    double t=2016.07+side*.031+(11-j)*.24/12+.1*i/pieces;
    if(side==2||j<6)t+=1.67;
    if(y<t)continue;
    V p=a+delta*i+n*.63f+Z*z,q=p+delta;
    if(!i){
     // Close the vertical arris where adjacent corrugations turn the corner.
     V r=a-d*.63f+Z*z;
     float end=j==11?H+.728f:H;
     m.quad(r,p,p+Z*end,r+Z*end,Steel|0x485059);
     m.beam(r+Z*H,p+Z*H,.843,iron,.193);
    }
    bool blue=(y>2019.502+i*.00065+j*.004+side*.007&&y<2020.046+j*.041+.183*hash01(i*15+j));
    Col c=blue?Film|0x164c91:flute|0x12212b;
    // A deep convex channel, interrupted by small joints at the floor slabs.
    // Generate the silhouette, including the free top edge, in world space.
    constexpr int ribs=8;
    auto xy=[&](float f){return p+delta*f+n*(.128f*sinf(pi*f));};
    auto normal=[&](float f){return unit(n-d*(.496f*cosf(pi*f)));};
    for(int k=0;k<ribs;k++){
     float u=float(k)/ribs,v=float(k+1)/ribs;
     V l=xy(u),r=xy(v),nl=normal(u),nr=normal(v);
     float size=j==11?H+.728f:H;
     m.face(l,r,r+Z*size,l+Z*size,c,nl,nr,nr,nl,v-u,1,i+u,j);
    }
    m.beam(p+n*.031,p+n*.031+Z*H,.039,Steel|0x303e42);
    m.beam(p+n*.12+Z*H,q+n*.12+Z*H,.738,Steel|0xd4d6d5,.182);
    m.beam(p+n*.468+Z*(H-.114),q+n*.468+Z*(H-.114),.079,0x2a3339,.067);

   }
  }
  if(y>date+.114){
   m.box({0,0,z+H-.185f},{64,49,.37},Concrete|0x87847e);
   for(int i=-3;i<=3;i++)m.box({i*8.f,0,z+H-.59f},{.38,52,.61},y<2018?red:gray);
  }
  });
 }
 bool scaff=(y>2015.05&&y<2015.81)||(y>=2017.68&&y<=2018.69);
 m.retain(4,scaff?-1:m.period({2015.05,2016.86,2017.68}),[&]{
 // Gridded access staging and external debris screens break down in lifts.
 for(int s=0;s<4;s++){
  V a=corners[s],b=corners[(s+1)%4],n=unit(cross(b-a,Z));
  for(int i=0;i<8;i++){
   V p=mix(a,b,i*.125)+n*1.35f,q=mix(a,b,(i+1)*.125)+n*1.35f;
   double t=2015.05+.021*i,e=2017.68+.23*(s==2)+.042*i;
   float h=min(step(y,t,t+.61),step(y,e+.48,e))*(height+1.4f);
   if(h>.2)m.scaffold(p,q,.18,h,(y<2016.86||s==2)&&y<e?Net|0x393c41:0);
  }
 }
 });
 // Fly tower, roof parapets and plant.
 for(int i=0;i<3;i++){
  float x=-27.f,y0=-17.f+i*17.1f,h=i==1?59.4:62.4;
  if(y>2014.65){
   for(float u:{-7.f,7.f})for(float w:{-8.f,8.f})m.beam({x+u,y0+w,height},{x+u,y0+w,h},.45,gray);
   m.box({x,y0,h},{14.6,16.45,.35},gray);
   if(y>2018.23+i*.17){
    m.box({x,y0,(h+height)*.5f},{14.54,16.4,h-height},Clad|0x34383f);
    m.rect({x,y0,h+.192f},X*14.64,Y*16.45,(49u<<24)|0x737572);
    for(int j=0;j<20;j++){
     m.box({x+7.281f,y0-8.06f+.84f*j,(h+height)*.5f},{.21,.185,h-height},Steel|0x646970);
     for(int s:{-1,1})m.box({x-7.03f+j*.731f,y0+8.214f*s,(h+height)*.5f},{.16,.19,h-height},Steel|0x5e6367);
    }
    for(float s:{-1.f,1.f}){
     V a{x+s*3.62f,y0,h+.21f};
     m.box(a+Z*.534,{4.76,7.63,1.07},Concrete|0x5f615c);
     for(int k=-1;k<=1;k++)m.tube(a+Y*(2.41*k)+Z*1.07,a+Y*(2.41*k)+Z*1.23,1.087,0x2b302f,14,-1,true);
    }
   }
  }
 }
 if(y>2020){
  m.box({0,0,height+.008f},{75.98,60.52,.221},Concrete|0x989992);
  for(int i=0;i<10;i++)if(y>2020.1+i*.112)m.box({-15.5f+5.1f*i,1,56.61f},{4.97,53,.36},Grass|0x778644);
  for(int i=0;i<4;i++){
   V a{-9+i*12.f,7,56.92f};
   m.box(a,{9,11,.58},Concrete|0x85847f);
   m.rect(a+Z*.304,X*8.56,Y*10.51,Glass|0x44505a);
   for(int j=-3;j<=3;j++)m.box(a+X*(j*1.41)+Z*.362,{.122,10.64,.102},Steel|0xabaeb1);
   for(int j=-2;j<=2;j++)m.box(a+Y*(j*2.563)+Z*.371,{8.56,.132,.116},Steel|0x878883);
  }
  for(int i=0;i<10;i++){
   V p{-17.99f+5.1f*i,1,56.819f};
   if(y>2020.1+i*.112)m.rect(p,X*.125,Y*53,Stone|0x7b776e);
  }
  for(float sign:{-1.f,1.f}){
   m.rect({7,sign*17.f,56.845f},X*51,Y*1.57,Paving|0x8d8a81);
   m.box({0,sign*29.747f,57.163f},{75.08,.26,.193},Steel|0x6c7076);
   m.box({sign*37.344f,0,57.163f},{.28,59.54,.193},Steel|0x6c7076);
  }
  for(int k=0;k<15;k++){
   V p{-16.04f+k*3.404f,23,56.833f};
   m.box(p+Z*.133,{3.26,3.11,.276},Concrete|0x6e6d61);
   m.box(p+Z*.313,{3.11,2.94,.138},Leaf|0x465322);
  }
 }
}
void boxTheatre(Scene&m,double y,bool south){
 float x0=south?-18.2:-16.45,x1=south?25.18:16.3;
 float ya=south?-depth:depth,yb=south?-65.16f:57.5f,s=south?-1:1;
 float bottom=south?17.62f:9.8f,h=south?16.36f:22.5f,top=bottom+h;
 const Col leg=y<2015.28?red:gray;
 for(int i=0;i<2;i++){
  V foot{(i?x1:x0)+(i?-5.f:5.f),ya+18*s,.22};
  V head=foot+Z*bottom+X*((i?-1:1)*(south?8.f:0));
  if(y>2013.72+i*.073){
   m.beam(foot,mix(foot,head,step(y,2013.72+i*.073,2013.91+i*.073)),south?1.12:2.76,leg);
   if(south)m.beam(foot,foot+Z*bottom+Y*9,.84,leg);
  }
 }
 V corners[]={{x0,ya},{x1,ya},{x1,yb},{x0,yb}};
 double clad=south?2017.68:2016.26;
 for(int i=0;i<8;i++){
  float ty=mix(ya,yb,(i+.5f)/8),d=(yb-ya)/8;
  double t=2013.96+.042*i;
  if(y>t+.05&&y<clad+.43){
   m.box({(x0+x1)*.5f,ty,bottom+.28f},{x1-x0,abs(d),.32},0x4f4a46);
   m.box({(x0+x1)*.5f,ty,top-.28f},{x1-x0,abs(d),.32},0x73675e);
  }
  if(y>t&&y<clad+.41){
   for(int j=0;j<4;j++)m.box({(x0+x1)*.5f,ty+d*.5f,bottom+.57f+j*(h-1.08f)/3},{x1-x0,.46,.67},red);
   for(int j=0;j<6;j++){
    V p{mix(x0,x1,j*.2f),ty-d*.5f,bottom+.44f};
    m.beam(p,p+Y*d,.5,red,.73);m.beam(p+Z*(h-.98f),p+Y*d+Z*(h-.98f),.38,orange,.72);
    if(i<7&&j%5==0)m.beam(p,p+Y*d+Z*(h-.98f),.347,red);
   }
  }
  if(y>clad+.035*i)for(float z:{bottom,top})m.box({(x0+x1)*.5f,ty,z},{x1-x0,abs(d),.23},silver);
 }
 for(int k=1;k<=3;k++){
  V a=corners[k],b=corners[(k+1)%4],dir=unit(b-a),n=cross(Z,dir)*(-s);
  float w=len(b-a);int cols=k==2?16:12;
  for(int i=0;i<cols;i++){
   V d=(b-a)*(1.f/cols),p=a+d*i-n*.51f+Z*bottom;
   double t=2014.02+.36*(k==1?i/float(cols):k==2?.97f:1-i/float(cols));
   if(y<t||y>clad+.31*i/cols+.045*k+.115)continue;
   m.beam(p,p+Z*(h*step(y,t,t+.032)),.386,orange);
   if(i%4==0&&y>t+.06)m.beam(p,p+d*4+Z*h,.381,red);
   if(y>t+.052)for(int j=0;j<=4;j++)m.beam(p+Z*(h*j*.25f),p+d+Z*(h*j*.25f),.28,red,.38);
  }
  int count=k==2?48:36;
  for(int i=0;i<count;i++){
   V d=(b-a)*(1.f/count),p=a+d*i+n*.08f;
   double at=clad+.31*i/count+.045*k;
   for(int j=0;j<6;j++){
    if(y<at+.023*j)continue;
    bool slot=south&&k==2&&i>=7&&i<41&&j==1;
    V f0=p+Z*(bottom+j*h/6),f1=f0+Z*(h/6);
    if(slot){
     V inset=n*1.28f;
     m.quad(f0-inset,f0+d-inset,f1+d-inset,f1-inset,Glass|0x122039);
     m.quad(f0,f0+d,f0+d-inset,f0-inset,gray);m.quad(f1,f1+d,f1+d-inset,f1-inset,gray);
     m.beam(f0-inset,f1-inset,.07,gray);
     if(i==7||i==40){V edge=d*float(i==40);m.quad(f0+edge,f1+edge,f1+edge-inset,f0+edge-inset,silver);}
    }else m.quad(f0,f0+d,f1+d,f1,tint(silver,.976f+.035f*hash01(i+94*k)),1,.17,i,j*.17);
   }
  }
  if(!south&&y>2016.84){
   for(float k:{0.f,.5f,1.f})m.beam(a+n*.12f+Z*(bottom+h*k),b+n*.12f+Z*(bottom+h*k),.04,iron);
   for(V p:{a,b})for(float z:{bottom,top})m.beam(p+n*.129f+Z*(bottom+h*.5f),(a+b)*.5f+n*.129f+Z*z,.05,iron);
  }
  for(int i=0;i<5;i++){
   V p=a+dir*(w*i/5)+n*.86f,q=p+dir*(w/5);
   float low=bottom*step(y,2015.02+i*.04,2015.46+i*.04)*step(y,south?2020.54-i*.038:2018.75,south?2019.82-i*.038:2018.21);
   if(low>0){
    m.scaffold(p,q,.22,low,0);
    for(int l=1;l<4;l++)m.scaffold(p-n*(l*1.91),q-n*(l*1.91),.22,low,0);
   }
   float up=(h+1)*step(y,2015.19+i*.042,2015.78+i*.042)*step(y,clad+.51+i*.04,clad+.27+i*.04);
   if(up>.1)m.scaffold(p,q,bottom,bottom+up,south?Net|0x444650:Net|0x74706c);
  }
 }
 if(south&&y>=2014.4){
  for(int i=0;i<6;i++){
   float z=2.74*i;
   m.box({16,-55,z+1.42f},{3.26,4.38,2.79},Concrete|0x6e6861);
   m.box({16,-55,z+2.7f},{3.56,4.69,.26},cement);
   m.beam({14.1f,-57,z},{14.1f,-53,z+2.7f},1.04,cement,.26);
  }
 }
}
void playhouse(Scene&m,double y){
 V c{39.11,0,34.05};float R=19.92;
 for(float s:{-1.f,1.f}){
  V p{55.4f,s*7.56f,.2f},q{50.41f,s*2.14f,19.52};
  if(y>2013.89)m.tube(p,mix(p,q,step(y,2013.89,2014.06)),1.16,y<2015.14?red:Steel|0x494f5a,32,.958f);
 }
 if(y<2014.01)return;
 // East-facing spherical space frame. Meridians and circumferential bracing.
 constexpr int spokes=14,bands=13;
 auto node=[&](float i,float j,float r){
  float a=(i/spokes-.5f)*(pi+.238f),b=(j/bands-.5f)*pi;
  return c+(dir(a)*cosf(b)+Z*sinf(b))*r;
 };
 if(y<2016.85)for(int j=0;j<bands;j++)for(int i=0;i<=spokes;i++){
  double at=2014.012+.041*j+.073f*abs(i-7)/7;
  if(y<at)continue;
  for(float r:{R-.52f,R-2.42f}){
   V a=node(i,j,r),b=node(i,j+1,r);
   m.beam(a,mix(a,b,step(y,at,at+.026)),r>18?.467:.304,red);
   if(i==spokes||y<at+.018)continue;
   V d=node(i+1,j,r);
   m.beam(a,d,.285,r>18?red:orange);
   m.beam(a,node(i+1,j+1,r),.233,red);
   if(r>18)m.beam(d,b,.18,red);
   if(i%2==0)m.beam(a,node(i+1,j+1,R-2.42),.226,orange);
  }
 }
 if(y<2014.68) return;
 if(y>=2015.43){
  m.retain(6,y>2016.8?0:-1,[&]{
  // The cladding lies on one sphere.  The twenty primary gores share the
  // exact same radius and vertices. Their local coordinates locate the thin
  // sealant joints without offset geometry, shadow lines or depth fighting.
  V ico[12]={X,-X};
  for(int j=0;j<10;j++){
   float a=pi*(j+.15f)/5;
   ico[j+2]=X*(j%2?-.4472135955f:.4472135955f)+(Y*cosf(a)+Z*sinf(a))*.894427191f;
  }
  constexpr int strips=48;
  struct PanelPoint{V d;float u,t;};
  int number=0;
  for(int i=0;i<12;i++)for(int j=i+1;j<12;j++)for(int k=j+1;k<12;k++){
   if(min({dot(ico[i],ico[j]),dot(ico[i],ico[k]),dot(ico[j],ico[k])})<.44f)continue;
   V a=ico[i],b=ico[j],d=ico[k];
   // Vary the strip orientation between adjacent triangular sectors.
   if(number%3==1)swap(a,b);
   if(number%3==2)swap(a,d);
   number++;
   auto panelPoint=[&](int s,int t){
    V ray=unit(a*float(strips-s-t)+b*float(s)+d*float(t));
    return PanelPoint{ray,float(s)/strips,float(t)/strips};
   };
   auto place=[&](PanelPoint A,PanelPoint B,PanelPoint C){
    if(max({A.d.x,B.d.x,C.d.x})<-.103f)return;
    if(y<2016.8){
    V n=(A.d+B.d+C.d)*(1.f/3.f);
    float az=atan2f(n.y,max(.0f,n.x));
    float el=asinf(clamp(n.z,-1.f,1.f));
    double at=2015.43+.86*(.5+el/pi)+.352*abs(az)/1.69+
       .082*hash01(int((az+1.7f)*16)*61+int((el+1.58f)*5.3f));
    if(y<at)return;
    }
    for(auto q:{A,B,C})
     m.v.push_back({m.pos(c+q.d*R),globe|0xc6c6c3,m.rot(q.d),q.u,q.t});
   };
   for(int s=0;s<strips;s++)for(int t=0;s+t<strips;t++){
    auto A=panelPoint(s,t),B=panelPoint(s+1,t),C=panelPoint(s,t+1);
    place(A,B,C);
    if(s+t+2<=strips)place(B,panelPoint(s+1,t+1),C);
   }
  }
  });
 }
 V points[]={{36.8,-23.9},{51.8,-23.9},{60.83,-17.5},{60.83,17.5},{51.8,23.9},{36.8,23.9}};
 for(int i=0;i<5;i++){
  V a=points[i],b=points[i+1];
  for(int j=0;j<4;j++){
   V p=mix(a,b,j*.25),q=mix(a,b,(j+1)*.25);
   double t=2014.67+.031*j+.017*i;
   double e=i==2?2016.72:2017.65+.026*j;
   float l=13.02*step(y,t,t+.127)*step(y,2018.28-.067*j,2017.83-.05*j);
   if(l>.1)m.scaffold(p,q,.15,l,j<2?Net|0x76716b:0);
   float f=step(y,t+.094,t+.364)*step(y,e+.196,e);
   if(f>.02){
    m.scaffold(p,q,13.04,13.04+f*45.4,y<2016.774?Net|0x80766d:0);
    if(f>.59f)m.beam(p+Z*37.2,q+Z*37.2,1.18,0x805038,.62);
   }
  }
 }
 if(y>2015.21&&y<2017.71){
  for(int i=0;i<5;i++)m.tri(points[i]+Z*58.52,points[i+1]+Z*58.52,{36.8,0,58.52},iron);
 }
}
void market(Scene&m,double y){
 constexpr Col sheet=50u<<24;
 constexpr Col cover[]={0x5a756e,0x657b77,0x77756e,0x627572,0x76827d,0x95786b,0x807e6e};
 constexpr Col shade[]={0x376268,0x9a4138,0x245052,0x726e58,0xcb863f,0x31404f};
 // Six sheds run across the parcel. Narrow laps, ridge ventilators and
 // translucent light strips are drawn in the roof plane, in metres.
 for(int i=0;i<6;i++){
  if(y>2011.66+i*.043)continue;
  Rng r{63172u+i*18161u};
  V p{0,-69.f+i*21.f,.15};
  float ridge=r(8.13,8.98);
  Col wall=(53u<<24)|tint(0x786f5a,r(.827,1.04));
  m.box(p+Z*3.08,{96.6,19.8,6.16},wall);
  m.rect(p+Z*6.16,X*96.6,Y*19.8,Concrete|0x544f45);
  for(float sign:{1.f,-1.f}){
   auto roof=[&](float x,float k){return p+X*x+Y*(sign*10.34f*(1-k))+Z*mix(6.02f,ridge,k);};
   for(int j=0;j<14;j++){
    float x=-49+j*7;
    Col metal=sheet|tint(cover[(i+j/4)%7],r(.913,1.031));
    m.quad(roof(x,0),roof(x+7,0),roof(x+7,1),roof(x,1),metal,7,10.6);
    m.beam(roof(x,0)+Z*.042,roof(x,1)+Z*.042,.074,Steel|0x5b584e);
    if((j+i)%3!=1){
     float x0=x+3.62f;
     m.quad(roof(x0,.218)+Z*.053,roof(x0+1.36,.218)+Z*.053,
       roof(x0+1.36,.781)+Z*.053,roof(x0,.781)+Z*.053,Clad|0xa1aaa1,1,3);
    }
    if(j%5==1){
     V a=roof(x+1.72,.602);
     m.tube(a-Z*.52,a+Z*1.68,.26,Steel|0x645d50,10);
     m.tube(a+Z*1.66,a+Z*1.91,.531,Metal|0x8e8b7d,10,.238,true);
    }
   }
   m.beam(roof(-49,0),roof(49,0),.267,0x554e43,.287);
   m.tri(p+V{sign*48.3f,-10,6},p+V{sign*48.3f,10,6},p+V{sign*48.3f,0,ridge},wall);
   m.beam(roof(sign*49,0),roof(sign*49,1),.197,Steel|0x706959);
   // Shallow service awnings and rows of shuttered shop openings.
   for(int k=0;k<5;k++){
    V a=p+X*(48.45*sign)+Y*(k*3.79-7.58);
    m.box(a+Z*1.681,{.337,3.37,3.28},k%3?0x302e29:0x595448);
    m.box(a+Z*4.472,{.351,3.58,1.15},Glass|0x283434);
    m.box(a+Z*5.327,{.419,3.525,.226},cement);
    for(int l=-2;l<=2;l++)m.box(a+Y*(l*.779)+Z*4.47,{.401,.057,1.22},0xbbb5a1);
    if(k%3)for(int l=0;l<15;l++)m.box(a+Z*(.298+l*.198),{.367,3.31,.041},0x3a3934);
    V d=Y*1.87f,b=a+Z*3.5,e=b+X*(sign*r(1.432,2.91))-Z*.416;
    Col awning=shade[(i*7+k)%6];
    m.quad(b-d,b+d,e+d,e-d,awning);
    m.quad(e-d,e+d,e+d-Z*.24,e-d-Z*.24,awning);
    for(float s:{-1.f,1.f})m.tube(e+d*s,{e.x,e.y+d.y*s,.063},.056,iron,5);
    if((i+k)%4==0)m.box(a+X*sign+Z*.423,{1.167,2.271,.82},Bark|0x88775b);
   }
  }
  for(int k=-2;k<=2;k++){
   V l=p+Z*ridge+X*(k*18.76);
   m.box(l+Z*.226,{16.51,2.842,.648},0x34332c);
   for(float side:{-1.f,1.f}){
    V a=l+Y*(side*1.802)+Z*.54,b=l+Z*1.024;
    m.quad(a-X*8.67,a+X*8.67,b+X*8.67,b-X*8.67,sheet|0x837f72,17.34,1.8);
   }
   for(int n=-3;n<=3;n++)m.box(l+X*(n*2.423)+Z*.262,{.16,3.02,.611},0xaea794);
  }
  if(i==0||i==5)for(int k=0;k<28;k++){
   V a=p+X*(k*3.42f-46.2f)+Y*(i==0?-9.95f:9.95f);
   V out=Y*(i==0?-1:1);
   m.box(a+Z*3.881,{3.19,.137,1.174},Glass|0x263130);
   for(int h=-2;h<3;h++)m.box(a+Z*3.88+X*(h*.762),{.081,.199,1.21},0xbbb49e);
   m.box(a+Z*3.328,{3.42,.226,.127},0xb0a687);
   m.box(a+Z*4.529,{3.42,.239,.119},0xc0b896);
   m.box(a+Z*1.53,{3.281,.15,2.91},k%7==3?0x242427:wall);
   m.box(a+X*1.63+Z*2.857,{.15,.254,5.747},0x817966);
   m.box(a+Z*5.74,{3.43,.78,.371},Concrete|0x9f987c);
   if(k%7==2)m.tube(a+out*.123+Z*5.11,a+out*.227+Z*5.11,.296,0x363833,12,-1,true);
   if(i==0){
    V b=a+out*2.31;
    for(float h:{.56f,1.14f})m.box(b+Z*h,{3.42,.066,.071},Steel|0x89816c);
    m.tube(b,b+Z*1.15,.044,iron,6);
    m.box(a+Z*6.411,{3.42,.281,1.262},Concrete|0xa39a7c);
    m.box(a+Z*7.11,{3.42,.379,.13},0x585548);
    if(k%5==1)m.box(a+out*1.154+Z*.273,{2.457,1.287,.571},0x81745e);
   }
  }
 }
 if(y<2011.88){
  // Rear goods yard and service drive. These stalls are estimates.
  m.rect({0,57,.019},X*100,Y*20,Asphalt|0x625f58);
  m.rect({58.8f,13,.032},X*14.34,Y*86,Asphalt|0x676763);
  for(int j=0;j<23;j++){
   V a{55.836f,-25.97f+j*3.437f,.058};
   m.rect(a,X*5.38,Y*.141,(45u<<24)|0xc0beb4);
   if(j%4!=1)m.car(a+Y*1.723,(j%3?0.f:pi),j%2?0xa3a198:0xe2e1d4,j%5==0?5:3);
  }
  for(int j=-7;j<=7;j++){
   V p{j*6.3f,52,.086};
   if(j%4==0)continue;
   Col c=shade[(j+7)%6];
   for(int s:{-1,1}){
    m.quad(p+V{-2.863f,2.6f*s,2.58},p+V{2.863f,2.6f*s,2.58},p+V{2.863,0,3.35},p+V{-2.863,0,3.35},c);
    for(int k:{-1,1}){
     V a=p+V{2.77f*k,2.5f*s};
     m.tube(a,a+Z*2.61,.049,iron,5);
    }
   }
   m.box(p+Z*.471,{4.711,3.421,.944},0x6c5e46);
   m.rect(p+Y*9.32,X*.171,Y*5.31,(45u<<24)|0xd2ccbc);
   if(j%3==1)m.car(p+Y*9.26,pi*.5,0xa09b92,5);
  }
 }
}
void avenues(Scene&m,double y){
 Rng r{59728};
 // The divided Jiantan Road meets Jihe Road immediately below the station.
 V x=unit(V{1,.072f}),z=cross(Z,x),c{21,-110.34,.117};
 auto roadPos=[&](float a,float b){return c+x*a+z*b;};
 V u=unit(V{.224,1}),e=cross(u,Z);
 V a{46.23,-92.89,.128},b=a+u*174;
 m.retain(10,m.period({2020}),[&]{
 m.street(roadPos(-109,0),roadPos(96,0),33,1,false);
 for(int k:{-1,1}){
  V a=roadPos(-91,k*8.64)+Z*.011,b=roadPos(4,k*8.64)+Z*.011;
  m.street(a,b,14.8,4);
  m.street(b+x*36,b+x*81,14.8,4);
  for(int j=0;j<7;j++){
   V p=roadPos(2.6f,-14.6f+j*4.29f);
   if(k==1)m.rect(p+Z*.053,x*5.21,z*.468,white);
  }
 }
 m.street(a,b,22,6);
 // Join the tiled promenade to the red kerb with a continuous foundation.
 // Tree wells overlap this strip even where the slanted plaza ends.
 m.obox((a+b)*.5-e*15.17-Z*.091,u*174,e*8.41,Z*.264,Paving|0x9d988e);
 for(int j=0;j<39;j++){
  V p=a+u*(j*4.47)-e*15.14+Z*.046;
  m.rect(p,u*.031,e*8.35,0x69665c);
 }
 m.rect((a+b)*.5-e*12.115+Z*.045,u*174,e*.389,Paving|0xb09b6b);
 // A low red kerb follows Jihe Road past the station. The breaks are
 // between the long grated inlet sections.
 for(int j=0;j<22;j++){
  V p=a+u*(j*7.52f+6.13)-e*10.927;
  m.obox(p+Z*.072,u*7.51,e*.25,Z*.148,Concrete|0x827b6f);
  m.obox(p+Z*.079+e*.134,u*7.341,e*.043,Z*.121,(45u<<24)|0xa84035);
  m.rect(p+e*.153+Z*.143,u*7.25,e*.111,(45u<<24)|0xbf4936);
  m.drain(p+e*.393+Z*.016,u);
  if(j%4==2)m.cover(p+e*3.61+Z*.01,.398);
 }
 m.beam(a,b,.536,0xc5a057,.087);
 for(float w=-15.6;w<16;w+=1.26)m.rect(roadPos(7.32,w)+Z*.055,x*4.38,z*.47,(45u<<24)|0xe9e7da);
 for(float w=-10;w<10;w+=1.26)m.rect(a+e*w+u*3.84+Z*.053,u*3.77,e*.49,(45u<<24)|white);
 m.obox(roadPos(-42,0),x*88,z*2.71,Z*.512,cement);
 m.obox(roadPos(-42,0)+Z*.251,x*87.6,z*2.47,Z*.14,Grass|0x737e42);
 m.tube(roadPos(1.86,0),roadPos(1.86,0)+Z*.23,1.35,cement,14,-1,true);
 for(int i=0;i<64;i++){
  V p=roadPos(-2.61-i*1.28,-.67);
  m.ball(p+Z*.412,{.863,.396,.132},Leaf|0x505d28,7,4,.44,r.i++);
  Rng blooms{8911u+i*326u};
  for(int j=0;j<10;j++){
   V q=p+Z*blooms(.436,.585)+x*blooms(-.676,.67)+z*blooms(-.297,.295);
   m.spray(q,Z,.314,.241,tint(Spray|0x4f662b,blooms(.71,1.27)),blooms,4);
   if(i<17)for(int k=0;k<4;k++){
    V petal=q+dir(blooms(0,tau))*blooms(.062,.187)+Z*.093;
    m.ball(petal,{.049,.051,.036},i%14<8?0xc9554b:0xd28789,4,3,.42,blooms.i++);
   }
  }
  if(i%5==3){
   ++r.i;
   m.tree(p+z*.87+Z*.327,1.13,5110+i);
  }
 }
 for(int i=0;i<4;i++){
  V p=roadPos(-1-24*i,0);float h=i?9.6:7.25;
  for(int k:{-1,1})m.lamp(p,float(k)*1.57,h);
  if(i)continue;
  V q=p+Z*5.41;m.beam(q-z*5.47,q+z*6.5,.081,iron);
  for(float s:{-1.f,1.f}){
   V t=q+z*(5.21f*s);
   m.obox(t,x*.343,z*1.41,Z*.407,0x18513f);
   V panel=q+z*(s*2.762f);
   m.obox(panel,x*.085,z*3.198,Z*.843,0x224c82);
   if(s<0)m.board(panel,z*2.919,x*.099,.836,0x235f50);
   if(s>0)for(int side:{-1,1})for(int lane=-2;lane<=2;lane++){
    V start=panel+x*(.056f*side)+z*(lane*.599f)-Z*.285;
    V joint=start+Z*.373;
    V turn=lane==0?Z:z*(lane>0?1.f:-1.f);
    V across=lane==0?z:Z;
    m.beam(start,joint,.098,white);
    m.beam(joint,joint+turn*.101,.091,white);
    m.tri(joint+turn*.264,joint+turn*.071+across*.154,joint+turn*.071-across*.154,white);
    if(lane<2)for(int j=0;j<4;j++)m.beam(start+z*.299+Z*(.173*j),start+z*.299+Z*(.173*j+.108),.014,white);
   }
   for(int k=-1;k<=1;k++)m.tube(t+z*(k*.43f)+x*.171,t+z*(k*.43f)+x*.366,.148,k==1?0x56dd98:0x183032,9,-1,true);
  }
  m.obox(p+Z*3.96,x*.31,z*.33,Z*1.46,0x175045);
  for(int j=0;j<3;j++)m.tube(p+Z*(3.514f+j*.433f)+x*.131,p+Z*(3.514f+j*.433f)+x*.376,.156,j==2?0xa23822:0x1d2d2d,10,-1,true);
  if(y<2020)for(int j=0;j<12;j++){
   auto wire=[&](float f){return p+z*(f*4.41f)+Z*(6.93f-1.8f*sinf(f*.2618f));};
   m.tube(wire(j),wire(j+1),.022,0x302e2e,4);
  }
 }
 });
 m.retain(11,m.period({2020.81,2020.86,2020.91,2021.,2021.03}),[&]{
 Rng r{59805}; // Independent of median cache hits.
 // Red kerbs, planting strips and street trees.
 m.quad(roadPos(-83,16.55)+Z*.12,roadPos(9,16.55)+Z*.12,
        roadPos(9,18.41)+Z*.12,roadPos(-83,18.41)+Z*.12,Paving|0x938d7f);
 m.beam(roadPos(-83,16.42),roadPos(9,16.42),.31,(45u<<24)|0xbe4e3f,.29);
 for(int i=0;i<14;i++){
  V p=roadPos(8.92-i*6.72,16.03)+Z*.021;
  m.drain(p,x);
  if(i%3==0)m.cover(p-z*2.49-x*2.94,.383);
  if(i%4==2)m.cover(p-z*23.68,.359);
  m.rect(p-x*1.67+z*.115,x*6.72,z*.105,(45u<<24)|0xbc4032);
 }
 for(int i=0;i<11;i++){
  V p=roadPos(8.91-i*8.24,17.94);float h=r(5.7f,10.31f);
  if(i==0){h=y<2021?13.12f:7.92f;if(y<2021)p=p-x*1.67f+z*.29f;}
  if(i==1&&y<2020.91){
   V trunk=p+z*1.18f;
   m.tree(trunk,8.57,3303);
  }
  if(i==2&&y<2020.91){
   V root=p-z*.55;
   // The open, layered crown of the roadside almond.
   Rng foliage{6917};
   V top=root+V{.527,-.233,11.96};
   m.tube(root,top,.159,Bark|0x796c52,9,.041);
   for(int k=0;k<4;k++)for(int j=0;j<6;j++){
    V v=dir(j*1.0472f+1.72f*k);
    V base=mix(root,top,.349f+.172f*k);
    V end=base+v*foliage(1.215,2.85)+Z*foliage(.84,1.66);
    m.tube(base,end,.052,Bark|0x75634e,6,.014);
    for(int l=0;l<4;l++){
     V q=end+dir(l*1.57)*foliage(.332,.98)+Z*foliage(.111,.52);
     m.tube(mix(base,end,.62),q,.018,Bark|0x75634e,4,.006);
     m.spray(q,v+Z*.61,.95,.618,tint(Spray|0x65792c,foliage(.767,1.185)),foliage,10);
    }
   }
  }
  if(i==3||i==5)h=y<2021?9.26f:5.6f;
  if(i!=1&&i!=2&&i!=4)m.tree(p,h,3301+i);
  else if(y>2021)m.tree(p,h*.65f,3910+i);
  if(i%3==0)m.lamp(p,-1.57,9.41f);
  if(y>2020.86)m.tree(p+z*8,7.52+1.7*sinf(i),4114+i);
 }
 for(int i=0;i<16;i++){
  V p=a+u*(i*9.62f+5.12f);
  if(i%3==0)m.lamp(p-e*12+u*3.44,.12,8.55);
  if(i!=11&&i!=12&&i!=13&&i!=14)m.tree(p-e*12.6,(i==0||i==1)?(y<2021?10.82:8.76):r(5.2,9.26),4301+i);
  if(i%2==1)m.lamp(p+e*11.96,3.1,7.26);
 }
 });
 m.retain(2,m.streetPeriod({2011.7,2012.53,2013,2016.2,2017.65,2020.1,2020.5}),[&]{
 Col cars[]={0xf4ac22,0x282932,0xe2e2df,0x919396,0x232730,0xc0c7cf,0x363944};
 for(int i=0;i<9;i++){
  V p=roadPos(-7.86-8.48*i,3.2+(i%3)*3.9f);
  m.car(p,pi+.072,cars[(i+1)%7],i==5?1:0);
  if(i>0)m.car(roadPos(-14.7-i*7,-4-i%3*3.46f),.072,cars[(i+4)%7]);
 }
 // The right-hand normal e points east. Northbound vehicles use +e,
 // those approaching the stop bar on Jihe Road use -e.
 bool queue=y>2013&&y<2020.1;
 for(int i=0;i<15;i++){
  V p=a+u*(i*10.44+(queue&&i%4?10.55f:6.6f))+e*(i%4==0?7.74f:-(i%3)*3.28f-2.15f);
  m.car(p,1.35+(i%4?pi:0),i%5==2?0x8caf45:cars[i%7],i%5==2?1:0);
 }
 if(y<2013||y>=2020.5){
  for(int j=0;j<6;j++){
   V p=roadPos(-36.72-2.36f*(j/2),-13.4f+j%2*1.116);
   m.car(p,.088f,cars[j],2);
  }
 }
 m.car(roadPos(43,7.4),pi+.072,0xef9749,1);
 m.car(roadPos(21.3,-2.88),.072,0xf4ac22);
 if(y>2013&&y<2020.1){
  if(y<2016.2)m.car(roadPos(15.52,4.61),pi+.072,0xf4ac22);
  else if(y<2017.65)m.car(roadPos(7.74,-4.34),.072,0x343a48);
  Rng jitter{unsigned(y>=2017.65?532:172)};
  for(int j=0;j<(y>=2017.65?13:8);j++){
   float across=2.31f+(j%5)*1.364f+jitter(-.179,.179);
   V front=a+u*(7.91f+int(j/5)*2.69f+jitter(-.39,.33))-e*across;
   m.car(front,pi+1.35+jitter(-.117,.129),j%5==1?0x784238:cars[(j+3)%7],2);
  }
  m.car(a+u*20.87-e*2.04,pi+1.35,0x25364a,3);
  m.car(a+u*21.4-e*8.73,pi+1.35,0xf5edda,4);
  m.car(roadPos(-11.3,13.69),pi+.072,0xe0a138,4);
  m.car(roadPos(-17.91,13.71),pi+.072,0x363447);
 }
 if(y>2011.7&&y<2012.53)m.car(roadPos(3.85,-4.34),.072,0x222b78,1);
 else if(y>=2020.5){
  m.car(roadPos(-3.85,-6.77),.072,0x121321,4);
  m.car(roadPos(9.12,-5.95),.072,0xe8e7e3,3);
 }
 });
}
// The school and track behind the theatre also provide scale in the aerial view.
void grounds(Scene&m,double y){
 Rng r{97831};
 // Northern service lane and perimeter of the campus.
 m.street({-72,64.1,.055},{58,75.16,.055},7.94,2);
 m.street({-73.78,-53.15,.058},{-81.15,63.2,.058},7.42,2);
 m.street({-80.63,66.17,.059},{-106.31,220.2,.059},7.83,2);
 m.rect({-70.1,120,.02},X*11.8,Y*89.7,Grass|0x5c6537);
 for(int j=0;j<12;j++){
  V p{-71.f+j*10.831f,70.f+j*.89f,.051f};
  m.lamp(p,-1.41f,6.57);
  if(j%3==2)m.cover(p-Y*3.712,.413);
 }
 for(int j=0;j<21;j++){
  V p{-72.6f,80.f+j*4.54f,.054};
  m.tree(p,4.72+hash01(j+674)*4,4861+j);
 }
 // The Jihe Road verge and planted walk beside the station.
 for(int j=0;j<9;j++){
  V a{49.53f+j*1.997f,-12.2f+j*9.46f,.172f};
  V u=unit(V{.224f,1}),v=cross(u,Z);
  if(j==4||j==5||j==7)continue;
  m.obox(a-Z*.052,u*6.28,v*3.146,Z*.273,Concrete|0x817e76);
  m.obox(a+Z*.066,u*6.33,v*3.19,Z*.043,Stone|0x777368);
  m.rect(a+Z*.091,u*5.95,v*2.86,Grass|0x5e7131);
  // Keep the inclined supports readable in the street-level camera.
  m.tree(a+Z*.082,j==6?3.3f:4.98f+hash01(j+1238)*2.72f,9284+j);
  for(int k=-3;k<=3;k++){
   V p=a+Z*.328+u*(k*.739)-v*.93;
   m.ball(p,{.544,.691,.39},Leaf|tint(0x3c522c,.727+.376*hash01(j*631+k)),6,4,.389,914+j*32+k);
   Rng shrubs{unsigned(86452+j*854+k*27)};
   for(int t=0;t<6;t++){
    V d=dir(t*2.39f+j*.43f);
    m.spray(p+d*.364+Z*.206,Z+d*.46,.372,.263,tint(Spray|0x485e32,shrubs(.721,1.224)),shrubs,6);
   }
  }
  if(j==1||j==3)m.lamp(a-X*1.72+u*3.9,.14,6.21);
 }
 m.rect({4,133,.024},X*132,Y*110,Grass|0x798242);
 auto capsule=[](float a,float r){return V{8,117,.118f}+dir(a)*r+X*(cosf(a)>0?26.f:-26.f);};
 for(int i=0;i<100;i++){
  float a=(i+.5f)*tau/100,b=(i+1.5f)*tau/100;
  m.quad(capsule(a,24),capsule(b,24),capsule(b,32),capsule(a,32),Asphalt|0x985147);
  for(int j=0;j<=6;j++){
   float w=24.16+j*1.27;m.beam(capsule(a,w)+Z*.018,capsule(b,w)+Z*.018,.06,0xd9bba0);
  }
 }
 for(int i=0;i<4;i++){
  float x=i==0?-46.f:i==1?5.f:i==2?51.f:8.f,y0=i==3?202.f:175.f;
  float w=i==0?26.f:i==1?70.f:i==2?22.f:103.f;
  V a{x,y0};
  m.building({a-X*(w*.5)-Y*9,a+X*(w*.5)-Y*9,a+X*(w*.5)+Y*9,a-X*(w*.5)+Y*9},17.5,5,Facade|0xd1bca3);
  for(float s:{-1.f,1.f})m.quad(a-X*(w*.51)+Z*19,a+X*(w*.51)+Z*19,a+X*(w*.51)+Y*(s*10)+Z*17.54,a-X*(w*.51)+Y*(s*10)+Z*17.54,i==1?0x9e493e:0x60716b);
  if(i==1)for(int j=0;j<5;j++){
   m.box(a-Y*10+Z*(1.61+j*3.41f),{w,2,1.76},Concrete|0xb9ae9f);
   for(int k=0;k<14;k++)m.box(a+X*(k*5-33.f)-Y*10+Z*(j*3.41f+2.78f),{.55,2,2.31},cement);
  }
 }
 for(int j=0;j<34;j++){
  V p{-58.f+(j%17)*7.69f,j<17?77.3f:156.45f};m.tree(p,r(6.56,11.1),6519+j);
 }
 for(int j=0;j<18;j++){
  m.tree({-86.f+j*.42f,52.f-j*8.24f},r(6.52,10.11),6590+j);
  if(j%4==0)m.lamp({-82.f+j*.55f,52.f-j*8.24f},0);
 }
 // Tower across the west road and window bays around the recessed centre.
 m.local({-130,-6,0},.16);
 for(int s:{-1,1}){
  m.box({7,11.16f*s,24.8},{17,6.5,49.6},Facade|0xc3b298);
  m.rect({15.53f,11.16f*s,25},Y*6.55,Z*49.8,Facade|0xd9c7af,3,14);
  for(int i=0;i<16;i++)m.box({9,11.16f*s,i*3.25f},{13.28,6.78,.24},Concrete|0xb9aa90);
 }
 m.box({11.53,0,49.2},{9.54,28.8,7.2},Concrete|0x8e7b5e);
 for(int j=0;j<13;j++)m.box({16.34f,-13.3f+j*2.2f,49.1f},{.51,1.02,4.51},glass);
 m.local();
 for(int i=0;i<10;i++){
  float x=-64+i*10.4f;
  m.tree({x,-88.55f+x*.07f},r(3.9,6.8),7220+i);
  if(i%4==0&&y>2020){
   m.box({x,-85.61f+x*.07f,.57f},{4.36,1.59,.83},cement);
   m.box({x,-85.61f+x*.07f,1.02f},{4.43,1.65,.11},0x86705c);
  }
 }
 // Lamp standards and an enclosed bus concourse below the suspended roof.
 m.local({67,-105,.1f},-12.3*rad);
 for(int i=-11;i<12;i++){
  if(abs(i)<3)continue;
  V a{-9.84f,7.52f*i,0};
  m.box(a+Z*3.05,{1.74,7.5,5.59},Concrete|0xdfdbce);
  m.box(a+Z*3.08,{1.86,7.56,3.22},Glass|0x36424b);
  m.box(a+Z*5.15,{1.96,7.56,.61},0x8e3932);
  m.box(a+Z*5.95,{2.31,7.56,.66},Concrete|0xc6c5bc);
  m.box(a-Y*3.61+Z*3.23,{2.37,.31,6.65},white);
  if(i%4==0)m.box(a+Z*6.31,{2.23,7.56,.34},0x41564f);
 }
 m.local();
 if(y>=2012.13&&y<2020.4){
  for(int j=0;j<23;j++){
   float x=-54.1f+r(-2.1,1.4),yl=-74.51f+j*5.5f;
   m.box({x,yl,1.46},{3.76,5.26,2.77},Hoar|0xe3e1d9);
   m.box({x,yl,2.86},{3.91,5.49,.25},0x367079);
   m.box({x+1.92f,yl,1.74},{.16,2.33,1.06},glass);
  }
  for(int j=0;j<9;j++)for(int k=0;k<7;k++){
   V a{-44.f+j*8.42f,-79.f+k*.297f,.38};
   m.beam(a,a+X*6.25,.254,k%3?red:iron);
  }
 }
 // Small groups on the pavement between the kerb and work fence.
 for(int i=0;i<10;i++){
  float x=-53.f+i*8.12f+r(-1.2,1.6);
  V p{x,-94.65f+x*.072f,.238f};
  float a=i%2?3.21f:.072f;
  m.person(p,a,650+i*2);
  if(i%3!=2)m.person(p+V{-.86,.31},a+r(-.71,.46),651+i*2);
 }
 if(y<2020.5)return;
 m.local({-15.15,-4.30,0},.158);
 for(int j=0;j<16;j++){
  float k=step(y,2020.52+j*.026,2020.7+j*.026);
  if(!k)continue;
  m.box({46.27f,22.21f+j*1.27f,.32f+k*.143f*j},{18.6f,1.31f,.284f*j*k+.256f},j%2?Paving|0x6a6761:Paving|0xdfd8c8);
 }
 for(int j=0;j<3;j++){
  V p{53.4f,9.13f+j*4.31f,.38f};
  m.quad(p-X*6,p+X*5,p+X*5+Y*4.31f,p-X*6+Y*4.31f,0x838084);
  m.quad(p+X*5,p-X*6+Z*6,p-X*6+Y*4.31f+Z*6,p+X*5+Y*4.31f,j==1?0x969389:0xdedcd5);
  m.tri(p+X*5,p-X*6+Z*6,p-X*6,0x777675);
  m.tri(p+X*5+Y*4.31,p-X*6+Y*4.31+Z*6,p-X*6+Y*4.31,0x777675);
 }
 for(int i=-4;i<=4;i++){
  V p{39.f,-24.f+i*5.52f,.3f};
  m.beam(p,p+X*2.23f+Y*(i%2?2.7f:-2.7f)+Z*4.39f,.47,gray);
 }
 for(int j=0;j<7;j++){
  V p{-40.f+j*10.3f,-78.f,.295f};
  m.box(p+Z*.147,{8.5f,6.79f,.29},lawn);
  for(int k=0;k<7;k++)m.ball(p+X*(k*1.03-3.4)+Z*.49,{.96,.89,.49},Leaf|0x60642e,6,4,.3,r.i++);
 }
 m.local();
}
void rail(Scene&m){
 m.local({67,-105,.1f},-12.3*rad);
 m.box({0,0,8.74},{19.21,425,2.38},cement);
 for(int s:{-1,1}){
  m.box({s*9.65f,0,10.27},{.37,425,1.34},cement);
  m.box({s*9.86f,0,10.18},{.12,197,.47},0xa04841);
  for(float k:{-1.f,1.f})m.box({s*4.94f+k*.79f,0,10.22},{.14,421,.26},iron);
  for(int i=0;i<2;i++){
   float d=i?1:-1;
   V p{9.31f*s,52*d,10},q{4.6f*s,64*d,31.8f};
   m.beam(p,q,1.51,Concrete|0xadaaa0,2.23);
   m.beam(q,{0,q.y,q.z},1.86,cement);
   m.beam(q-Z*5-Y*(d*2.8f),{0,q.y-d*2.8f,26.8},1.38,cement);
   m.box(q+Z*.52,{1.54,3.96,2.97},cement);
   for(int j=0;j<3;j++)m.tube(q+Z*(.45f*j),{9.4f*s,d*(81.f+j*4),10.71},.12,0x313339,6);
   auto anchor=[&](float y){return V{s*(6.21f-.031f*abs(y)),y,25.1f+.00168f*y*y};};
   for(int j=0;j<16;j++){
    float a=d*j*4,b=d*(j+1)*4;
    m.tube(anchor(a),anchor(b),.148,0x403f39,7);
    m.box(anchor(a),{.64,1.41,.57},0xc5a372);
    if(j<12)m.tube(anchor(a),{s*8.67f,a,16.11},.069,iron,5);
   }
  }
  for(int i=-25;i<25;i++){
   auto roof=[&](float x,float y){return V{x*s,y,15.56f+.095f*x+.00046f*y*y};};
   float y=i*3.42f;
   m.quad(roof(0,y),roof(10.77,y),roof(10.77,y+3.42f),roof(0,y+3.42f),Clad|0x709d9b,2,1);
   m.beam(roof(0,y),roof(10.77,y),.21,white);
   m.beam(roof(10.77,y),roof(10.77,y+3.42),.31,cement,.495);
   if(i%3==0)m.beam(roof(3,y),{s*3.f,y,9.74},.43,iron);
  }
 }
 for(int i=-10;i<=10;i++){
  m.box({0,i*20.f,3.87},{3.21,2.83,7.74},cement);
  m.box({0,i*20.f,7.13},{15.83,3.96,1.52},cement);
 }
 for(float s:{-1.f,1.f})m.box({0,s*52,3.81},{18.62,64.2,7.56},Concrete|0xb2937b);
 m.local();
}
}
void Scene::tpac(){
 double y=year;
 // Hold every work item between contractor shutdown and the 9 August restart.
 if(y>2016.885&&y<2017.60275)y=2016.885;
 float afternoon=step(y,2019.02,2019.42)*step(y,2020.24,2019.92);
 sun={.51f+.241f*afternoon,-.89f+1.48f*afternoon,1.024f+.357f*afternoon};
 retain(1,0,[&]{rail(*this);});
 avenues(*this,y);
 int park=y>2020.52&&y<2021.12?-1:streetPeriod({2012.13,2020,2020.4,2020.5,2020.52});
 retain(3,park,[&]{grounds(*this,y);});
 local({-15.15,-4.30,0},.158);
 if(y<2012)retain(14,y>2011.66?-1:streetPeriod({2011.66}),[&]{market(*this,y);});
 if(y>2012.126&&y<2013.343){
  for(int i=0;i<3;i++){
   float k=step(y,2012.126+i*.223,2012.76+i*.291);
   if(k>0&&k<1)digger({-41.f+23.f*i+17.f*k,57.f-k*113,.216},-1.57f+.51f*sinf(k*27+i),k*32);
  }
 }
 if(y>=2012.17&&y<=2020.49)retain(15,period({2014.37,2018.74,2020.1}),[&]{
  for(int i=0;i<15;i++){
   if(i%5==0||(i%3==0&&y>2018.74)||(i%2==1&&y>2020.1))continue;
   V c{-35+i*5.16f,-70.f+3.31f*hash01(i+16),.132f};
   if(i%4==1){
    box(c+Z*1.511,{3.92,9.419,2.93},Concrete|0xc0bbaf);
    rect(c+Z*3.06,X*4.22,Y*9.79,(50u<<24)|0x337377,4.22,9.79);
    for(int k=0;k<2;k++)box(c+X*(k*1.81-1.05)-Y*4.764+Z*1.676,{1.61,.127,1.31},glass);
   }else for(int j=0;j<6;j++){
    V t=c+X*(j*.553-1.38);
    for(int l=0;l<3;l++)box(t+Z*(l*.38+.21),{.49f,8.37f+hash01(i+j+l),.354f},y<2014.37?Steel|0x84442a:Concrete|0x888881);
   }
  }
  for(int i=0;i<14;i++){
   V p{48.f,-54.f+8.464f*i,.210};
   if(i%5==1||(i%3==0&&y>2018.74))continue;
   box(p+Z*.781,{3.312,6.312,1.55},i%2?0x788b92:0x714631);
   for(int k=-2;k<=2;k++)box(p+Y*(k*1.311)+Z*1.573,{3.341,.091,.067},0x55504a);
  }
 });
 if(y>2011.87&&y<2021.34){
  rect({0,-7,.087},X*103,Y*148,Dirt|0x977b61);
  if(y>2012.125)for(int i=0;i<12;i++)if(y>2012.126+i*.074){
   V center{-48.f+i*8.6f,-2,.131f};
   box(center,{8.47,124,.141},Concrete|0x837b6f);
   if(y<=2014.22)for(int j=0;j<13;j++){
    V a=center+Y*(j*9.47-57)+Z*.076;
    if(y<2012.126+i*.074+j*.007)continue;
    box(a+Z*.312,{2.74,2.817,.654},Concrete|0x65645e);
    if(y>2012.207+i*.074+j*.007&&y<2013.45+hash01(j*12+i)*.684)
     for(int k=0;k<6;k++){
      V b=a+dir(k*tau/6)*.844;
      tube(b,b+Z*2.054,.061,Steel|0x69432c,5);
     }
   }
  }
  if(y>2012.37&&y<2015.12){
   float h=(23+46*step(y,2013,2014.22))*step(y,2015.12,2014.94);
   crane({38.7f,34.7f,0},h,67,2.87f+1.39f*sinf((y-2014.55)*5.6),Steel|0x137f76);
   crane({-44,-31,0},h*.92,-41,.66f+.72f*sinf((y-2014)*6.6),Steel|0xb97832);
  }
 }
 if(y>=2013){

  central(*this,y);
  // Each hall has its own outer skin and scaffolding handover.
  bool build=y>2013.72&&y<2014.46, scaffold=y>2015.02&&y<2015.96;
  bool south=build||scaffold||(y>=2017.68&&y<2018.36)||(y>=2019.66&&y<2020.55);
  bool north=build||scaffold||(y>=2016.26&&y<2016.94)||(y>=2018.21&&y<2018.76);
  retain(5,south?-1:period({2013.72,2015.02,2017.68,2019.66}),[&]{boxTheatre(*this,y,true);});
  retain(12,north?-1:period({2013.72,2015.02,2016.26,2018.21}),[&]{boxTheatre(*this,y,false);});
  playhouse(*this,y);
 }
 if(y>2020.67)for(int i=0;i<42;i++)if(y>2020.67+.023*i)rect({-1,-83.5f+3.65f*i,.27},X*118,Y*3.652,i%2?Paving|0xbebdb7:Paving|0x625e59);
 if(y>2021.24)retain(13,period({2021.69}),[&]{
  Rng crowd{66945};
  for(int i=0;i<19;i++){
   V p=i<12?V{-30+i*6.37f,crowd(-72,-55),.271f}:V{44.5f+crowd(-5,5),-49.f+(i-12)*7.91f,.271f};
   int seed=801+i*3;
   float a=i%4?crowd(.81,2.22):crowd(4.2,5.3);
   person(p,a,seed);
   if(i%3!=2)person(p+V{.91f,.227f},a+crowd(-.74,.44),seed+1);
   if(i%4==0)person(p+V{.15f,-1.068f},1.41f,seed+2);
  }
 });
 local();
 if(y>2011.85&&y<2021.7){
  fence({-58,-94,.16},{29,-88,.16},3.76,Hoar|0x244333);
  for(int j=0;j<22;j++){
   V p{28.77f-j*3.967f,-88.26f-j*.274f,0};
   tube(p-Y*2.54,p-Y*2.54+Z*4.24,.065,white,6);
   obox(p-Y*1.21+Z*4.14,X*4.12+Y*.282,Y*3.11,Z*.177,cement);
   if(j%4==0)board(p-X*1.84+Z*2.34,X*3.5+Y*.241,Y*.31,2.69,(j==0||j==12)?0x8d6056:j==8?0x376c6e:j==16?0xbab0a2:0x535969);
  }
  if(y<2012.32)fence({-58,-93,.16},{29,-87,.16},7.11,Net|0x32685d);
  fence({29,-88,.16},{62,66,.16},3.76,Hoar|0x3b614b);
 }
}
