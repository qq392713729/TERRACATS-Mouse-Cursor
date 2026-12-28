#include "pet.h"
constexpr UINT Tray=WM_APP+1;
constexpr wchar_t ClassName[]=L"TerraCats.Portable.1";
UINT restart;
HINSTANCE instance;
HWND host;
NOTIFYICONDATAW nid{};
Pet pet;
bool paused=false,menuOpen=false,first=true;
int sizeId=1,preview=-1,speedId=1;
const wchar_t* speeds[]={L"悠闲",L"标准",L"敏捷",L"紧跟"};
double zoom[]={.74,1.,1.36,1.75};
ULONGLONG previous;
HMONITOR monitor;
HCURSOR busyCursor,loading;
struct Layer {
 HWND win=nullptr;
 HDC dc=nullptr;
 HBITMAP bmp=nullptr;
 HGDIOBJ old=nullptr;
 cat::Canvas2D canvas;
 int n=0;
 bool create(){
   win=CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TOPMOST,
      L"STATIC",L"",WS_POPUP,0,0,1,1,nullptr,nullptr,instance,nullptr);
   dc=CreateCompatibleDC(nullptr);
   return win&&dc;
 }
 bool resize(int dim){
   if(dim==n)return true;
   BITMAPINFO bi{};auto &h=bi.bmiHeader;h.biSize=sizeof(h);h.biWidth=dim;h.biHeight=-dim;h.biPlanes=1;h.biBitCount=32;
   void* bits=nullptr;
   auto bitmap=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
   if(!bitmap)return false;
   auto last=SelectObject(dc,bitmap);
   if(bmp)DeleteObject(bmp);else old=last;
   bmp=bitmap;n=dim;canvas.resize(n,n,(uint32_t*)bits);return true;
 }
 bool show(V xy,double y,double alpha=1){
   POINT dst{LONG(round(xy.x-n*.5)),LONG(round(xy.y-n*y))},src{};
   SIZE sz{n,n};BLENDFUNCTION blend{AC_SRC_OVER,0,BYTE(255*alpha),AC_SRC_ALPHA};
   if(!UpdateLayeredWindow(win,nullptr,&dst,&sz,dc,&src,0,&blend,ULW_ALPHA))return false;
   if(!IsWindowVisible(win))ShowWindow(win,SW_SHOWNOACTIVATE);
   return true;
 }
 void hide(){if(IsWindowVisible(win))ShowWindow(win,SW_HIDE);}
 ~Layer(){if(old)SelectObject(dc,old);if(bmp)DeleteObject(bmp);if(dc)DeleteDC(dc);if(win)DestroyWindow(win);}
} kitten,gem;
V vec(POINT p){return {double(p.x),double(p.y)};}
void reset(bool white){
 pet=Pet{};pet.follow.mode=speedId;pet.white=white;first=true;previous=GetTickCount64();preview=-1;
}
bool frame(){
 POINT p;
 if(!GetCursorPos(&p)){kitten.hide();gem.hide();return true;}
 auto now=GetTickCount64();double dt=clamp(double(now-previous),1.,80.);previous=now;
 auto mon=MonitorFromPoint(p,MONITOR_DEFAULTTONEAREST);
 if(first||monitor!=mon){
   MONITORINFO mi{sizeof(mi)};
   if(!GetMonitorInfoW(mon,&mi))return false;
   monitor=mon;auto b=mi.rcWork;pet.bounds=b;
   UINT dx=96,dy=96;GetDpiForMonitor(mon,MDT_EFFECTIVE_DPI,&dx,&dy);
   double s=pet.scale=std::min({zoom[sizeId]*dx/96.,4.,(b.right-b.left)/230.,(b.bottom-b.top)/230.});
   if(s<=0||!kitten.resize(int(228*s))||!gem.resize(int(66*s)))return false;
   pet.mouse=vec(p);pet.pos=pet.limit(pet.mouse+V{0,78*s},70*s,102*s,34*s);
   pet.shakeX=p.x;first=false;
 }
 if(pet.down&&!(GetAsyncKeyState(VK_LBUTTON)&0x8000))pet.button(RI_MOUSE_LEFT_BUTTON_UP,vec(p));
 CURSORINFO ci{sizeof(ci)};
 bool wait=GetCursorInfo(&ci)&&(ci.hCursor==busyCursor||ci.hCursor==loading);
 if(preview>=0&&pet.now+dt<pet.end){
   pet.now+=dt;
   if(preview==15){
     pet.stone.active=true;pet.stone.pos=pet.pos+V{0,6*pet.scale};
     pet.stone.roll({dt*.06,0},18.54*pet.scale);
   }
 }else{
   if(preview>=0){preview=-1;pet.stone={};pet.mouse=vec(p);}
   pet.step(vec(p),dt,wait);
 }
 pet.pos=pet.limit(pet.pos,70*pet.scale,102*pet.scale,34*pet.scale);
 pet.draw(kitten.canvas,kitten.n);
 if(!kitten.show(pet.pos,.63))return false;
 if(pet.stone.active){
   auto &s=pet.stone;
   s.draw(gem.canvas,18.54*pet.scale,gem.n*.5);
   if(!gem.show(s.pos,.5,s.drop<0?1:clamp((1250-pet.now+s.drop)/480,0.,1.)))return false;
 }else gem.hide();
 return true;
}
bool tray(DWORD op){
 swprintf(nid.szTip,128,L"TerraCats · %ls · %ls%ls\n单击切换猫猫，右键打开菜单",pet.white?L"凯尔希":L"M3",speeds[speedId],paused?L"（已隐藏）":L"");
 return Shell_NotifyIconW(op,&nid);
}
bool listen(bool on){
 RAWINPUTDEVICE r{1,2,DWORD(on?RIDEV_INPUTSINK:RIDEV_REMOVE),on?host:nullptr};
 return RegisterRawInputDevices(&r,1,sizeof(r));
}
void command(int id){
 if(id==99){DestroyWindow(host);return;}
 if(id>=40&&id<44){
   speedId=id-40;
   pet.follow=Follow{speedId};
   previous=GetTickCount64();
   tray(NIM_MODIFY);return;
 }
 if(id==90){
   menuOpen=true;MessageBoxW(host,L"单击托盘图标切换猫猫，右键可调整跟随速度、大小或隐藏。\n\n移动鼠标追逐，左右键和中键挥爪，滚轮翻滚。\n左键拖动推源石，持续 8 秒会累趴。\n2 秒内连点 5 下或持续绕圈追逐 5 秒会闹情绪。\n轻轻划过额头安抚，再摸一次会撒娇。\n\n鼠标操作仍会传给下面的窗口。请在空白区域试用。\n\nTerraCats 1.1  ·  CatCursor Native / MIT",L"猫猫互动指南",MB_OK|MB_TOPMOST);menuOpen=false;return;
 }
 if(id==91){
   auto res=FindResourceW(instance,MAKEINTRESOURCEW(100),RT_RCDATA);
   auto str=(const char*)LockResource(LoadResource(instance,res));
   std::vector<wchar_t> msg(SizeofResource(instance,res)+1);
   MultiByteToWideChar(CP_UTF8,0,str,int(msg.size()-1),msg.data(),int(msg.size()));
   menuOpen=true;MessageBoxW(host,msg.data(),L"Open source notices",MB_OK);menuOpen=false;return;
 }
 if(id==30){paused=!paused;}
 else if(id==1||id==2||id==3|| (id>=10&&id<14)|| (id>=100&&id<125))paused=false;
 else return;
 if(id>=10&&id<14)sizeId=id-10;
 reset(id==3?!pet.white:id==1?true:id==2?false:pet.white);
 if(id>=100){preview=id-100;pet.play(preview);}
 if(paused){KillTimer(host,1);listen(false);kitten.hide();gem.hide();}
 else{listen(true);SetTimer(host,1,22,nullptr);}
 tray(NIM_MODIFY);
}
void popup(){
 menuOpen=true;
 HMENU menu=CreatePopupMenu(),sizes=CreatePopupMenu(),rates=CreatePopupMenu(),acts=CreatePopupMenu();
 auto item=[](HMENU m,int id,const wchar_t* name,bool on=false){AppendMenuW(m,MF_STRING|(on?MF_CHECKED:0),id,name);};
 item(menu,1,L"凯尔希  ·  白猫",pet.white);item(menu,2,L"M3  ·  黑猫",!pet.white);
 AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
 const wchar_t* levels[]={L"小巧",L"标准",L"大号",L"特大"};
 for(int i=0;i<4;i++)item(sizes,10+i,levels[i],sizeId==i);
 for(int i=0;i<25;i++)item(acts,100+i,i==6&&!pet.white?L"委屈":names[i]);
 for(int i=0;i<4;i++)item(rates,40+i,speeds[i],speedId==i);
 AppendMenuW(menu,MF_POPUP,(UINT_PTR)rates,L"跟随速度");
 AppendMenuW(menu,MF_POPUP,(UINT_PTR)sizes,L"猫猫大小");
 AppendMenuW(menu,MF_POPUP,(UINT_PTR)acts,L"播放动作");
 item(menu,30,paused?L"恢复跟随":L"暂停并隐藏");
 item(menu,90,L"互动指南");item(menu,91,L"开源许可");
 AppendMenuW(menu,MF_SEPARATOR,0,nullptr);item(menu,99,L"退出");
 POINT p;GetCursorPos(&p);SetForegroundWindow(host);
 int id=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON|TPM_NONOTIFY,p.x,p.y,0,host,nullptr);
 DestroyMenu(menu);PostMessageW(host,WM_NULL,0,0);menuOpen=false;
 command(id);
}
LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==restart&&restart){tray(NIM_ADD);return 0;}
 switch(m){
 case WM_INPUT:{
   RAWINPUT data{};UINT n=sizeof(data);
   if(paused||menuOpen)break;
   UINT read=GetRawInputData((HRAWINPUT)l,RID_INPUT,&data,&n,sizeof(RAWINPUTHEADER));
   if(read!=UINT(-1)&&read>=sizeof(RAWINPUTHEADER)+sizeof(RAWMOUSE)&&data.header.dwType==RIM_TYPEMOUSE){
     unsigned flags=data.data.mouse.usButtonFlags;
     POINT p;if(flags&&preview<0&&GetCursorPos(&p))pet.button(flags,vec(p));
   }
   break;
 }
 case WM_DISPLAYCHANGE: first=true;break;
 case Tray:
   if(!menuOpen){
     if(l==WM_LBUTTONUP)command(3);
     else if(l==WM_RBUTTONUP)popup();
   }return 0;
 case WM_COMMAND:command(LOWORD(w));return 0;
 case WM_TIMER:
   if(!paused&&!menuOpen){
     if(!frame()){DestroyWindow(h);return 0;}
     SetTimer(h,1,pet.act==5?80:pet.act==4?45:22,nullptr);
   }return 0;
 case WM_DESTROY:KillTimer(h,1);listen(false);tray(NIM_DELETE);PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE app,HINSTANCE,LPWSTR args,int){
 SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2); instance=app;
 bool test=!wcscmp(args,L"--test");
 if(!test){
   HANDLE single=CreateMutexW(nullptr,FALSE,L"Local\\TerraCats.Portable.1");
   if(!single||GetLastError()==ERROR_ALREADY_EXISTS){
     if(HWND h=FindWindowW(ClassName,nullptr))PostMessageW(h,WM_COMMAND,3,0);
     return 0;
   }
 }
 restart=RegisterWindowMessageW(L"TaskbarCreated");
 busyCursor=LoadCursorW(nullptr,IDC_WAIT);loading=LoadCursorW(nullptr,IDC_APPSTARTING);
 WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.lpszClassName=ClassName;wc.hInstance=app;
 if(!RegisterClassW(&wc))return 1;
 host=CreateWindowExW(WS_EX_TOOLWINDOW,ClassName,L"TerraCats",WS_POPUP,0,0,0,0,nullptr,nullptr,app,nullptr);
 if(!host||!kitten.create()||!gem.create())return 2;
 nid.cbSize=sizeof(nid);nid.hWnd=host;nid.uID=1;nid.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;
 nid.uCallbackMessage=Tray;nid.hIcon=LoadIconW(app,MAKEINTRESOURCEW(1));
 if(!nid.hIcon||!tray(NIM_ADD)||!listen(true)){DestroyWindow(host);return 3;}
 reset(true);
 if(test){
   for(int i=0;i<2;i++){
     command(i+1);if(pet.white!=(i==0))return 4;
     for(int a=0;a<25;a++){
       command(100+a);pet.now=duration[a]*.35;
       if(!frame()||pet.act!=a||!IsWindowVisible(kitten.win))return 5;
       int total=0;
       for(int j=0;j<kitten.n*kitten.n;j++)total+=kitten.canvas.pixels()[j]>>31;
       if(total<50||(a==15&&!IsWindowVisible(gem.win)))return 6;
     }
   }
   command(30);if(IsWindowVisible(kitten.win))return 7;
   for(int i=0;i<4;i++){command(10+i);if(!frame())return 8;}
   if(pet.follow.mode!=1)return 10;
   for(int i=0;i<4;i++){
     command(40+i);command(3);command(10+i);
     if(pet.follow.mode!=i||!frame())return 11;
     command(30);command(30);
     if(pet.follow.mode!=i)return 12;
   }
   command(99);return 0;
 }
 if(!frame()||!SetTimer(host,1,22,nullptr)){DestroyWindow(host);return 9;}
 MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 return 0;
}


