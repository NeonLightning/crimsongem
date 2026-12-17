#define UNICODE
#include <windows.h>
#include <shlobj.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
namespace fs=std::filesystem;
static void check(bool ok,const wchar_t *why){if(!ok)throw why;}
static void start(fs::path exe,std::wstring args,bool wait){
 STARTUPINFOW si{sizeof(si)}; PROCESS_INFORMATION pi{};
 std::wstring cmd=L"\""+exe.wstring()+L"\" "+args;
 check(CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,wait?CREATE_NO_WINDOW:0,nullptr,exe.parent_path().c_str(),&si,&pi),L"Could not start the extracted tool.");
 CloseHandle(pi.hThread);
 DWORD rc=0;
 if(wait){
  while(MsgWaitForMultipleObjects(1,&pi.hProcess,FALSE,INFINITE,QS_ALLINPUT)==WAIT_OBJECT_0+1){
   MSG msg;while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
  }
  GetExitCodeProcess(pi.hProcess,&rc);
 }
 CloseHandle(pi.hProcess);
 check(!rc,L"Could not unpack the offline tools. Check free disk space.");
}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR arg,int) try {
 wchar_t local[MAX_PATH],self[32768];
 check(SUCCEEDED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA,nullptr,0,local))&&GetModuleFileNameW(nullptr,self,32768),L"Cannot locate the application folder.");
 auto root=fs::path(local)/L"CrimsonGemSaga";
 auto launcher=root/L"Crimson Gem Saga Launcher.exe";
 bool extractOnly=std::wstring(arg)==L"--extract-only";
 auto marker=root/L"offline-v5.complete";
 if(!fs::exists(marker)||!fs::exists(launcher)||extractOnly){
  fs::create_directories(root);
  std::ifstream in(fs::path(self),std::ios::binary);
  in.seekg(-16,std::ios::end);uint64_t sizes[2]={};
  in.read((char*)sizes,16);
  check(in.good()&&sizes[0]&&sizes[1]&&sizes[0]+sizes[1]+16<static_cast<uint64_t>(in.tellg()),L"Invalid setup package.");
  in.seekg(-static_cast<int64_t>(sizes[0]+sizes[1]+16),std::ios::end);
  auto stage=root/(L"install-"+std::to_wstring(GetCurrentProcessId()));
  check(fs::create_directory(stage),L"Cannot create temporary folder.");
  auto banner=CreateWindowW(L"STATIC",L"Preparing Crimson Gem Saga offline tools…",WS_VISIBLE|WS_CAPTION|SS_CENTER|SS_CENTERIMAGE,CW_USEDEFAULT,CW_USEDEFAULT,450,100,nullptr,nullptr,nullptr,nullptr);
  UpdateWindow(banner);
  int index=0;
  for(auto name:{L"7zr.exe",L"tools.7z"}){
   std::ofstream out(stage/name,std::ios::binary);
   std::vector<char> buf(1024*1024);
   for(auto left=sizes[index++];left;){
    auto n=std::min<uint64_t>(left,buf.size());in.read(buf.data(),n);out.write(buf.data(),n);
    check(in.good()&&out.good(),L"Error reading setup files.");left-=n;
   }
  }
  start(stage/L"7zr.exe",L"x tools.7z -y -o\""+root.wstring()+L"\"",true);
  fs::remove_all(stage);
  check(fs::exists(launcher),L"Launcher missing.");
  std::ofstream(marker)<<"1";
  DestroyWindow(banner);
 }
 if(!extractOnly)start(launcher,L"",false);
 return 0;
} catch(const wchar_t *message){MessageBoxW(nullptr,message,L"Crimson Gem Saga",MB_ICONERROR);return 1;}
catch(...){MessageBoxW(nullptr,L"Check free space and write access to LocalAppData.",L"Crimson Gem Saga",MB_ICONERROR);return 1;}
