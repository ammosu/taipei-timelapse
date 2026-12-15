#include "scene.h"

void Scene::car(V p,float angle,Col paint,int type){
 V a=dir(angle),b=cross(Z,a);
 auto P=[&](float x,float y,float z){return p+a*x+b*y+Z*z;};
 auto B=[&](float x,float y,float z,float l,float w,float h,Col c){obox(P(x,y,z),a*l,b*w,Z*h,c);};
 auto wheel=[&](float x,float y,float r){
  float s=y>0?1:-1;
  tube(P(x,y-.156f*s,r),P(x,y+.043f*s,r),r,0x202126,14,-1,true);
  tube(P(x,y+.046f*s,r),P(x,y+.058f*s,r),r*.61f,iron,12,-1,true);
  tube(P(x,y+.06f*s,r),P(x,y+.074f*s,r),r*.26f,0x414145,7,-1,true);
 };
 constexpr Col dark=0x181b20;
 if(type==1){
  B(0,0,1.69,10.84,2.5,2.67,white);
  B(0,0,.88,10.9,2.54,.63,paint);
  B(0,0,2.07,10.96,2.556,1.51,0x13202c);
  B(-.84,0,3.153,5.48,1.8,.25,cement);
  for(int s:{-1,1}){
   for(int i=0;i<8;i++){
    float x=-4.51f+1.305f*i;
    B(x,s*1.287,2.1,1.248,.03,1.29,Glass|0x152730);
    B(x,s*1.299,2.264,1.26,.032,.037,0x273234);
   }
   for(int i=0;i<3;i++)B(5.462*s,0,1.52f+i*.094, .11,1.5,.04,dark);
   for(float k:{-1.f,1.f}){
    B(s*5.47,k*1.04,.905,.14,.286,.66,dark);B(s*5.56,k*1.04,1.04,.062,.23,.26,s<0?0xa52b20:0xffebbc);
    B(s*5.56,k*1.04,.76,.062,.23,.18,0xe78e32);
   }
   B(s*5.46,0,.47,.12,2.5,.21,white);
   if(s<0){
    B(-5.537,0,2.83,.044,2.16,.23,paint);
    B(-5.571,0,1.315,.026,2.36,.109,white);
    B(-5.577,0,.847,.026,1.46,.376,white);
    for(int k=0;k<6;k++)B(-5.596,0,.738+k*.049,.018,1.12,.021,0x555357);
    B(-5.612,0,2.71,.018,1.32,.21,0x23232b);
    B(-5.615,0,2.652,.034,.88,.031,0xc9945f);
    for(int j=0;j<23;j++)if(j%7)B(-5.627,-.55f+j*.049f,2.73,.022,.031,.051,0xe5ab56);
    B(-5.56,0,1.184,.065,1.83,.211,paint);
    B(-5.61,0,1.196,.041,.438,.156,0xb8b8af);
    for(float w:{-.89f,.89f})B(-5.519,w,2.412,.13,.091,.886,white);
   }
   B(s*5.49,0,2.619,.08,1.7,.285,0x19191d);
   B(s*5.49,0,2.02,.077,2.37,.83,Glass|0x1a2c37);
   B(.2,s*1.321,.98,6.16,.04,.83,0x24475c);
   B(1.71,s*1.345,.94,2.1,.023,.59,0x86505d);
   B(-1.43,s*1.345,.94,2.15,.023,.59,0x98927b);
   B(4.54,s*1.33,1.48,1.08,.055,2.43,dark);B(4.54,s*1.37,1.57,.86,.043,1.95,glass);
   B(5.4,s*1.545,2.12,.19,.14,.44,dark);beam(P(5.23,s*1.2,2.66),P(5.4,s*1.545,2.28),.051,dark);
   for(float x:{-3.3f,3.32f})wheel(x,1.26f*s,.51);
  }
  return;
 }
 if(type==2){
  for(int s:{-1,1})wheel(s*.61,0,.262);
  B(-.26,0,.488,.94,.51,.38,paint);B(-.26,0,.712,.88,.44,.136,dark);
  B(-.751,0,.598,.107,.358,.114,0xbd2f1c);B(-.748,0,.387,.068,.273,.167,0xbeb9ac);
  beam(P(.62,0,.22),P(.505,0,.98),.25,paint,.37);
  B(.512,0,.969,.24,.695,.082,dark);B(.61,0,1,.14,.297,.176,0xeedabb);
  Col jacket=hash01(int(p.x*53))<.42?0x818596:0x2d3c4d;
  ball(P(-.12,0,1.058),{.224,.25,.456},jacket,10,6);
  B(-.351,0,1.086,.123,.33,.383,0x1a2031);
  ball(P(-.045,0,1.613),{.18,.163,.198},hash01(int(p.x*164))<.6?Steel|0xc4c9d0:Steel|0x353139,12,7);
  ball(P(.046,0,1.578),{.132,.159,.112},Glass|0x19242a,9,5);
  for(float s:{-1.f,1.f}){
   tube(P(-.11,s*.21,1.27),P(.13,s*.275,1.07),.087,jacket,7);
   tube(P(.13,s*.275,1.07),P(.48,s*.26,.96),.073,jacket,7);
   tube(P(.53,s*.29,1),P(.488,s*.396,1.194),.012,dark,5);
   ball(P(.49,s*.395,1.19),{.029,.082,.052},dark,7,4);
   tube(P(-.21,s*.172,.79),P(.22,s*.226,.58),.092,dark,6);
   tube(P(.22,s*.226,.58),P(.105,s*.237,.23),.075,dark,6);
  }
  return;
 }
 const bool detail=len(pos(p)-camera(0).p)<78;
 bool taxi=(paint&0xffffff)==0xf4ac22;
 paint=(paint&0xffffff)|Steel;
 const Col trim=Steel|0x272827,chrome=Steel|0xa9b2bb;
 bool wagon=!taxi&&hash01(int(p.x*15+p.y*3))<.28f;
 // Sections follow the fenders, shoulder, window sill and the edge of the roof.
 struct Ring{float z,x,r,w;};
 Ring section[]={{.185,2.056,-2.082,.812},{.34,2.21,-2.23,.91},{.68,2.22,-2.2,.947},
  {.817,2.103,-2.16,.922},{.929,1.339,-1.721,.88},{1.419,.49,-.975,.757},{1.49,.324,-.814,.68}};
 if(wagon){
  section[4].r=-2.16;section[5]={1.563,.382,-1.886,.794};section[6]={1.609,.31,-1.754,.714};
 }
 auto point=[&](int j,int i){
  auto [z,x,r,w]=section[j];int k=i%4;bool rear=i>=2&&i<6;
  float y=(i==0||i==3||i==4||i==7)?.76f*w:w;
  return P((rear?r:x)+(rear?1:-1)*((k==1||k==2)?.19f:0.f),i>=4?-y:y,z);
 };
 for(int j=0;j<6;j++)for(int i=0;i<8;i++){
  int k=(i+1)%8;
  Col c=j==4?((i%2)?(Glass|0x101923):trim):paint;
  V p1=point(j,i),p2=point(j,k),p3=point(j+1,k),p4=point(j+1,i);
  if(detail&&j!=4){
   V n=unit(cross(p2-p1,p4-p1));
   V la=unit(cross(p1-point(j,(i+7)%8),p4-p1)),lb=unit(cross(point(j,(i+2)%8)-p2,p3-p2));
   face(p1,p2,p3,p4,c,unit(n+la*.45f-Z*.126f),unit(n+lb*.45f-Z*.126f),unit(n+lb*.45f+Z*.191f),unit(n+la*.45f+Z*.191f));
  }else quad(p1,p2,p3,p4,c);
 }
 float roof=section[6].z;
 B((section[6].x+section[6].r)*.5,0,roof,section[6].x-section[6].r-.18,1.311,.035,paint);
 for(float s:{-1.f,1.f}){
  for(float x:{-1.398f,1.407f}){
   wheel(x,s*.941,.338);
   if(detail)for(int k=0;k<7;k++){
    V n=a*cosf(k*tau/7)+Z*sinf(k*tau/7),f=P(x,s*1.016f,.338);
    beam(f+n*.068,f+n*.185,.026,chrome);
   }
  }
  beam(P(-.19,s*.887,.924),P(-.19,s*(section[5].w+.014),section[5].z),.089,dark);
  beam(P(section[4].r,s*.786,.912),P(section[5].r,s*(section[5].w-.05),section[5].z),.075,paint);
  B(.91,s*.953,1.02,.22,.247,.116,paint);
  B(-2.215,.599*s,.674,.054,.512,.204,0x9f1b13);
  B(2.22,s*.617,.65,.062,.469,.154,Steel|0xd6dfdf);
  if(!detail)continue;
  B(-.872,s*.944,.725,.19,.036,.038,chrome);
  B(.091,s*.944,.725,.196,.037,.034,chrome);
  B(0,s*.928,.293,2.45,.056,.093,trim);
  B(.784,s*.987,1.022,.028,.174,.087,0x283c44);
  B(-.58,s*.929,.812,2,.016,.016,chrome);
  B(-2.238,.612*s,.687,.031,.459,.042,0xe04727);
  B(-2.242,.526*s,.62,.03,.248,.049,0xe5d3bc);
  B(-2.228,.682*s,.318,.041,.211,.054,0xa12116);
  B(2.24,s*.648,.62,.04,.429,.035,0xfbedd9);
  B(2.218,s*.688,.397,.057,.286,.104,trim);
  B(2.248,s*.711,.408,.028,.145,.045,0xe8e7d2);
  for(float z:{.93f,section[5].z}){
   Ring k=section[z<1?4:5];
   beam(P(k.x-.16,s*k.w,z),P(k.r+.16,s*k.w,z),.029,chrome);
  }
  for(float x:{-.178f,1.04f,-1.14f})beam(P(x,s*.944,.687),P(x-.052,s*.922,.335),.014,trim);
  for(float x:{1.407f,-1.398f})for(int i=0;i<9;i++){
   auto pt=[&](float j){return P(x+.368*cosf(pi*j/9),s*.952f,.34+.363*sinf(pi*j/9));};
   beam(pt(i),pt(i+1),.042,trim);
  }
  beam(P(.61,s*.693,section[5].z-.058),P(1.36,s*.754,.932),.048,paint);
  if(wagon)beam(P(-1.67,s*.597,roof+.04),P(.26,s*.597,roof+.04),.056,trim);
 }
 B(2.229,0,.565,.06,.938,.255,trim);
 B(-2.248,0,.511,.039,.484,.177,0x949893);
 if(detail){
  B(2.22,0,.332,.06,1.12,.11,dark);
  for(int j=0;j<4;j++)B(2.261,0,.46+j*.061,.013,.73+j*.066,.016,chrome);
  for(int j=0;j<3;j++)B(2.257,0,.295+j*.035,.019,.97,.01,0x555559);
  B(2.274,0,.454,.019,.434,.153,0xb1b1a4);
  B(-2.228,0,.753,.069,.94,.037,chrome);
  B(-2.203,0,.275,.069,1.61,.075,trim);
  B(-2.245,0,.805,.061,1.393,.028,paint);
 }
 if(taxi){B(-.17,0,roof+.089,.231,.584,.153,0xf9e6a5);B(-.17,0,roof+.026,.318,.751,.061,0x8d7654);}
}

