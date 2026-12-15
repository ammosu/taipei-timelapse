#include "scene.h"
void Scene::build(){
 v.clear();if(!v.capacity())v.reserve(3160000);local();
 shadowRange=site==0?87:(site==1?235:176);
 cloud=site==0?(year<1960?.38:year<2013?.72:year<2016.07?.92:year<2017?.19:.23):.25;
 sun=site==0?V{.57f,-.76f,1.17f}:V{-.65f,-.47f,.97f};
 rect({0,0,-.08},X*3500,Y*3500,site==0&&year<1930?Dirt|0xb19d7a:pave);
 context();if(site==0)beimen();else if(site==1)dome();else tpac();
}
Camera Scene::camera(int mode,float phase)const{
 if(site==0){
  if(mode==1){float a=(phase<0?132:109+phase*58)*rad;return aim(dir(a)*52+Z*31,{1,2,4},44);}
  if(mode==2){
   if(year<1975.99||year>2016.16)return aim({13.28,46.14,year<1950?2.28f:3.46f},{1.35,1,6.02},24.8);
   return aim({6.78,29.9,1.72},{1.35,1,6.06},42);
  }
  bool deck=year>=1977.97&&year<2016.08&&(year<2011||year>=2013);
  if(year>2016.19&&year<2017.41)return {{-22.8,34.28,2.62},144.8f*rad,15*rad,66};
  return {{-21.2,31,deck?11.35f:2.55f},148.5f*rad,(deck?15.f:15.1f)*rad,66};
 }
 if(site==1){
  if(mode==1){
   float a=(phase<0?-62.f:-78.f+phase*47)*rad;
   return aim(V{15,-4}+dir(a)*416+Z*210,{41,2,27},33);
  }
  if(mode==2)return aim({-51,-139.2,1.74},{24,-15,34},62);
  // Successive panoramas switch lanes. The two nearest kerb trees are our control points.
  if(year>2014.865&&year<2015.31)return {{-97.82,-110.32,2.48},51*rad,17.53f*rad,66};
  if(year>2016.61&&year<2018.35)return {{-96.72,-116.91,2.64},51*rad,17.5f*rad,66};
  return {{-101.9,-115.2,2.64},51*rad,17.5f*rad,66};
 }
 if(mode==1){
  float a=(phase<0?-39.f:-63.f+phase*55)*rad;
  return aim(V{-8,0,0}+dir(a)*230+Z*122,{-8,-8,24},36);
 }
 if(mode==2)return aim({76,56,2.95},{12,-2,25.7},56);
 if(year>2017.81&&year<2020.43)return {{34,-115.7,2.7},-25*rad,18.22f*rad,66};
 return {{29.2,-123,2.63},-25*rad,18.29f*rad,66};
}
