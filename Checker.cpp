#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {
std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
void trim(std::string& s) {
    auto a = std::find_if_not(s.begin(), s.end(), [](unsigned char c){ return std::isspace(c); });
    auto b = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char c){ return std::isspace(c); }).base();
    s = a < b ? std::string(a,b) : std::string();
}
std::string uncomment(const std::string& s) {
    bool q=false, esc=false; char quote=0;
    for (size_t i=0;i<s.size();++i) {
        char c=s[i];
        if(q){ if(esc) esc=false; else if(c=='\\') esc=true; else if(c==quote) q=false; continue; }
        if(c=='"' || c=='\''){ q=true; quote=c; continue; }
        if(c=='/' && i+1<s.size() && s[i+1]=='/') return s.substr(0,i);
    }
    return s;
}
struct Rules {
    bool readable=true, delimiters=true, strings=true, noBraces=true;
    std::set<std::string> forbidden;
};
bool loadRules(const std::filesystem::path& path, Rules& r, std::wstring& error) {
    std::ifstream in(path);
    if(!in){ error=L"Cannot read checker.txt:\n"+path.wstring(); return false; }
    std::map<std::string,std::string> values;
    std::string line; int n=0;
    while(std::getline(in,line)){
        ++n; trim(line);
        if(line.empty() || line[0]=='#') continue;
        auto p=line.find('=');
        if(p==std::string::npos){ error=L"Invalid checker.txt line "+std::to_wstring(n); return false; }
        std::string k=line.substr(0,p), v=line.substr(p+1); trim(k); trim(v); k=lower(k);
        if(values.count(k)){ error=L"Duplicate checker rule on line "+std::to_wstring(n); return false; }
        values[k]=v;
    }
    auto boolean=[&](const char* key,bool& out)->bool{
        auto i=values.find(key); if(i==values.end()) return true;
        std::string v=lower(i->second);
        if(v=="true"){out=true;return true;} if(v=="false"){out=false;return true;}
        error=L"Rule "+std::wstring(key,key+strlen(key))+L" must be true or false."; return false;
    };
    for(const auto& item:values){
        if(item.first=="version"){ if(item.second!="1"){error=L"Unsupported checker.txt VERSION. Expected 1.";return false;} }
        else if(item.first!="require_source_readable" && item.first!="check_balanced_delimiters" &&
                item.first!="check_quoted_strings" && item.first!="reject_curly_braces" &&
                item.first!="forbid_command"){ error=L"Unknown checker rule: "+std::wstring(item.first.begin(),item.first.end());return false; }
    }
    if(!values.count("version")){error=L"checker.txt is missing VERSION=1.";return false;}
    if(!boolean("require_source_readable",r.readable) ||
       !boolean("check_balanced_delimiters",r.delimiters) ||
       !boolean("check_quoted_strings",r.strings) ||
       !boolean("reject_curly_braces",r.noBraces)) return false;
    auto f=values.find("forbid_command");
    if(f!=values.end() && !f->second.empty()){
        size_t start=0;
        while(start<f->second.size()){
            size_t end=f->second.find(';',start);
            std::string name=f->second.substr(start,end==std::string::npos?end:end-start);
            trim(name); if(name.empty()){error=L"FORBID_COMMAND contains an empty entry.";return false;}
            r.forbidden.insert(lower(name));
            if(end==std::string::npos) break; start=end+1;
        }
    }
    return true;
}
bool verifySource(const std::filesystem::path& path,const Rules& r,std::wstring& error){
    std::ifstream in(path,std::ios::binary);
    if(!in){ if(r.readable) error=L"Source file is not readable."; return !r.readable; }
    std::vector<std::pair<char,int>> stack;
    std::string line; int lineNo=0; bool quoted=false, escaped=false; char quote=0;
    while(std::getline(in,line)){
        ++lineNo;
        for(size_t i=0;i<line.size();++i){
            char c=line[i];
            if(quoted){
                if(escaped){escaped=false;continue;}
                if(c=='\\'){escaped=true;continue;}
                if(c==quote) quoted=false;
                continue;
            }
            if(c=='"' || c=='\''){ if(r.strings){quoted=true;quote=c;} continue; }
            if(c=='/' && i+1<line.size() && line[i+1]=='/') break;
            if(r.noBraces && (c=='{' || c=='}')){
                error=L"Rule violation at line "+std::to_wstring(lineNo)+L": TRG blocks use parentheses, not curly braces."; return false;
            }
            if(r.delimiters){
                if(c=='(' || c=='[') stack.push_back({c,lineNo});
                else if(c==')' || c==']'){
                    char expected=c==')'?'(': '[';
                    if(stack.empty() || stack.back().first!=expected){
                        error=L"Unmatched closing delimiter at line "+std::to_wstring(lineNo); return false;
                    }
                    stack.pop_back();
                }
            }
        }
        std::string code=uncomment(line); trim(code);
        if(!code.empty()){
            size_t p=0; while(p<code.size() && (std::isalpha((unsigned char)code[p]) || code[p]=='_')) ++p;
            if(p>0 && r.forbidden.count(lower(code.substr(0,p)))){
                error=L"Forbidden command at line "+std::to_wstring(lineNo)+L": "+std::wstring(code.begin(),code.begin()+p); return false;
            }
        }
        if(quoted){ error=L"Unclosed quoted string at line "+std::to_wstring(lineNo); return false; }
    }
    if(r.delimiters && !stack.empty()) error=L"Unclosed delimiter opened at line "+std::to_wstring(stack.back().second);
    return error.empty();
}
bool uiDirective(const std::string& raw){
    std::string s=uncomment(raw); trim(s); s=lower(s);
    return s.rfind("add (ui)",0)==0 || s.rfind("add (animation)",0)==0 || s.rfind("add (easy)",0)==0;
}
bool allDirective(const std::string& raw){std::string s=lower(uncomment(raw));trim(s);return s.rfind("add (all)",0)==0;}
bool uiCommand(const std::string& raw){
    std::string s=lower(uncomment(raw));trim(s);
    static const std::set<std::string> cmds={"text","button","block","rectangle","circle","image","sprite","animate","scroll","particle","box","sphere","camera","spawn","plane","3d","set_text","set_color"};
    size_t p=s.find_first_of(" \t("); return cmds.count(s.substr(0,p))!=0;
}
bool usesUi(const std::filesystem::path& path){
    std::ifstream in(path); std::string line; bool all=false,display=false;
    while(std::getline(in,line)){if(uiDirective(line))return true;if(allDirective(line))all=true;if(uiCommand(line))display=true;}
    return all&&display;
}
void showError(const std::wstring& s){MessageBoxW(nullptr,s.c_str(),L"TRG Rule Checker",MB_OK|MB_ICONERROR);}
struct Search{DWORD pid=0;HWND hwnd=nullptr;};
BOOL CALLBACK findWindow(HWND w,LPARAM p){
    auto*s=reinterpret_cast<Search*>(p);DWORD pid=0;GetWindowThreadProcessId(w,&pid);
    if(!s||pid!=s->pid||GetWindow(w,GW_OWNER)||(GetWindowLongPtrW(w,GWL_STYLE)&WS_CHILD))return TRUE;
    s->hwnd=w;return FALSE;
}
void showApp(HANDLE h){
    if(!h)return;DWORD pid=GetProcessId(h);if(!pid)return;
    for(int i=0;i<100;++i){Search s;s.pid=pid;EnumWindows(findWindow,(LPARAM)&s);
        if(s.hwnd){ShowWindow(s.hwnd,SW_SHOWNORMAL);SetForegroundWindow(s.hwnd);UpdateWindow(s.hwnd);return;}
        if(WaitForSingleObject(h,0)==WAIT_OBJECT_0)return;Sleep(100);}
}
}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int){
    int argc=0;LPWSTR* argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    if(!argv){showError(L"Cannot read command line.");return 1;}
    if(argc<2||!argv[1]||!*argv[1]){LocalFree(argv);showError(L"Open a .trg file through File Explorer.");return 2;}
    std::error_code ec;std::filesystem::path source=std::filesystem::absolute(argv[1],ec);if(ec)source=argv[1];LocalFree(argv);
    if(!std::filesystem::is_regular_file(source,ec)||ec){showError(L"Cannot find selected TRG file:\n"+source.wstring());return 1;}
    wchar_t exe[32768]={};DWORD len=GetModuleFileNameW(nullptr,exe,(DWORD)std::size(exe));
    if(!len||len>=std::size(exe)){showError(L"Cannot locate Checker installation folder.");return 1;}
    auto folder=std::filesystem::path(std::wstring(exe,len)).parent_path();
    auto rulesPath=folder/L"checker.txt";
    if(!std::filesystem::exists(rulesPath)) rulesPath=source.parent_path()/L"checker.txt";
    Rules rules;std::wstring error;
    if(!loadRules(rulesPath,rules,error)){showError(error);return 3;}
    if(!verifySource(source,rules,error)){showError(L"TRG CHECK FAILED\n\n"+error+L"\n\nNo program was launched.");return 4;}
    auto app=folder/(usesUi(source)?L"UI-app.exe":L"Console-app.exe");
    if(!std::filesystem::exists(app)){showError(L"Required TRG application is missing:\n"+app.wstring());return 1;}
    std::wstring params=L"\""+source.wstring()+L"\"";auto cwd=source.parent_path();
    SHELLEXECUTEINFOW launch={};launch.cbSize=sizeof(launch);launch.fMask=SEE_MASK_NOCLOSEPROCESS|SEE_MASK_NOASYNC;
    launch.lpVerb=L"open";launch.lpFile=app.c_str();launch.lpParameters=params.c_str();launch.lpDirectory=cwd.c_str();launch.nShow=SW_SHOWNORMAL;
    if(!ShellExecuteExW(&launch)){showError(L"Could not launch TRG application. Windows error: "+std::to_wstring(GetLastError()));return 1;}
    if(launch.hProcess){showApp(launch.hProcess);CloseHandle(launch.hProcess);}return 0;
}
