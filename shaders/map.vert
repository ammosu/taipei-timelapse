#version 450
layout(location=0) in vec3 p;
layout(location=1) in uint color;
layout(location=0) out vec3 pos;
layout(location=1) flat out uint mat;
void main(){
 // Orthographic, 80 cm per texel across the whole neighbourhood.
 gl_Position=vec4(p.xy/614.4,(p.z+10.)/256.,1.);
 pos=p;mat=color;
}
