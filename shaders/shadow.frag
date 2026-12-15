#version 450
#include "common.glsl"
#include "foliage.glsl"
layout(location=0) flat in uint id;
layout(location=1) in vec2 st;
void main(){
 if(id==30u||id==36u)discard;
 if(id==28u)leafSpray(st);
 if(id==22u||id==12u){
  if(hash(floor(gl_FragCoord.xy))<.42)discard;
 }
}
