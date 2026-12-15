#version 450
layout(location=0) in vec3 pos;
layout(location=1) flat in uint mat;
layout(location=0) out vec4 surface;
void main(){
 vec3 albedo=unpackUnorm4x8(mat).bgr;
 uint id=mat>>24u;
 if(id==12u)albedo*=vec3(.8,.96,.74);
 if(id==9u||id==20u||id==25u)albedo*=.92;
 surface=vec4(albedo,pos.z);
}
