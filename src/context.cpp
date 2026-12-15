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
// Painted board with a folded edge, steel divider, and a different graphic on
// each face. No source text or brand graphics. UV encodes a count of motifs.
void Scene::board(V p,V d,V thick,float h,Col color){
 float w=len(d);
 if(w<.02)return;
 V n=unit(thick);
 obox(p,d,thick,Z*h,Steel|0x46423f);
 float marks=clamp(roundf(w/(h*1.04f)),3.f,12.f);
 for(float side:{1.f,-1.f}){
  V front=p+n*(side*(len(thick)*.5f+.022f));
  rect(front,d*.994f,Z*(h*.958f),(37u<<24)|(color&0xffffff),marks,1.f);
 }
}
void Scene::building(vector<V>const&points,float h,int floors,Col c){
 if(h<.1||points.size()<3)return;
 V center{};for(auto p:points)center+=p;center=center*(1.f/points.size());
 int type=c>>24;V top=Z*h;
 bool near=len(center)<(site?215:120);
 V observer=site==0?V{-21,31}:site==1?V{-101,-115}:V{29,-123};
 bool detail=(site||year>=1977)&&len(center-observer)<(site?207:152);
 uint32_t seed=uint32_t(int(center.x*49)+int(center.y*571));
 int style=int(hash01(seed)*5);
 if(type==10){
  if(c==(Facade|0xa69983))style=1;
  else if(c==(Facade|0xc3b6a2))style=2;
  else if(c==(Facade|0x33343a))style=4;
  else if(floors>12&&style==0)style=3;
  if(style<4)c=((38u+style)<<24)|(c&0xffffff);
 }
 for(size_t i=0;i<points.size();i++){
  V a=points[i],b=points[(i+1)%points.size()],d=b-a;
  float w=len(d);if(w<.01)continue;
  int n=max(1,int(round(w/(type==17?3.35f:type==11?2.1f:2.9f))));
  if(type==10&&style==2)n=max(1,int(round(w/3.93f)));
  quad(a,b,b+top,a+top,c,n,floors);
  tri(center+top,a+top,b+top,Concrete|0x888681);
  if(near&&w>.52){
   beam(a+top,b+top,.3,cement,.5);
   if(type==17){
    for(float z:{.7f,5.1f,10.3f,15.3f,h-.71f,h-.35f})if(z<h)beam(a+Z*z,b+Z*z,.61,tint(cement,.83),.34);
    for(int j=0;j<n;j++){
     V p=a+d*(float(j)/n);beam(p,p+top,.41,Concrete|0xb9a081);
     box(p+Z*10.37,{.77,.72,.46},Concrete|0xa18d74);
     if(h>17){
      for(float z:{.97f,5.46f,15.13f,h-.946f})obox(p+Z*z,unit(d)*.813,unit(cross(d,Z))*.889,Z*.303,Concrete|0xbfa382);
      V u=unit(d),nrm=unit(cross(d,Z));
      for(float s:{-.146f,.146f})obox(p+u*s+Z*10.36,u*.09,nrm*.552,Z*9.364,Concrete|0xbdab91);
     }
    }
   }else if(floors>4&&w>1.3){
    for(int j=1;j<floors;j++){
     V p=Z*(h*j/floors);
     beam(a+p,b+p,.23,(c&0xffffff)|Concrete,.22);
    }
   }
  }
  // Draw the closer, street-facing walls in relief. Keep the distant city
  // economical by generating its windows and tile courses in the shader.
  if(!detail||w<3.6f||floors<2||type!=10||h<6.32f)continue;
  V u=unit(d),front=cross(u,Z);
  if(dot(front,(a+b)*.5f-center)<0)front=-front;
  if(dot(front,observer-(a+b)*.5f)<-2)continue;
  float floorHeight=h/floors;
  Rng rand{seed+uint32_t(i*1669)};
  if(style==2||style==4){
   for(int j=0;j<=n;j++){
    if(style==4&&j!=0&&j!=n&&j%4)continue;
    V p=a+d*(float(j)/n)+front*.072;
    beam(p,p+top,.286,tint(Concrete|(c&0xffffff),1.115),.331);
   }
  }
  if(floorHeight>2.8f&&w>5&&floors<=14){
   V p=a+front*.815+Z*(floorHeight-.432f);
   Col awning[]={0x655d51,0x3f594e,0x6e584e,0x555357,0x325766};
   obox(p+d*.5f,d,front*1.682,Z*.22,Concrete|0x98938b);
   int lots=max(1,int(roundf(w/5.27f)));
   for(int j=0;j<lots;j++){
    V q=a+d*((j+.5f)/lots);
    float size=w/lots;
    obox(q+front*.159+Z*1.48,u*(size-.16f),front*.153,Z*2.93,Glass|0x1b2427);
    for(float t:{-.47f,.147f,.481f}){
     V r=q+front*.27+u*(size*t);
     beam(r,r+Z*3.1,.091,Steel|0x595854);
    }
    obox(q-u*(size*.443)+front*1.391+Z*1.54,u*.287,front*.303,Z*3.11,cement);
    auto hue=awning[int(rand()*5)];
    if(rand()>.25)board(q+front*1.793+Z*(floorHeight-.329f),u*(size-.053f),front*.248,.804,hue);
    else obox(q+front*1.78+Z*(floorHeight-.452f),u*(size-.053f),front*.36,Z*.583,hue);
    if(j%4==2&&rand()>.36){
     board(q+front*.858+Z*5.21,front*1.46,u*.237,2.73,j%3?0x964237:0xd6ba83);
    }
   }
  }
  if(style==4||floors>16)continue;
  for(int j=1;j<floors;j++){
   for(int k=0;k<n;k++){
    V mid=a+d*((k+.5f)/n)+Z*(j*floorHeight);
    bool balcony=(style==0||style==3)&&k%3==0;
    if(balcony&&floorHeight>2.7f){
     V p=mid+front*.55;
     float bw=w/n*.99;
     obox(p,u*bw,front*1.185,Z*.187,Concrete|0xb5a99b);
     V f=mid+front*1.123;
     obox(f+Z*.399,u*bw,front*.132,Z*.633,style==3?Glass|0x506163:Concrete|0xa09688);
     obox(f+Z*.946,u*bw,front*.066,Z*.064,iron);
     for(float s:{-.47f,.47f})beam(f+u*(bw*s),f+u*(bw*s)+Z*.983,.081,iron);
     if(rand()>.78)obox(p+Z*.816,u*.897,front*.43,Z*.543,Leaf|0x42562b);
    }else if(rand()<(style==1?.53:.212)){
     V p=mid+front*.263+u*(w/n*.312f)+Z*.413;
     obox(p,u*.967,front*.502,Z*.621,Concrete|tint(0xd2cec1,rand(.81f,1.028f)));
     rect(p+front*.262-u*.082,u*.55,Z*.55,(42u<<24)|0x514f4a);
     obox(p-Z*.346,u*1.018,front*.596,Z*.065,iron);
     if(k%2==0)beam(p+u*.513,p+u*.513+Z*(floorHeight-.327f),.059,0x858077);
    }
   }
  }
 }
 if(floors>3&&near){
  box(center+top+Z*1.18,{4.5,5.3,2.36},cement);
  tube(center+top+X*3,center+top+X*3+Z*2.2,1.12,iron,12,-1,true);
  if(detail&&type==10){
   for(int i=0;i<3;i++)tube(center+top+X*3+Z*(.33+i*.74),center+top+X*3+Z*(.428+i*.74),1.151,Steel|0xb1ad9e,12);
   if(seed%2)box(center+top+Z*2.44,{5.36,6.217,.17},Steel|0x4a6472);
   if(seed%3==0)tube(center+top,center+top+Z*5.87,.056,iron,6);
  }
 }
}
void Scene::street(V a,V b,float w,int lanes,bool mark){
 V d=b-a;float l=len(d);if(l<.05)return;
 V u=unit(d),s=unit(cross(u,Z)),mid=(a+b)*.5f;
 Col surf=road;
 if(site==0&&year<1961.){
  surf=(32u<<24)|0xa69379;
  if(year<1959.5)mark=false;
 }
 rect(mid,u*(l+.55),s*w,surf);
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
   if(!site&&(year<1949.5+hash01(567+i)*19.3||i==44||i==52||i==48))continue;
   for(size_t j=1;j<poly.size();j++){
    auto p=poly[j-1],q=poly[j];p.z=q.z=.025f+.00031f*i;
    street(p,q,f.n?f.n*3.25f+1.1f:6.6f,max(1,f.n),year>1962.6+hash01(i)*9.4);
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
     V a=p+Z*(3.76*j);board(a,d*15.1,cross(d,Z)*.77,2.451,signs[(j*5+2)%6]);
     for(int k=0;k<5;k++)obox(a+d*(-6.76+k*3.01),d*.073,cross(d,Z)*.96,Z*2.62,iron);
    }
   }
   if(i==13){if(year<1928)continue;h=20.6*step(year,1928,1930);levels=4;c=Post|0xbea384;}
   else if(i==20)continue;
   else if(i==39){
    if(year<1968)continue;
    h=36.65;levels=10;c=Facade|0xa69983;
    for(int j=0;j<13;j++){
     V a=poly[j],b=poly[j+1],u=unit(b-a),s=cross(Z,u);
     if(len(b-a)<.71)continue;
     for(int k=1;k<10;k++){
      V z=Z*(h*k/10);
      if(year>1976&&hash01(i*33+k+114*j)>.6){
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
    if(year<1941+hash01(i)*14)continue;
    h=6;levels=2;c=Facade|0x987e65;
   }
  }
  building(poly,h,levels,c);
 }
 // Earlier lots use arcaded two-storey shophouses with shutters, tiled ridges,
 // raised thresholds and shaded timber shopfronts instead of present-day offices.
 if(site==0&&year<1976.&&year>1905.6){
  for(int k=0;k<4;k++){
   V along=dir(k*pi*.5f-14.8f*rad),across=cross(Z,along);
   for(int j=0;j<20;j++){
    int id=41*k+j;
    float width=4.92f,height=6.497f+.427f*sinf(float(j));
    V p=V{1.35,1,0}+along*(25.7f+j*5.048f)+across*(k%2?17.7f:19.13f);
    if(year<1906+hash01(364+id)*18.61||year>1954+hash01(78+id)*22.)continue;
    if((k==3&&j<10)||(k==1&&j<3))continue;
    Col brick=Plaster|tint(id%3==1?0x945f47:0xbfad8c,.834+.186*hash01(id+9));
    auto P=[&](float u,float v,float z){return p+along*u+across*v+Z*z;};
    obox(P(0,5,height*.5),along*width,across*10,Z*height,brick);
    obox(P(0,-.796,3.153),along*width,across*1.64,Z*.253,Concrete|0x968872);
    obox(P(0,-.18,.169),along*width,across*2.48,Z*.316,Stone|0x796457);
    obox(P(0,-.066,1.645),along*3.75,across*.206,Z*2.603,0x30261e);
    obox(P(0,-.163,2.684),along*3.82,across*.17,Z*.51,0x674133);
    for(int key=-4;key<=4;key++)beam(P(.384*key,-.196,.4),P(.384*key,-.196,2.442),.042,0x795337);
    for(float s:{-1.f,1.f}){
     V q=P(s*2.205,-1.377,0);
     beam(q,q+Z*3.082,.29,brick);
     obox(P(s*1.02,-.098,4.841),along*1.16,across*.226,Z*1.811,0x332d27);
     for(int z=0;z<9;z++)obox(P(s*1.02,-.223,4.091+z*.18),along*1.117,across*.076,Z*.073,0x725742);
     quad(P(-2.57,5,height+1.571),P(2.57,5,height+1.571),P(2.57,5+s*5.593,height-.073),P(-2.57,5+s*5.593,height-.073),Tile|0x4e4b40,23,16);
    }
    obox(P(0,5,height+1.556),along*5.117,across*.283,Z*.315,Concrete|0x685549);
    if(j%3==1)obox(P(.48,-1.006,3.554),along*2.79,across*.186,Z*.663,0x4d3429);
   }
  }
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
   for(int j=0;j<3;j++)board(p+Z*(3.4*j),d*21,n*.44,3.26,j==0?0x246352:j==1?0xc3b99a:0x2b3856);
   V b{-25,-33,39.6};d=unit(V{.82,-.57});n=cross(Z,d);
   board(b,d*15,n*.35,5.7,year>2011?0xc89854:0x4a4543);
   for(int k=0;k<8;k++){
    V q=b+d*(-6.98f+k*1.983f);beam(q-Z*5,q+Z*3.43,.123,iron);beam(q+Z*3.42,q+Z*3.42+n*1.31,.067,iron);
    beam(q-Z*5-n*3.41,q+Z*2.43,.106,iron);
   }
   for(float z:{5.f,8.f,12.f,16.f,21.f}){
    V a=b+Z*(z-39.6f)+n*.47;
    board(a,d*15,n*.34,1.72,z==16?0xbb8497:z==12?0xb5a57e:z==21?0xd3c5bd:0x315851);
    for(int i=-3;i<4;i++)obox(a+d*(2.1f*i)+n*.188,d*.148,n*.12,Z*2.17,iron);
   }
  }
 }
 if(site||year>1945){
  for(int i=0;i<235;i++){
   float a=rand(0,tau),r=rand(site?338:268,640);
   V p=dir(a)*r;float h=rand(18,64)*(site?1:.175+.825*step(year,1954.1+hash01(i)*14.3,1978.5+hash01(i)*6.));
   if(!site&&year<1945.1+hash01(i+112)*13)h=0;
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
   float h=urban(13,54)*(site?1.:.262+.738*step(year,1964.6,1978.));if(urban()>.923f)h*=1.87;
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

// Isolated so the continuously rising tower does not invalidate every block
// in the city while the viaduct is being dismantled.
void Scene::northTower(){
 const auto& poly=footprint(20);
 float h=80*step(year,2015.15,2016.48);
 Col c=year<2017.63?Net|0x9b9181:Facade|0x33343a;
 if(year<2017.63){
  V core{-60.71,-44.47};
  box(core+Z*(h*.5),{8.31,7.43,h},Concrete|0x796f69);
  for(int j=0;j<26;j++){
   float z=j*3.077f,level=min(h-z,3.077f);
   if(level<.129f)break;
   for(size_t k=0;k<poly.size();k++){
    V a=poly[k]+Z*z,b=poly[(k+1)%poly.size()]+Z*z;
    if(len(a-b)<.62)continue;
    V n=unit(cross(Z,b-a));
    if(dot(n,a-core)<0)n=-n;
    bool done=year>=2016.24+.041*j+.078*hash01(k);
    if(done){
     quad(a,b,b+Z*level,a+Z*level,Curtain|0x27343c,max(1.f,roundf(len(b-a)*.427)),1);
    }
    beam(a,a+Z*level,.592,cement);
    int spans=max(1,int(len(a-b)/4.4));
    for(int l=1;l<spans;l++){
     V p=mix(a,b,float(l)/spans);
     beam(p,p+Z*level,.481,cement);
    }
    beam(a,b,.752,Concrete|0x837f78,.383);
    tri(a,b,core+Z*z,Concrete|0x938e89);
    if(!done){
     V offset=n*.493;
     for(float dz:{.513f,1.049f})if(dz<level)beam(a+offset+Z*dz,b+offset+Z*dz,.055,iron);
     if(level>1.04)quad(a+offset,b+offset,b+offset+Z*1.022,a+offset+Z*1.022,(36u<<24)|0xb09447,len(a-b)*11,11);
    }
    if(year>2016.306&&year<2017.6-.016*j){
     V o=n*.623;quad(a+o,b+o,b+o+Z*level,a+o+Z*level,Net|0x928b7f);
    }
   }
  }
  return;
 }
 if(year>=2017.63){
  for(size_t j=0;j<poly.size();j++){
   V a=poly[j],b=poly[(j+1)%poly.size()],d=b-a;
   if(len(d)<3)continue;
   int n=roundf(len(d)/3.71);
   for(int k=0;k<n;k++)beam(a+d*(float(k)/n),a+d*(float(k)/n)+Z*h,.58,0x6b6e75);
   for(int k=2;k<25;k++)beam(a+Z*(3.07*k),b+Z*(3.07*k),.657,0x73747c,.47);
  }
 }
 for(auto&f:plan(site))if(f.kind=='b'&&f.index==20){
  building(poly,h,f.n?f.n:3+int(hash01(20)*6),c);break;
 }
}
