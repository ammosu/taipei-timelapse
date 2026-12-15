#include "scene.h"
#include <fstream>
#include <map>
#include <ft2build.h>
#include FT_FREETYPE_H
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
// Direction plates use real typeset characters. Coalesce adjacent pixels
// into horizontal spans once for each character, using the local TC font.
static void wayfinding(Mesh &m,V p,V u,float size,wstring_view words){
 static map<wchar_t,vector<array<float,4>>> spans;
 for(size_t i=0;i<words.size();++i){
  auto ch=words[i];
  if(!spans.count(ch)){
   auto &glyph=spans[ch];
   FT_Library library;FT_Face face;
   if(FT_Init_FreeType(&library))return;
   if(!FT_New_Face(library,"/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc",3,&face)){
    FT_Set_Pixel_Sizes(face,0,32);
    if(!FT_Load_Char(face,ch,FT_LOAD_RENDER)){
     const auto &b=face->glyph->bitmap;
     for(unsigned j=0;j<b.rows;++j)for(unsigned x=0;x<b.width;){
      if(b.buffer[j*b.pitch+x]<88){++x;continue;}
      unsigned first=x++;while(x<b.width&&b.buffer[j*b.pitch+x]>=88)++x;
      glyph.push_back({(first+x-b.width*1.f)/64.f,(b.rows*.5f-j-.5f)/32.f,(x-first)/32.f,1.012f/32.f});
     }
    }
    FT_Done_Face(face);
   }
   FT_Done_FreeType(library);
  }
  V center=p+u*((float(i)-.5f*(words.size()-1))*size*1.18f);
  for(const auto &a:spans[ch])
   m.rect(center+(u*a[0]+Z*a[1])*size,u*(a[2]*size),Z*(a[3]*size),0xfaf8ea);
 }
}
void Scene::board(V p,V d,V thick,float h,Col color){
 float w=len(d);
 if(w<.02)return;
 V n=unit(thick);
 obox(p,d,thick,Z*h,Steel|0x46423f);
 wstring_view text=color==0xc63832?L"臺北大巨蛋":color==0x235f50?L"劍潭路":color==0x225657?L"施工中":color==0x246352?L"停車場":color==0x315851?L"出口":L"";
 for(float side:{1.f,-1.f}){
  V front=p+n*(side*(len(thick)*.5f+.022f));
  if(text.empty())rect(front,d*.994f,Z*(h*.958f),(37u<<24)|(color&0xffffff));
  else{
   V right=unit(cross(Z,n))*side;
   rect(front,d*.994f,Z*(h*.958f),color);
   float size=min(h*.684f,w/(text.size()*1.42f));
   wayfinding(*this,front+n*(side*.012f),right,size,text);
   for(float t:{-1.f,1.f})rect(front+n*(side*.009f)+Z*(t*h*.415f),d*.966f,Z*(h*.023f),0xebe8d8);
  }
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
  tri(center+top,a+top,b+top,(49u<<24)|tint(0x918e87,.758+.386*hash01(seed+791)));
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
 if(site&&floors>=4&&type!=17&&len(center)<468){
  // Only place new enclosures on usable roof space. Concave parcel
  // centroids can lie outside the roof, hence a winding / clearance test.
  bool inside=false;
  float radius=24.f;
  V edge=X;float longest=0;
  for(size_t i=0;i<points.size();i++){
   V a=points[i]-center,b=points[(i+1)%points.size()]-center,d=b-a;
   if((a.y>0)!=(b.y>0)&&a.x-d.x*a.y/d.y>0)inside=!inside;
   float length=len(d);if(length<.05)continue;
   radius=min(radius,len(a+d*sat(-dot(a,d)/dot(d,d))));
   if(length>longest){longest=length;edge=unit(d);}
  }
  if(inside&&radius>6.34){
   Rng roof{seed+451};
   V u=edge,v=cross(Z,u),a=center+top;
   Col lids[]={0x908b77,0x406973,0x4c697e,0x756760,0xbabbb0,0x865349};
   float rise=roof(2.6,4.62);
   if(floors<9){
    V p=a-v*(radius*.412);
    float x=radius*roof(.94,1.32),y=radius*.537;
    obox(p+Z*(rise*.5),u*x,v*y,Z*rise,Concrete|0x928675);
    rect(p+Z*(rise+.129f),u*(x+.432),v*(y+.442)+Z*.179,(50u<<24)|lids[seed%6],x,y);
    obox(p+v*(y*.508)+Z*(rise*.541),u*(x*.783),v*.213,Z*(rise*.27),Glass|0x28363b);
    for(int j=0;j<4;j++){
     V q=p+u*((j-1.5f)*x*.273)+v*(y*.527);
     beam(q,q+Z*rise,.094,0x635e56);
    }
   }else{
    V p=a-v*radius*.347;
    obox(p+Z*(rise*.5),u*(radius*1.3),v*(radius*.7),Z*rise,Concrete|0x847e75);
    for(int k=0;k<4;k++){
     V q=p+u*((k-1.5f)*radius*.27)+Z*rise;
     obox(q+Z*.51,u*(radius*.212),v*(radius*.436),Z*1.02,Steel|0x8d9192);
     for(float sign:{-1.f,1.f}){
      V base=q+Z*1.028+v*(radius*.108*sign);
      tube(base,base+Z*.11,radius*.086,0x424340,8,-1,true);
     }
    }
   }
   V q=a+v*(radius*.559)-u*(radius*.246);
   int count=min(4,int(radius*.231));
   for(int i=0;i<count;i++){
    V t=q+u*(i*2.1);
    tube(t,t+Z*2.79,.943,(52u<<24)|0xb3b4b2,9,-1,true);
    tube(t+Z*2.797,t+Z*3.09,.947,Metal|0x8c908d,9,.372,true);
   }
   if(seed%3==1){
    V foot=a+u*(radius*.574)+v*(radius*.341);
    beam(foot,foot+Z*6.19,.085,iron);
    for(int k=0;k<4;k++)beam(foot+Z*(4.79+k*.35)-v*.85,foot+Z*(4.79+k*.35)+v*.85,.047,iron);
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
// Cast iron grate and recessed inspection covers, in the pavement plane.
void Scene::drain(V p,V along){
 V x=unit(along),y=cross(Z,x);
 rect(p+Z*.004,x*.695,y*.4,Concrete|0x776d62);
 rect(p+Z*.006,x*.655,y*.368,0x323133);
 for(int j=-6;j<=6;j++)rect(p+Z*.008+x*(j*.05),x*.021,y*.36,0x766f62);
 for(int j=-1;j<=1;j++)rect(p+Z*.009+y*(j*.164),x*.657,y*.024,0x5e5a52);
}
void Scene::cover(V p,float radius){
 for(int j=0;j<3;j++){
  V a=p+Z*(j*.006f+.002f);
  tube(a,a+Z*.006,radius*(1-.071*j),j==0?0x625a4e:j==1?0x221f1e:0x494443,24,-1,true);
 }
 for(int j=-3;j<4;j++){
  float k=j*.191f;
  float w=radius*sqrtf(.56f-k*k);
  for(float sign:{1.f,-1.f}){
   V a=unit(V{.51f,sign}),v=cross(Z,a);
   rect(p+Z*.022+v*(radius*k),a*(w*2),v*.014,0x696159);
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
  if(!i||i==lanes)rect(p+d*.5,d,s*.124,(45u<<24)|0xd6d2bc);
  else for(float x=0;x<l-1;x+=7)rect(p+u*(x+1.23),u*2.46,s*.136,(45u<<24)|0xdbd9ce);
 }
}
void Scene::district(){
// A Taipei street block, in metres. Split the two sides of a service alley
// into independent lots. Reserve through streets between adjacent blocks.
// This outside ring is estimated, inland of the measured plan boundary.
 Scene& m=*this;int age=site?1980:clamp(int(year)/5*5,1945,1980);
 const int site=m.site;
 const float angle=site==0?-.251f:site==1?-.038f:.157f;
 const V u=dir(angle),v=cross(Z,u);
 constexpr Col roof=49u<<24,sheet=50u<<24,canopy=51u<<24;
 constexpr Col walls[]={0xa29986,0x8e8177,0xdbd7ce,0x8f5e51,0xd6baa2,0x9b9285,0xceccc3,0x999791,0xe3d5c1,0x92756c,0xa49889};
 constexpr Col caps[]={0xbab6a4,0x97736b,0x44837d,0x46617a,0x527998,0x919594,0x926b55,0x853e39,0x777b78,0x777068};
 // Corner offsets prevent every roof in a row from having the same edge.
 auto put=[&](V p,V along,V normal,float w,float d,float h,Col c,Col lid,int floors){
  V a=along*(w*.5f),b=normal*(d*.5f),top=Z*h;
  V pts[]={p-a-b,p+a-b,p+a+b,p-a+b};
  for(int j=0;j<4;j++){
   V x=pts[j],y=pts[(j+1)%4];
   int n=max(1,int(roundf(len(y-x)/3.12f)));
   m.quad(x,y,y+top,x+top,c,n,floors);
  }
  m.rect(p+top,along*w,normal*d,lid,w,d);
 };
 // Use dates in five-year bands for the distant post-war expansion.
 float growth=site?1.f:sat((age-1944)/35.f);
 for(int iy=-11;iy<23;iy++)for(int ix=-14;ix<=14;ix++){
  int index=(iy+22)*65+ix+25;
  Rng r{uint32_t(129172*index+site*781)};
  V p=u*(ix*84.f)+v*(iy*64.f);
  float radius=len(p);
  if(radius>1195||(!site&&radius<248))continue;
  if(site==1){
   if(p.x>299&&p.x<391&&p.y> -301&&p.y< -157)continue;
   if(p.x>-268&&p.x<339&&p.y>-330&&p.y<320)continue;
   if(p.y< -125&&p.x<337&&p.x>-390)continue;
  }
  if(site==2&&((p.x<208&&p.x>-255&&p.y>-278&&p.y<219)||(p.x>147&&p.y>37)))continue;
  if(!site&&p.y>-.41*p.x&&p.x>0&&p.x<490&&p.y<106)continue;
  if(p.y< -398&&p.x< -270)continue;
  if(!site&&r()>.23f+.77f*growth)continue;
  bool near=radius<(site==1?625.f:492.f);
  // A continuous road surface with the kerb, bike lane and lane paint
  // resolved by the surface shader rather than thousands of tiny quads.
  m.rect(p-Z*.051,u*84.01,v*64.01,(48u<<24)|0x514e50,84,64);
  bool square=r()>.833f;
  bool towers=r()>.819f && (site||age>1971);
  for(int row=0;row<2;row++){
   V normal=row?v:-v,along=row?u:-u;
   int count=near?(3+int(r(0,4))):2+int(r(0,2));
   if(towers)count=2;
   float x=-35.8f;
   for(int j=0;j<count;j++){
    float end=j==count-1?35.8f:mix(-35.8f,35.8f,(j+1.f)/count)+r(-3.4f,3.4f);
    float w=end-x-r(.116,1.29),d=r(15.8,21.4);
    float mid=(x+end)*.5f;x=end;
    V q=p+along*mid+normal*(23.33f-d*.5f+r(-.84,.42));
    V at=q;
    if((site==1&&abs(q.y+123+.038*q.x)<31)||(site==2&&q.x>62&&q.x<137))continue;
    if((square&&row==1&&j==0)||r()<.038){
     m.rect(q-Z*.038,along*w,normal*d,Grass|0x536135);
     if(near)for(int t=0;t<4;t++)m.ball(q+along*r(-w*.38f,w*.38f)+normal*r(-4,4)+Z*4,{4,3.61,4.9},canopy|0x354627,6,3,.46,index+t);
     continue;
    }
    int levels=towers?int(r(8,17)):int(r(4,8));
    if(!site)levels=max(2,int(levels*growth));
    if(site==2&&q.x>-50&&q.y>0)levels=min(levels,6);
    float h=levels*r(3.08,3.49)+r(.24,1.12);
    Col wall=walls[int(r(0,11))];
    int style=int(r(0,5));
    Col facade=style==4?Facade:((38u+style)<<24);
    if(towers&&r()>.68)facade=Curtain,wall=0x516470;
    Col roofTint=tint(r()>.293?0x88857b:0x536362,r(.72,1.19));
    put(q,along,normal,w,d,h,facade|wall,roof|roofTint,levels);
    if(!near)continue;
    // Rooftop stairwell, ribbed sheet-metal extensions and a spun
    // stainless tank. Dark skirts meet the weathered roof slab.
    at+=Z*h;
    float rw=w*r(.48,.93),rd=d*r(.22,.57),rise=r(2.16,3.52);
    V shed=at+normal*((d-rd)*r(-.456,.431))+along*((w-rw)*r(-.44,.44));
    if(!towers||r()>.45){
     Col c=caps[int(r(0,10))];
     put(shed,along,normal,rw,rd,rise,Concrete|tint(0xa4a095,r(.63,1.07)),sheet|c,1);
     if(r()>.54)m.rect(shed+Z*(rise+.131),along*(rw+.52),normal*(rd+.51)+Z*.226,sheet|c,rw,rd);
    }
    V core=at+normal*(-d*.327)+along*(w*.21);
    if(r()>.34)put(core,along,normal,min(w*.53f,4.32f),3.15f,rise+1,Concrete|0x858079,roof|0xafa99d,1);
    if(r()>.237){
     V foot=at+normal*(d*.351f)-along*(w*.272f);
     float rad=r(.72,1.14),z=r(1.74,2.92);
     m.tube(foot,foot+Z*z,rad,(52u<<24)|0xc4c6c3,7,-1,true);
     if(r()>.68)m.tube(foot+along*2.21f,foot+along*2.21f+Z*z,rad,(52u<<24)|0xb3b5b6,7,-1,true);
    }
    if(r()>.486f){
     V base=q+normal*(d*.5f+.46f);
     float span=min(13.f,w*.83f);
     for(int k=1;k<levels;k++){
      V a=base+Z*(k*h/levels);
      m.rect(a,along*span,normal*1.18,Concrete|0x9b9283);
      m.rect(a+normal*.57+Z*.43,along*span,Z*.823,Concrete|tint(wall,.934));
     }
    }
   }
   if(near)for(int j=-3;j<=3;j++){
    if(r()<.34)continue;
    V t=p+along*(j*10.7+r(-1.24,1.24))+normal*25.03;
    if(site==1&&abs(t.y+123+.038*t.x)<25)continue;
    if(site==2&&t.x>60&&t.x<142)continue;
    float h=r(4.68,9.64);
    m.beam(t,t+Z*(h*.79),.198,0x463f32);
    V a=t+Z*(h*.74);
    m.ball(a,{h*.44f,h*.351f,h*.38f},canopy|tint(0x395329,r(.72,1.24)),5,3,.537f,index+j);
   }
  }
 }
}

// The inset light wells, double-height attic and the narrow paired windows
// are specific to the apartment building on the west side of the market.
static void jiantanHomes(Scene& m,const vector<V>& poly){
 constexpr float level=3.63f,top=14*level;
 constexpr Col ivory=(53u<<24)|0xe3e0d2, brown=(53u<<24)|0x897361;
 V center=(poly[0]+poly[2])*.5;
 for(int i=0;i<4;i++){
  V a=poly[i],b=poly[(i+1)%4],d=b-a,u=unit(d),n=cross(Z,u);
  float half=len(d)*.5;
  V p=(a+b)*.5;
  auto P=[&](float x,float y,float z){return p+u*x+n*y+Z*z;};
  auto bay=[&](float x0,float x1,float recess,Col color){
   V l=P(x0,recess,0),r=P(x1,recess,0);
   int windows=max(2,int(roundf((x1-x0)/2.92f)));
   m.quad(l,r,r+Z*top,l+Z*top,color,windows,14);
   for(float x:{x0+.21f,x1-.21f})
    m.obox(P(x,recess+.14,top*.5),u*.44,n*.317,Z*top,ivory);
  };
  float well=i%2?3.73f:5.15f;
  bay(-half,-well,0,(54u<<24)|0xeeeae2);
  bay(well,half,0,(54u<<24)|0xeeeae2);
  bay(-well,well,-4.4,(41u<<24)|0x756558);
  for(float side:{-1.f,1.f}){
   m.obox(P(well*side,-2.2,top*.5),u*.22,n*4.49,Z*top,tint(ivory,.79));
   m.obox(P((well+.732)*side,.23,top*.5),u*.512,n*.83,Z*top,ivory);
   m.obox(P((half-.678)*side,.116,top*.5),u*.527,n*.42,Z*top,ivory);
  }
  for(int j=1;j<=14;j++){
   float z=j*level;
   if(j>=11){
    m.obox(P(0,-2.08,z),d+n*.001,n*5.16,Z*.419,ivory);
    if(j==11)m.obox(P(0,0,z-.386),d,n*.97,Z*.58,tint(ivory,.81));
    if(j<14){
     m.rect(P(0,-.27,z+level*.5),u*well*2,Z*level,Curtain|0x42525a,6,1);
     for(int l=-3;l<=3;l++)m.obox(P(well*l/3,.061,z+level*.5),u*.319,n*.73,Z*level,j==13?brown:ivory);
    }
   }else{
    m.obox(P(0,-3.7,z),u*(well*2),n*1.56,Z*.22,ivory);
    m.rect(P(0,-2.89,z+.472),u*well*2,Z*.854,Glass|0x3c4445);
    m.obox(P(0,-2.88,z+1),u*well*2,n*.071,Z*.094,iron);
   }
   if(j==13){
    for(float side:{-1.f,1.f}){
     float w=half-well;
     m.obox(P((half+well)*.5f*side,.47,z+level*.51),u*w,n*.53,Z*level,brown);
     for(int k=0;k<4;k++){
      V q=P((well+w*(k+.5)/4)*side,.764,z+level*.51);
      m.rect(q,u*(w*.135),Z*2.94,Glass|0x383737);
     }
    }
   }
   if(i>1||j>=12)continue;
   float edge=half-1.07;
   for(float s:{-1.f,1.f}){
    V q=P(s*edge,.482,z+.619);
    if(hash01(i*461+j*7+int(s))>.47){
     m.obox(q,u*.968,n*.723,Z*.682,Concrete|0xccc8c2);
     m.rect(q+n*.382,u*.67,Z*.616,(42u<<24)|0x57534d);
    }
    m.obox(P(s*edge,.43,z),u*2.1,n*.95,Z*.196,ivory);
    m.obox(P(s*edge,.926,z+.9),u*2.1,n*.09,Z*.113,iron);
   }
  }
  m.tri(center+Z*top,a+Z*top,b+Z*top,(49u<<24)|0x928e86);
  m.obox(P(0,.064,top+.594),d,n*.61,Z*1.16,ivory);
  for(int j:{-1,1})m.obox(P(j*(half-2),-.31,top+1.426),u*.31,n*.81,Z*3.21,brown);
 }
 m.obox(center+Z*(top+1.38),V{16,2.609},V{-3.5,21.7},Z*2.76,ivory);
 for(int i=-2;i<3;i++)m.tube(center+X*(i*2.98)+Z*(top+2.72),center+X*(i*2.98)+Z*(top+4.94),1.12,(52u<<24)|0xb1b3ae,10,-1,true);
}

void Scene::context(){
 local();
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
    int lanes=(!site&&(i==59||i==10))?2:f.n;
    street(p,q,lanes?lanes*3.25f+1.1f:6.6f,max(1,lanes),year>1962.6+hash01(i)*9.4);
   }continue;
  }
  if(f.kind!='b')continue;
  int levels=f.n?f.n:3+int(hash01(i)*6);
  float h=levels*3.42;Col c=Facade|tint(0xc4b6a7,.71+.35*hash01(i*375));
  if(site==2){
   if(i==10||i==5||i==3)continue;
   if(i==4){jiantanHomes(*this,poly);continue;}
   if(i==17||i==18||i==39||i==40){
    levels=i==40?5:i==17?4:i==18?3:2;h=3.54*levels;
    c=i==40?(41u<<24)|0xbdb5a4:i==17?(39u<<24)|0xe9dfcd:Facade|0xbbac9a;
   }
   if(i==26){h=30;levels=8;c=(54u<<24)|0xc5ad91;}
   if(i==25){
    block({-143.7,50.7},23.1,28.7,65.36,Curtain|0x48555c);
    for(int j=0;j<18;j++)box({-143.7,50.7,3.84f*j},{24,29.56,.611},Concrete|0xc9c5ba);
    box({-143.7,49.31,67.63},{17.82,20.55,4.88},Steel|0x635952);
    continue;
   }
   if(i==2){levels=4;h=14.7;}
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
    h=36.65;levels=10;c=(39u<<24)|0xcaba97;
    constexpr Col tile=(53u<<24)|0xc7b694;
    // Follow the shallow curve of the old corner block. Continuous solid
    // parapets are interrupted by enclosed loggias, cages and condenser bays.
    for(int j=0;j<14;j++){
     V a=poly[j],b=poly[j+1],u=unit(b-a),s=cross(Z,u);
     float w=len(b-a);
     if(w<.51)continue;
     bool front=j>=5&&j<13;
     float depth=front?1.073:.53;
     auto P=[&](float z,float d){return (a+b)*.5+Z*z+s*d;};
     for(int k=1;k<=10;k++){
      float z=h*k/10.f;
      uint32_t seed=566*k+159*j;
      float r=hash01(seed);
      Col paint=tint(tile,.885+.212*hash01(k*393)+.051*r);
      obox(P(z,.5*depth),u*(w+.11),s*(depth+.14),Z*.218,paint);
      obox(P(z-.143,depth),u*(w+.128),s*.16,Z*.128,tint(paint,.71));
      if(k==10)continue;
      float rail=k==1?.61f:k==6?.852f:1.245f;
      obox(P(z+.5*rail,depth),u*(w+.143),s*.193,Z*rail,paint);
      obox(P(z+rail,depth),u*(w+.129),s*.236,Z*.069,0x777164);
      if(front&&r>.52&&year>1976){
       rect(P(z+2.317,depth-.094),u*w,Z*2.206,r>.76?Glass|0x766f60:Glass|0x465257);
       for(int l=-2;l<=2;l++)obox(P(z+2.332,depth-.063)+u*(w*l*.25),u*.059,s*.091,Z*2.27,0xbdbbad);
       obox(P(z+2.926,depth-.013),u*w,s*.099,Z*.067,0xbebcaf);
      }
      if(year>1976&&r<.221){
       V p=P(z+rail+.352,depth+.216);
       obox(p,u*.963,s*.509,Z*.674,0xc6bcab);
       rect(p+s*.262+u*.095,u*.577,Z*.557,(42u<<24)|0x53544b);
       obox(p-Z*.364,u*1.06,s*.686,Z*.065,iron);
      }
     }
     if(j%3==2||j==13)obox(a+s*(depth*.73)+Z*(h*.5),u*.29,s*(depth*.64),Z*h,tint(tile,.822));
     obox(P(3.242,.866),u*(w+.227),s*2.038,Z*.29,tint(tile,.93));
     obox(a+s*1.637+Z*1.64,u*.276,s*.372,Z*3.275,tint(tile,.79));
     rect(P(1.458,.134),u*w,Z*2.861,Glass|0x191f1e);
     for(float f:{-.39f,.15f})obox(P(1.443,.168)+u*(w*f),u*.064,s*.098,Z*2.9,iron);
     Col shade[]={0x8f382e,0x45535b,0x654138,0xf1d1b7,0x34423e};
     board(P(3.393,1.93),u*(w+.064),s*.179,.891,shade[(j/2)%5]);
     obox(P(2.77,1.448),u*(w+.048),s*1.124-Z*.375,Z*.098,shade[(j/2)%5]);
    }
    obox({-25.4,-36.85,37.701},V{11.8,-8.5},V{2.22,3.08},Z*2.12,Steel|0x623f36);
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
  // Loom of buildings beyond the Zhongxiao alignment, stepping down
  // to the low railway frontage. Leave the approach to the gate open.
  for(int j=0;j<10;j++){
   V p=V{204,-31}+V{24,-6.27}*j;
   float h=24.f+hash01(j+815)*45.f;
   block(p,22.2,25,h,j%3?Facade|0x978e89:Curtain|0x354657);
   box(p+Z*(h+1.71),{12,13,3.42},Steel|0x6b7173);
  }
  for(int i=0;i<16;i++){
   V a{58.f+5.8f*i,31.4f-1.44f*i,.03};
   if(i%2==0)tree(a,7.283+hash01(i)*3.5,5520+i);
  }
  block({190,-82},34,35,74,Curtain|0x315769);
  box({190,-82,75.5},{32,33,2.96},Concrete|0xbac2c2);
  box({190,-82,78.15},{22,22,2.38},Glass|0x788d99);
  for(int i=0;i<21;i++)box({190,-82,3.65f*i},{34.43,35.41,1.23},Concrete|0xd2caca);
  block({-98,-60},27,23,42,Facade|0x8e8374);
  block({-58,-108},27,31,33,Facade|0xb49282);
  block({-78,-118},28,22,46,Facade|0x867f76);
  for(int j=0;j<17;j++){
   V p{-7.4f-j*1.06f,-82.1f-j*6.71f,4.42};
   box(p,{1.03,2.61,5.64},j%4==0?0xae5441:j%4==1?0x376373:j%4==2?0xdeae6a:0xa06560);
  }
  block({250,-92},40,39,114,Curtain|0x354150);
  for(int i=0;i<32;i++)box({250,-92,3.66f*i},{40.71,39.65,1.01},Concrete|0xb6b8bb);
  for(float t:{-1.f,1.f}){
   box({250+19.926f*t,-92,62},{1.32,10.4,124},Glass|0x152439);
   box({250,-92+19.73f*t,62},{10.4,1.362,124},Glass|0x152439);
  }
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
 Col c=year<2017.63?Net|0x9b9181:Curtain|0x161b25;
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
   int n=max(1,int(roundf(len(d)/3.38)));
   V out=unit(cross(Z,d));
   if(dot(out,a-V{-61,-44})<0)out=-out;
   for(int k=0;k<=n;k++){
    V p=a+d*(float(k)/n)+out*.376;
    obox(p+Z*(h*.5),unit(d)*.58,out*.886,Z*h,Concrete|0x55565d);
   }
   for(int k=1;k<=26;k++){
    V level=Z*(h*k/26);
    obox((a+b)*.5+level+out*.347,d,out*.794,Z*.652,Concrete|0x55555b);
    rect((a+b)*.5+level+out*.756+Z*.282,d,Z*.069,0x82848b);
   }


  }
 }
 for(auto&f:plan(site))if(f.kind=='b'&&f.index==20){
  building(poly,h,f.n?f.n:3+int(hash01(20)*6),c);break;
 }
}
