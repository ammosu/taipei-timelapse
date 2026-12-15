layout(push_constant) uniform View{
 vec3 eye;float fx;vec3 right;float fy;vec3 up;float haze;vec3 forward;float year;
 vec3 light;float range;vec3 sx;float width;vec3 sy;float height;vec3 center;float cloud;
} v;
vec3 shadowCoord(vec3 w){
 vec3 p=w-v.center;
 return vec3(dot(p,v.sx)/v.range,dot(p,v.sy)/v.range,.5-dot(p,v.light)/900.);
}
float hash(vec2 a){
 vec3 p=fract(a.xyx*vec3(.1031,.1030,.0973));p+=dot(p,p.yzx+33.33);
 return fract((p.x+p.y)*p.z);
}
float noise(vec2 x){
 vec2 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
float fbm(vec2 x){
 mat2 m=mat2(1.67,1.23,-1.23,1.67);
 return noise(x)*.5+noise(m*x)*.25+noise(m*m*x)*.125+noise(m*m*m*x)*.075+noise(m*m*m*m*x)*.05;
}
vec3 sky(vec3 d){
 float h=max(.0,d.z),sun=max(.0,dot(d,v.light));
 float ang=acos(min(.999999,sun));
 vec3 zenith=vec3(.064,.245,.625);
 vec3 horizon=vec3(.928,1.09,1.361);
 vec3 sky=mix(horizon,zenith,pow(min(1.,h*1.39),.505));
 vec2 p=d.xy/(h+.103)*vec2(2.4,3.6)+vec2(1.742,-.71);
 float body=fbm(p+fbm(1.28*p)*.86);
 float wisps=fbm(vec2(p.x*4.95,p.y*9.72)+body*2.15);
 float f=body*.931+.159*wisps-.043;
 f+=.062*(noise(p*46.)-.5);
 float c=smoothstep(.53,.704,f+v.cloud*.265);
 vec3 cl=mix(vec3(.76,.827,.938),vec3(1.86,1.91,1.95),
  smoothstep(.285,.68,noise(p*.83)+.227*sun+.511*(wisps-.52)));
 sky=mix(sky,cl,c);
 float cirrus=smoothstep(.48,.78,wisps+.38*(body-.46));
 sky+=vec3(.236,.236,.242)*cirrus*max(0.,1.-c);
 float overcast=smoothstep(.58,.986,v.cloud);
 sky=mix(sky,vec3(.675,.72,.789)*(.52+.995*f+.206*wisps),overcast);
 sky+=vec3(1.,.896,.722)*(.32*pow(sun,8.)+.032/(.017+ang*ang)
  +8.7*exp(-ang*ang*2400.))*(1.-.887*max(c,overcast));
 return mix(vec3(.821,.869,.972),sky,smoothstep(-.05,.14,h));
}
