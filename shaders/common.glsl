layout(push_constant) uniform View{
 vec3 eye;float fx;vec3 right;float fy;vec3 up;float haze;vec3 forward;float year;
 vec3 light;float range;vec3 sx;float width;vec3 sy;float height;vec3 center;float cloud;
} v;
vec3 shadowCoord(vec3 w){
 vec3 p=w-v.center;
 return vec3(dot(p,v.sx)/v.range,dot(p,v.sy)/v.range,.5-dot(p,v.light)/900.);
}
float hash(vec2 a){
 // Noise cells must share identical edge values. Contracting a multiply
 // with a neighbouring cell offset can shift fract() across an integer.
 precise vec3 p=fract(a.xyx*vec3(.1031,.1030,.0973));p+=dot(p,p.yzx+33.33);
 precise float v=(p.x+p.y)*p.z;return fract(v);
}
float noise(vec2 x){
 vec2 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
float fbm(vec2 x){
 mat2 m=mat2(1.67,1.23,-1.23,1.67);
 return noise(x)*.5+noise(m*x)*.25+noise(m*m*x)*.125+noise(m*m*m*x)*.075+noise(m*m*m*m*x)*.05;
}
// A broad marine haze layer and two layers of broken cloud.  Sample on the
// curved sky dome, so the horizon never stretches into stripes.
vec3 atmosphere(vec3 d){
 float h=clamp(d.z,0.,1.),mu=max(dot(d,v.light),0.);
 vec3 zenith=vec3(.017,.118,.418);
 vec3 horizon=vec3(.921,1.138,1.48);
 vec3 c=mix(zenith,horizon,exp(-h*5.9));
 c+=vec3(.081,.156,.382)*exp(-h*1.85);
 float sun=1./max(.012,1.014-mu);
 c+=vec3(1.,.926,.815)*(.013*sun+.094*pow(mu,5.));
 vec3 grey=mix(vec3(.84,.913,1.013),vec3(.51,.58,.708),h);
 return mix(c,grey,smoothstep(.41,.982,v.cloud));
}
vec3 sky(vec3 d){
 float h=clamp(d.z,0.,1.),mu=clamp(dot(d,v.light),0.,1.);
 float t=(v.year-2014.)*.247+v.range*.139;
 vec2 wind=vec2(.76*t+.52*sin(t),.37*t+.67*cos(t));
 vec2 p=2.72*d.xy/(.255+h*.805)+wind;
 float wide=fbm(p*.753);
 vec2 warp=vec2(wide,noise(p+9.8))-.5;
 float cotton=fbm(p*1.36+.777*warp);
 float mid=fbm(p*4.4+warp*.901);
 float detail=noise(p*24.+mid)*.66+noise(p*47.+mid)*.34;
 float f=.328*wide+.463*cotton+.17*mid+.039*detail;
 float edge=.685-.332*v.cloud+.026*sin(1.38*t);
 float cover=smoothstep(edge-.021,edge+.054,f);
 float over=smoothstep(.566,.974,v.cloud);
 float slope=fbm(p*1.36+.77*warp+v.light.xy*.23)-cotton;
 float light=clamp(.775-slope*1.92-.88*(f-edge)+.19*(mid-.5),0.,1.);
 vec3 cl=mix(vec3(.328,.421,.548),vec3(2.37,2.39,2.44),light*light);
 cl+=pow(mu,9.)*vec3(1.51,1.314,1.025)*(.85-.76*over);
 vec3 air=atmosphere(d);
 vec3 result=mix(air,cl,cover);
 // High broken, translucent layer.
 float veil=smoothstep(.493,.794,fbm(d.xy*5.25/(h+.37)-wind*.44)+.18*(mid-.5));
 result=mix(result,vec3(1.31,1.37,1.52),.155*veil);
 vec3 blanket=mix(vec3(.348,.388,.457),vec3(1.264,1.287,1.34),
                   smoothstep(.18,.83,.58*wide+.42*cotton+.06*(mid-.5)));
 result=mix(result,blanket,over);
 result+=vec3(1.,.91,.766)*(.034/(1.004-mu)+22.*smoothstep(.99971,.999991,mu))*(1.-.952*max(cover,over));
 return mix(mix(vec3(1.,1.098,1.214),vec3(.92,.925,.94),over),result,smoothstep(-.049,.14,h));
}
