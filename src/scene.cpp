#include "scene.h"
void Scene::build(bool useCache){
 caching=useCache;draws.clear();cursor=0;reused=0;
 v.clear();if(!v.capacity())v.reserve(caching?760000:3160000);local();
 shadowRange=site==0?87:(site==1?235:176);
 rect({0,0,-.08},X*3500,Y*3500,site==0&&year<1959.6?(58u<<24)|0x9b8264:Paving|0x9d9b91);
 int contextKey=site==1?period({2011.5}):0;
 if(!site){
  bool evolving=year>1905.6&&year<=1987;
  contextKey=evolving?-1:period({1985,2011,2013,2015.14,2016.08,2016.19,2016.5,2017,2017.41});
 }
 if(site||year>=1945)retain(9,site?0:min(396,int(year)/5),[&]{district();});
 retain(0,contextKey,[&]{context();});
 if(site==0){
  if(year>=2015.15)northTower();
  beimen();
 }else if(site==1)dome();else tpac();
 flush();
 // Smooth weather between the dated reference views, independent of geometry.
 auto weather=[&](initializer_list<pair<double,float>> keys){
  auto [a,x]=*keys.begin();
  for(auto [b,y]:keys)if(b>a){
   if(year<=b){float k=step(year,a,b);return mix(x,y,k*k*(3-2*k));}
   a=b;x=y;
  }
  return x;
 };
 if(site==0){
  cloud=weather({{1895,.33},{1934,.46},{1942,.28},{1976,.34},{2009.7,.61},{2012.37,.809},
    {2014.29,.95},{2015.91,.75},{2016.1,.19},{2016.55,.245},{2018.95,.17},{2022.2,.28},{2025.2,.386}});
  sun={.57f,-.76f,1.17f};
 }else if(site==1){
  cloud=weather({{2009.87,.47},{2012.7,.849},{2014.28,.77},{2015.04,.954},{2015.95,.731},{2017.45,.742},{2018.7,.314},{2020.706,.305},{2022.79,.029},{2023.92,.185}});
 }else{
  cloud=weather({{2009.28,.87},{2012.03,.73},{2014.65,.242},{2015.20,.951},{2016.45,.907},{2018.87,.64},{2019.62,.092},{2022.04,.179}});
 }
 float shift=.172f*sinf((year-2014.26)*.414);
 sun.x+=shift;sun.z+=.151f*cosf((year-2014.37)*.517);

}
Camera Scene::camera(int mode,float phase)const{
 if(site==0){
  if(mode==1){float a=(phase<0?132:109+phase*49)*rad;return aim(dir(a)*52+Z*31,{1,2,4},44);}
  if(mode==2){
   if(year<1975.99||year>2016.16)return aim({13.28,46.14,year<1950?2.28f:3.46f},{1.35,1,6.02},24.8);
   return aim({6.78,29.9,1.72},{1.35,1,6.06},42);
  }
  // No panorama exists before the viaduct. The surveyed spot sits under a
  // farmhouse eave until 1905 and behind the street trees after that.
  if(year<1905)return aim({-18,24,2.5},{0,0,6.5},58);
  if(year<1975.99)return aim({8,34,2.4},{0,0,6.5},48);
  bool deck=year>=1977.97&&year<2016.08&&(year<2011||year>=2013);
  if(year>2016.19&&year<2017.41)return {{-22.8,34.28,2.62},144.8f*rad,15*rad,66};
  return {{-21.2,31,deck?11.35f:2.55f},148.5f*rad,(deck?15.f:15.1f)*rad,66};
 }
 if(site==1){
  if(mode==1){
   if(phase<0)return aim(V{15,-4}+dir(-62*rad)*416+Z*210,{41,2,27},33);
   // The SE tower is 151 m high. Fly south of the site, closing the
   // radius as the camera turns rather than crossing its roof.
   float a=(-91+33*phase)*rad;
   return aim(V{15,-4}+dir(a)*(412-40*phase)+Z*(208+24*phase),
              {34,2,27},33);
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
