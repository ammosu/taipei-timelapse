#version 450
#include "common.glsl"
layout(location=0) in vec3 pos;
layout(location=1) in flat uint mat;
layout(location=2) in vec3 normal;
layout(location=3) in vec2 uv;
layout(location=0) out vec4 frag;
layout(binding=0) uniform sampler2DShadow shadowmap;
float shadow(vec3 n,float nl){
 vec3 p=shadowCoord(pos+n*(.00032*v.range*(1.-nl)+.006));
 p.xy=p.xy*.5+.5;p.z-=.000013;
 float edge=max(abs(p.x-.5),abs(p.y-.5));
 if(edge>.499)return 1.;
 float s=0.;
 for(int i=0;i<12;i++){
  float a=i*2.39996;s+=texture(shadowmap,p+vec3(vec2(cos(a),sin(a))*(sqrt(i+.25)*.63/4096.),0));
 }
 return mix(s/12.,1.,smoothstep(.445,.499,edge));
}
float border(vec2 t,vec2 size){
 vec2 d=min(fract(t),1.-fract(t));
 vec2 k=smoothstep(size-.5*fwidth(t),size+.5*fwidth(t)+.0001,d);
 return 1.-k.x*k.y;
}
vec3 reflection(vec3 r){
 float h=max(.0,r.z);
 vec2 t=r.xy/(h+.14)*1.9;
 float f=noise(t)*.55+.28*noise(t*2.4)+.17*noise(t*5.);
 vec3 env=mix(vec3(.87,1.,1.16),vec3(.17,.41,.80),sqrt(h));
 env=mix(env,vec3(1.22),smoothstep(.5,.72,f+v.cloud*.23));
 float a=atan(r.y,r.x)*13.;
 float roof=hash(floor(vec2(a,13.)))*.29-.065;
 vec3 city=mix(vec3(.075,.094,.12),vec3(.39,.36,.33),noise(vec2(a*1.5,r.z*25.)));
 city*=.72+.43*smoothstep(.25,.35,fract(r.z*35.));
 return mix(city,env,smoothstep(roof-.04,roof+.05,r.z));
}
void main(){
 int id=int(mat>>24u);
 vec3 base=unpackUnorm4x8(mat).bgr;
 vec3 n=normalize(normal),view=normalize(v.eye-pos);
 if(dot(n,view)<0.)n=-n;
 vec3 an=abs(n);vec2 q=an.z>.62?pos.xy:vec2(an.x>an.y?pos.y:pos.x,pos.z);
 float grain=hash(floor(q*170.))-.5;
 float fine=noise(q*47.)-.5;
 float pat=noise(q*.63)*.5+noise(q*3.7)*.3+noise(q*16.)*.2-.5;
 float rough=.85,metal=0.,reflective=0.,ao=1.;
 base*=1.+.04*pat;
 if(id==1){
  vec2 st=q/vec2(.833,.267);st.x+=floor(st.y)*.5;
  float block=hash(floor(st));
  float line=border(st,vec2(.011,.024));
  base*=.731+.367*block+pat*.641+grain*.17+fine*.244;
  base+=vec3(.06,.017,-.033)*(hash(floor(st)+9.)-.5);
  base=mix(base,vec3(.68,.64,.58),line*.82);
  base*=.74+.26*smoothstep(.0,.94,pos.z);
 }else if(id==27){
  vec2 st=q/vec2(.326,.104);
  st.x+=floor(st.y)*.5;
  float chips=noise(q*.81)*.41+noise(q*3.6)*.24+noise(q*17.)*.22+.13*grain;
  float bare=smoothstep(.42,.56,chips);
  base*=.97+.41*pat+grain*.26+fine*.32-.14*(1.-smoothstep(5.52,6.23,pos.z));
  base*=1.-bare*(.129+.313*border(st,vec2(.012,.064))+.148*hash(floor(st)));
  base*=.933+.134*noise(q*vec2(6.,.227));
 }else if(id==2||id==3||id==18){
  float streak=noise(q*vec2(5.,.31))-.5;
  base*=1.+pat*(id==2?.15:.36)+grain*.091+streak*(id==2?.08:.21);
  if(id==3)base*=1.-.12*border(q/vec2(2.4,1.2),vec2(.003));
  if(id==18)base*=.88+.36*streak;
 }else if(id==4||id==14){
  base*=.952+pat*.251+grain*.198+fine*.159+(noise(q*.105)-.5)*.19;
  if(id==4){
   float runoff=noise(q*vec2(.24,.049));
   base*=1.+.13*(runoff-.51);
   float crack=noise(q*.74+vec2(noise(q*2.),noise(q*7.))*.063);
   base*=1.-.239*(1.-smoothstep(.0,.008,abs(.47-crack)))*smoothstep(.51,.74,runoff);
  }
  base*=.91+.1*noise(q*vec2(18.,.15));rough=.69;
 }else if(id==5){
  float k=noise(q*1.7)*.4+noise(q*.38)*.6;
  base*=.713+.36*k+grain*.29+fine*.23+pat*.22;
  base+=vec3(.07,.026,.0)*smoothstep(.46,.75,k);
 }else if(id==6){
  vec2 s=q/vec2(1.12,.57);s.x+=.5*floor(s.y);
  base*=.94+.12*hash(floor(s))+.18*pat+.09*grain;
  base*=1.-.27*border(s,vec2(.007,.013));rough=.6;
 }else if(id==10||id==11||id==17){
  vec2 f=fract(uv);float rnd=hash(floor(uv));
  bool office=id==11;
  bool window=office||(f.x>.113&&f.x<.887&&f.y>.19&&f.y<.79);
  base*=.95+.17*pat+.12*(noise(q*vec2(2.9,.11))-.5);
  if(id==17){
   window=f.x>.24&&f.x<.76&&f.y>.14&&f.y<.81;
   if(floor(uv.y)==1.&&length((f-vec2(.5,.64))*vec2(1.,1.35))<.26)window=true;
   if(f.y<.054||f.x<.053||f.x>.947)base*=.68;
   if(f.y>.94||f.x<.027)base*=1.22;
  }
  if(window){
   vec3 frame=base;
   base=office?base*vec3(.72,.87,1.):vec3(.13,.18,.21);
   base*=office?.84+rnd*.25:.58+rnd*.83;
   if(rnd>(office?.963:.795))base+=vec3(.29,.265,.208)*(.76+.24*cos(uv.y*70.));
   reflective=office?.196:.103;rough=.14;
   if((office&&(f.x<.04||f.y<.09))||abs(f.x-.5)<.013||abs(f.y-.64)<.016||(!office&&f.x<.136)){
    base=frame*(office?1.84:.81);reflective=.04;rough=.44;
   }
   if(!office)ao*=.78+.22*smoothstep(.04,.16,.79-f.y);
  }
  if(!office&&f.y>.79&&f.y<.85)base*=.72;
  if(floor(uv.y)==0.&&id==10){
   base*=.54;
   if(f.x>.09&&f.x<.91&&f.y<.73){base=vec3(.09,.11,.131);reflective=.108;}
  }
  if(id==10){
   float rain=noise(q*vec2(7.15,.056))-.5;
   base*=.924+rain*.28+fine*.086;
   if(f.y<.141&&f.y>.087)base*=.65;
   if(f.y<.185&&f.y>.154)base*=1.28;
   if(f.y>.245&&f.y<.374&&rnd<.28)base=mix(base,vec3(.64,.625,.56),.46);
  }
  if(office&&f.y>.89){base*=1.38;reflective*=.35;}
 }else if(id==7||id==19){
  reflective=id==19?.28:.267;rough=.12;
  base*=.86+.24*noise(q*.75);
 }else if(id==8||id==9||id==16){
  rough=id==8?.39:.245;metal=id==8?.28:.7;reflective=id==8?.10:.28;
  base*=.984+.046*pat+.033*grain;
  if(id==16){base*=1.-.21*border(uv,vec2(.008,.004));base*=.973+.05*hash(floor(uv));}
 }else if(id==20){
  float panel=hash(floor(uv));
  base*=.956+.089*panel+.061*pat+.041*grain;
  base*=1.-.226*border(uv,vec2(.014,.008));
  metal=.92;rough=.359;reflective=.791;
  base*=.965+.022*sin(uv.x*77.)+.026*noise(q*vec2(18.,.124));
 }else if(id==25){
  base*=.96+.075*hash(floor(uv))+.064*pat+.048*grain;
  base*=1.-.154*border(uv,vec2(.011,.009));
  metal=.76;rough=.49;reflective=.55;
 }else if(id==26){
  float wave=sin(uv.x*6.283185);
  n=normalize(n+cross(n,vec3(0,0,1))*wave*.541);
  base*=1.+.43*wave+hash(floor(uv))*.31;
  base*=1.-.39*border(uv,vec2(.055,.041));
  reflective=.197;rough=.169;
 }else if(id==22){
  ivec2 m=ivec2(floor(q*12.));if((m.x+m.y)%3!=0)discard;
 }else if(id==24){
  base*=.83+.48*pat+.46*fine+.26*grain;
  base*=.82+.18*noise(q*vec2(.16,1.16));
 }else if(id==23){
  base*=.93+pat*.193+grain*.08+.058*cos(q.x*44.88);
  base*=1.-.12*border(q/vec2(1.09,2.61),vec2(.008,.006));rough=.565;
 }else if(id==21){
  base*=.82+.34*noise(q*.47);reflective=.174;rough=.172;
  float crossbar=min(abs(fract(uv.x*.27+uv.y)-.5),abs(fract(uv.x*.27-uv.y)-.5));
  if(crossbar<.022)base*=1.412;
 }else if(id==12){
  vec2 coord=pos.xy+vec2(pos.z*.73,-pos.z*1.327);
  vec2 coord2=pos.xz+vec2(-pos.y*.85,pos.y*.469);
  float twigs=noise(coord*11.)*.37+noise(coord2*18.)*.35+.28*noise(coord*35.);
  float shade=noise(coord2*4.67)*.46+noise(coord*7.23)*.54;
  if(uv.x>2.||uv.y>2.){
   vec2 o=uv-4.;
   float coverage=twigs*.73+.27*shade;
   if(coverage<.39+dot(o,o)*.217)discard;
  }
  if(twigs+shade*.17<.515)discard;
  base*=.018+.581*shade+grain*.172+1.143*twigs;
  base=mix(base,vec3(.376,.344,.16),.136);
  float variety=noise(floor(pos.xy*3.)+.174*pos.z);
  base+=vec3(.12,.048,-.01)*(variety-.376);
  n=normalize(n+vec3(noise(coord*13.2),noise(coord2*12.1),noise(coord*17.3))*1.2-.6);
  ao=.85+.15*n.z;
 }else if(id==13){
  vec2 s=q*vec2(.48,.55);
  base*=.7+.46*pat+.16*grain+.46*border(s,vec2(.022,.022))+.18*border(s*vec2(5,9),vec2(.054));
 }else if(id==15){
  base*=.9+.1*pat+.09*grain+.13*sin(uv.x*6.2831853);
  base*=1.-border(uv,vec2(.035,.055))*.29;rough=.46;
 }
 float nl=max(dot(n,v.light),0.);
 float sha=shadow(n,nl);
 float exposure=1.37-v.cloud*1.197;
 vec3 sun=vec3(1.486,1.336,1.163)*exposure;
 vec3 ambient=mix(vec3(.238,.216,.186),vec3(.613,.748,.901),n.z*.5+.5);
 ambient*=.789+.283*v.cloud;
 ambient*=mix(.798,1.,sha);
 if(id==1||id==2||id==17)ambient*=1.28;
 if(id==20||id==25)ambient*=.91;
 if(id==2){
  ao*=.768+.232*smoothstep(.0,.62,10.01-pos.z);
  float dirty=1.-smoothstep(.0,.436,mod(pos.z-.064,5.51));
  base*=1.-.164*dirty;
  base*=.979+.063*noise(vec2(q.x*11.,q.y*.251));
 }
 if(id==12){nl=.27+.72*abs(dot(n,v.light));ambient+=vec3(.05,.085,.02);}
 float fr=pow(max(0.,1.-dot(view,n)),4.);
 vec3 r=reflect(-view,n);
 vec3 lit=base*base*(ambient*ao+sun*(nl*sha));
 if(reflective>0.){
  vec3 env=reflection(r);
  if(id==20||id==25){
   float zenith=smoothstep(-.21,.88,r.z);
   vec3 horizon=mix(vec3(.135,.15,.168),vec3(.742,.77,.816),smoothstep(-.91,.08,r.z));
   env=mix(horizon,vec3(.093,.186,.314),zenith);
   env+=vec3(.045,.054,.065)*noise(r.xy*5.);
   env+=vec3(1.,.944,.849)*pow(max(0.,dot(r,v.light)),11.)*1.26;
   env*=.972+.058*hash(floor(uv));
  }
  float k=reflective*(.44+.49*fr+.42*metal);
  if(id==20)k=.64+.216*fr;
  if(id==25)k=.51+.158*fr;
  lit=mix(lit,env*mix(vec3(1.),base,metal)*(.76+.28*sha),k);
 }
 float nh=max(dot(normalize(view+v.light),n),.0);
 float power=2./pow(rough,3.);
 lit+=sun*pow(nh,power)*min(4.,(power+2.)*.0018)*(1.+metal*2.)*sha*nl;
 float distance=length(v.eye-pos);
 float fog=1.-exp(-distance*v.haze*mix(.24,.85,smoothstep(48.,475.,distance)));
 fog+=.49*smoothstep(660.,1640.,distance);fog=min(.976,fog);
 lit=mix(lit,vec3(.61,.683,.76),fog);
 frag=vec4(lit,1);
}
