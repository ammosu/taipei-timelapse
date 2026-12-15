#version 450
#include "common.glsl"
#include "foliage.glsl"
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
  float a=i*2.39996;s+=texture(shadowmap,p+vec3(vec2(cos(a),sin(a))*(sqrt(i+.25)*(.436+.557*v.cloud)/4096.),0));
 }
 return mix(s/12.,1.,smoothstep(.445,.499,edge));
}
float border(vec2 t,vec2 size){
 vec2 d=min(fract(t),1.-fract(t));
 vec2 k=smoothstep(size-.5*fwidth(t),size+.5*fwidth(t)+.0001,d);
 return 1.-k.x*k.y;
}
layout(binding=3) uniform sampler2D cityMap;
vec4 city(vec2 p){return textureLod(cityMap,p/1228.8+.5,0.);}
vec3 environment(vec3 N,vec3 r,float rough){
 vec3 skyLight=atmosphere(r);
 float a=(v.year-2014.)*.247+v.range*.139;
 vec2 st=2.72*r.xy/(.255+max(0.,r.z)*.805)+vec2(.76*a+.52*sin(a),.37*a+.67*cos(a));
 float cloudy=.48*noise(st*.753)+.34*noise(st*1.36)+.18*noise(st*2.84);
 skyLight=mix(skyLight,vec3(1.34,1.41,1.53),.82*smoothstep(.623-.244*v.cloud,.82-.23*v.cloud,cloudy));
 vec3 result=mix(vec3(.158,.144,.13),skyLight,smoothstep(-.15,.069,r.z));
 if(r.z>.92)return result;
 uint surface=mat>>24u;
 // Skip the overhanging cornice of a recessed shop window in the height field.
 float offset=surface==7u?5.47:surface==11u||surface==26u?1.86:.816;
 vec3 start=pos+N*offset;
 vec3 horizon=vec3(0.);
 float remain=1.,t=1.6;
 for(int j=0;j<19;j++){
  vec3 at=start+t*r;
  vec4 hit=city(at.xy);
  // The height field contains the crown of the globe, never the space below it.
  if((mat>>24u)==25u && distance(at.xy,vec2(23.47,1.854))<20.61)
   hit=vec4(.459,.45,.437,.24);
  float dz=hit.a-at.z;
  float blur=(.35+rough*rough*t*.92);
  float weight=smoothstep(-blur,blur,dz);
  if( max(abs(at.x),abs(at.y))>604.)break;
  if(weight>.001){
   vec3 al=hit.rgb;
   float wall=smoothstep(.6,2.,dz)*smoothstep(6.,16.,hit.w);
   vec2 grid=vec2((at.x+at.y)*.28,at.z*.28);
   float win=smoothstep(.18,.24,fract(grid.y))*(1.-smoothstep(.76,.81,fract(grid.y)));
   al=mix(al,mix(vec3(.526,.48,.435),vec3(.17,.243,.301),mix(win,.5,clamp(rough*t*.135,0.,1.))),wall*.84);
   vec3 bounced=al*al*mix(.51,1.14,clamp(.24+at.z*.03,0.,1.))+.011;
   bounced=mix(bounced,vec3(.55,.61,.68),min(.35,t*.00089));
   horizon+=remain*weight*bounced;
   remain*=1.-weight;
   if(remain<.02)break;
  }
  t=t*1.273+.6;
 }
 return horizon+remain*result;
}
// Nearby roof and canopy heights restrict the sky hemisphere.  Use their
// albedo for low-frequency colour bleeding and let SSAO supply fine contacts.
vec3 skylight(vec3 n,out float access){
 float occupied=0.;vec3 bounce=vec3(0.);
 vec2 dir=vec2(.819,.574);
 for(int i=0;i<12;i++){
  float d=i%3==0?1.72:i%3==1?5.16:16.9;
  vec4 h=city(pos.xy+n.xy*.85+dir*d);
  if((mat>>24u)==25u && distance(pos.xy+n.xy*.85+dir*d,vec2(23.47,1.854))<20.6)h=vec4(.42,.42,.414,.24);
  float slope=(h.a-pos.z-.35)/d;
  float block=clamp(slope*.87,0.,1.)*clamp(dot(dir,n.xy)*1.6+.81,0.,1.);
  occupied+=block;bounce+=block*h.rgb*h.rgb;
  dir=mat2(.866025,.5,-.5,.866025)*dir;
 }
 access=clamp(1.-occupied*.061,.34,1.);
 return bounce*.026;
}
// Continue the high resolution shadow past the edge of the site using
// the neighbourhood height field. A low sun casts shadows into the alleys.
float districtShadow(vec3 n, float s){
 vec3 sc=shadowCoord(pos);float edge=max(abs(sc.x),abs(sc.y));
 if(edge<.886||max(abs(pos.x),abs(pos.y))>610.)return s;
 float trans=1.;
 vec3 start=pos+vec3(n.xy*1.32,1.14);
 for(int i=0;i<12;i++){
  float t=2.41*float(i)+.266*float(i*i)+1.3;
  vec3 a=start+t*v.light;
  float d=city(a.xy).a-a.z;
  trans=min(trans,1.-smoothstep(-.53,2.2+t*.047,d));
 }
 return mix(s,trans,smoothstep(.886,.99,edge));
}
void main(){
 int id=int(mat>>24u);
 vec3 base=unpackUnorm4x8(mat).bgr;
 float contact=1.;
 if(id==30){
  vec2 q=abs(uv*2.-1.);
  float k=pow(q.x,4.)+pow(q.y,4.);
  if(k>1.)discard;
  contact=.399+.601*smoothstep(.108,.827,k);id=4;
 }
 vec3 n=normalize(normal+vec3(0,0,1e-9)),view=normalize(v.eye-pos);
 if(id!=28&&dot(n,view)<0.)n=-n;
 vec3 an=abs(n);vec2 q=an.z>.62?pos.xy:vec2(an.x>an.y?pos.y:pos.x,pos.z);
 float grain=hash(floor(q*170.))-.5;
 float fine=noise(q*47.)-.5;
 float pat=noise(q*.63)*.5+noise(q*3.7)*.3+noise(q*16.)*.2-.5;
 float rough=.85,metal=0.,reflective=0.,ao=1.;
 base*=1.+.04*pat;
 if(id==48){
  vec2 c=abs(uv-vec2(42.,32.));
  vec2 street=vec2(42.,32.)-c;
  bool main=street.y<6.;
  float along=main?uv.x:uv.y;
  float across=main?street.y:street.x;
  float halfWidth=main?5.73:3.81;
  if(!main&&street.x>3.81){
   base=mix(vec3(.212,.212,.218),vec3(.44,.417,.381),smoothstep(2.,2.19,c.y));
   base*=.837+.335*noise(q*.247);
   base*=1.-.351*border(uv/vec2(1.84,2.07),vec2(.017));
  }else{
   base*=.826+.33*noise(q*.481)+.251*grain;
   if(uv.y>6.&&uv.y<58.&&abs(across-3.52)<.137)base=vec3(.704,.635,.584);
   if(main&&street.x>4.07){
    if(abs(across-.136)<.133)base=vec3(.819,.679,.307);
    if(abs(across-3.092)<.107&&mod(along,7.)<2.3)base=vec3(.81);
    if(abs(across-5.38)<.144)base=vec3(.626,.256,.184);
    if(abs(street.x-6.12)<1.55&&fract(across*.921)<.536)base=vec3(.686);
   }
  }
 }else if(id==49){
  float run=noise(q*.42);
  float stain=noise(q*.18+.27*pat);
  float crack=border(q/vec2(3.67,5.21),vec2(.009));
  base*=.744+.295*stain+.179*run+.267*grain-crack*.152;
  base=mix(base,vec3(.186,.291,.221),.278*smoothstep(.552,.87,stain));
  rough=.823;
 }else if(id==50){
  float rib=1.-smoothstep(.045,.123,abs(fract(uv.x*3.8)-.5));
  float seam=border(uv/vec2(1.16,4.),vec2(.047,.022));
  float rust=smoothstep(.489,.891,noise(uv*vec2(2.61,.346))+.255*pat);
  base=mix(base,vec3(.475,.284,.183),rust*.689);
  base*=.938+.153*pat+.148*rib-.178*seam;
  metal=.35;rough=.531;reflective=.046;
 }else if(id==51){
  vec2 canopy=pos.xy+pos.z*vec2(.711,.59);
  float c=noise(canopy*1.529);
  float sprout=noise(canopy*4.28);
  float cluster=.573*c+.427*sprout;
  float rim=abs(dot(view,n));
  if(cluster+.391*rim<.397)discard;
  base*=.618+.664*cluster+.373*grain+.247*n.z;
  n=normalize(n+vec3(sprout-.5,c-.5,.06)*.792);
  ao*=.698+.31*max(0.,n.z);
 }else if(id==54){
  vec2 f=fract(uv)-.5;
  float r=hash(floor(uv)+float(mat&255u));
  base*=.917+.107*noise(q*vec2(3.91,.227))+.115*pat+.053*grain;
  vec2 w=abs(f-vec2(0.,.068));
  if(w.y<.223&&w.x<.294){
   if(w.y>.193||w.x>.266)base*=.423;
   else{
    base=mix(vec3(.111,.144,.176),vec3(.32,.39,.412),r);
    if(r>.52&&f.y>.011)base+=.229;
    reflective=.136;rough=.231;
    if(w.x<.022||abs(f.y-.138)<.016)base=vec3(.68,.69,.67);
   }
  }else if(w.y<.26&&w.x<.326)base*=1.16;
  if(abs(f.y+.236)<.042)base*=.826;
 }else if(id==53){
  vec2 face=q*vec2(5.39,9.8);
  float rain=noise(q*vec2(3.49,.172));
  float soil=smoothstep(.482,.865,rain*.72+.27*noise(q*vec2(16.,.16))+.12*pat);
  base*=.866+.213*hash(floor(face))+.138*pat-.293*soil+.092*border(face,vec2(.053,.061));
  base*=1.-.229*smoothstep(.65,.879,fract(pos.z/3.665));
  rough=.416;reflective=.032;
 }else if(id==52){
  base*=.891+.13*cos(pos.z*27.);
  reflective=.491;metal=.81;rough=.32;
 }else if(id==1){
  vec2 st=q/vec2(.833,.267);st.x+=floor(st.y)*.5;
  float block=hash(floor(st));
  float line=border(st,vec2(.011,.024));
  base*=.731+.367*block+pat*.641+grain*.17+fine*.244;
  base+=vec3(.06,.017,-.033)*(hash(floor(st)+9.)-.5);
  base=mix(base,vec3(.68,.64,.58),line*.82);
  base*=.74+.26*smoothstep(.0,.94,pos.z);
 }else if(id==56){
  // Soffits collect diffuse moisture and formwork marks. No vertical
  // rain runs on the underside of a slab.
  vec2 st=pos.xy+vec2(.75,.25)*pos.z;
  float soffitMottle=fbm(st*.58+noise(st*1.71)*.134);
  float algae=smoothstep(.38,.82,soffitMottle+.034*fine);
  base=mix(vec3(.506,.538,.499),vec3(.371,.411,.352),algae);
  base*=.845+.253*noise(st*3.556)+.127*grain+.17*fine;
  base*=1.-.114*border(st/vec2(3.87,1.381),vec2(.0018,.0031));
  ao=.708;rough=.89;
 }else if(id==27){
  vec2 st=q/vec2(.326,.104);
  st.x+=floor(st.y)*.5;
  float chips=noise(q*.81)*.41+noise(q*3.6)*.24+noise(q*17.)*.22+.13*grain;
  float bare=smoothstep(.42,.56,chips)*(1.-.74*smoothstep(1902.,1925.,v.year));
  base*=.97+.34*pat+grain*.21+fine*.251-.14*(1.-smoothstep(5.52,6.23,pos.z));
  base*=1.-bare*(.129+.313*border(st,vec2(.012,.064))+.148*hash(floor(st)));
  base*=.933+.134*noise(q*vec2(6.,.227));
 }else if(id==2||id==3||id==18){
  float rain=noise(q*vec2(4.17,.282)+pat*.37);
  float drip=noise(q*vec2(17.,.136)+rain*.92);
  float wet=smoothstep(.512,.836,.71*rain+.29*drip);
  float crust=smoothstep(.52,.825,noise(q*vec2(.317,1.42))+.32*pat);
  base*=1.+pat*(id==2?.228:.395)+grain*.121+(rain-.5)*.112;
  base*=1.-wet*(id==2?.116:.235)-crust*.102;
  base=mix(base,vec3(.324,.278,.211),wet*crust*.235);
  if(id==3){
   base*=1.-.119*border(q/vec2(2.47,1.223),vec2(.0027));
   float chip=smoothstep(.761,.844,noise(q*54.)+.087*grain);
   base*=1.-.146*chip;
   rough=clamp(.72+.22*pat-.25*wet,.47,.88);
  }
  if(id==18){
   float lichen=smoothstep(.532,.72,fbm(q*vec2(4.8,2.31))+.158*fine);
   float fibre=fbm(q*vec2(29.,1.64)+vec2(1.2*pat,0.));
   base*=.577+.251*drip+.473*fibre+.171*grain;
   base=mix(base,vec3(.62,.606,.527),.728*lichen);
   base*=1.-.259*smoothstep(.551,.82,noise(q*vec2(81.,7.5)+fibre));
  }
 }else if(id==33){
  vec2 g=pos.xy+vec2(pos.z*.775,pos.z*1.141);
  float mixgrain=noise(g*76.)-.5;
  float aggregate=smoothstep(.6,.72,noise(g*27.)+.125*grain);
  base*=.928+.358*pat+.39*mixgrain+.395*grain-.159*aggregate;
  base+=vec3(.101,.094,.078)*smoothstep(.666,.76,noise(g*93.)+.066*grain);
  rough=.902;
  ao*=.77+.146*smoothstep(.0,.67,pos.z);
 }else if(id==34){
  vec2 g=pos.xy+pos.z*vec2(.915,.341);
  vec2 band=vec2(pos.x+pos.y,.958*pos.z+.251*pos.x-.133*pos.y);
  float vein=fbm(g*4.2);
  float bed=fbm(band*vec2(1.517,26.)+vein*2.38);
  float fleck=noise(g*72.)-.5;
  float moss=smoothstep(.55,.78,fbm(g*2.4)+.085*fleck);
  float dust=noise(g*31.73)-.5;
  base*=.618+.279*vein+.447*bed+.189*grain+.326*dust+.275*fleck;
  base=mix(base,vec3(.223,.258,.124),moss*.53);
  base+=vec3(.209,.172,.129)*smoothstep(.689,.793,bed+.18*fleck);
  base*=.469+.531*smoothstep(.017,.284,pos.z);
  n=normalize(n+.201*vec3(fleck,dust,bed-.5));
 }else if(id==35){
  float grit=noise(q*49.)-.5;
  float tracks=noise(q*vec2(2.38,14.41));
  base*=.759+.393*grit+.269*grain+.386*pat+.285*tracks;
  base*=1.-.186*smoothstep(.44,.71,fbm(q*.56));
  n=normalize(n+vec3(grit,tracks-.5,grain)*.611);
  rough=.837;
 }else if(id==36){
  vec2 wire=abs(fract(vec2(uv.x+uv.y,uv.y-uv.x))-.5);
  if(min(wire.x,wire.y)>.045)discard;
  rough=.381;
 }else if(id==59){
  // Broad wear and compacted wheel paths in the grassy vacant lot and
  // the staging yard. Cut front moves SW to NE independently of the piles.
  vec2 d=q-vec2(18.22,-3.73);
  float soil=fbm(q*.072),coarse=fbm(q*.43),mud=fbm(q*vec2(.181,.063));
  float t=smoothstep(2012.27,2012.41,v.year);
  float route=min(abs(d.y+3.16*sin(q.x*.026)-1.72),abs(q.x+111.+q.y*.139));
  route=min(route,min(abs(q.y+92.),abs(q.x-148.)));
  route+=1.66*(fbm(q*.027)-.5)+.227*coarse;
  float track=(1.-smoothstep(.23,.733,abs(route-1.18)+.17*pat))*smoothstep(.242,.665,mud);
  float lane=1.-smoothstep(2.83,4.68,route+pat*.635);
  float scrub=smoothstep(.262,.656,soil*.89+.248*coarse+.28*pat-.11-.33*lane);
  vec3 dry=mix(vec3(.536,.432,.325),vec3(.233,.29,.146),scrub);
  vec3 gravel=mix(vec3(.329,.29,.238),vec3(.631,.602,.539),mud);
  base=mix(dry,gravel,t);
  float bowl=length(d/vec2(114.,85.));
  float cut=clamp((v.year-2012.292)/.646,0.,1.)*2.61-1.34;
  float edge=dot(d,vec2(.0044,.0103))+soil*.482-.22+pat*.067;
  float pit=(1.-smoothstep(.974,1.024,bowl+.03*pat))*(1.-smoothstep(cut-.061,cut+.049,edge));
  float dirt=.17*noise(q*vec2(.17,1.33))+.673*soil+.159*coarse;
  base=mix(base,mix(vec3(.233,.177,.121),vec3(.547,.424,.306),dirt),pit);
  base*=.862+pat*.321+.189*grain+.284*coarse;
  base*=1.-.166*track-.103*lane;
  base*=1.-.311*pit*smoothstep(.837,1.,bowl);
  rough=.896;
 }else if(id==58){
  // Mud and crushed brick outside the north gate. The dirt road is kept
  // bare by carts, while scrub and darker planting plots cover the verges.
  vec2 d=q-vec2(1.35,1.);
  vec2 g=vec2(dot(d,vec2(.9668,-.25545)),dot(d,vec2(.25545,.9668)));
  float broad=fbm(g*.059+.17*pat),bed=fbm(g*vec2(.276,.057)+.21*pat);
  float eroded=smoothstep(.36,.79,bed+.148*pat);
  float yard=hash(floor((g+pat*.288)/vec2(14.29,10.7)));
  float farm=smoothstep(13.,29.,min(abs(g.x),abs(g.y))+broad*5.);
  float dry=smoothstep(.37,.81,fbm(g*.329)+.21*pat);
  float verge=smoothstep(3.,12.,abs(g.x)+7.8*(bed-.5))*smoothstep(4.,12.,abs(g.y)+2.*pat);
  float field=verge*smoothstep(.25,.7,bed*.392+.531*broad+.47*(yard-.4)*farm+.343*farm);
  float faint=smoothstep(1903.,1915.,v.year)*.61+smoothstep(1949.,1959.,v.year)*.28;
  float ridge=noise(g*vec2(3.65,.231));
  base*=.886+.269*pat+.324*grain+.172*fine+.216*(broad-.5)-.165*eroded;
  vec3 crop=mix(vec3(.187,.249,.119),vec3(.418,.371,.211),dry);
  base=mix(base,crop*(.76+.349*ridge+.241*grain),(1.-faint)*field);
  base+=.115*vec3(.879,.796,.677)*smoothstep(.673,.772,noise(g*24.)+pat*.141);
  rough=.858;
 }else if(id==32){
  float compact=fbm(q*vec2(.446,.036));
  float wear=fbm(q*.37+pat);
  float gravel=smoothstep(.622,.784,noise(q*33.)+.168*grain);
  float stria=noise(q*vec2(6.,.118))-.5;
  base*=.957+.276*(wear-.5)+.389*pat+.187*grain+.223*fine+.11*stria;
  base+=vec3(.146,.12,.09)*gravel;
  float paved=smoothstep(1942.+compact*8.,1953.7+4.79*compact,v.year);
  base=mix(base,vec3(.376,.362,.338)*(.966+.315*pat+.218*grain+.17*fine),paved);
  rough=.81;
 }else if(id==4||id==14){
  float broad=fbm(q*.126)-.5;
  float rock=noise(q*27.)*.57+.43*noise(q*54.);
  float clump=smoothstep(.423,.75,noise(q*1.37)+.31*pat);
  float runoff=fbm(q*vec2(.29,.039));
  if(id==4){
   // Asphalt aggregate, feathered repairs and small irregular fissures.
   vec2 square=floor(q/vec2(4.3,6.4)+.021*pat);
   float patchShade=hash(square);
   float repair=smoothstep(.446,.456,noise(q*.153+.044*pat))*.7;
   vec2 cc=q*.354+vec2(noise(q*1.68),noise(q*3.12))*.091+.025*pat;
   float crack=abs(noise(cc)-.538);
   float fissure=(1.-smoothstep(.0003,.004+fwidth(crack)*.35,crack))*smoothstep(.48,.73,runoff);
   if(base.r<base.g*1.21)base=mix(base,vec3(dot(base,vec3(.33333))),.69);
   base*=vec3(1.128,1.084,1.037);
   float longitudinal=fbm(v.range>200.?vec2(q.x*.083,(q.y+.038*q.x)*1.172):vec2(q.y*.188,q.x*.975));
   base*=.884+.214*longitudinal;
   float tar=1.-smoothstep(.0,.009,abs(noise(q*.57+noise(q*6.16)*.031)-.457));
   base*=1.-.158*tar*smoothstep(.499,.805,runoff);
   base*=.965+.28*pat+.173*grain+.224*(rock-.5)+.395*broad+.13*(patchShade-.5)-repair*.19;
   base*=1.+.162*(runoff-.5)+.066*(noise(q*vec2(13.,.427))-.5)-.292*fissure;
   rough=.582+clump*.12+pat*.074;
   reflective=0.;base*=contact;
  }else{
   base*=.95+pat*.49+.209*grain+.249*(rock-.5)+broad*.383;
   base=mix(base,vec3(.459,.407,.332),clump*.354);
   base*=.946+.128*noise(q*vec2(16.,.125));
   base+=vec3(.123,.114,.094)*smoothstep(.71,.81,rock+.121*grain);
  }
 }else if(id==5){
  float k=fbm(q*.645+.28*pat),tuft=noise(q*5.65)*.4+.6*noise(q*1.89);
  float slope=fbm(q*vec2(.193,.119));
  float path=fbm(q*vec2(.513,.071)+pat*.273);
  float worn=smoothstep(.47,.727,slope*.681+.319*path);
  float dry=smoothstep(.318,.813,.416*k+.194*tuft+.39*slope);
  vec3 grass=mix(vec3(.186,.243,.116),vec3(.395,.403,.19),dry);
  grass=mix(grass,vec3(.38,.35,.251),worn*.571);
  float mottling=noise(q*vec2(7.2,26.9)+noise(q*3.71)*1.31);
  grass+=vec3(.069,.047,.019)*(mottling-.5);
  float blades=noise(q*vec2(94.,37.)+vec2(.3,1.2)*noise(q*24.));
  base=grass*clamp(.935+pat*.371+grain*.261+fine*.274+.373*(tuft-.5)+.344*(blades-.5),.438,1.54);
  n=normalize(n+vec3(blades-.5,grain,.11)*.486);
  ao*=.889;
 }else if(id==6){
  vec2 s=q/vec2(.957,.477);s.x+=.5*floor(s.y);
  float slab=hash(floor(s));
  float wet=smoothstep(.433,.741,fbm(q*.483)+.145*pat);
  float seam=border(s,vec2(.006,.011));
  float rust=fbm(q*vec2(1.07,3.1)+pat*.16);
  float efflorescence=smoothstep(.51,.74,rust+.12*grain);
  base*=.827+.174*slab+.283*pat+.113*grain+.151*fine;
  base*=1.-.105*efflorescence;
  base*=.933+.137*noise(q*.171);
  float joint=border(q/vec2(3.827,2.862),vec2(.0028,.0039));
  base*=1.-.446*seam-wet*.186-.184*joint;
  base+=vec3(.032,.008,-.020)*(hash(floor(s)+7.)-.5);
  rough=.623+.083*pat-.251*wet;
  reflective=0.;
 }else if(id==43){
  vec2 g=vec2(uv.x*8.,uv.y);
  float tint=hash(vec2(floor(g.x),1.37));
  base*=.762+.47*tint;
  float pole=1.-smoothstep(.004,.022,abs(fract(g.x)-.266));
  float seat=(1.-smoothstep(.404,.437,abs(fract(g.x)-.51)))*(1.-smoothstep(.199,.358+.084*tint,g.y));
  base=mix(base,vec3(.197,.241,.267),seat*.839);
  base=mix(base,vec3(.419,.389,.246),pole*.64);
  reflective=.246+.078*tint;rough=.136;
 }else if(id==44){
  float rust=fbm(q*vec2(1.67,4.247));
  float streak=fbm(q*vec2(8.34,.51));
  float stain=smoothstep(.466,.689,rust*.69+streak*.31+.227*fine);
  base*=.687+.521*pat+.189*grain+.168*fine+.393*streak-.279*stain;
  base=mix(base,vec3(.238,.187,.153),.466*stain);
 }else if(id==45){
  float missing=fbm(q*11.7)+.17*grain;
  float polish=fbm(q*1.32);
  float fade=smoothstep(.556,.766,missing+polish*.354-.138);
  base=mix(base*(.764+.381*noise(q*13.7)+.161*grain),vec3(.324,.307,.286),fade*.869);
  rough=.741;
 }else if(id==46){
  float wave=sin(uv.x*4.189+sin(uv.x*2.094))*.057;
  float crest=abs(uv.y-.293+wave);
  base=mix(base,vec3(.285,.612,.661),smoothstep(.066,.089,crest)*step(uv.y,.36-wave));
  base+=.257*vec3(.479,.851,.872)*(1.-smoothstep(.011,.037,crest));
  base*=.929+.117*pat+.086*grain;
 }else if(id==47){
  // Frosted vertical glazed fins at the mall above the shop fronts.
  float joint=border(uv,vec2(.019,.007));
  base*=.896+.183*smoothstep(.018,.354,uv.x)+.056*pat-.199*joint;
  base*=1.-.154*exp(-uv.y*14.);
  n=normalize(n+.0097*vec3(uv.x,pat,.1));
  reflective=.31;rough=.276;
 }else if(id==42){
  float d=length(uv-.5);
  if(d>.487)discard;
  base*=.427+.83*smoothstep(.137,.221,d)+.349*cos(d*76.);
  if(d<.127)base=vec3(.584);
 }else if(id>=38&&id<=41){
  vec2 f=fract(uv),k=floor(uv);
  float rnd=hash(k+float(mat&255u));
  float rain=noise(q*vec2(3.72,.137)),drip=noise(q*vec2(19.3,.139));
  float grime=.79+.281*rain+.114*drip+.182*pat+.087*grain;
  float sides=min(f.x,1.-f.x);
  bool block=id==40;
  float bar=block?.224:id==38?.048:id==39?.032:.132;
  float sill=block?.272:id==39?.239:.159;
  float lintel=block?.755:id==41?.81:.858;
  if(id==38||id==39){
   vec2 tile=q*vec2(5.44,8.38);
   float grout=border(tile,vec2(.039,.043));
   base*=.899+.172*hash(floor(tile))+.104*grout;
  }
  float dirty=1.-smoothstep(.01,.293,abs(f.y-.04));
  base*=grime-.13*dirty-.146*dirty*rain;
  if(id==39){
   base*=.953;
   float ledge=1.-smoothstep(.091,.13,abs(f.y-.112));
   base*=1.-.174*ledge;
   if(uv.y>6.)base*=.864;
  }
  if(f.y>lintel&&f.y<lintel+.049)base*=.713;
  if(f.y<sill&&f.y>sill-.037)base*=1.296;
  if(sides>bar&&f.y>sill&&f.y<lintel){
   float cols=id==41?2.:id==40?1.:3.;
   float pane=fract((f.x-bar)/(1.-2.*bar)*cols);
   vec3 frame=base;
   base=mix(vec3(.063,.086,.109),vec3(.226,.276,.283),rnd);
   if(id==39){
    base*=vec3(.874,.861,.789);
    if(rnd>.495)base+=vec3(.231,.226,.181)*(.89+.11*sin(uv.x*88.));
   }
   reflective=block?.232:.114+.081*hash(k);
   if(id==39)reflective*=.36;
   rough=.151;
   float curtain=hash(k.yx+floor(f.x*cols)*.31+15.);
   if(curtain>.688&&f.y>.119+(curtain-.688)*1.6){
    base=mix(vec3(.49,.461,.421),vec3(.262,.323,.351),rnd);
    base*=.822+.274*abs(sin(f.y*73.));
    reflective*=.47;
   }
   if(rnd<.129)base*=vec3(.436,.496,.574);
   if(pane<.047||abs(f.y-.671)<.011||sides<bar+.024||f.y<sill+.019||f.y>lintel-.031){
    base=frame*(id==39?.69:.833);
    reflective=.015;
   }
   ao*=.561+.439*smoothstep(.0,.147,lintel-f.y);
  }
  if(uv.y<1.&&f.y<.881){
   base*=.385;
   if(f.x>.083&&f.x<.917&&f.y<.734){base=vec3(.076,.091,.114);reflective=.097;}
  }
  if(id==41){
   if(f.y<.291){base*=.803;reflective*=.517;}
   if(f.x<.061)base*=1.19;
  }
 }else if(id==37){
  // A single continuous graphic in panel space. No per-cell type simulation.
  float key=fract(float(mat&255u)*.375596+float((mat>>16u)&255u)*.03479);
  vec3 ink=dot(base,vec3(.3,.5,.2))>.548?vec3(.22,.28,.32):vec3(.961,.934,.871);
  float x=uv.x,y=uv.y;
  if(key<.35){
   float ridge=.21+.18*sin(4.*x+1.3)+.07*sin(13.2*x+.21);
   if(length((uv-vec2(.72,.61))*vec2(1.,.53))<.118)base=mix(base,vec3(1.,.773,.49),.93);
   if(y<ridge+.17)base=mix(base,ink,.46);
   if(y<ridge)base*=.65;
  }else if(key<.63){
   float k=x-.168*y;
   if(k<.062||k>.877)base*=.66;
   if((k>.075&&k<.112)||(k>.128&&k<.142)||abs(y-.15)<.035)base=mix(base,ink,.88);
  }else if(key<.82){
   float r=length((uv-vec2(.193,-.782))*vec2(1.35,1.));
   if(r<1.29)base*=1.27;
   if(abs(r-1.22)<.068||abs(r-1.38)<.023)base=mix(base,ink,.71);
  }else if(y>.847||y<.14)base=mix(base,ink,.71);
  base*=.96+.085*pat;
  rough=.54;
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
   reflective=office?.274:.132;rough=.14;
   if((office&&(f.x<.04||f.y<.09))||abs(f.x-.5)<.013||abs(f.y-.64)<.016||(!office&&f.x<.136)){
    base=frame*(office?1.51:.81);reflective=.04;rough=.44;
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
 }else if(id==31){
  // Frit border, glass transmission, the shaded dashboard, rear light
  // and seat headrests viewed through the tinted windscreen.
  float x=abs(uv.x-.5)*2.,y=uv.y;
  float edge=1.-smoothstep(.011,.043,min(min(y,1.-y),.5-.5*x));
  float seat=1.-smoothstep(.021,.118,length((vec2(x,y)-vec2(.486,.438))*vec2(.502,.923))-.068);
  float cabin=smoothstep(.21,.35,y)*(1.-smoothstep(.77,.927,y));
  float behind=cabin*(1.-smoothstep(.67,.86,x))*(1.-.897*seat);
  float pillar=1.-smoothstep(.039,.105,abs(x-.933+.094*y));
  base=vec3(.098,.109,.112)+vec3(.094,.122,.124)*behind;
  base+=vec3(.079,.068,.046)*(1.-smoothstep(.11,.24,y));
  base*=1.-.57*edge-.244*pillar;
  reflective=.19+.186*smoothstep(.289,.951,y);
  rough=.084;
  n=normalize(n+vec3(.011*pat,.013*pat,.002*fine));
 }else if(id==57){
  // Blurred neutral registration panel with a raised surround.
  float edge=border(uv,vec2(.047,.092));
  float strip=smoothstep(.13,.41,uv.y)*(1.-smoothstep(.59,.86,uv.y));
  base*=.951-.185*strip-.518*edge+.037*pat;
  rough=.564;
 }else if(id==29){
  rough=.251+.052*pat;
  reflective=.195;
  metal=.23;
  base*=1.+.036*fine+.022*grain;
 }else if(id==7){
  reflective=.403;rough=.12;
  n=normalize(n+vec3(.009,.016,.011)*(noise(q*.294)-.5));
  base*=.86+.24*noise(q*.75);
 }else if(id==8||id==9||id==16){
  rough=id==8?.365+pat*.165:.245+.115*pat;metal=id==8?.28:.7;reflective=id==8?.10:.28;
  base*=.984+.046*pat+.033*grain;
  if(id==16){base*=1.-.21*border(uv,vec2(.008,.004));base*=.973+.05*hash(floor(uv));}
 }else if(id==20){
  float panel=hash(floor(uv));
  float roll=noise(vec2(uv.x*13.34,uv.y*.444));
  float sequence=hash(vec2(floor(uv.x),floor(uv.y*.241)));
  base*=.926+.093*panel+.061*pat+.033*grain+.058*sequence;
  base*=1.-.493*border(uv,vec2(.0151,.0118));
  base*=1.+.165*border(uv+vec2(.024,.019),vec2(.007,.004));
  n=normalize(n+vec3(.47,.29,.114)*(.018*(roll-.5)+.029*(panel-.5)));
  metal=.952;rough=.302+.057*panel;reflective=.791;
  base*=.965+.022*sin(uv.x*77.)+.026*noise(q*vec2(18.,.124));
 }else if(id==25){
  // Analytic seams on each spherical triangle. Integrate subpixel lines over
  // the current footprint, rather than adding darker, raised geometry.
  vec3 bary=vec3(uv,1.-uv.x-uv.y);
  vec3 fw=max(fwidth(bary),vec3(.00004));
  vec3 edge=clamp(.5+(.000637-bary)/fw,0.,1.)*min(vec3(1.),.001984/fw);
  float seal=max(max(edge.x,edge.y),edge.z);
  vec2 sheet=vec2(18.*uv.x,4.*(uv.y+uv.x*.5));
  vec2 w=max(fwidth(sheet),vec2(.0001)),k=abs(fract(sheet+.5)-.5);
  vec2 line=clamp(.5+(vec2(.017,.0039)-k)/w,0.,1.)*min(vec2(1.),vec2(.069,.018)/w);
  float brushed=noise(sheet*vec2(15.36,.67))-.5;
  float panel=hash(floor(sheet));
  float bloom=fbm(vec2(pos.x*.172+pos.y*.157,pos.z*.135))-.5;
  base*=.963+.047*panel+.044*brushed+.119*bloom+.034*grain;
  base*=1.+.268*line.x+.103*line.y-.617*seal;
  float drip=exp(-120.*abs(n.y*.873+n.x*.383-.651))*smoothstep(.036,.247,n.z);
  base*=1.-.118*drip;
  metal=.936;rough=.508+.081*(panel-.5)+brushed*.057;reflective=.618;
 }else if(id==26||id==19){
  float u=fract(uv.x),t=fract(uv.y);
  float wave=sin(3.14159265*u);
  float seam=1.-smoothstep(.006,.04,min(u,1.-u));
  float rib=smoothstep(.48,.893,wave);
  float frost=noise(vec2(uv.x*4.,uv.y*.141))-.5;
  float rnd=hash(floor(uv));
  if(id==19){
   // Indigo film over the corrugation, overlapping strips and adhesive lines.
   base*=.53+.226*wave+.169*rnd+frost*.31;
   base+=vec3(.008,.029,.067)*smoothstep(.771,.879,u);
   base*=1.-.273*seam;
   reflective=.098;rough=.294;
  }else{
   base*=.561+.495*rnd+.237*wave;
   base*=.627+.393*smoothstep(.12,.43,t);
   reflective=.093+.124*rib+.103*rnd;
   if(abs(t-.847)<.009&&rnd>.719&&u>.176&&u<.746){
    base=vec3(.975,.781,.413);reflective=.062;
   }
   rough=.137+.03*frost;
  }
  reflective*=1.-.91*seam;
  base*=1.-.26*seam;
 }else if(id==22){
  ivec2 m=ivec2(floor(q*12.));if((m.x+m.y)%3!=0)discard;
 }else if(id==24){
  vec2 plant=q*vec2(8.61,11.43);
  float bed=fbm(q*1.561);
  float petal=smoothstep(.43,.12+1.,noise(plant)+grain*.18);
  float lower=1.-smoothstep(.63,3.41,q.y);
  base=mix(vec3(.118,.191,.104),vec3(.28,.365,.117),.392*lower+.453*bed);
  base*=.751+.64*pat+.46*fine+.26*grain+.323*petal;
  base*=.94+.321*noise(q*vec2(.971,2.16))+.156*lower;
  n=normalize(n+vec3(grain,fine,petal-.5)*.493);
 }else if(id==23){
  base*=.93+pat*.193+grain*.08+.058*cos(q.x*44.88);
  base*=1.-.12*border(q/vec2(1.09,2.61),vec2(.008,.006));rough=.565;
 }else if(id==21){
  base*=.82+.34*noise(q*.47);reflective=.174;rough=.172;
  float crossbar=min(abs(fract(uv.x*.27+uv.y)-.5),abs(fract(uv.x*.27-uv.y)-.5));
  if(crossbar<.022)base*=1.412;
 }else if(id==55){
  float vein=1.-smoothstep(.022,.066,abs(uv.x));
  base*=.857+.241*uv.y+.174*vein+.082*grain;
  base+=vec3(.024,.035,-.006)*uv.y;
  ao=.716+.24*uv.y;
  rough=.54;
 }else if(id==28){
  vec3 sampleLeaf=leafSpray(uv);
  base*=sampleLeaf.z;
  base+=vec3(.053,.027,-.014)*(sampleLeaf.x*.5+sampleLeaf.y*.5);
  n=normalize(n+vec3(sampleLeaf.xy,sampleLeaf.x*sampleLeaf.y)*.567+vec3(0.,0.,.29));
  ao=clamp(.71+.27*n.z,.55,1.);
  rough=.61;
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
 float sha=districtShadow(n,shadow(n,nl));
 float air=aerial();
 float clear=1.-smoothstep(.09,1.02,v.cloud);
 // Overhead the air column to the construction site is mostly above
 // the boundary layer. Keep direct light on the steel even in thin cloud.
 clear=mix(clear,.58+.42*clear,air);
 float photo=1.-air;
 float warmth=jiantanSun()*photo;
 float extra=.544*warmth+.227*mallSun()*photo;
 float exposure=mix(.16,2.48+extra,clear)*(1.-.043*air);
 vec3 sun=mix(vec3(1.04,1.045,1.067),vec3(1.225,1.116,.921)+warmth*vec3(.067,.013,-.044),clear)*exposure;
 float access=1.;
 vec3 bleed=(id==28||id==12||id==55)?vec3(.0):skylight(n,access);
 access*=1.-.253*air*(1.-smoothstep(.0,13.,pos.z));
 float up=clamp(.49+.51*n.z,0.,1.);
 vec3 dome=mix(vec3(.884,.931,1.008),vec3(.362,.511,.862)+warmth*vec3(.058,.16,.329),clear);
 vec3 ground=mix(vec3(.204,.183,.161),vec3(.292,.236,.172),clear);
 vec3 ambient=mix(ground,dome,up*up*.64+up*.36);
 ambient=ambient*access+bleed;
 ambient*=mix(.711-.123*air+.136*gateCloud(),1.,sha);
 if(id==56)ambient=vec3(.285,.281,.262)*(.74+.36*access);
 if(id==3&&gateCloud()>.05)ambient+=vec3(.109,.127,.07)*gateCloud();
 ambient+=vec3(.056,.037,.018)*(1.-up)*clear;
 ambient*=mix(vec3(1.),vec3(.555,.621,.721),air);
 if(id==1||id==2||id==17)ambient*=1.145;
 if(id==1||id==2){
  // Recess inside the through-passage, and the shadow below the eaves.
  vec2 local=mat2(.9668,.25545,-.25545,.9668)*(pos.xy-vec2(1.35,1.));
  float recess=1.-smoothstep(2.2,5.692,abs(local.y));
  float gate=1.-smoothstep(1.88,2.18,abs(local.x));
  ao*=1.-.788*recess*gate*(1.-smoothstep(4.68,5.3,pos.z));
 }
 if(id==2){
  float repair=noise(q*vec2(1.89,.975)+.1*fine);
  base=mix(base,vec3(.575,.27,.204),.107+.118*repair);
  base*=.942+.114*fbm(q*.811);
 }
 if(id==20||id==25)ambient*=.952;
 if(id==2){
  ao*=.636+.364*smoothstep(.0,.79,10.01-pos.z);
  float dirty=1.-smoothstep(.0,.436,mod(pos.z-.064,5.51));
  base*=1.-.164*dirty;
  base*=.979+.063*noise(vec2(q.x*11.,q.y*.251));
 }
 if(id==12||id==28||id==55){
  nl=.18+.72*abs(dot(n,v.light));
  float through=pow(max(0.,dot(v.light,-view)),2.);
  ambient+=vec3(.047,.063,.023)+vec3(.53,.651,.101)*through*(.21+.79*sha);
  ambient*=.726+.311*sha;
  if(id==55)nl=.14+.66*abs(dot(n,v.light))+.212*through;
  ambient+=vec3(.496,.555,.154)*pow(max(0.,dot(v.light,-view)),4.)*sha*clear;
 }
 float fr=pow(max(0.,1.-dot(view,n)),5.);
 vec3 r=reflect(-view,n);
 vec3 lit=base*base*(ambient*ao+sun*(nl*sha));
 // Grazing reflection on the aggregate, strongest on tire-polished patches.
 if(id==4||id==6){
  float grazing=pow(1.-max(.0,dot(view,n)),4.);
  float polish=smoothstep(.45,.812,noise(q*vec2(.17,.517))+.159*pat);
  lit+=vec3(.73,.81,.927)*grazing*(.006+.021*polish)*access*(.41+.59*sha)*contact;
 }
 if(reflective>.001){
  vec3 env=environment(n,r,rough);
  float k=reflective*(.64+.19*metal)+fr*(.73-.54*metal);
  if(id==7){
   env*=vec3(.727,.842,.881);
   float shelf=(1.-smoothstep(.015,.053,abs(fract(pos.z*.716)-.573)))*noise(q*.24);
   lit+=vec3(.045,.041,.034)*shelf;
   float blinds=.895+.105*noise(vec2(floor((pos.x+pos.y)*.732),floor(pos.z*.24)));
   k*=blinds;
  }
  if(id==47){
   float bend=noise(vec2(floor((pos.x-pos.y)*.788),floor(pos.z*.217)));
   float gloss=pow(max(0.,dot(r,normalize(vec3(-.74,-.76,.44)))),10.);
   env=mix(env,vec3(.601,.688,.742),.218);
   env+=vec3(1.51,1.527,1.48)*clear*(.053+gloss)*(.427+.961*bend);
   k=.309+.456*fr;
  }
  if(id==29){
   float facing=max(dot(n,view),0.);
   k=clamp(.074+.426*fr+.085*(1.-facing),.044,.635);
   env+=vec3(1.,.935,.899)*pow(max(.0,dot(r,v.light)),81.)*clear*sha*2.41;
   lit*=.873+.086*n.z;
  }
  if(id==31){
   env=mix(env,vec3(.071,.088,.096),.146);
   env*=vec3(.595,.667,.685);
   env+=vec3(.082,.116,.123)*smoothstep(.5,.93,uv.y);
   env+=vec3(.284,.341,.362)*smoothstep(.49,.72,noise(r.xy*5.7+2.7*r.z))*smoothstep(.02,.376,r.z);
   k=.097+reflective*.227+.284*fr;
  }
  if(id==16&&jiantanSun()>.01)env*=vec3(.87,1.06,1.436);
  if(id==19){
   k=.067+.044*fr;
   env*=vec3(.293,.459,.63);
  }
  if(id==26){
   float front=clamp(dot(view,n),0.,1.);
   float stripe=pow(abs(cos(uv.x*3.14159265)),3.);
   env*=vec3(.532,.71,.74)*(.53+.774*stripe);
   k=clamp(.051+reflective*.483+fr*.407,.032,.527);
   float glint=pow(max(.0,cos((uv.x+.217)*6.283185)),5.);
   lit+=vec3(.024,.038,.044)*glint;
   lit+=vec3(.012,.019,.022)*smoothstep(.619,.91,front);
  }
  if(id==25){
   vec3 sharp=env;
   // Wide reflection lobe of satin aluminium. Sky/ground transition is broad,
   // the underside occluded by the plaza and the glass core.
   vec3 reflected=vec3(.0);
   vec3 t=normalize(cross(r,abs(r.z)<.93?vec3(0,0,1):vec3(0,1,0))),b=cross(t,r);
   for(int j=0;j<6;j++){
    float a=2.39996*float(j);
    reflected+=environment(n,normalize(r+(cos(a)*t+sin(a)*b)*(.148+.056*j)),.69);
   }
   vec3 broad=reflected*(1./6.);
   float skySide=smoothstep(-.81,.51,n.z);
   vec3 aluminium=mix(vec3(.154,.148,.139),vec3(.704,.741,.79),skySide);
   aluminium*=.672+.329*smoothstep(-.92,.398,n.x);
   env=mix(aluminium,broad,.321)+sharp*.019;
   float glint=pow(max(.0,dot(r,normalize(vec3(.37,-.79,.47)))),9.);
   env+=vec3(.203,.225,.289)*glint;
   env*=.796+.265*smoothstep(-.432,.659,r.z);
   env+=vec3(1.,.944,.833)*pow(max(.0,dot(r,v.light)),7.51)*.756*clear*sha;
   env*=.743+base*.322;
   k=.768+.085*fr;
   lit*=.67;
  }
  if(id==20){
   float zenith=smoothstep(-.21,.88,r.z);
   vec3 horizon=mix(vec3(.116,.14,.173),vec3(.682,.693,.726),smoothstep(-.87,.09,r.z));
   vec3 blurred=mix(horizon,mix(vec3(.459,.496,.57),vec3(.056,.135,.292),clear),zenith);
   env=mix(blurred,env,.179)*(.607+.323*smoothstep(-.91,.05,r.z));
   env+=vec3(1.,.944,.849)*pow(max(0.,dot(r,v.light)),12.)*1.33*clear*sha;
   k=.649+.216*fr;
  }
  lit=mix(lit,env*mix(vec3(1.),base,metal)*(.76+.24*sha),min(.945,k));
 }
 float nh=max(dot(normalize(view+v.light),n),.0);
 float power=2./max(.00019,pow(rough,3.5));
 lit+=sun*pow(nh,power)*min(5.,(power+2.)*.00197)*(1.+metal*2.)*sha*nl;
 float distance=length(v.eye-pos);
 float siteDistance=length(v.eye-v.center);
 float beyond=max(0.,distance-siteDistance*.97);
 float optical=distance*v.haze*mix(.47,1.39,smoothstep(42.,439.,distance));
 optical=mix(optical,distance*.000019+beyond*(.00013+.00045*smoothstep(65.,640.,beyond)),air);
 float fog=1.-exp(-optical*(1.32-.55*clear));
 fog+=.11*smoothstep(913.,1780.,distance);fog=min(.94,fog);
 vec3 mist=mix(vec3(.442,.488,.531),vec3(.345,.524,.79),clear);
 mist+=vec3(.103,.181,.246)*warmth;
 lit=mix(lit,mist,fog);
 frag=vec4(lit,1);
}
