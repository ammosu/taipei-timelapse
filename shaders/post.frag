#version 450
#include "common.glsl"
layout(location=0) in vec2 uv;
layout(binding=1) uniform sampler2D scene;
layout(binding=2) uniform sampler2D depth;
layout(location=0) out vec4 frag;
vec3 ray(vec2 t){return v.forward+v.right*((2.*t.x-1.)*v.fx)-v.up*((2.*t.y-1.)*v.fy);}
float dist(vec2 t){return .12/max(textureLod(depth,t,0.).x,.000001);}
vec3 point(vec2 t){return ray(t)*dist(t);}
float occlusion(vec3 p,float z,vec2 px){
 vec3 a=point(uv+vec2(px.x,0.))-p,b=p-point(uv-vec2(px.x,0.));
 vec3 c=point(uv+vec2(0.,px.y))-p,d=p-point(uv-vec2(0.,px.y));
 vec3 n=-normalize(cross(dot(a,a)<dot(b,b)?a:b,dot(c,c)<dot(d,d)?c:d));
 float sum=0.,angle=hash(gl_FragCoord.xy)*6.283;
 float radius=clamp(2.0/(z*v.fy),.011,.187);
 for(int i=0;i<36;i++){
  float k=(float(i)+.75)/36.;
  vec2 offset=vec2(cos(angle),sin(angle))*vec2(v.fy/v.fx,1.)*radius*k*k;
  vec3 delta=point(uv+offset)-p;
  float l=length(delta);sum+=max(0.,(dot(n,delta)-.012)/(l+.005)-.085)*(1.-smoothstep(.15,4.,l));
  angle+=2.399963;
 }
 return clamp(1.-sum*.109,.235,1.);
}
void main(){
 vec2 px=1./vec2(v.width,v.height);
 float z=dist(uv);vec3 d=ray(uv);
 vec3 col;
 if(z>4000.)col=sky(normalize(d));
 else{
  col=texture(scene,uv).rgb;
  col*=occlusion(d*z,z,px);
 }
 vec2 s=uv*2.-1.;
 col*=(.97-.079*dot(s,s))*(1.06-.205*v.cloud);
 vec3 x=max(vec3(.0),col);
 x=(x*(2.15*x+.27))/(x*(2.06*x+1.22)+.175);
 x=pow(max(x,vec3(0)),vec3(.48));
 x=clamp(x*1.074-.051,0.,1.);
 x+=.011*(hash(gl_FragCoord.xy+5.)-.5);
 frag=vec4(x,1);
}