void Scene::tree(V p,float h,int id){
 Rng rand{uint32_t(id)*3571};bool small=h<3;bool far=len(p)>175;
 bool close=!small&&len(pos(p)-camera(0).p)<56.f;
 float size=h*rand(.77,1.13)*(close?.899f:1.f);V tip=p+V{rand(-.026,.026),rand(-.024,.024),.44}*h;
 Col bark=Bark|0x655445;
 if(!small){
  tube(p,tip,.023*h,bark,9,.014*h);
  tube(p,tip*.15f+p*.85f,.035*h,bark,7,.02*h);
 }
 int count=small?6:far?7:11;
 float a=rand(0,6);
 Col leaf=tint(rand()>.42?Leaf|0x47662d:Leaf|0x64783a,rand(.8,1.12));
 for(int j=0;j<count;j++){
  a+=2.39996f;float k=(j+.5f)/count;
  V b=tip+dir(a)*(size*rand(.09,.18))+Z*(h*rand(.07,.21));
  V c=p+dir(a)*(size*sqrtf(k)*(small?.54f:.317f))+Z*(h*((small?.642f:.917f)-k*.29f+rand(-.064,.064)));
  if(!small){
   V fork=mix(p,tip,rand(.69,.99));
   tube(fork,b,.0108*h,bark,5,.0061*h);
   tube(b,c,.0064*h,bark,5,.0023*h);
   if(!far)for(float q:{-1.f,1.f})tube(b,c+dir(a+q*1.61f)*(.104*h),.0035*h,bark,4,.0017*h);
  }
  float radius=size*(small?.44f:rand(.132,.208));
  Col color=tint(leaf,rand(.82,1.21)*(1.12-.24*k));
  float hz=rand(.7,1.17);
  if(close){
   Rng leaves{uint32_t(rand.i+571)};
   for(int k=0;k<5;k++){
    V n=dir(2.4f*k+a);float f=leaves(.25f,.77f);
    V w=c+n*(radius*f)+Z*leaves(-.6f,.6f)*radius;
    float rr=radius*leaves(.37,.59);
    tube(b,w,.0029*h,bark,4,.0014*h);
    ball(w,{rr,rr*.91f,rr*hz},tint(color,leaves(.86,1.18)),6,4,.763,leaves.i);
   }
  }else ball(c,{radius,radius*.88f,radius*hz},color,far?5:7,far?3:5,.58,rand.i);
  if(!far)for(int i=0;i<(small?12:close?51:27);i++){
   V u=dir(rand(0,tau));float f=rand(-.9,1);
   V n=u*sqrtf(1-f*f)+Z*f;V l=c+n*(radius*rand(.76,1.2));
   V d=dir(rand(0,tau))*radius*.26;V e=unit(cross(d,n)+Z*.082f)*radius*.33;
   face(l-d-e,l+d-e,l+d+e,l-d+e,tint(color,rand(.76,1.35)),n,n,n,n,2,2,3,3);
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
 constexpr Col jacket[]={0x363f50,0x5a6677,0x4c362c,0xdfd7c3,0xb77f6f,0xd7d9dd,0x3a3436,0x865345,0xb1a493};
 Col shirt=work?0xe17b23:jacket[seed%9],trousers=seed%4?0x232932:0x415269,skin=0xad8264;
 float stride=r(.018,.281);
 for(float sign:{1.f,-1.f}){
  V hip=f(0,sign*.096,.849),knee=f(stride*.44*sign+.044,sign*.102,.434);
  V ankle=f(stride*sign,sign*.137,.106);
  tube(hip,knee,.108,trousers,6,.085);
  tube(knee,ankle,.085,trousers,6,.062);
  obox(ankle+u*.065-z*.047,u*.24,v*.133,z*.103,seed%4?0x292523:0xaaa69c);
  V shoulder=f(.023,sign*.195,1.329),elbow=f(-stride*.371*sign,sign*.233,1.024),hand=f(-stride*.83*sign+.11,sign*.205,.785);
  tube(shoulder,elbow,.077,shirt,6,.064);tube(elbow,hand,.065,work?0x585d64:shirt,6,.043);
  ball(hand,{.044,.044,.071},skin,6,3);
 }
 ball(f(.007,0,1.104),{.156f*scale,.242f*scale,.363f*scale},shirt,8,6);
 tube(f(.021,0,1.358),f(.036,0,1.581),.078,skin,6);
 ball(f(.036,0,1.587),{.111f*scale,.099f*scale,.146f*scale},skin,8,5);
 ball(f(.008,0,1.629),{.117f*scale,.111f*scale,.121f*scale},work?0xe5c351:0x332a25,8,5);
 if(work){
  tube(f(.04,0,1.612),f(.04,0,1.664),.154,0xf5cf6c,9,.137,true);
  obox(f(0,0,1.054),u*.31,v*.479,z*.07,0xf6e9ae);
 }else if(seed%3==0)ball(f(-.154,0,1.176),{.111,.174,.211},0x332f37,7,5);
}
