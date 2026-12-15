#include "scene.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/cursorfont.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <png.h>
#include <chrono>
#include <cstring>
#include <thread>
#include <fstream>

const array<string,3> ids={"beimen","dome","tpac"};
const array<wstring,3> titles={L"臺北府城北門",L"臺北大巨蛋",L"臺北表演藝術中心"};
constexpr double demo=2016.+37./366.;
using Stop=pair<double,double>;
const array<vector<Stop>,3> stops={{
 {{0,1895},{.08,1901},{.155,1905},{.235,1934},{.30,1976},{.4,1978},{.5,2009},{.56,2015.99},{.60,demo},{.79,demo+7./366},{.83,2016.5},{.91,2017.62},{.98,2024.9},{1,2025.2}},
 {{0,2009.8},{.12,2012.29},{.41,2015.4},{.485,2017.42},{.69,2019.94},{.96,2023.92},{1,2024.4}},
 {{0,2009.25},{.14,2012.1},{.4,2014.85},{.55,2016.92},{.61,2017.6},{.82,2019.7},{1,2022.65}}
}};
double timeline(int site,double value,bool inverse=false){
 const auto& a=stops[site];
 for(size_t i=1;i<a.size();i++){
  auto [p,y]=a[i-1];auto [q,z]=a[i];
  if(inverse){swap(p,y);swap(q,z);}
  if(value<=q||i==a.size()-1)return y+(z-y)*clamp((value-p)/(q-p),0.,1.);
 }return 0;
}
wstring dateLabel(double year){
 using namespace chrono;
 int y=int(year);
 auto first=sys_days{January/1/y};int daysInYear=(sys_days{January/1/(y+1)}-first).count();
 auto date=year_month_day{first+days{int((year-y)*daysInYear+.000001)}};
 wchar_t s[64];swprintf(s,64,L"%04d 年 %02u 月 %02u 日",y,unsigned(date.month()),unsigned(date.day()));return s;
}
struct Caption{
 FT_Library lib{};FT_Face face{};
 Caption(){if(FT_Init_FreeType(&lib)||FT_New_Face(lib,"/usr/share/fonts/opentype/noto/NotoSansCJK-Medium.ttc",3,&face))throw runtime_error("Noto CJK font");}
 ~Caption(){FT_Done_Face(face);FT_Done_FreeType(lib);}
 Frame im{};
 void dotAt(int x,int y,Col c,int a){
  if(x<0||x>=im.width||y<0||y>=im.height)return;
  auto p=im.pixels+4*(x+im.width*y);
  for(int j=0;j<3;j++){p[j]=(p[j]*(255-a)+(c&255)*a+127)/255;c>>=8;}
 }
 void rectangle(int x,int y,int w,int h,Col c,int a){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)dotAt(i,j,c,a);}
 int label(wstring str,int x,int y,int h,Col c,bool draw=true){
  FT_Set_Pixel_Sizes(face,0,h);for(auto ch:str){
   if(FT_Load_Char(face,ch,FT_LOAD_RENDER))continue;
   auto g=face->glyph;auto b=g->bitmap;
   if(draw)for(unsigned j=0;j<b.rows;j++)for(unsigned i=0;i<b.width;i++)dotAt(x+g->bitmap_left+i,y-g->bitmap_top+j,c,b.buffer[j*b.pitch+i]);
   x+=g->advance.x>>6;
  }return x;
 }
 void paint(Frame f,int site,double y,bool scale){
  im=f;int u=max(11,min(f.width/52,f.height/39)),m=u*1.55;auto title=titles[site],date=dateLabel(y);
  int a=label(title,0,0,u,0,false),b=label(date,0,0,u*.74,0,false),line=f.height-m-(scale?u*1.45:0);
  rectangle(m,line-2*u,a+b+u*2.72,2*u,0x0c1921,203);
  rectangle(m,line-2*u,max(2,u/8),2*u,0xe7b36a,255);
  label(title,m+u*.68,line-u*.63,u,0xffffff);
  rectangle(m+u*1.21+a,line-1.45*u,1,u,white,135);
  label(date,m+u*1.78+a,line-u*.68,u*.74,0xffdfad);
  if(scale){
   int l=m,r=f.width-m,base=f.height-m;float p=timeline(site,y,true);
   rectangle(l,base-2,r-l,6,0x0f1922,180);rectangle(l,base,r-l,2,0xffffff,200);rectangle(l,base,(r-l)*p,3,0xf6ae50,255);
   for(auto [t,v]:stops[site])rectangle(l+t*(r-l)-1,base-4,2,10,0xffffff,230);
   rectangle(l+p*(r-l)-3,base-u*.4,7,u*.9,0xffbf68,255);
  }
 }
};
// On-screen controls for the interactive window. Stills and sequences never
// include them.
enum Control{NoControl=-1,SiteA,SiteB,SiteC,ViewA,ViewB,ViewC,Help,Home,Back,Play,Forward,End};
struct Button{Control id;int x,y,w,h;bool hit(int a,int b)const{return a>=x&&a<x+w&&b>=y&&b<y+h;}};
struct Controls{
 Caption& cap;vector<Button> buttons;Button box{};int w,h,u,m,size;
 const array<wstring,3> sites={L"北門",L"大巨蛋",L"北藝中心"},views={L"街景",L"空拍",L"地面"};
 Controls(Caption& c,int W,int H):cap(c),w(W),h(H){
  u=max(11,min(w/52,h/39));m=u*1.55;size=max(8,int(u*.74));
  int bh=u*1.9,pad=u*.62,x=m,key=width(L"1")+u*.4;
  for(int i=0;i<3;i++){int n=width(sites[i])+key+2*pad;buttons.push_back({Control(SiteA+i),x,m,n,bh});x+=n;}
  int help=width(L"說明")+width(L"H")+u*.4+2*pad;x=w-m-help;buttons.push_back({Help,x,m,help,bh});
  x-=u*.6;for(int i=2;i>=0;i--){int n=width(views[i])+2*pad;x-=n;buttons.push_back({Control(ViewA+i),x,m,n,bh});}
  int y=h-m-int(u*1.45)-2*u,play=width(L"播放")+u*1.25+2*pad;x=w-m;
  for(Control id:{End,Forward,Play,Back,Home}){int n=id==Play?play:int(u*2.1);x-=n;buttons.push_back({id,x,y,n,2*u});}
 }
 int width(const wstring& t){return cap.label(t,0,0,size,0,false);}
 const Button& get(Control id)const{for(auto& b:buttons)if(b.id==id)return b;throw runtime_error("control");}
 Control at(int x,int y)const{for(auto& b:buttons)if(b.hit(x,y))return b.id;return NoControl;}
 // Antialiased triangle pointing right (d=1) or left (d=-1).
 void arrow(int x,int y,float r,int d,Col c){
  for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){
   float edge=min(i*d+r*.6f,(r*.9f-i*d)*.5f-abs(j)*.87f+.1f*r);
   cap.dotAt(x+i,y+j,c,255*clamp(edge+.5f,0.f,1.f));
  }
 }
 void group(Control first,Control last){
  int l=w,r=0,y=0,k=0;for(auto& b:buttons)if(b.id>=first&&b.id<=last){l=min(l,b.x);r=max(r,b.x+b.w);y=b.y;k=b.h;}
  cap.rectangle(l,y,r-l,k,0x0c1921,203);
 }
 void paint(Frame f,int site,int view,bool play,Control hover){
  cap.im=f;group(SiteA,SiteC);group(ViewA,ViewC);group(Help,Help);group(Home,End);
  int pad=u*.62;
  for(auto& b:buttons){
   bool on=b.id==SiteA+site||(view>=0&&b.id==ViewA+view)||(b.id==Play&&play);
   if(on)cap.rectangle(b.x,b.y,b.w,b.h,0xe7b36a,255);
   else if(b.id==hover)cap.rectangle(b.x,b.y,b.w,b.h,0xffffff,48);
   Col ink=on?0x14212a:0xffffff,hint=on?0x5d4620:0xffcf8f;
   int base=b.y+b.h/2+size*.37,x=b.x+pad,cx=b.x+b.w/2,cy=b.y+b.h/2;float k=u*.42f;
   if(b.id<=SiteC){cap.label(to_wstring(b.id+1),x,base,size,hint);cap.label(sites[b.id],x+width(L"1")+u*.4,base,size,ink);}
   else if(b.id<=ViewC)cap.label(views[b.id-ViewA],x,base,size,ink);
   else if(b.id==Help){cap.label(L"H",x,base,size,hint);cap.label(L"說明",x+width(L"H")+u*.4,base,size,ink);}
   else if(b.id==Play){
    int ix=x+u*.4;
    if(play){int t=max(2,int(u*.2));cap.rectangle(ix-t*1.5,cy-k,t,2*k,ink,255);cap.rectangle(ix+t*.5,cy-k,t,2*k,ink,255);}
    else arrow(ix,cy,k*1.15f,1,ink);
    cap.label(play?L"暫停":L"播放",x+u*1.25,base,size,ink);
   }else{
    int d=b.id==Forward||b.id==End?1:-1;
    if(b.id==Back||b.id==Forward){arrow(cx-k*.75f,cy,k,d,ink);arrow(cx+k*.75f,cy,k,d,ink);}
    else{int t=max(2,u/9);arrow(cx-d*t,cy,k,d,ink);cap.rectangle(cx+d*k-(d<0?t:0),cy-k,t,2*k,ink,255);}
   }
  }
 }
 bool inGuide(int x,int y)const{return box.hit(x,y);}
 void guide(Frame f){
  cap.im=f;
  const vector<pair<wstring,wstring>> rows={
   {L"1　2　3",L"切換地點"},{L"空白鍵",L"播放／暫停"},{L"<　>",L"時間倒轉／快轉（按住）"},
   {L"C",L"切換街景／空拍／地面"},{L"滑鼠拖曳",L"轉動視角"},{L"W A S D",L"前後左右移動"},
   {L"E　Q",L"上升／下降"},{L"Shift",L"加速"},{L"Home　End",L"回到開頭／結尾"},
   {L"Tab",L"隱藏／顯示按鈕"},{L"H",L"開關這個說明"},{L"Esc",L"離開"}};
  int step=u*1.62,pw=u*21,ph=step*rows.size()+u*4.6,x=(w-pw)/2,y=max(0,(h-ph)/2);box={Help,x,y,pw,ph};
  cap.rectangle(x,y,pw,ph,0x0c1921,232);cap.rectangle(x,y,pw,max(2,u/8),0xe7b36a,255);
  cap.label(L"操作方式",x+u*1.5,y+u*2.05,u,0xffffff);
  int yy=y+u*3.9;for(auto& [k,v]:rows){cap.label(k,x+u*1.5,yy,size,0xffcf8f);cap.label(v,x+u*8.2,yy,size,0xffffff);yy+=step;}
 }
};
void save(Frame im,fs::path path){
 if(path.has_parent_path())fs::create_directories(path.parent_path());
 png_image info{};info.version=PNG_IMAGE_VERSION;info.width=im.width;info.height=im.height;info.format=PNG_FORMAT_BGRA;info.flags=PNG_IMAGE_FLAG_FAST;
 if(!png_image_write_to_file(&info,path.c_str(),0,im.pixels,0,nullptr))throw runtime_error(info.message);
}
int siteId(string a){for(int i=0;i<3;i++)if(a==ids[i]||a==to_string(i+1))return i;throw runtime_error("unknown site "+a);}
int cameraId(string a){
 if(a=="sv"||a=="streetview"||a=="matched"||a=="0")return 0;
 if(a=="aerial"||a=="air"||a=="1")return 1;
 if(a=="street"||a=="ground"||a=="2")return 2;
 throw runtime_error("camera: streetview, aerial, street");
}
using Clock=chrono::steady_clock;
void benchmark(Renderer& renderer,Caption& caption,int site,int count,bool cache){
 if(count<2||count>10000)throw runtime_error("benchmark samples from 2 to 10000");
 Scene s;s.site=site;
 vector<double> total;
 double sum=0,build=0,draw=0,reuse=0,vertices=0;
 auto ms=[](auto a,auto b){return chrono::duration<double,milli>(b-a).count();};
 // Run the same normalized clock as playback. Exclude PNG and X image transfer.
 for(int i=-2;i<count;i++){
  auto a=Clock::now();
  s.year=timeline(site,double(max(0,i))/(count-1));
  s.build(cache);
  auto b=Clock::now();
  Frame f=renderer.draw(s,s.camera(0),true);
  auto c=Clock::now();
  caption.paint(f,s.site,s.year,true);
  auto d=Clock::now();
  if(i<0)continue;
  sum+=ms(a,d);total.push_back(ms(a,d));build+=ms(a,b);draw+=ms(b,c);
  reuse+=s.reused;vertices+=s.vertexCount();
 }
 sort(total.begin(),total.end());
 printf("%s %s %d frames | mean %.2f ms | %.1f fps | p50 %.2f ms | p95 %.2f ms | max %.2f ms | build %.2f ms | GPU + copy %.2f ms | %.1f%% retained\n",
        ids[site].c_str(),cache?"cached":"cold",count,sum/count,count*1000./sum,
        total[(count-1)/2],total[(count*95+99)/100-1],total.back(),build/count,draw/count,reuse*100./vertices);
 fflush(stdout);
}
void interactive(int w,int h,int limit,bool test=false){
 Display* d=XOpenDisplay(nullptr);if(!d)throw runtime_error("Cannot open X display");
 int sc=DefaultScreen(d);w=min(w,DisplayWidth(d,sc));h=min(h,DisplayHeight(d,sc)-70);
 auto win=XCreateSimpleWindow(d,RootWindow(d,sc),0,0,w,h,0,0,0);
 XSizeHints hints{};hints.flags=PMinSize|PMaxSize;hints.min_width=hints.max_width=w;hints.min_height=hints.max_height=h;XSetWMNormalHints(d,win,&hints);
 XStoreName(d,win,"Taipei");XSelectInput(d,win,ExposureMask|KeyPressMask|KeyReleaseMask|ButtonPressMask|ButtonReleaseMask|PointerMotionMask|FocusChangeMask|StructureNotifyMask);
 Atom close=XInternAtom(d,"WM_DELETE_WINDOW",False);XSetWMProtocols(d,win,&close,1);if(!test)XMapWindow(d,win);
 XImage* im=XCreateImage(d,DefaultVisual(d,sc),DefaultDepth(d,sc),ZPixmap,0,nullptr,w,h,32,0);
 Renderer renderer(w,h);Caption cap;Controls ui(cap,w,h);Scene s;s.year=2022.2;
 Control hover=NoControl,held=NoControl;bool panel=!test,controls=true;
 Cursor hand=XCreateFontCursor(d,XC_hand2);
 // Beimen opens from the air, where one fixed view works for every year.
 auto home=[](int site){return site==0?1:0;};
 int mode=home(s.site),mx=0,my=0;bool quit=false,play=false,drag=false,scrub=false,freeCam=false,dirty=true,redraw=true;
 double t=timeline(s.site,s.year,true);Camera cam=s.camera(mode);auto start=Clock::now(),last=start;
 bool down[65536]{};
 auto setTime=[&](double u){t=clamp(u,0.,1.);s.year=timeline(s.site,t);dirty=true;if(!freeCam)cam=s.camera(mode);};
 auto slider=[&](int x){float m=1.55*max(11,min(w/52,h/39));setTime((x-m)/(w-2*m));};
 auto pick=[&](int site){s.site=site;mode=home(site);freeCam=false;setTime(.945);};
 auto view=[&](int i){mode=i;cam=s.camera(mode);freeCam=false;redraw=true;};
 auto toggle=[&]{if(t>=1)setTime(0);play=!play;redraw=true;};
 auto jump=[&](double u){play=false;setTime(u);};
 auto press=[&](Control id){
  if(id<=SiteC)pick(id-SiteA);
  else if(id<=ViewC)view(id-ViewA);
  else if(id==Help)panel=redraw=true;
  else if(id==Play)toggle();
  else if(id==Home||id==End)jump(id==Home?0:1);
  else{play=false;held=id;}
 };
 auto point=[&](Control id){if(id==hover)return;hover=id;redraw=true;if(id==NoControl)XUndefineCursor(d,win);else XDefineCursor(d,win,hand);};
 // Test keys only on our own Xlib event queue. The test window is never
 // mapped or focused. There is no global key injection or keyboard grab.
 int tick=0;
 auto inject=[&](int step){
  auto key=[&](KeySym sym,bool press){
   XEvent e{};e.xkey.display=d;e.xkey.window=win;
   e.xkey.type=press?KeyPress:KeyRelease;
   e.xkey.keycode=XKeysymToKeycode(d,sym);
   e.xkey.time=1000+step;
   XPutBackEvent(d,&e);
  };
  auto tap=[&](KeySym sym){key(sym,false);key(sym,true);};
  auto mouse=[&](int type,int x,int y){
   XEvent e{};e.type=type;e.xany.display=d;e.xany.window=win;
   if(type==MotionNotify){e.xmotion.x=x;e.xmotion.y=y;}
   else{e.xbutton.x=x;e.xbutton.y=y;}
   XPutBackEvent(d,&e);
  };
  auto click=[&](Control id,bool release=true){auto& b=ui.get(id);int x=b.x+b.w/2,y=b.y+b.h/2;if(release)mouse(ButtonRelease,x,y);mouse(ButtonPress,x,y);};
  switch(step){
   case 0:tap(XK_2);break;
   case 1:tap(XK_3);break;
   case 2:tap(XK_1);break;
   case 3:case 4:case 5:tap(XK_c);break;
   case 6:tap(XK_Home);break;
   case 7:tap(XK_period);break;
   case 8:tap(XK_comma);break;
   case 9:case 10:tap(XK_space);break;
   case 11:key(XK_w,true);key(XK_Right,true);key(XK_Up,true);break;
   case 12:key(XK_w,false);key(XK_Right,false);key(XK_Up,false);break;
   case 13:mouse(ButtonRelease,73,35);mouse(MotionNotify,73,35);mouse(ButtonPress,44,46);break;
   case 14:mouse(ButtonRelease,w/2,h-4);mouse(MotionNotify,w/2,h-4);mouse(ButtonPress,21,h-4);break;
   case 15:tap(XK_End);break;
   case 16:key(XK_Shift_L,true);key(XK_s,true);key(XK_q,true);key(XK_a,true);break;
   case 17:{XEvent e{};e.type=FocusOut;XPutBackEvent(d,&e);break;}
   case 18:key(XK_d,true);key(XK_e,true);key(XK_Left,true);key(XK_Down,true);break;
   case 19:{click(SiteB);XEvent e{};e.type=FocusOut;XPutBackEvent(d,&e);break;}
   case 20:click(ViewB);break;
   case 21:case 22:click(Play);break;
   case 23:click(Home);break;
   case 24:click(Forward,false);break;
   case 25:mouse(ButtonRelease,1,1);break;
   case 26:click(End);break;
   case 27:click(Help);break;
   case 28:click(SiteC);break;
   case 29:tap(XK_Tab);break;
   case 30:click(SiteB);break;
   case 31:case 32:tap(XK_h);break;
   case 33:mouse(ButtonRelease,-40,h-9);mouse(MotionNotify,-40,h-9);mouse(MotionNotify,90,h-9);mouse(ButtonPress,w/2,h-9);break;
   case 34:tap(XK_Escape);break;
   default:throw runtime_error("input test did not exit");
  }
 };
 int frames=0;
 while(!quit){
  auto now=Clock::now();float dt=clamp(chrono::duration<float>(now-last).count(),.001f,.08f);last=now;
  if(limit&&chrono::duration<float>(now-start).count()>limit)break;
  auto prev=cam;double prevTime=t;
  if(test){inject(tick);dt=1.f/60;}
  while(XPending(d)){
   XEvent e;XNextEvent(d,&e);
   if(e.type==ClientMessage&&Atom(e.xclient.data.l[0])==close)quit=true;
   if(e.type==Expose)redraw=true;
   if(e.type==FocusOut){memset(down,0,sizeof down);drag=scrub=false;held=NoControl;}
   if(e.type==ButtonPress&&e.xbutton.button<4){
    mx=e.xbutton.x;my=e.xbutton.y;
    // Any click closes the guide. Outside its box the click also acts, so the
    // timeline and buttons respond at once.
    if(panel){panel=false;redraw=true;if(ui.inGuide(mx,my))continue;}
    if(auto id=controls?ui.at(mx,my):NoControl;id!=NoControl){press(id);continue;}
    drag=my<h-70;scrub=!drag;
    if(scrub){play=false;slider(mx);}
   }
   if(e.type==ButtonRelease){drag=scrub=false;held=NoControl;}
   if(e.type==MotionNotify){
    if(drag){cam.yaw+=(e.xmotion.x-mx)*.004f;cam.pitch-=(e.xmotion.y-my)*.004f;freeCam=redraw=true;}
    if(scrub)slider(e.xmotion.x);
    mx=e.xmotion.x;my=e.xmotion.y;if(!drag&&!scrub&&held==NoControl)point(controls&&!panel?ui.at(mx,my):NoControl);
   }
   if(e.type==KeyPress||e.type==KeyRelease){
    auto k=XLookupKeysym(&e.xkey,0)&65535;
    if(e.type==KeyRelease){
     if(XPending(d)){XEvent n;XPeekEvent(d,&n);if(n.type==KeyPress&&n.xkey.time==e.xkey.time&&n.xkey.keycode==e.xkey.keycode)continue;}
     down[k]=false;continue;
    }
    if(down[k])continue;
    down[k]=true;
    if(k==XK_h||(k==XK_Escape&&panel)){panel=!panel;redraw=true;continue;}
    if(panel)panel=false,redraw=true;
    if(k==XK_Tab){controls=!controls;redraw=true;point(NoControl);}
    if(k==XK_Escape)quit=true;
    if(k>=XK_1&&k<=XK_3)pick(k-XK_1);
    if(k==XK_c)view((mode+1)%3);
    if(k==XK_space)toggle();
    if(k==XK_Home||k==XK_End)jump(k==XK_Home?0:1);
    if(k==XK_comma||k==XK_period){play=false;setTime(t+(k==XK_comma?-.0006:.0006));}
   }
  }
  bool shift=down[XK_Shift_L]||down[XK_Shift_R];
  int turn=down[XK_Right]-down[XK_Left],tilt=down[XK_Up]-down[XK_Down],seek=(down[XK_period]||held==Forward)-(down[XK_comma]||held==Back);
  if(seek)setTime(t+seek*dt*(shift?.32:.055));
  if(play){setTime(t+dt/44.);if(t>=1)play=false;}
  V move=cam.forward()*(down[XK_w]-down[XK_s])+cam.right()*(down[XK_d]-down[XK_a])+Z*(down[XK_e]-down[XK_q]);
  if(turn||tilt||len(move)>0){
   cam.p+=move*((shift?49.f:10.f)*dt);cam.yaw+=turn*dt*1.3;cam.pitch+=tilt*dt;freeCam=redraw=true;
  }
  cam.pitch=clamp(cam.pitch,-1.54f,1.54f);
  if(test){
   bool ok=false;
   switch(tick){
    case 0:case 1:case 2:ok=s.site==(tick+1)%3&&!freeCam&&mode==home(s.site);break;
    case 3:case 4:case 5:ok=mode==(tick-1)%3&&len(cam.p-s.camera(mode).p)<.001;break;
    case 6:case 8:ok=t<1e-7;break;
    case 7:ok=t>.0005;break;
    case 9:ok=play&&t>prevTime;break;
    case 10:ok=!play&&t==prevTime;break;
    case 11:ok=freeCam&&cam.yaw>prev.yaw&&cam.pitch>prev.pitch&&len(cam.p-prev.p)>.005;break;
    case 12:case 17:ok=!shift&&len(cam.p-prev.p)<.001&&cam.yaw==prev.yaw;break;
    case 13:ok=!drag&&cam.yaw-prev.yaw>.1f&&cam.pitch>prev.pitch;break;
    case 14:ok=!scrub&&abs(t-.5)<.004;break;
    case 15:ok=t==1&&!play;break;
    case 16:ok=shift&&cam.p.z<prev.p.z&&dot(cam.p-prev.p,prev.right())<0;break;
    case 18:ok=!shift&&cam.p.z>prev.p.z&&cam.pitch<prev.pitch&&cam.yaw<prev.yaw;break;
    case 19:ok=s.site==1&&mode==0&&!freeCam;break;
    case 20:ok=mode==1&&len(cam.p-s.camera(1).p)<.001;break;
    case 21:ok=play&&t>prevTime;break;
    case 22:ok=!play;break;
    case 23:ok=t==0;break;
    case 24:ok=t>0&&held==Forward;break;
    case 25:ok=held==NoControl&&t==prevTime&&!drag;break;
    case 26:ok=t==1;break;
    case 27:ok=panel;break;
    case 28:ok=!panel&&s.site==2;break;
    case 29:ok=!controls;break;
    case 30:ok=s.site==2;break;
    case 31:ok=panel;break;
    case 32:ok=!panel&&!quit;break;
    case 33:ok=t==0&&!scrub;break;
    case 34:ok=quit;break;
   }
   if(!ok)throw runtime_error("Xlib input check failed at "+to_string(tick));
   tick++;
  }
  if(redraw||dirty){
   if(dirty)s.build(true);
   Frame f=renderer.draw(s,cam,dirty);cap.paint(f,s.site,s.year,true);
   if(controls)ui.paint(f,s.site,freeCam?-1:mode,play,hover);
   if(panel)ui.guide(f);
   im->data=(char*)f.pixels;
   if(!test){XPutImage(d,win,DefaultGC(d,sc),im,0,0,0,0,w,h);XFlush(d);}
   im->data=nullptr;
   dirty=redraw=false;frames++;
  }else this_thread::sleep_for(chrono::milliseconds(6));
  if(chrono::duration<float>(Clock::now()-now).count()<.012f)this_thread::sleep_until(now+chrono::milliseconds(14));
 }
 if(test){
  if(tick!=35)throw runtime_error("input test ran out of time");
  puts("35/35 Xlib event checks passed on an unmapped window");
 }
 fprintf(stderr,"%d frames\n",frames);XFreeCursor(d,hand);XDestroyImage(im);XDestroyWindow(d,win);XCloseDisplay(d);
}
int main(int argc,char**argv)try{
 int w=1920,h=1080,limit=0;bool clean=false,ssaa=false;
 vector<string> a;
 for(int i=1;i<argc;i++){
  string s=argv[i];if(s=="--size"&&i+1<argc){if(sscanf(argv[++i],"%dx%d",&w,&h)!=2)throw runtime_error("size WxH");}
  else if(s=="--ssaa")ssaa=true;
  else if(s=="--clean")clean=true;
  else if(s=="--close-after"&&i+1<argc)limit=stoi(argv[++i]);else a.push_back(s);
 }
 if(w<32||h<32||w>7680||h>4320)throw runtime_error("invalid size");
 if(a.empty()){interactive(w,h,limit);return 0;}
 if(a[0]=="--test-input"){interactive(640,360,5,true);return 0;}
 if(a[0]=="--help"){puts("taipei [--size WxH] [--shot site year streetview|aerial|street out.png | --sequence site seconds fps outdir | --batch list | --film list | --ui site year camera out.png [help] | --benchmark site|all frames | --test-input] [--clean] [--ssaa]");return 0;}
 if(ssaa&&(w>3840||h>2160))throw runtime_error("maximum size with --ssaa is 3840x2160");
 int scale=ssaa?2:1;
 Renderer r(w*scale,h*scale);Scene scene;Caption caption;
 if(a.size()==3&&(a[0]=="--benchmark"||a[0]=="--benchmark-cold")){
  for(int i=0;i<3;i++)if(a[1]=="all"||siteId(a[1])==i)
    benchmark(r,caption,i,stoi(a[2]),a[0]=="--benchmark");
  return 0;
 }
 vector<unsigned char> resolved(ssaa?w*h*4:0);
 Camera path{};
 auto shot=[&](string site,double y,int camera,string file,float phase=-1.f){
  auto t=Clock::now();scene.year=y;scene.site=siteId(site);scene.build(true);auto b=Clock::now();
  Frame f=r.draw(scene,camera<0?path:scene.camera(camera,phase),true);auto g=Clock::now();
  if(ssaa){
   for(int row=0;row<h;row++){
    const auto *a=f.pixels+row*16*w,*b=a+8*w;
    auto *dst=resolved.data()+row*4*w;
    for(int x=0;x<w;x++)for(int i=0;i<4;i++){
     const int k=x*8+i;
     dst[x*4+i]=(a[k]+a[k+4]+b[k]+b[k+4]+2)>>2;
    }
   }
   f={w,h,resolved.data()};
  }
  if(!clean)caption.paint(f,scene.site,y,phase>=0);
  if(file!="-")save(f,file);
  fprintf(stderr,"%s %.6f  %zu triangles  %.1f + %.1f ms  %s\n",site.c_str(),y,scene.vertexCount()/3,chrono::duration<float,milli>(b-t).count(),chrono::duration<float,milli>(g-b).count(),file.c_str());
 };
 if(a.size()>=5&&a[0]=="--ui"){ // Still of the interactive layout, for review and documentation.
  scene.site=siteId(a[1]);scene.year=stod(a[2]);int view=cameraId(a[3]);scene.build(true);
  Frame f=r.draw(scene,scene.camera(view),true);caption.paint(f,scene.site,scene.year,true);
  Controls ui(caption,f.width,f.height);ui.paint(f,scene.site,view,false,NoControl);if(a.size()>5)ui.guide(f);
  save(f,a[4]);
 }else if(a.size()==5&&a[0]=="--shot")shot(a[1],stod(a[2]),cameraId(a[3]),a[4]);
 else if(a.size()==5&&a[0]=="--sequence"){
  int n=lround(stod(a[2])*stod(a[3]));int site=siteId(a[1]);if(n<=0)throw runtime_error("duration and fps must be positive");
  for(int i=0;i<n;i++){float u=float(i)/max(n-1,1);char name[40];snprintf(name,sizeof name,"%06d.png",i);shot(a[1],timeline(site,u),1,(fs::path(a[4])/name).string(),u);}
 }else if(a.size()==2&&a[0]=="--film"){
  // Scripted camera moves. Each line: site year eye(xyz) target(xyz) fov file
  ifstream in(a[1]);if(!in)throw runtime_error(a[1]);
  string site,file;double y;V p,q;float fov;
  while(in>>site>>y>>p.x>>p.y>>p.z>>q.x>>q.y>>q.z>>fov>>file){path=aim(p,q,fov);shot(site,y,-1,file);}
 }else if(a.size()==2&&a[0]=="--batch"){
  ifstream in(a[1]);if(!in)throw runtime_error(a[1]);string s,c,p;double y;while(in>>s>>y>>c>>p)shot(s,y,cameraId(c),p);
 }else throw runtime_error("see --help");
 return 0;
}catch(exception const&e){fprintf(stderr,"taipei: %s\n",e.what());return 1;}
