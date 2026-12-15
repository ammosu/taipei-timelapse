#version 450
#include "common.glsl"
layout(location=0) in vec3 p;
void main(){gl_Position=vec4(shadowCoord(p),1);}
