#version 450
#include "common.glsl"
layout(location=0) in vec3 p;
layout(location=1) in uint color;
layout(location=2) in vec3 normal;
layout(location=3) in vec2 st;
layout(location=0) out vec3 pos;
layout(location=1) out flat uint mat;
layout(location=2) out vec3 n;
layout(location=3) out vec2 uv;
void main(){
 vec3 d=p-v.eye;
 gl_Position=vec4(dot(d,v.right)/v.fx,-dot(d,v.up)/v.fy,.12,dot(d,v.forward));
 pos=p;mat=color;n=normal;uv=st;
}
