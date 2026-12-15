#version 450
#include "common.glsl"
layout(location=0) in vec3 p;
layout(location=1) in uint mat;
layout(location=3) in vec2 uv;
layout(location=0) flat out uint id;
layout(location=1) out vec2 st;
void main(){gl_Position=vec4(shadowCoord(p),1);id=mat>>24u;st=uv;}
