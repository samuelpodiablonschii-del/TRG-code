/*
 * TRG native AOT source compiler (portable subset).
 * Translates supported TRG statements directly into C++17 source.
 * It does not emit bytecode and does not link the TRG VM.
 *
 * Supported: num declarations, numeric assignment, say of
 * numeric expressions or string literals, if/else-if/else, while/loop,
 * arithmetic, comparisons, and/or/not, parentheses and unary minus.
 * Unsupported statements fail with a source line instead of interpreter fallback.
 */
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdint>
#include <string>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Line { std::string text; int number; };
struct Aot {
    std::vector<Line> lines;
    size_t at=0;
    std::map<std::string,std::string> vars;
    bool memory_enabled=false;
    std::ostringstream out;
    std::string error;
    int indent=1;

    static std::string trim(std::string s) {
        size_t a=s.find_first_not_of(" \t\r");
        if(a==std::string::npos) return {};
        size_t b=s.find_last_not_of(" \t\r");
        return s.substr(a,b-a+1);
    }
    static bool starts(const std::string& s,const std::string& p) {
        return s.size()>=p.size() && s.compare(0,p.size(),p)==0;
    }
    void emit(const std::string& s) {
        for(int i=0;i<indent;i++) out<<"    ";
        out<<s<<"\n";
    }
    bool fail(int line,const std::string& msg) {
        std::ostringstream e; e<<"TRG AOT line "<<line<<": "<<msg; error=e.str(); return false;
    }
    static bool ident(const std::string& s) {
        if(s.empty() || !(std::isalpha((unsigned char)s[0])||s[0]=='_')) return false;
        for(char c:s) if(!(std::isalnum((unsigned char)c)||c=='_')) return false;
        return true;
    }
    std::string expr(std::string s,int line,const char *integer_suffix="") {
        s=trim(s);
        if(s.empty()){ fail(line,"expected an expression"); return {}; }
        std::string r; bool quoted=false; char quote=0;
        for(size_t i=0;i<s.size();) {
            char c=s[i];
            if(quoted) {
                r+=c; i++;
                if(c=='\\' && i<s.size()) r+=s[i++];
                else if(c==quote) quoted=false;
                continue;
            }
            if(c=='"'||c=='\''){ quoted=true; quote=c; r+=c; i++; continue; }
            if(std::isalpha((unsigned char)c)||c=='_') {
                size_t j=i+1; while(j<s.size()&&(std::isalnum((unsigned char)s[j])||s[j]=='_'))j++;
                std::string w=s.substr(i,j-i);
                if(w=="and") r+="&&";
                else if(w=="or") r+="||";
                else if(w=="not") r+="!";
                else if(w=="true") r+="1";
                else if(w=="false") r+="0";
                else {
                    if(!vars.count(w)){ fail(line,"unknown variable '"+w+"'"); return {}; }
                    r+=w;
                }
                i=j; continue;
            }
            if(std::isdigit((unsigned char)c)) {
                size_t j=i+1;
                while(j<s.size()&&(std::isalnum((unsigned char)s[j])||s[j]=='.'||s[j]=='_')) j++;
                std::string number=s.substr(i,j-i);
                bool floating=number.find_first_of(".eE")!=std::string::npos;
                r+=number;
                if(!floating && integer_suffix && *integer_suffix) r+=integer_suffix;
                i=j; continue;
            }
            if(c=='.'||c==' '||c=='\t'||
               c=='+'||c=='-'||c=='*'||c=='/'||c=='%'||c=='('||c==')'||
               c=='<'||c=='>'||c=='='||c=='!'||c=='&'||c=='|' ) {
                r+=c; i++; continue;
            }
            fail(line,std::string("unsupported character in expression: '")+c+"'"); return {};
        }
        if(quoted){ fail(line,"unterminated string literal"); return {}; }
        return r;
    }
    bool block(int line) {
        if(at>=lines.size()) return fail(line,"expected a block after '('");
        while(at<lines.size()) {
            std::string s=trim(lines[at].text);
            if(s==")"){ at++; return true; }
            if(s.empty()||starts(s,"//")){ at++; continue; }
            if(!statement()) return false;
        }
        return fail(line,"unterminated block; expected ')'");
    }
    bool statement() {
        Line ln=lines[at++]; std::string s=trim(ln.text);
        if(s==")") return fail(ln.number,"unexpected ')'");
        if(s=="add (memory)") { memory_enabled=true; return true; }
        {
            std::string type,cpp_type,suffix;
            size_t type_end=0;
            if(starts(s,"long long ")) { type="long long"; cpp_type="long long"; suffix="LL"; type_end=10; }
            else {
                const char *types[]={"num","word","bool","int","i64","u64","double","float"};
                for(const char *candidate:types) {
                    std::string prefix=std::string(candidate)+" ";
                    if(starts(s,prefix)) { type=candidate; type_end=prefix.size(); break; }
                }
                if(type=="num") cpp_type="double";
                else if(type=="word") cpp_type="std::string";
                else if(type=="bool") cpp_type="bool";
                else if(type=="int") cpp_type="std::int32_t";
                else if(type=="i64") { cpp_type="std::int64_t"; suffix="LL"; }
                else if(type=="u64") { cpp_type="std::uint64_t"; suffix="ULL"; }
                else if(type=="double") cpp_type="double";
                else if(type=="float") { cpp_type="float"; suffix="F"; }
            }
            if(!type.empty()) {
                if((type=="int"||type=="i64"||type=="u64"||type=="long long"||type=="double"||type=="float")&&!memory_enabled)
                    return fail(ln.number,"type '"+type+"' requires add (memory) before its declaration");
                size_t eq=s.find('=',type_end);
                std::string name=trim(s.substr(type_end,eq==std::string::npos?std::string::npos:eq-type_end));
                if(!ident(name)) return fail(ln.number,"invalid variable name");
                if(vars.count(name)) return fail(ln.number,"duplicate variable '"+name+"'");
                if(type=="word"||type=="bool") return fail(ln.number,"this declaration type is not yet supported by native AOT");
                vars[name]=cpp_type;
                std::string value=eq==std::string::npos?"0":expr(s.substr(eq+1),ln.number,suffix.c_str());
                if(!error.empty()) return false;
                emit(cpp_type+" "+name+" = "+value+";");
                return true;
            }
        }
        if(starts(s,"say ")) {
            std::string v=trim(s.substr(4));
            if(v.size()>=2&&(v[0]=='"'||v[0]=='\'')&&v.back()==v[0]) {
                std::string raw=v.substr(1,v.size()-2),escaped;
                for(char c:raw){ if(c=='\\'||c=='"')escaped+='\\'; if(c=='\n')escaped+="\\n"; else escaped+=c; }
                emit("trg_say_word(\""+escaped+"\");");
            } else {
                std::string e=expr(v,ln.number); if(!error.empty())return false;
                emit("trg_say_num((double)("+e+"));");
            }
            return true;
        }
        if(starts(s,"if ")||starts(s,"while ")||starts(s,"loop ")) {
            bool is_if=starts(s,"if ");
            size_t p=s.find('(');
            if(p==std::string::npos) return fail(ln.number,"control statement requires '('");
            size_t start=is_if?3:(starts(s,"while ")?6:5);
            std::string cond=expr(s.substr(start,p-start),ln.number);
            if(!error.empty())return false;
            if(trim(s.substr(p+1)).size()) return fail(ln.number,"put block contents on following lines");
            emit(std::string(is_if?"if (":"while (")+cond+") {"); indent++;
            if(!block(ln.number))return false;
            indent--; emit("}"); return true;
        }
        if(starts(s,"else if ")) {
            size_t p=s.find('('); if(p==std::string::npos)return fail(ln.number,"else if requires '('");
            std::string cond=expr(s.substr(8,p-8),ln.number); if(!error.empty())return false;
            emit("else if ("+cond+") {"); indent++;
            if(!block(ln.number))return false;
            indent--; emit("}"); return true;
        }
        if(s=="else (") {
            emit("else {"); indent++;
            if(!block(ln.number))return false;
            indent--; emit("}"); return true;
        }
        size_t eq=s.find('=');
        if(eq!=std::string::npos) {
            std::string name=trim(s.substr(0,eq));
            if(!vars.count(name))return fail(ln.number,"assignment to undeclared variable '"+name+"'");
            const std::string &type=vars[name];
            const char *suffix=(type=="std::uint64_t")?"ULL":((type=="std::int64_t"||type=="long long")?"LL":(type=="float"?"F":""));
            std::string value=expr(s.substr(eq+1),ln.number,suffix); if(!error.empty())return false;
            emit(name+" = "+value+";"); return true;
        }
        return fail(ln.number,"statement is outside the native AOT subset: "+s);
    }
    bool compile(const std::string& input,const std::string& output) {
        std::ifstream f(input); if(!f)return fail(1,"cannot open input file");
        std::string line; int n=0;
        while(std::getline(f,line)){ ++n; lines.push_back({line,n}); }
        out<<"#include <cstdio>\n#include <cmath>\n#ifdef __ANDROID__\n#include <android/log.h>\n#endif\n";
        out<<"static void __attribute__((unused)) trg_say_num(double v){\n#ifdef __ANDROID__\n __android_log_print(ANDROID_LOG_INFO, \"TRG\", \"%.15g\", v);\n#else\n std::printf(\"%.15g\\n\",v);\n#endif\n}\n";
        out<<"static void __attribute__((unused)) trg_say_word(const char *v){\n#ifdef __ANDROID__\n __android_log_print(ANDROID_LOG_INFO, \"TRG\", \"%s\", v);\n#else\n std::puts(v);\n#endif\n}\n";
        out<<"extern \"C\" __attribute__((visibility(\"default\"))) int trg_app_main() {\n";
        while(at<lines.size()) {
            std::string s=trim(lines[at].text);
            if(s.empty()||starts(s,"//")){at++;continue;}
            if(!statement()) { std::cerr<<error<<"\n"; return false; }
        }
        out<<"    return 0;\n}\n";
        std::ofstream o(output); if(!o)return fail(1,"cannot create generated C++ file");
        o<<out.str(); if(!o)return fail(1,"failed writing generated C++ file");
        return true;
    }
};
int main(int argc,char**argv){
    if(argc!=3){std::cerr<<"Usage: trg-aot <input.trg> <output.cpp>\n";return 2;}
    Aot c; if(!c.compile(argv[1],argv[2]))return 1;
    std::cout<<"Native AOT C++ generated: "<<argv[2]<<"\n"; return 0;
}
