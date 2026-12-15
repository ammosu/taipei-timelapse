#include "scene.h"

void Scene::car(V p,float angle,Col paint,int type){
 if(year<1930)return;
 uint32_t seed=uint32_t(int(p.x*181)+int(p.y*1453))+41521u*(site+1);
 V a=dir(angle),b=cross(Z,a);
 // Keep known foreground vehicles. Background traffic turns over by period.
 uint32_t era=year<1978?0:year<1998?1:year<2011?2:year<2013.5?3:
   year<2014.9?4:year<2016.1?5:year<2017.7?6:year<2019.2?7:year<2021.1?8:9;
 seed+=era*24161u;
 bool far=len(pos(p)-camera(0).p)>32;
 if(far && type==0 && year>=1978){
  const Col colors[]={0x21262f,0x8b9197,0x333d45,0x922e2a,0xd9d4cb,0xb5b8b4,0xf3b123,0x294259,0xdfdeda,0x171b24,0xefefed};
  paint=colors[seed%11];p+=a*(hash01(seed)*3.12f-1.56f);
  if((seed%31)==2&&year>=1995)type=2;
 }
 if(!site&&p.z>7)p.z-=.028f;
 // Soft contact beneath the chassis, independent of the sun.
 if(year>=1977&&p.z<9.1){
  float l=type==1?11.51f:type==2?1.93f:5.33f;
  float w=type==1?3.02f:type==2?.847f:2.35f;
  rect(p+Z*.006,a*l,b*w,(30u<<24)|(road&0xffffff));
 }
 auto P=[&](float x,float y,float z){return p+a*x+b*y+Z*z;};
 auto B=[&](float x,float y,float z,float l,float w,float h,Col c){obox(P(x,y,z),a*l,b*w,Z*h,c);};
 auto wheel=[&](float x,float y,float r){
  float s=y>0?1:-1;
  int steps=far?12:24;
  tube(P(x,y-.156f*s,r),P(x,y+.024f*s,r),r,0x202126,steps,-1,true);
  tube(P(x,y+.024f*s,r),P(x,y+.052f*s,r),r,0x232326,steps,.907f*r,true);
  tube(P(x,y+.052f*s,r),P(x,y+.058f*s,r),r*.639f,0x313237,steps,-1,true);
  if(len(pos(p)-camera(0).p)<39&&type!=2){
   float side=y+.06f*s;
   tube(P(x,y+.053f*s,r),P(x,y+.056f*s,r),r*.782,0x2d2d2d,steps,r*.714,true);
   for(int k=0;k<16;k++){
    auto pt=[&](float R,int i){return P(x+R*cosf(tau*i/16),side,r+R*sinf(tau*i/16));};
    quad(pt(.584*r,k),pt(.651*r,k),pt(.651*r,k+1),pt(.584*r,k+1),Metal|0x8f9395);
   }
  }
  tube(P(x,y+.06f*s,r),P(x,y+.074f*s,r),r*.24f,Metal|0x929294,9,-1,true);
 };
 constexpr Col dark=0x181b20;
 if(year<1977){
  // Rounded mudguards, high radiator, steel bumpers and separate running boards.
  bool saloon=year>=1956.8&&seed%3!=0;
  float tire=saloon?.325f:.363f;
  Col body=(29u<<24)|(saloon?(seed%2?0x6a7d77:0x7b5243):0x282c2c);
  Col plating=Metal|0xaba69d;
  B(0,0,.435,4.397,1.489,.323,body);
  B(-.482,0,.826,2.781,1.604,.658,body);
  B(1.32,0,.835,1.482,1.142,.677,body);
  B(-.494,0,1.333,2.53,1.427,.659,Glass|0x242628);
  B(-.536,0,1.657,2.604,1.47,.121,body);
  B(2.079,0,.843,.092,.977,.634,dark);
  for(int j=-7;j<=7;j++)B(2.139,j*.057,.828,.024,.023,.563,plating);
  for(float s:{-1.f,1.f}){
   B(.0,s*.814,.363,2.86,.234,.096,dark);
   B(-.521,s*.737,1.347,.109,.067,.599,body);
   B(-1.66,s*.737,1.347,.182,.067,.599,body);
   B(.729,s*.737,1.347,.112,.067,.599,body);
   B(-.41,s*.774,1.108,2.55,.055,.047,plating);
   for(float x:{-1.379f,1.333f}){
    wheel(x,s*.821,tire);
    for(int j=0;j<12;j++){
     auto arc=[&](int k){return P(x+.509f*cosf(k*pi/12),s*.822,tire+.486f*sinf(k*pi/12));};
     auto off=b*.167f;
     quad(arc(j)+off,arc(j)-off,arc(j+1)-off,arc(j+1)+off,body);
    }
   }
   tube(P(1.854,s*.654,.895),P(2.13,s*.654,.895),.154,plating,10,.143,true);
   tube(P(2.13,s*.654,.895),P(2.142,s*.654,.895),.118,0xf4e6c6,10,-1,true);
   B(2.227*s,0,.407,.115,1.891,.136,plating);
  }
  return;
 }
 if(type==1){
  // Low-floor city bus, rolled roof shoulders, inset engine cover, glazed doors.
  Col whiteShell=(29u<<24)|0xe1e0d9;
  Col stripe=(29u<<24)|(paint&0xffffff);
  auto ring=[&](int i,float s,float z,float in){
   float x=i<5?5.28f-in:-5.27f+in;
   float y=1.262f-in;
   int k=i<5?i:9-i;
   float a=k==0?0:k==1?.942:k==2?1.142:k==3?1.219:1.262;
   float q=k<2?0:k==2?.042:k==3?.11:.25;
   float lean=i<5?max(0.f,z-1.151f)*.151f:0;
   return P(x+(i<5?-q-lean:q),s*y*(a/1.262f),z);
  };
  float z[]={.285,.36,.485,1.156,1.332,2.615,2.86,2.962,3.023,3.067};
  float inset[]={.12,.039,0,0,.018,.01,.023,.049,.127,.213};
  Col body[]={dark,whiteShell,stripe,whiteShell,(43u<<24)|0x1a2428,0x22232b,whiteShell,whiteShell,whiteShell};
  for(float s:{1.f,-1.f})for(int i=0;i<9;i++)for(int j=0;j<9;j++){
   auto point=[&](int a,int b){return ring(a,s,z[b],inset[b]);};
   Col c=body[j];
   if(i>4&&j==4)c=whiteShell;
   if(i!=4&&j==4&&i<=2)c=Glass|0x192425;
   if((i==3||i==5)&&j>=4&&j<=5)c=whiteShell;
   if(i==4&&j<=3)c=0x243348;
   quad(point(i,j),point(i+1,j),point(i+1,j+1),point(i,j+1),c);
  }
  B(-.089,0,3.052,9.73,2.12,.057,whiteShell);
  B(-.84,0,3.159,5.48,1.8,.185,Concrete|0xaaa9a1);
  B(0,0,.276,9.822,2.362,.102,0x15161b);
  for(int k=0;k<7;k++)B(-2.44+k*.52,0,3.245,.098,1.66,.046,iron);
  for(float s:{-1.f,1.f}){
   for(int i=0;i<9;i++){
    float x=-4.91f+1.218f*i;
    B(x,s*1.255,2.064,.08,.036,1.648,dark);
    B(x+.609f,s*1.26,2.296,1.218,.024,.029,0x27292a);
    B(x+.609f,s*1.257,2.671,1.21,.028,.053,0x374043);
    B(x+.609f,s*1.266,1.329,1.217,.031,.065,0x16191e);
   }
   B(-.087,s*1.273,1.21,9.84,.033,.118,whiteShell);
   B(.013,s*1.29,.793,5.65,.022,.723,0x344d64);
   for(int j=0;j<8;j++){
    Col ad[]={0x583859,0x6d6684,0x55889e,0xb6baa8,0xb77146,0x714547,0x957872,0x546f8a};
    B(-2.397+j*.68,s*1.313,.787,.657,.024,.615,ad[j]);
    float cx=-2.397f+j*.68f;
    tube(P(cx,1.326*s,.917),P(cx,1.342*s,.917),.135,tint(ad[(j+3)%8],1.24),12,-1,true);
    B(cx,s*1.347,.917,.243,.009,.039,0xddd3b3);
    for(int k=0;k<4;k++){
     B(-2.412+j*.68,s*1.331,.573+k*.063,.26+.263*hash01(j+25*k),.012,.022,0xc1bfb0);
    }
   }
   B(s*5.256,0,.408,.077,2.165,.181,whiteShell);
   if(s<0){
    B(-5.263,0,1.714,.041,2.149,.807,stripe);
    B(-5.29,0,2.472,.041,1.987,.684,Glass|0x151c21);
    B(-5.319,0,2.619,.044,1.564,.338,0x15141a);
    for(int i=0;i<3;i++){
     V q=P(-5.345,-.23+i*.23,2.624);
     for(float z:{-1.f,1.f})beam(q,q-b*.093+Z*(z*.08),.038,0xee9731);
    }
    B(-5.284,0,1.179,.035,1.756,.847,whiteShell);
    for(float side:{-1.f,1.f}){
     B(-5.315,side*.585,.956,.034,.433,.53,0x373939);
     for(int j=0;j<7;j++)B(-5.341,side*.585,.756+j*.065,.015,.438,.023,0xaaaaa6);
    }
    B(-5.347,0,1.268,.041,.494,.177,0xb4aba2);
    B(-5.31,0,.647,.037,.992,.123,whiteShell);
    for(float side:{-1.f,1.f}){
     B(-5.292,side*.953,1.748,.044,.073,.679,0x393d41);
     B(-5.298,side*.868,1.736,.035,.022,.57,whiteShell);
     B(-5.297,side*.733,1.902,.03,.168,.049,0xffc25c);
     B(-5.307,side*.839,1.116,.026,.027,.892,0x575b58);
     B(-5.327,side*.545,.355,.037,.43,.042,0x8c1e17);
     B(-5.312,side*.524,1.443,.033,.193,.042,0x62615b);
     for(int k=0;k<7;k++)B(-4.41,side*1.281,.648+k*.056,.829,.037,.033,0x3c4547);
    }
    B(-5.303,0,2.047,.021,1.973,.059,0xd9d8d3);
    B(-5.301,0,1.643,.024,1.754,.031,0x953e22);
    B(-5.329,0,1.437,.016,.239,.046,Metal|0x4c5457);
    B(-5.33,0,.534,.021,1.694,.036,0x554e4b);
    B(-5.328,0,.769,.047,.391,.143,0x55585a);
    for(int k=0;k<5;k++)B(-5.362,0,.725+k*.024,.021,.293,.007,0x26282b);
    for(float x:{.662f,4.28f}){
     B(x,s*1.314,1.513,1.176,.034,2.35,dark);
     for(float j:{-1.f,1.f})B(x+.283*j,s*1.355,1.527,.48,.028,2.06,Glass|0x232d31);
    }
   }else{
    B(5.036,0,2.623,.04,1.915,.278,0x1b2125);
    for(int i=0;i<3;i++){
     V q=P(5.072,-.23+i*.23,2.624);
     for(float z:{-1.f,1.f})beam(q,q+b*.093+Z*(z*.08),.038,0xee9731);
    }
    for(int i=0;i<4;i++)B(5.292,0,.707+i*.089,.022,1.41,.032,0x26292b);
    for(float j:{-1.f,1.f}){
     beam(P(5.271,j*.814,1.39),P(5.181,j*.113,1.88),.038,dark);
     beam(P(5.18,j*.462,1.69),P(5.258,j*.019,1.495),.024,dark);
    }
   }
   for(float k:{-1.f,1.f}){
    B(s*5.268,k*1.028,.871,.083,.219,s<0?.717:.482,dark);
    for(int j=0;j<3;j++)B(s*5.317,k*1.029,.697+.172*j,.036,.162,.135,j==1?0xe98e32:s<0?0xac201b:0xffedcf);
   }
   B(5.19,s*1.473,2.112,.136,.173,.385,dark);
   beam(P(4.782,s*1.232,2.632),P(5.168,s*1.46,2.365),.051,dark);
   for(float x:{-3.271f,3.038f}){
    for(int k=0;k<15;k++){
     auto arc=[&](int j){return P(x+.605f*cosf(pi*j/15),s*1.31,.502f+.605f*sinf(pi*j/15));};
     tri(P(x,s*1.303,.377),arc(k),arc(k+1),dark);
     beam(arc(k),arc(k+1),.052,whiteShell);
    }
    wheel(x,1.312f*s,.512);
    tube(P(x,s*1.38,.51),P(x,s*1.396,.51),.271,Steel|0x8e9192,16,-1,true);
    for(int j=0;j<9;j++){
     float r=.187f,t=tau*j/9;
     V p=P(x+r*cosf(t),s*1.401,.51+r*sinf(t));
     tube(p,p+b*(s*.015),.036,0x222326,7,-1,true);
    }
   }
  }
  return;
 }
 if(type==2){
  Col shell=(29u<<24)|(paint&0xffffff);
  Col cloth[]={0x303947,0x84767b,0x5b5975,0x354954,0x893431,0xdbcab4,0x999a97,0x20212b};
  Col helmets[]={0x25282c,0xecdfd0,0x525e70,0x872828,0xebe7da,0xd4ac5c,0x2a353f,0xb0ad9f};
  Col jacket=cloth[int(8*hash01(seed))],helmet=(29u<<24)|helmets[int(8*hash01(seed+7493))];
  auto pod=[&](V center,V size,Col c){
   V old=origin,xx=ex,yy=ey;
   origin=pos(center);ex=xx*a.x+yy*a.y;ey=cross(Z,ex);
   ball({},size,c,11,6);
   origin=old;ex=xx;ey=yy;
  };
  for(float s:{-1.f,1.f}){
   tube(P(s*.613,-.065,.252),P(s*.613,.065,.252),.252,dark,16,-1,true);
   tube(P(s*.613,-.069,.252),P(s*.613,.069,.252),.163,iron,13,-1,true);
   tube(P(s*.613,-.078,.252),P(s*.613,.078,.252),.111,0x464646,11,-1,true);
   tube(P(.616,s*.089,.26),P(.459,s*.089,.782),.032,iron,6);
  }
  pod(P(-.316,0,.541),{.512,.251,.228},shell);
  pod(P(-.268,0,.731),{.471,.242,.103},dark);
  pod(P(-.484,0,.346),{.362,.167,.122},0x444447);
  B(-.789,0,.598,.086,.314,.113,0xb82916);
  B(-.792,0,.415,.046,.262,.148,0xbeb9ac);
  B(.116,0,.228,.611,.361,.091,dark);
  pod(P(.416,0,.58),{.175,.249,.391},shell);
  pod(P(.618,0,.459),{.249,.106,.079},shell);
  pod(P(.511,0,.977),{.181,.258,.139},shell);
  pod(P(.658,0,.984),{.058,.156,.082},0xf9eed6);
  tube(P(.433,-.359,.963),P(.433,.359,.963),.032,dark,8);
  pod(P(-.111,0,1.132),{.196,.238,.386},jacket);
  tube(P(-.101,0,1.215),P(-.037,0,1.524),.124,jacket,9,.097);
  if(seed%3==2)pod(P(-.26,0,1.124),{.121,.215,.271},0x253038);
  float lean=.111f*hash01(seed+931)-.044f;
  pod(P(-.016+lean,0,1.644),{.157,.153,.184},helmet);
  if(!far){
   pod(P(-.024+lean,0,1.564),{.149,.157,.091},0x292626);
   for(int k:{-1,1})tube(P(.03+lean,k*.144,1.647),P(.03+lean,k*.162,1.647),.032,0x373338,8,-1,true);
   B(-.796,0,.414,.049,.282,.169,0x77726a);
   B(-.823,0,.414,.015,.26,.129,0xd7d3c7);
  }
  pod(P(.059+lean,0,1.608),{.137,.149,.114},(31u<<24)|0x232632);
  for(float s:{-1.f,1.f}){
   tube(P(-.09,s*.188,1.33),P(.132,s*.281,1.088),.085,jacket,7,.072);
   tube(P(.13,s*.281,1.088),P(.438,s*.29,.966),.074,jacket,7,.051);
   pod(P(.439,s*.287,.964),{.066,.054,.049},dark);
   tube(P(.497,s*.255,1),P(.461,s*.395,1.211),.011,dark,5);
   pod(P(.461,s*.395,1.211),{.032,.083,.055},dark);
   tube(P(-.186,s*.166,.837),P(.209,s*.201,.591),.111,dark,7,.089);
   tube(P(.209,s*.201,.6),P(.104,s*.184,.278),.084,dark,7,.057);
   pod(P(.169,s*.187,.282),{.139,.069,.054},0x30302f);
   B(.571,s*.174,.759,.055,.055,.138,0xff9831);
  }
  return;
 }
 // Cross sections from rocker to roof, sampled around the corners of each
 // panel.  Body shell, pillars, windscreen and side glass share their edges.
 bool detail=len(pos(p)-camera(0).p)<87;
 bool taxi=(paint&0xffffff)==0xf4ac22;
 bool vintage=year<1991;
 float choice=hash01(seed+7031);
 bool van=!vintage&&!taxi&&(type==4||(type==0&&choice<.101f));
 bool suv=!vintage&&!van&&(type==3||(type==0&&choice<.371f&&!taxi));
 bool coupe=!van&&!suv&&choice>.835f&&!taxi&&!vintage;
 float w=van?.961f:suv?.953f:coupe?.946f:.906f;
 float f=van?2.407f:suv?2.289f:2.344f;
 float back=van?-2.475f:suv?-2.213f:-2.343f;
 float hip=van?.969f:suv?.957f:vintage?.915f:.872f;
 float roof=van?1.742f:suv?1.604f:vintage?1.462f:coupe?1.334f:1.421f;
 float rr=van?.354f:suv?.358f:.328f;
 float dx=van?1.516f:suv?1.392f:1.414f;
 float hood=van?1.698f:suv?1.28f:vintage?1.227f:1.282f;
 float trunk=van?back+.044f:suv?back+.143f:coupe?-1.797f:-1.571f;
 float brow=van?.597f:suv?.432f:vintage?.73f:.288f;
 float rear=van?back+.322f:suv?back+.59f:coupe?-.891f:-.876f;
 constexpr Col chrome=Metal|0xbec3c4,trim=0x17191c;
 Col enamel=(paint&0xffffff)|(29u<<24);
 Col rubber=0x191c20,window=(31u<<24)|0x0c1921;
 if(vintage){enamel=(29u<<24)|(paint&0xffffff);window=Glass|0x263440;}
 struct Band{float z,front,rear,width,round;};
 Band ring[]={
  {.155f,f-.166f,back+.155f,w*.878f,.253f},
  {.216f,f-.055f,back+.054f,w*.955f,.284f},
  {.336f,f,back,w*.988f,.322f},
  {hip*.674f,f-.019f,back+.024f,w,.326f},
  {hip*.776f,f-.095f,back+.047f,w*1.005f,.34f},
  {hip*.856f,f-.317f,back+.107f,w*.985f,.236f},
  {hip,hood,trunk,w*.965f,.179f},
  {mix(hip,roof,.455f),mix(hood,brow,.46f),mix(trunk,rear,.42f),w*(van?.965f:.898f),.131f},
  {roof-.119f,brow+.104f,rear-.132f,w*(van?.917f:.814f),.124f},
  {roof-.056f,brow,rear,w*(van?.852f:.744f),.162f},
  {roof-.014f,brow-.178f,rear+.147f,w*(van?.72f:.623f),.111f}
 };
 if(van||suv){ring[5].rear=back+.049;ring[5].front+=.194f;}
 auto surf=[&](int j,int i,float s){
  auto [z,x,r,y,c]=ring[j];
  float U,Vv;float bow=j>=6?.082f:.061f;
  switch(i){
   case 0: U=x;Vv=0;break;
   case 1: U=x-.018f;Vv=y*.46f;break;
   case 2: U=x-bow;Vv=y*.81f;break;
   case 3: U=x-c*.567f;Vv=y*.944f;break;
   case 4: U=x-c;Vv=y*.991f;break;
   case 5: U=mix(x,r,.367f);Vv=y;break;
   case 6: U=mix(x,r,.673f);Vv=y*.998f;break;
   case 7: U=r+c;Vv=y*.987f;break;
   case 8: U=r+c*.51f;Vv=y*.946f;break;
   case 9: U=r+bow;Vv=y*.807f;break;
   case 10: U=r+.019f;Vv=y*.454f;break;
   default: U=r;Vv=0;
  }
  if(j==5||j==6||j>=8)z+=(j>=8?.082f:.056f)*(1.-Vv*Vv/(y*y));
  if(j==6)z+=clamp(-U*.056f,-.065f,.087f);
  if(j==7)z+=.021f*(1.-Vv*Vv/(y*y));
  if(j<=6&&i<=3)U-=.068f*Vv*Vv/(y*y);
  if(j==6&&i>=4&&i<=7)z+=.042f;
  if(j>=8&&i<5)U-=.093f*Vv*Vv/(y*y);
  if(j>=8&&i>6)U+=.095f*Vv*Vv/(y*y);
  if(j==5&&i>=7&&!suv&&!van)z+=.075;
  return P(U,s*Vv,z);
 };
 auto norm=[&](int j,int i,float s){
  V left=surf(j,i?i-1:1,i?s:-s),right=surf(j,i<11?i+1:10,i<11?s:-s);
  V up=surf(min(10,j+1),i,s)-surf(max(0,j-1),i,s);
  return unit(cross(right-left,up))*s;
 };
 B(0,0,.228f,(f-back)*.913f,1.694f,.136,trim);
 for(float s:{1.f,-1.f}){
  V normalRow[11][12];
  for(int j=0;j<=10;j++)for(int i=0;i<=11;i++)normalRow[j][i]=norm(j,i,s);
  for(int j=0;j<10;j++)for(int i=0;i<11;i++){
   Col c=j==0?trim:enamel;
   if(j==6||j==7){
    if(i<3||(i>=4&&i<7)||i>=9)c=window;
    if(i==3||i==7||i==8)c=(van||suv)?trim:enamel;
    if(i==3&&(van||suv))c=window;
   }
   if(j==1&&i>=4&&i<7&&suv)c=trim;
   V aa=surf(j,i,s),bb=surf(j,i+1,s),cc=surf(j+1,i+1,s),dd=surf(j+1,i,s);
   V n1=normalRow[j][i],n2=normalRow[j][i+1],n3=normalRow[j+1][i+1],n4=normalRow[j+1][i];
   if(j==6||j==7){
    V nn=unit(cross(bb-aa,dd-aa))*s;
    n1=unit(nn*1.21+n1);n2=unit(nn*1.21+n2);n3=unit(nn*1.21+n3);n4=unit(nn*1.21+n4);
   }
   if(c==window&&!vintage){
    float x0=i<3?i/3.f:i>=9?(11-i)*.5f:2.f*(i-4)/3.f-1.f;
    float x1=i<3?(i+1)/3.f:i>=9?(10-i)*.5f:2.f*(i-3)/3.f-1.f;
    face(aa,bb,cc,dd,c,n1,n2,n3,n4,(x1-x0)*.5f*s,.5f,.5f+x0*.5f*s,(j-6)*.5f);
   }else face(aa,bb,cc,dd,c,n1,n2,n3,n4);
  }
  for(int i=0;i<11;i++)tri(P(-.11,0,roof+.078),surf(10,i,s),surf(10,i+1,s),enamel);
  // Black wheel wells with painted lips and turned alloy rims.
  for(float x:{dx,-dx}){
   float lip=rr+.057f;
   int n=detail?16:8;
   for(int j=0;j<n;j++){
    auto arc=[&](int k,float R,float y){float t=-.34+(pi+.68)*k/n;return P(x+cosf(t)*R,s*y,rr+sinf(t)*R);};
    V a=arc(j,lip,w+.012),b=arc(j+1,lip,w+.012);
    tri(a,b,P(x,s*(w+.013),rr-.119),rubber);
    if(detail)quad(a,b,arc(j+1,lip+.021,w+.015),arc(j,lip+.021,w+.015),suv?trim:enamel);
   }
   wheel(x,s*(w-.019f),rr);
   if(detail){
    for(int k=0;k<7;k++){
     float t=tau*k/7;
     V q=P(x,s*(w+.061),rr),dir1=a*cosf(t)+Z*sinf(t),dir2=cross(b,dir1);
     quad(q+dir1*.047-dir2*.012,q+dir1*.047+dir2*.012,q+dir1*(rr*.56)+dir2*.028,q+dir1*(rr*.56)-dir2*.028,chrome);
    }
   }
  }
  auto sill=[&](int j,float t){return mix(surf(j,4,s),surf(j,7,s),t)+b*(s*.009f);};
  if(detail){
   beam(sill(6,0),sill(6,1),.024,chrome);
   beam(sill(8,0),sill(8,1),.024,trim);
   for(int j=6;j<=7;j++){
    beam(sill(j,.45f),sill(j+1,.45f),.095,trim);
    if(van||suv)beam(surf(j,3,s),surf(j+1,3,s),.065,trim);
    if(van||suv)beam(sill(j,.823f),sill(j+1,.823f),.083,trim);
    beam(surf(j,4,s),surf(j+1,4,s),.05,enamel);
   }
   // Locate trim *on* the curved rings rather than at a constant width,
   // which buries the handle and most of the shut line at the shoulder.
   auto skin=[&](float x,int j){
    for(int i=4;i<7;i++){
     V l=surf(j,i,s),r=surf(j,i+1,s);
     float left=dot(l-p,a),right=dot(r-p,a);
     if(x>right||i==6)return mix(l,r,sat((left-x)/(left-right)))+b*(s*.006f);
    }
    return surf(j,7,s);
   };
   float split=-.107f,backDoor=van?-1.221f:-1.047f;
   for(float x:{1.021f,split,backDoor}){
    V last=skin(clamp(x,-.973f,.919f),2);
    for(int j=3;j<=6;j++){
     float t=sat((j-2)/4.f);
     float k=mix(clamp(x,-.973f,.919f),x,t);
     V next=skin(k,j);
     beam(last,next,.012,0x292827);
     last=next;
    }
   }
   V a0=skin(.963,2),b0=skin(-.966,2);
   beam(a0,b0,.019,0x252522);
   beam(a0-Z*.055,b0-Z*.055,.024,suv?trim:tint(enamel,.747));
   for(int j=4;j<7;j++){
    V a0=surf(4,j,s)+b*(s*.006f),b0=surf(4,j+1,s)+b*(s*.006f);
    beam(a0,b0,.012,tint(enamel,1.147));
   }
   for(float x:{split+.15f,van?-.36f:backDoor+.168f}){
    V base=mix(skin(x,4),skin(x,5),.742f)+b*(s*.011f);
    obox(base,a*.21,b*.021,Z*.061,tint(enamel,.404));
    obox(base+b*(s*.021f),a*.173,b*.039,Z*.033,suv?enamel:chrome);
    obox(base+b*(s*.042f)+a*.069,a*.01,b*.004,Z*.029,trim);
   }
   if(van)beam(skin(-.26,5),skin(back+.329,5),.032,trim);
   if(len(pos(p)-camera(0).p)<45){
    // Front and rear screen gaskets, wipers and a thin hood joint.
    for(int j=0;j<3;j++){
     V u=a*.014+Z*.016;
     V l=surf(6,j,s)+u,r=surf(6,j+1,s)+u;
     beam(l,r,.021,trim);
     V lower=surf(5,j,s)+u,other=surf(5,j+1,s)+u;
     beam(lower,other,.011,0x454444);
     beam(surf(6,11-j,s)-a*.021+Z*.012,surf(6,10-j,s)-a*.021+Z*.012,.018,trim);
    }
    V left=mix(surf(6,0,s),surf(7,0,s),.141)+Z*.021;
    V right=mix(surf(6,2,s),surf(7,2,s),.203)+Z*.028;
    beam(left,right,.015,0x232326);
    beam(surf(6,2,s)+Z*.031,mix(left,right,.621f),.018,0x242324);
    for(int k=0;k<5;k++){
     V q=surf(6,0,s)+Z*.014;
     V t=mix(q,surf(6,1,s)+Z*.014,k/5.f);
     beam(t,t-a*.067,.012,trim);
    }
   }
   V mirror=P(hood-.345,s*(w+.149),hip+.112);
   beam(P(hood-.268,s*w,hip),mirror,.058,trim);
   ball(mirror,{.103,.142,.076},trim,11,5);
   obox(mirror+Z*.033,a*.148,b*.266,Z*.024,enamel);
   obox(mirror+a*.091+Z*.006,a*.009,b*.177,Z*.013,white);
   ball(mirror-a*.068,{.034,.103,.046},window,8,4);
   if(suv||van)beam(P(brow-.046,s*w*.69,roof+.026),P(rear+.081,s*w*.69,roof+.026),.037,chrome);
  }
  // Wraparound lenses and daytime running light strips.
  auto lens=[&](int i,bool red){
   int j=red?4:3;float sign=red?-1.f:1.f;
   V o=a*(sign*.018)+b*(s*.011);
   V A=surf(j,i,s)+o,B=surf(j,i+1,s)+o,C=surf(j+1,i+1,s)+o,D=surf(j+1,i,s)+o;
   V tl=mix(A,D,.06f),tr=mix(B,C,.17f);
   quad(tl,tr,C,D,red?0x922017:Metal|0xbfc4c7);
   quad(mix(tl,D,.62f)+o,mix(tr,C,.62f)+o,C+o,D+o,red?0xe03220:0xfffbe3);
  };
  for(int i=1;i<=3;i++)lens(i,false);
  for(int i=7;i<=9;i++)lens(i,true);
  beam(P(f-.013,s*.12,.352),P(f-.071,s*.712,.356),.041,trim);
  if(detail)beam(P(back+.032,s*.13,.364),P(back+.089,s*.682,.377),.045,0xa4221b);
 }
 // The lower face varies by vehicle class. Split kidney-shaped intakes on
 // compact cars, swept trapezoids on minivans, broad mesh on crossovers.
 int grille=van?2:suv?1:taxi?0:type==5?(paint==white?0:paint==0xe4e2db?3:1):int(seed%4);
 float high=van?.798f:suv?.741f:.641f;
 for(float s:{-1.f,1.f}){
  float gap=grille==0?.045:.001;
  float highWidth=grille==2?.39f:grille==0?.44f:grille==3?.277f:.536f;
  float lowWidth=grille==2?.73f:grille==0?.359f:grille==3?.586f:.47f;
  float bottom=grille==0?.413f:.245f;
  V center0=P(f+.023,s*gap,bottom),center1=P(f+.013,s*gap,high);
  V corner0=P(f+.008,s*lowWidth,bottom),corner1=P(f-.025,s*highWidth,high-.036f);
  quad(center0,corner0,corner1,center1,trim);
  if(detail){
   beam(center1,corner1,.024,chrome);
   beam(corner1,corner0,.026,chrome);
   beam(corner0,center0,.018,chrome);
   if(grille==0){
    beam(center0,center1,.02,chrome);
    for(int k=1;k<7;k++)beam(mix(center0,corner0,k/7.f)+a*.013,mix(center1,corner1,k/7.f)+a*.013,.011,0x616063);
   }else for(int k=1;k<9;k++){
    V l=mix(center0,center1,k/9.f)+a*.014,r=mix(corner0,corner1,k/9.f)+a*.015;
    beam(l,r,k==7?.019:.012,k%4==0&&grille==2?chrome:0x38393a);
   }
   // Lower bumper air duct, daytime lights and fog lamp.
   V edge=P(f-.099,s*.77,.414),inside=P(f-.021,s*.632,.277);
   quad(inside,P(f-.074,s*.809,.285),edge,P(f-.031,s*.632,.389),trim);
   if(grille!=3)beam(edge+a*.014,P(f-.01,s*.632,.391),.022,0xf5e9cf);
   V a0=surf(6,1,s)+a*.021+Z*.008,a1=surf(6,2,s)+a*.021+Z*.008;
   beam(a0,a1,.019,trim);
   // Wrap the LED around the shoulder instead of a single floating block.
   V outer=P(f-.148,s*.784,high+.037);
   beam(corner1+a*.021,outer,.069,trim);
   beam(corner1+a*.058+Z*.014,outer+a*.041+Z*.031,.037,0xfffbe6);
   beam(outer+a*.028,P(f-.277,s*.868,high+.112),.034,Metal|0xdce0e2);
   beam(P(f-.026,s*.52,.246),P(f-.091,s*.767,.217),.042,trim);
   if(van||suv){
    beam(P(back-.006,s*.779,hip*.654),P(back+.097,s*.846,hip*1.083),.07,0xa9261a);
    beam(P(back+.108,s*.801,hip*1.089),P(back+.256,s*.913,hip*1.087),.05,0x741917);
   }
  }
 }
 if(grille==0||grille==3)B(f+.011,0,.299,.054,1.266,.119,trim);
 if(detail){
  tube(P(f+.029,0,high-.058),P(f+.053,0,high-.058),.061,chrome,9,-1,true);
  tube(P(f+.055,0,high-.058),P(f+.056,0,high-.058),.042,trim,9,-1,true);
 }
 for(float n:{-1.f,1.f}){
  float x=n>0?f+.075f:back-.026f,z=n>0?.349f:.523f;
  B(x,0,z,.052,.476,.184,0x242529);
  rect(P(x+n*.028f,0,z),b*.448,Z*.166,(57u<<24)|0xe4e2da);
  if(detail)for(float sign:{-1.f,1.f})B(x+n*.032f,.182*sign,z+.054,.008,.013,.013,trim);
 }
 B(back+.021,0,.721,.063,1.135,.029,chrome);
 if(taxi){
  B(-.19,0,roof+.081,.257,.623,.082,trim);
  B(-.19,0,roof+.154,.204,.558,.094,0xf4ece0);
  if(year<2016)for(float s:{-1.f,1.f})B(-.233,s*(w+.013),.632,1.16,.012,.19,0x357354);
 }
}
// Fixed branch-tip sprays instead of camera-facing billboards. Randomness
// comes only from the trunk id and branch number, never the frame number.
// A terminal shoot ramifies twice. The four facets of a leaf have a raised
// central fold, a paler tip and two normals. The branch and the individual
// blades are real geometry in the depth, reflection and sun passes.
static void twigs(Scene& m,V p,V outward,float w,float h,Col color,Rng g,int density){
 constexpr Col stem=Bark|0x594230;
 bool dry=m.site==1&&m.year<2011.6;
 int stems=clamp((density+1)/2,2,6);
 float yaw=g(0,tau);
 for(int j=0;j<stems;j++){
  V axis=dir(yaw+2.39996f*j);
  V end=p+axis*w*g(.624,1.174)+Z*(h*g(-.718,1.02))+outward*w*.162;
  V joint=mix(p,end,g(.35,.72))+Z*(h*g(-.26,.21));
  m.tube(p,joint,.0083,stem,3,.0054);
  m.tube(joint,end,.0058,stem,3,.0026);
  for(int k=0;k<3;k++){
   V a=mix(joint,end,.289f*k);
   V d=dir(yaw+2.39996f*j+(k-1)*1.33f);
   V b=k==1?end:a+d*g(.175,.361)+Z*g(-.11,.251);
   m.tube(a,b,.0037,stem,3,.0013);
   int blades=dry?9:8;
   if(k==1)b+=d*.094;
   for(int l=0;l<blades;l++){
    V start=mix(a,b,(l+.25f)/blades);
    float angle=yaw+2.39996f*j+(k-1)*1.33f+(l%2?-1:1)*g(.53,1.52);
    V f=dir(angle),s=cross(Z,f);
    float length=g(.083,.163)*(dry?1.01f:1.f);
    V side=unit(s+Z*g(-.87,.86))*(length*g(.186,.325));
    V reach=unit(f+Z*g(-.845,.65))*length;
    V spine=start+reach*g(.323,.521)+Z*(length*.106);
    V tip=start+reach-Z*(length*g(.02,.19));
    V lobe=spine-Z*(length*g(.048,.134));
    V left=lobe-side,right=lobe+side;
    float shade=g(.76,1.315)*(.74f+.315f*(l+1)/blades);
    Col c=tint((55u<<24)|(color&0xffffff),shade);
    V n0=unit(cross(spine-start,left-start));
    V n1=unit(cross(right-start,spine-start));
    // Signed UV across midrib; smooth normals bend towards the free end.
    auto half=[&](V wing,V normal,float x){
     auto v=[&](V pt,V n,float u,float v){return Vert{m.pos(pt),c,m.rot(n),u,v};};
     Vert A=v(start,normal,0,0),B=v(wing,normal,x,.48),C=v(spine,unit(n0+n1),0,.487);
     Vert D=v(tip,unit(normal+f*.314),0,1);
     m.v.quad(B,D,C,A);
    };
    half(left,n0,-1);half(right,n1,1);
   }
  }
 }
}
static float crownDistance(int site,V p){
 // Fixed work zones. These do not switch LOD as the moving camera turns.
 if(site==2)return min(len(p-V{76,56,4}),len(p-V{30,-119,4}));
 if(site==1)return min(len(p-V{-99.5,-112.4,5.3}),len(p-V{-51,-139,4}));
 return 1000;
}
void Scene::spray(V end,V outward,float width,float height,Col leaf,Rng&r,int count){
 float distance=crownDistance(site,pos(end));
 if(distance<12.6f&&width>.244f&&end.z>1.51f){
  twigs(*this,end,outward,width,height,leaf,r,count);
  r.i+=1+12*count;
  return;
 }
 if(distance<20.5f&&width>.35f&&end.z>2.f&&site==1)
  twigs(*this,end,outward,width,height,leaf,r,3);
 float a=r(0,tau);
 for(int i=0;i<count;i++){
  V d=dir(a+2.399963f*i);
  V n=unit(outward+d*r(.3,.99)+Z*r(-.65,.83));
  V u=dir(r(0,tau));
  V v=Z*r(.31,1.f)+cross(u,Z)*r(-.94,.94);
  V p=end+d*(width*r(.04,.67))+Z*(height*r(-.756,.82));
  V x=u*(r(.381,.754)*width),y=unit(v)*(r(.47,.837)*height);
  V hi=unit(n+Z*.66f),lo=unit(n-Z*.38f);
  Col c=tint(leaf,r(.793,1.216f));
  float seed=floorf(r(1,183));
  face(p-x-y,p+x-y,p+x+y,p-x+y,c,lo,lo,hi,hi,1,1,seed,floorf(r(1,123)));
 }
}
void Scene::tree(V p,float h,int id){
 if(h<.05)return;
 Rng r{uint32_t(id)*3571u+798u};
 const V survey=site==0?V{-21.2,31,3}:site==1?V{-101.9,-115.2,2.6}:V{29.2,-123,2.63};
 float range=min(len(pos(p)-survey),crownDistance(site,pos(p)));
 bool near=range<65,mid=range<130;
 bool bush=h<3;
 bool row=site==2&&id>=3301&&id<3320;
 bool tall=site==2&&((id==3301&&year<2021.03)||id==4301||id==4302||id==3303);
 bool spreading=site==2&&(id==4301||id==4302);
 bool pruned=site==2&&year>2020.81&&(row||(id>=3910&&id<4130));
 bool autumn=site==1&&year>2014.86&&year<2015.23&&id%3!=2;
 int species=spreading?0:tall?2:pruned?3:row?0:int(r(0,3.98f));
 float radius=h*r(.838,1.165)*(species==0?.467f:species==1?.339f:species==2?.209f:.358f);
 float fork=species==0?.32f:species==1?.431f:species==2?.29f:.38f;
 if(bush){fork=.15f;radius=.464f*h;}
 float lean=r(-.064,.064),yaw=r(0,tau);
 V start=p+Z*(fork*h)+dir(yaw)*(lean*h);
 V elbow=mix(p,start,.536f)+dir(yaw+1.57f)*r(-.015,.015)*h;
 V tip=p+Z*(h*.826f)+dir(yaw)*(lean*h*1.483f);
 Col trunk=tint(Bark|(pruned?0x978875:species==0?0x635844:species==2?0x5f554a:0x746653),r(.736,1.187));
 Col leafPalette[]={0x455e2d,0x53672c,0x374c28,0x667339};
 Col leaf=tint(Spray|leafPalette[species],r(.856,1.174));
 if(autumn||pruned)leaf=Spray|(autumn?0x674d37:id%3==0?0xa07239:id%3==1?0x82873a:0x926032);
 float trunkWidth=h*(pruned?.0122f:species==0?.029f:species==1?.022f:species==2?.0191f:.021f);
 if(!bush){
  tube(p,elbow,trunkWidth*1.19,trunk,near?10:6,trunkWidth);
  tube(elbow,start,trunkWidth,trunk,near?10:6,trunkWidth*.817);
  tube(start,mix(tip,start,.23f),trunkWidth*.638,trunk,6,trunkWidth*.238);
  if(near&&!pruned)for(int j=0;j<5;j++){
   V d=dir(yaw+j*1.256f);
   tube(p+d*trunkWidth*2.1f,mix(p,elbow,.36f),trunkWidth*.517,trunk,5,trunkWidth*.396);
  }
 }
 int branches=bush?6:near?12:mid?10:7;
 float treetop=species==2?.968f:species==0?.888f:.915f;
 for(int i=0;i<branches;i++){
  float a=yaw+2.399963f*i+r(-.275,.275);
  V u=dir(a),v=cross(Z,u);
  float k=(i+.83f)/branches;
  float offset=sqrtf(max(.022f,1.f-k*k))*r(.585f,1.069f)*radius;
  float z=mix(species==2?.504f:species==0?.655f:.594f,treetop,k)+r(-.093,.078);
  if(bush)z=.424f+.429f*k;
  V b=mix(start,tip,(species==0?.325f:.722f)*k);
  V end=p+u*offset+Z*(h*z)+dir(yaw)*(lean*h*1.341f);
  V m=mix(b,end,r(.381,.703))+v*r(-.053,.053)*h+Z*r(-.04,.065)*h;
  if(!bush){
   tube(b,m,trunkWidth*(.523f-.286f*k),trunk,near?6:4,h*.0052);
   tube(m,end,h*.00543,trunk,near?5:4,h*.0018);
  }
  Col c=tint(leaf,r(.785,1.18)*(.827+.257*k));
  float width=radius*r(.319,.565);
  if(bush)width=radius*.476;
  float ht=width*(species==2?1.78f:species==0?.723f:1.013f);
  if(pruned){width*=.666;ht*=.738;}
  if(!near&&!mid){
   ball(end,{width,width*.89f,ht},(c&0xffffff)|Leaf,5,3,.76,r.i);
   spray(end,u+Z*.24,width*1.14,ht*1.19,c,r,4);
   continue;
  }
  int shoots=near?6:4;
  for(int j=0;j<shoots;j++){
   V du=dir(a+2.399963*j);
   V l=end+du*width*r(.27,1.104)+Z*ht*r(-.64,.87);
   V l0=mix(m,end,r(.31,.968));
   V e=mix(l0,l,r(.42,.69))+v*r(-.095,.095)*width+Z*(r(-.12,.12)*ht);
   if(!bush){
    tube(l0,e,h*.00281,trunk,4,h*.00168);
    tube(e,l,h*.00173,trunk,3,h*.00078);
   }
   float f=near?.707f:.896f;
   if(!pruned&&!autumn&&!bush&&j<2&&range>15)
    ball(l,{width*.347f,width*.33f,ht*.335f},(tint(c,.924)&0xffffff)|Leaf,5,3,.812,r.i);
   spray(l,unit(l-end+u*.16f+Z*.15),width*f,ht*f,c,r,pruned?4:near?9:7);
  }
 }
}
void Scene::lamp(V p,float angle,float h){
 V a=dir(angle),b=p+Z*h;
 tube(p,b,.107,iron,9,.058);tube(p,p+Z*.62,.172,0x48535d,8,.15);
 V q=b;for(int i=1;i<=9;i++){
  float k=i*pi/18;V r=b+a*(1.74f*(1-cosf(k)))+Z*(.84f*sinf(k));tube(q,r,.048,iron,6);q=r;
 }
 obox(q+a*.28,a*.8,cross(a,Z)*.357,Z*.144,0x56565b);
 obox(q+a*.28-Z*.091,a*.685,cross(a,Z)*.276,Z*.048,0xede2c9);
}
void Scene::fence(V a,V b,float h,Col c){
 int n=ceilf(len(a-b)/2.1f);if(n<1)return;
 V d=(b-a)*(1.f/n),r=unit(cross(d,Z));Col bar=Steel|0xb8bec1;
 for(int j=0;j<n;j++){
  V p=a+d*j;
  quad(p,p+d,p+d+Z*h,p+Z*h,tint(c,.957+hash01(j)*.073),3,1);
  box(p+Z*(h*.5),{.083,.083,h+.08f},bar);
  if(h>1.91f)obox(p+d*.5+Z*(h+.031),d,r*.19,Z*.11,bar);
 }
 beam(a+Z*.12,b+Z*.12,.18,cement);
}
void Scene::scaffold(V a,V b,float lo,float hi,Col net){
 if(hi<=lo+.1f)return;
 int n=max(1,int(ceilf(len(a-b)/2.45f)));
 V d=(b-a)*(1.f/n),r=unit(cross(d,Z));Col pole=Steel|0x989388;
 if(net)quad(a+Z*lo,b+Z*lo,b+Z*hi,a+Z*hi,net,len(b-a)*.46,(hi-lo)*.53);
 for(int i=0;i<=n;i++){
  V p=a+d*i+r*.08f;beam(p+Z*lo,p+Z*hi,.075,pole);
  if(i<n)for(float z=lo;z<hi-.34;z+=3.65f)if(i%3==0)beam(p+Z*z,p+d+Z*min(z+3.64f,hi),.056,pole);
 }
 for(float z=lo;z<hi;z+=1.81f){
  beam(a+r*.075+Z*z,b+r*.075+Z*z,.084,pole);
  if(fmodf(z-lo,7.24)<1.5)beam(a+r*.19+Z*z,b+r*.19+Z*z,.56,0x78746e,.116);
 }
}

