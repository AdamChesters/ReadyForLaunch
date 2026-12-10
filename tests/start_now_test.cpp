#include "windows.hpp"
#include <tlhelp32.h>
#include <functional>
#include <iostream>
#include <set>
#include <stdexcept>

using namespace rfl;
void check(bool condition,const char* message){if(!condition)throw std::runtime_error(message);}
bool until(const std::function<bool()>& predicate,int timeout=5000){auto start=GetTickCount64();while(GetTickCount64()-start<DWORD(timeout)){if(predicate())return true;Sleep(25);}return false;}
std::set<DWORD> fixtures(const std::wstring& name) {
    std::set<DWORD> ids;HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);PROCESSENTRY32W entry{sizeof(entry)};
    if(Process32FirstW(snapshot,&entry))do{if(_wcsicmp(entry.szExeFile,name.c_str())==0)ids.insert(entry.th32ProcessID);}while(Process32NextW(snapshot,&entry));
    CloseHandle(snapshot);return ids;
}
// Ends only the fixture copies this test started.
struct Cleanup {
    std::wstring name;std::set<DWORD> before;
    ~Cleanup(){for(auto id:fixtures(name))if(!before.contains(id))if(HANDLE process=OpenProcess(PROCESS_TERMINATE,FALSE,id)){TerminateProcess(process,1);CloseHandle(process);}}
};
int main(int argc,char** argv) {
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    try {
        check(argc==2,"fixture path required");Task t;t.id="fixture";t.name="Fixture";t.target=argv[1];t.settleMs=0;
        auto name=std::filesystem::path(wide(t.target)).filename().wstring();Cleanup cleanup{name,fixtures(name)};
        auto started=[&]{return fixtures(name).size()-cleanup.before.size();};
        WindowsBackend backend;auto first=backend.start(t);check(first.error.empty()&&first.managed,"session launch starts the app");
        check(until([&]{return backend.poll(first.ticket).alive;}),"app is running");
        auto again=backend.start(t);check(again.reused&&started()==1,"a session does not start a second copy");
        check(launchNow(t).empty(),"start now succeeds while the app is running");
        check(until([&]{return started()==2;}),"start now opens another copy");
        check(backend.poll(first.ticket).alive&&backend.ownedAlive(first.ticket),"the session's own copy is untouched");
        t.target="C:/not-a-real-folder/no-such-app.exe";check(!launchNow(t).empty(),"missing EXE reported");
        t.source=Source::Steam;t.target="not-a-number";check(launchNow(t)=="Invalid Steam App ID","invalid Steam ID reported");
        std::cout<<"Start now passed.\n";
    } catch(const std::exception& error) {std::cerr<<"FAILED: "<<error.what()<<"\n";CoUninitialize();return 1;}
    CoUninitialize();return 0;
}
