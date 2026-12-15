#include "scene.h"
#include <iostream>
int main() {
 Scene s;
 for(int i=0;i<3;i++){
  s.site=i;size_t peak=0;
  double begin[]={1895.,2009.8,2009.25};
  double end[]={2025.2,2024.4,2022.65};
  int count=0;
  auto check=[&](double year){
   s.year=year;s.build();count++;
   if(s.v.size()%3||s.v.size()<1000)throw runtime_error("Invalid triangle count");
   peak=max(peak,s.v.size());
   for(auto &pt:s.v){
    if(!isfinite(pt.p.x+pt.p.y+pt.p.z+pt.u+pt.v+pt.n.x+pt.n.y+pt.n.z)){
     cerr<<year<<": non-finite vertex\n";exit(1);
    }
   }
   for(int j=0;j<3;j++){
    auto c=s.camera(j);
    if(!isfinite(c.p.x+c.p.y+c.p.z+c.yaw+c.pitch+c.fov)||abs(len(c.forward())-1)>.001)exit(2);
   }
  };
  for(int j=0;j<=38;j++)check(begin[i]+(end[i]-begin[i])*j/38);
  if(!i)for(int j=-1;j<16;j++)check(2016.+(37.+j*.5)/366);
  cout<<"site "<<i+1<<", "<< count<<" dates validated, peak "<<peak/3<<" triangles, "<<peak*sizeof(Vert)/1048576<<" MiB"<<endl;
 }
}