// Lattice tower crane. A negative outreach selects a crawler and luffing boom.
void Scene::crane(V p,float height,float reach,float angle,Col paint){
 if(height<3)return;
 V u=dir(angle),v=cross(Z,u);
 Col pale=Steel|0xe9e4d9,dark=Steel|0x34363c;
 auto truss=[&](V a,V b,float half,int cells,bool band){
  V d=unit(b-a),r=unit(cross(v,d));
  V corners[]={v+r,v-r,-v-r,-v+r};
  for(int i=0;i<cells;i++){
   V start=mix(a,b,float(i)/cells),end=mix(a,b,float(i+1)/cells);
   Col c=band&&((i/3)%2==1)?pale:paint;
   for(int j=0;j<4;j++){
    V e=corners[j]*half,f=corners[(j+1)%4]*half;
    tube(start+e,end+e,.095f*half,c,5);
    tube(start+e,start+f,.065f*half,c,4);
    tube(start+e,end+f,.064f*half,c,4);
   }
  }
 };
 V tip,top;
 if(reach<0){
  for(float s:{-1.f,1.f})obox(p+v*(s*1.85)+Z*.66,u*6.75,v*.98,Z*1.32,dark);
  obox(p+Z*1.74,u*6.95,v*4.48,Z*1.76,paint);obox(p-u*2.12+Z*3.12,u*2.76,v*4.49,Z*1.61,dark);
  obox(p+u*1.58-v*1.41+Z*3.49,u*2.73,v*1.39,Z*2.61,paint);
  obox(p+u*1.58-v*1.41+Z*3.84,u*2.86,v*1.47,Z*1.55,glass);
  V base=p+Z*2.6f,knuckle=p+u*(-reach*.34f)+Z*(height*.69f);
  top=p-u*4+Z*13;tip=p-u*reach+Z*height;
  truss(base,knuckle,1.1,max(4,int(height*.23f)),true);truss(knuckle,tip,.74f,max(4,int(height*.18f)),false);
  truss(base,top,.591f,6,false);
  for(float s:{-1.f,1.f}){
   tube(top+v*(s*.43f),tip+v*(s*.43f),.063,dark,4);
   tube(top+v*(s*.43f),knuckle+v*(s*.43f),.082,dark,4);
   tube(top+v*(s*.43f),base-u*3.3f+v*s,.077,dark,4);
  }
 }else{
  top=p+Z*height;
  box(p+Z*.68,{6.4,6.4,1.36},cement);
  truss(p,top,1.014f,max(1,int(height*.41f)),false);
  V tail=top-u*(reach*.285f);
  tip=top+u*reach+Z*.85;
  truss(tail,tip,.832f,max(2,int(reach*.51f)),true);
  obox(tail+u*2-Z*1.17,u*4.89,v*2.48,Z*2.69,cement);
  obox(top-Z*1.39,u*4.18,v*4.64,Z*.51,paint);
  obox(top+v*1.69+Z*.36,u*2.75,v*1.93,Z*2.86,pale);
  obox(top+v*1.69+Z*.72,u*2.83,v*1.99,Z*1.76,glass);
  V head=top+Z*8.6;
  for(float s:{-1.f,1.f}){
   tube(top+v*s,head,.163f,paint,6);
   tube(head,tail+v*(s*.66),.059,dark,4);
   tube(head,mix(top,tip,.46f)+v*(s*.66),.042,dark,4);
   tube(head,tip+v*(s*.66),.06,dark,4);
  }
  tip=mix(top,tip,.73f+.21f*sinf(angle*3.34f));
 }
 V hook=tip-Z*(height*(.235f+.178f*abs(sinf(angle*2))));
 for(float s:{-1.f,1.f})tube(tip+v*(s*.29),hook+v*(s*.12),.043,0x35373b,4);
 box(hook,{.68,.38,.91},0xe3ac40);tube(hook,hook-Z*1.27,.096,0x373737,6);
}

