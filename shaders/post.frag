#version 450
#include "common.glsl"
layout(location=0) in vec2 uv;
layout(binding=1) uniform sampler2D scene;
layout(binding=2) uniform sampler2D depth;
layout(location=0) out vec4 frag;
vec3 ray(vec2 t){return v.forward+v.right*((2.*t.x-1.)*v.fx)-v.up*((2.*t.y-1.)*v.fy);}
float dist(vec2 t){return .12/max(textureLod(depth,t,0.).x,.000001);}
vec3 point(vec2 t){return ray(t)*dist(t);}
vec3 indirect(vec3 p,float z,vec2 px,vec3 col){
 vec3 a=point(uv+vec2(px.x,0.))-p,b=p-point(uv-vec2(px.x,0.));
 vec3 c=point(uv+vec2(0.,px.y))-p,d=p-point(uv-vec2(0.,px.y));
 vec3 n=-normalize(cross(dot(a,a)<dot(b,b)?a:b,dot(c,c)<dot(d,d)?c:d)+vec3(1e-12));
 float sum=0.,angle=fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))))*6.283;
 float radius=clamp(2.17/(z*v.fy),.005,.231);
 vec3 bounce=vec3(0.);
 for(int i=0;i<40;i++){
  float k=(float(i)+.75)/40.;
  vec2 offset=vec2(cos(angle),sin(angle))*vec2(v.fy/v.fx,1.)*(radius*k*k+px.y*.96);
  vec3 delta=point(uv+offset)-p;
  float l=length(delta);
  float h=max(0.,(dot(n,delta)-.004)/(l+.002)-.049);
  float occ=h*(1.-smoothstep(.24,5.7,l));
  sum+=occ*(1.36-.60*k);
  if(i%3==0)bounce+=min(vec3(.82),textureLod(scene,uv+offset,0.).rgb)*occ;
  angle+=2.399963;
 }
 float ao=exp(-.252*sum);
 float weight=1.-smoothstep(67.,340.,z);
 return col*mix(1.,.081+.919*ao,weight)+col*bounce*.056*weight;
}
// Subpixel coverage for fine geometry. The resolve follows the local edge
// tangent, giving narrow bars and leaf silhouettes an intermediate coverage
// even when rendering a native-resolution moving view. No temporal history.
float lum(vec3 c){return sqrt(max(0.,dot(c,vec3(.2126,.7152,.0722))));}
vec3 resolve(vec2 px,vec3 center){
 vec3 a=textureLod(scene,uv+px*vec2(-1.,0.),0.).rgb;
 vec3 b=textureLod(scene,uv+px*vec2(1.,0.),0.).rgb;
 vec3 c=textureLod(scene,uv+px*vec2(0.,-1.),0.).rgb;
 vec3 d=textureLod(scene,uv+px*vec2(0.,1.),0.).rgb;
 float A=lum(a),B=lum(b),C=lum(c),D=lum(d),E=lum(center);
 float lo=min(E,min(min(A,B),min(C,D)));
 float hi=max(E,max(max(A,B),max(C,D)));
 if(hi-lo<max(.033,hi*.098))return center;
 vec2 t=vec2(D-C,A-B);
 t/=max(.071,length(t));
 vec3 l=textureLod(scene,uv+t*px*.808,0.).rgb;
 vec3 r=textureLod(scene,uv-t*px*.808,0.).rgb;
 float local=abs(.25*(A+B+C+D)-E)/max(.001,hi-lo);
 vec3 along=clamp(.5*(l+r),min(center,min(min(a,b),min(c,d))),max(center,max(max(a,b),max(c,d))));
 vec3 edge=mix(center,along,.467);
 return mix(edge,(a+b+c+d)*.25,.32*smoothstep(.172,.793,local));
}
void main(){
 vec2 px=1./vec2(v.width,v.height);
 float z=dist(uv);vec3 d=ray(uv);
 vec3 col;
 if(z>4000.)col=sky(normalize(d));
 else{
  col=texture(scene,uv).rgb;
  if(v.height<1500.)col=resolve(px,col);
  if(z<340.)col=indirect(d*z,z,px,col);
 }
 vec2 s=uv*2.-1.;
 float air=aerial(),photo=(1.-air);
 float warm=jiantanSun()*photo;
 float stop=(.092+.302*warm+.052*gateCloud())*photo;
 float meter=z>4000.?.021+.19*warm-.288*mallSun():stop;
 col*=(1.09-.073*dot(s,s))*(1.063-.179*v.cloud)*exp2(meter);
 // Veiling glare from very bright material near the sun.
 float facing=max(0.,dot(normalize(d),v.light));
 col+=vec3(1.,.94,.856)*pow(facing,41.)*.041*(1.-v.cloud);
 col*=mix(vec3(1.009,1.,1.007),vec3(1.015,1.003,.995),v.cloud);
 vec3 x=max(vec3(.0),col);
 vec3 film=(x*(2.13*x+.17))/(x*(2.03*x+1.151)+.148);
 x=pow(max(film,vec3(0)),vec3(.476));
 float y=dot(x,vec3(.2126,.7152,.0722));
 x=mix(vec3(y),x,1.096+.035*air+.057*warm);
 x=clamp((x-.45)*(1.133+.028*air)+.446,0.,1.);
 x+=.009*(hash(gl_FragCoord.xy+5.)-.5);
 frag=vec4(x,1);
}
