// Each twig uses its own warped leaf distribution.  The same deterministic
// mask is used by the sun and the camera, including the windows between shoots.
vec3 leafSpray(vec2 st){
 vec2 q=(fract(st)-.5)*2.;
 float radial=dot(q,q);
 if(radial>1.15)discard;
 vec2 seed=floor(st);
 float clump=noise(q*2.57+seed);
 float holes=noise(q*6.67+seed);
 if(radial>.139+.925*clump+.26*holes || clump+.571*holes<.536)discard;
 vec2 x=q*vec2(8.2,9.23)+seed;
 x+=vec2(noise(x*.356+.61),noise(x*.425+.99))*2.09;
 vec2 cell=floor(x);
 float phase=hash(cell)*6.28318;
 vec2 axis=vec2(cos(phase),sin(phase));
 vec2 v=fract(x)-.5;
 v+=.52*(vec2(hash(cell+5.),hash(cell-3.))-.5);
 vec2 along=vec2(dot(v,axis),dot(v,vec2(axis.y,-axis.x)));
 float size=hash(cell+4.);
 float blade=abs(along.x)*.86+along.y*along.y*3.04;
 if(blade>.228+.249*size && abs(q.x+.05*sin(q.y*3.5))>.009*(1.-q.y))discard;
 return vec3(axis,.509+.459*clump+.312*size-.254*blade);
}