// Small anonymous silhouettes for scale. No faces or photographic textures.
void Scene::person(V p,float angle,int seed,bool work){
 Rng r{uint32_t(seed)*2341};float scale=r(.902f,1.053f);
 V u=dir(angle)*scale,v=cross(Z,u),z=Z*scale;
 auto f=[&](float x,float y,float h){return p+u*x+v*y+z*h;};
 constexpr Col jacket[]={0x185772,0x55779d,0x902b38,0xfff4df,0xdd927c,0xeaebef,0x262533,0x416360,0xe3aa4d};
 Col shirt=work?0xe17b23:jacket[seed%9],trousers=seed%4?0x232932:0x415269,skin=0xad8264;
 if(year<1962){
  shirt=(seed%4)?0xc2b39a:0x504237;
  trousers=(seed%3)?0x484339:0x94816b;
  if(seed%3==0){
   tube(f(.02,0,1.701),f(.02,0,1.731),.193,0x8e795d,12,-1,true);
   tube(f(.02,0,1.731),f(.02,0,1.822),.133,0xb09974,10,.085,true);
  }
 }
 // Give each pedestrian a load-bearing leg, a moving leg and an opposed
 // shoulder swing. All profiles use the same local frame as the feet.
 bool formal=seed%4==2&&!work;
 bool bag=year>=1975&&!work&&seed%3==0;
 bool phone=!work&&year>2004&&seed%7==2;
 bool close=len(pos(p)-camera(0).p)<60;
 bool streetwear=year>1975&&!work;
 bool umbrella=streetwear&&seed%11==1;
 bool tote=streetwear&&!bag&&seed%4==1;
 bool skirt=streetwear&&seed%6==2;
 bool shorts=streetwear&&seed%5==0&&!skirt;
 bool gesture=streetwear&&seed%8==4;
 bool cap=streetwear&&seed%5==2;
 if(umbrella)phone=false;
 if(gesture)bag=false;
 if(shorts||skirt)trousers=seed%2?0x3b4f6a:0x66615d;
 Col hair=seed%7==0?0x61554a:seed%3?0x262123:0x3b302b;
 float stride=seed%4==0||phone?.034f:r(.103,skirt?.145:.235);
 float build=r(.868,1.07);
 float lean=stride*.24f;
 float hipZ=.873f-.33f*stride*stride;
 auto circle=[&](float x,float h,float depth,float width,int i){
  float a=i*tau/10;
  return f(x+depth*cosf(a)*build,width*sinf(a)*build,h);
 };
 auto course=[&](float x,float y,float a,float b,float X,float Y,float A,float B,Col mat){
  for(int i=0;i<10;i++){
   V n=unit(u*(cosf(i*tau/10)*b)+v*(sinf(i*tau/10)*a));
   V nn=unit(u*(cosf((i+1)*tau/10)*b)+v*(sinf((i+1)*tau/10)*a));
   face(circle(x,y,a,b,i),circle(x,y,a,b,i+1),circle(X,Y,A,B,i+1),circle(X,Y,A,B,i),mat,n,nn,nn,n);
  }
 };
 Col coat=work?0xc56a26:shirt;
 course(.0,hipZ-.111,.121,.169,.0,hipZ+.051,.12,.172,trousers);
 course(0,hipZ-.046,.148,.19,.014,1.012,.118,.165,coat);
 course(.014,1.012,.118,.165,lean,1.279,.149,.194,shirt);
 course(lean,1.279,.149,.194,lean,1.378,.111,.20,shirt);
 course(lean,1.378,.111,.20,lean+.008,1.441,.087,.098,tint(shirt,.937));
 course(lean+.008,1.441,.087,.098,lean+.011,1.456,.071,.077,tint(shirt,.712));
 if(skirt){
  course(.013,.52,.197,.234,0,.914,.134,.177,trousers);
  course(.013,.51,.197,.234,.013,.543,.199,.235,tint(trousers,.79));
 }
 if(streetwear&&seed%7==0){
  course(.0,.711,.174,.218,.012,1.01,.124,.174,coat);
  course(.0,.72,.175,.22,.005,.764,.174,.217,tint(coat,.737));
 }
 if(streetwear&&seed%4==3){
  for(int k=0;k<5;k++)course(.014+((lean-.014)*.171*k),1.051+.047*k,.13+.005*k,.179+.005*k,
    .015+((lean-.014)*.171*k),1.068+.047*k,.132+.005*k,.179+.005*k,tint(shirt,.776));
 }
 for(float sign:{1.f,-1.f}){
  V hip=f(0,sign*.084,hipZ),knee=f(stride*.48*sign+.032,sign*.085,.462);
  V ankle=f(stride*sign,sign*.097,.106);
  Col leg=shorts||skirt?skin:trousers;
  tube(hip,knee,.096*build,leg,7,.072*build);
  if(shorts)tube(hip,mix(hip,knee,.847),.106*build,trousers,7,.094*build,true);
  V shin=mix(knee,ankle,.377);
  tube(knee+z*.016,shin,.068*build,leg,7,.077*build);
  tube(shin,ankle-z*.016,.075*build,leg,7,.056*build,true);
  V heel=ankle-u*.051-z*.044,toe=ankle+u*.173-z*.061;
  tube(heel,toe,.068,seed%3?0x231e19:0xb6b4a7,8,.043,true);
  obox(ankle+u*.059-z*.093,u*.24,v*.116,z*.024,seed%4?0x201f1d:0xbdc0b7);
  V shoulder=f(lean,sign*.179*build,1.318);
  V elbow=f(-stride*.443*sign+.017,sign*.227*build,1.044);
  V hand=f(-stride*.81*sign+.111,sign*.198*build,.829);
  if(phone&&sign==1){elbow=f(.117,.216,1.081);hand=f(.32,.056,1.21);}
  if(bag&&sign<0)hand=f(.163,-.128,1.222);
  if(gesture&&sign<0){elbow=f(.198,-.248,1.217);hand=f(.457,-.281,1.332);}
  if(tote&&sign<0){
   hand=f(.076,-.266,.823);
   for(int k:{-1,1})tube(hand,hand-z*.149+u*(.076*k),.008,0x614633,4);
   obox(hand-z*.325,u*.347,v*.131,z*.365,seed%3?0xc9bb9a:0xa2673e);
   obox(hand-z*.467,u*.35,v*.137,z*.082,seed%3?0x6e5648:0x6e3734);
  }
  if(umbrella&&sign==1){
   elbow=f(.069,.262,1.062);hand=f(.223,.158,1.201);
   V peak=f(.101,.095,2.064);
   tube(hand+(hand-peak)*.095,peak+z*.044,.012,0x373739,5);
   constexpr Col panel[]={0x335679,0x9e3742,0xe9be74,0xf1d8c6,0x3a343d,0x634d77};
   for(int i=0;i<8;i++){
    V a=dir(angle+i*pi/4)*scale,b=dir(angle+(i+1)*pi/4)*scale;
    Col color=tint(panel[seed%6],i%2?.948:1);
    V tip=peak+a*.612-z*.289;
    V mid=peak+(a+b)*.294-z*.247;
    for(int half:{0,1}){
     V e=half?mid:tip,g=half?peak+b*.612-z*.289:mid;
     V e1=mix(peak,e,.589)+z*.099,g1=mix(peak,g,.589)+z*.099;
     tri(peak,e1,g1,color);quad(e1,e,g,g1,color);
     if(close)tube(e,g,.008,tint(color,.655),4);
    }
    if(close)tube(peak,mix(peak,tip,.589)+z*.099,.007,tint(color,.77),4);
   }
  }
  ball(shoulder,{.083,.087,.087},shirt,7,4);
  tube(shoulder,elbow,.081*build,shirt,7,.061*build);
  bool shortSleeve=!work&&!formal&&seed%3!=1;
  if(shortSleeve)tube(mix(shoulder,elbow,.562),elbow,.068,skin,7,.067);
  tube(elbow,hand,.065,work?0x565e63:shortSleeve?skin:shirt,7,.037,true);
  ball(hand,{.038,.04,.069},skin,6,4);
  if(close&&phone&&sign==1)obox(hand+u*.042+z*.06,u*.012,v*.073,z*.138,0x2a2b32);
  if(close&&bag){
   tube(shoulder+z*.082,f(.171,sign*.14,1.207),.022,0x252528,5);
   tube(f(.171,sign*.14,1.207),f(.032,sign*.162,1.045),.02,0x2b2b2e,5);
  }
 }
 if(close&&formal)beam(f(lean+.124,0,1.354),f(.14,0,1.051),.021,tint(shirt,.669));
 // Anonymous head and hair, without facial features.
 tube(f(lean+.011,0,1.381),f(lean+.038,0,1.569),.069*scale,skin,8,.063*scale);
 V head=f(lean+.048,0,1.584);
 ball(head,{.103f*scale,.092f*scale,.132f*scale},skin,10,6);
 ball(head-u*.022+z*.038,{.116f*scale,.104f*scale,.115f*scale},work?0xe5c351:hair,10,6);
 if(cap){
  Col fabric=seed%2?0x344266:0xc19973;
  ball(head+z*.093,{.121,.113,.076},fabric,9,4);
  obox(head+u*.112+z*.076,u*.155,v*.19,z*.014,fabric);
 }
 if(streetwear&&seed%4==1){
  ball(head-u*.092,{.082,.093,.112},hair,7,5);
  tube(head-u*.133,head-u*.202-z*.192,.041,hair,6,.053,true);
 }
 if(!work&&seed%4==0)ball(head-u*.086-z*.038,{.087,.109,.151},hair,7,5);
 if(work){
  tube(head+z*.018,head+z*.051,.154,0xf5cf6c,10,.137,true);
  course(.014,1.014,.124,.176,.021,1.086,.137,.184,0xe9da9c);
 }else if(bag)ball(f(-.148,0,1.176),{.117,.153,.207},0x332f37,8,6);
}
