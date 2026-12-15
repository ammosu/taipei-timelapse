#include "scene.h"
#include <cstring>
#include <iostream>

// Compare a warm forward/backward seek against a complete reconstruction.
// This checks triangle order and every bit of position, normal, UV and colour.
int main(int argc,char **argv){
 Scene retained,cold;
 long long n=0,reuse=0,total=0;int bad=0;
 for(int site:{0,1,2,0}){
  retained.site=cold.site=site;
  vector<double> dates;
  if(!site)dates={1895,1900,1906,1917,1934.22,1939,1960,1976.65,1977.97,1985.31,1992.7,2009.7,2011,2012.92,2014.29,2015.8,2016.08,2016.093,2016.105,2016.11,2016.12,2016.13,2016.27,2016.318,2016.49,2016.8,2016.85,2017.25,2017.57,2017.855,2018.68,2020.1,2022.2,2025.1};
  else for(int i=0;i<=72;i++)dates.push_back(2009.8+i*(site==1?.2:.177));
  auto seek=[&](double year){
   retained.year=cold.year=year;
   retained.build(true);cold.build();n++;
   size_t at=0;
   for(auto span:retained.draws){
    auto& src=span.slot<0?retained.v:retained.packages[span.slot].mesh;
    if(at+span.count>cold.v.size()||memcmp(src.data()+span.first,cold.v.data()+at,span.count*sizeof(Vert))){
     cerr.precision(13);
     cerr<<"seek mismatch site "<<site<<" at "<<year<<" slot "<<span.slot<<endl;bad++;return;
    }
    at+=span.count;
   }
   if(at!=cold.v.size())throw runtime_error("vertex count mismatch");
   reuse+=retained.reused;total+=at;
  };
  for(auto y:dates)seek(y);
  for(auto i=dates.rbegin();i!=dates.rend();++i)seek(*i+.00497);
  if(argc>1&&!strcmp(argv[1],"--edges")){
   // Check both sides of each change, and the exact date itself.
   vector<double> edges;
   if(!site)edges={1905.6,1906,1939,1960,1976,1977,1977.96,1977.97,1978,1987,1991,1995,1998,2004,2011,2013,2013.5,2014.9,2015.14,2016,2016.08,2016.1,2016.+37./366,2016.17,2016.19,2016.21,2016.+92./366,2016.27,2016.5,2016.8,2017,2017.41,2017.6,2017.7,2019.2,2020,2021.1,2022.11,2022.18,2022.245,2022.31};
   if(site==1)edges={2011.5,2011.6,2012.29,2013,2013.24,2014.86,2014.862,2014.865,2014.9,2015.23,2015.242,2015.31,2015.43,2015.46,2015.88,2016,2016.07,2016.1,2016.13,2016.2,2016.45,2016.61,2017.1,2017.645,2018.1,2018.19,2018.35,2018.81,2019.06,2019.89,2020.41,2021.38,2021.56,2021.65,2021.81,2022.29,2022.52,2023.39,2023.83,2023.+335./365.};
   if(site==2)edges={2011.66,2011.7,2011.88,2012.13,2012.17,2012.53,2013,2014.37,2016,2016.2,2016.8,2016.885,2017.60275,2017.65,2017.81,2018.74,2019.2,2020,2020.1,2020.4,2020.43,2020.49,2020.5,2020.52,2020.56,2020.81,2020.86,2020.91,2021,2021.03,2021.12,2021.24,2021.27,2021.69};
   for(auto y:edges)for(double d:{-.0001,0.,.0001})seek(y+d);
  }
 }
 cout<<n<<" seeks, "<<bad<<" mismatches, "<<100.*reuse/total<<"% vertices reused\n";
 return bad?1:0;
}
