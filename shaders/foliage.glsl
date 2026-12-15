// Each twig uses its own warped leaf distribution.  The same deterministic
// mask is used by the sun and the camera, including the windows between shoots.
vec3 leafSpray(vec2 st){
 vec2 q=(fract(st)-.5)*2.;
 float radial=dot(q,q);
 if(radial>.979)discard;
 vec2 seed=floor(st);
 float clump=noise(q*2.57+seed);
 float holes=noise(q*6.67+seed);
 if(radial>.148+.748*clump+.233*holes || clump+.486*holes<.468)discard;
 vec2 x=q*vec2(7.9,8.81)+seed;
 x+=vec2(noise(x*.356+.61),noise(x*.425+.99))*2.09;
 vec2 cell=floor(x);
 float phase=hash(cell)*6.28318;
 vec2 axis=vec2(cos(phase),sin(phase));
 vec2 v=fract(x)-.5;
 v+=.52*(vec2(hash(cell+5.),hash(cell-3.))-.5);
 vec2 along=vec2(dot(v,axis),dot(v,vec2(axis.y,-axis.x)));
 float size=hash(cell+4.);
 float blade=abs(along.x)*.86+along.y*along.y*3.04;
 if(blade>.266+.232*size && abs(q.x+.05*sin(q.y*3.5))>.009*(1.-q.y))discard;
 return vec3(axis,.583+.339*clump+.307*size-.21*blade+.079*radial);
}
