#include <cctype>
// TRG Native Compiler: emits a standalone x86-64 Linux ELF executable directly.
// This backend deliberately accepts only compile-time constant programs. It does
// not invoke a C/C++ compiler, assembler, linker, VM, or interpreter for output.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace {
using Value = std::variant<double, std::string>;
struct Line { std::string text; int number; };

std::string trim(const std::string& s) {
    const auto a=s.find_first_not_of(" \t\r");
    if(a==std::string::npos) return {};
    return s.substr(a,s.find_last_not_of(" \t\r")-a+1);
}
bool starts(const std::string& s,const std::string& p) {
    return s.size()>=p.size() && s.compare(0,p.size(),p)==0;
}
std::string numberText(double v) {
    if(!std::isfinite(v)) throw std::runtime_error("non-finite numeric result");
    if(v==0) v=0;
    std::ostringstream o;
    o<<std::setprecision(15)<<std::defaultfloat<<v;
    return o.str();
}

std::string decodeQuoted(const std::string& token) {
    if(token.size()<2 || (token.front()!='"' && token.front()!='\\'') ||
       token.back()!=token.front())
        throw std::runtime_error("expected a quoted text value");
    std::string out;
    for(size_t i=1;i+1<token.size();++i) {
        char c=token[i];
        if(c!='\\\\') { out.push_back(c); continue; }
        if(++i+1>=token.size()) throw std::runtime_error("incomplete escape sequence");
        switch(token[i]) {
            case 'n': out.push_back('\\n'); break;
            case 'r': out.push_back('\\r'); break;
            case 't': out.push_back('\\t'); break;
            case '0': out.push_back('\\0'); break;
            case '\\\\': out.push_back('\\\\'); break;
            case '"': out.push_back('"'); break;
            case '\\'': out.push_back('\\''); break;
            default: throw std::runtime_error(std::string("unsupported escape sequence: \\\\")+token[i]);
        }
    }
    return out;
}

class Expr {
    const std::string& s; size_t p=0; const std::map<std::string,Value>& vars;
    void ws(){while(p<s.size()&&(s[p]==' '||s[p]=='\t'))++p;}
    bool take(char c){ws();if(p<s.size()&&s[p]==c){++p;return true;}return false;}
    double primary(){
        ws();
        if(take('(')){double v=add();if(!take(')'))throw std::runtime_error("missing ')' in expression");return v;}
        if(take('-'))return -primary();
        if(p<s.size()&&(std::isdigit((unsigned char)s[p])||s[p]=='.')){
            size_t q=p; while(p<s.size()&&(std::isdigit((unsigned char)s[p])||s[p]=='.'||s[p]=='e'||s[p]=='E'||((s[p]=='+'||s[p]=='-')&&p>q&&(s[p-1]=='e'||s[p-1]=='E'))))++p;
            try{return std::stod(s.substr(q,p-q));}catch(...){throw std::runtime_error("invalid number");}
        }
        if(p<s.size()&&(std::isalpha((unsigned char)s[p])||s[p]=='_')){
            size_t q=p++;while(p<s.size()&&(std::isalnum((unsigned char)s[p])||s[p]=='_'))++p;
            const std::string name=s.substr(q,p-q);
            if(name=="sqrt"&&take('(')){double v=add();if(!take(')'))throw std::runtime_error("missing ')' after sqrt");if(v<0)throw std::runtime_error("square root of a negative number");return std::sqrt(v);}
            auto it=vars.find(name); if(it==vars.end())throw std::runtime_error("unknown variable '"+name+"'");
            if(!std::holds_alternative<double>(it->second))throw std::runtime_error("text variable used as a number");
            return std::get<double>(it->second);
        }
        throw std::runtime_error("expected a number, variable, or '('");
    }
    double power(){double v=primary();if(take('^'))v=std::pow(v,power());return v;}
    double mul(){double v=power();for(;;){if(take('*'))v*=power();else if(take('/')){double r=power();if(r==0)throw std::runtime_error("division by zero");v/=r;}else if(take('%')){double r=power();if(r==0)throw std::runtime_error("remainder by zero");v=std::fmod(v,r);}else return v;}}
    double add(){double v=mul();for(;;){if(take('+'))v+=mul();else if(take('-'))v-=mul();else return v;}}
public:
    Expr(const std::string& x,const std::map<std::string,Value>& v):s(x),vars(v){}
    double run(){double v=add();ws();if(p<s.size()&&(s[p]=='p'||s[p]=='P'||s[p]=='r'||s[p]=='R')){const char mode=static_cast<char>(std::tolower(static_cast<unsigned char>(s[p++])));ws();size_t used=0;double step=0;try{step=std::stod(s.substr(p),&used);}catch(...){throw std::runtime_error("precision suffix requires a positive decimal step, e.g. p0.01");}if(!used||step<=0||!std::isfinite(step))throw std::runtime_error("precision suffix requires a positive decimal step, e.g. p0.01");p+=used;double ratio=v/step;ratio=std::nextafter(ratio,ratio>=0?std::numeric_limits<double>::infinity():-std::numeric_limits<double>::infinity());v=(mode=='p'?std::trunc(ratio):std::round(ratio))*step;ws();}if(p!=s.size())throw std::runtime_error("unsupported token in expression");if(!std::isfinite(v))throw std::runtime_error("non-finite numeric result");return v;}
};

void put16(std::vector<uint8_t>& b,size_t p,uint16_t v){b[p]=uint8_t(v);b[p+1]=uint8_t(v>>8);}
void put32(std::vector<uint8_t>& b,size_t p,uint32_t v){for(int i=0;i<4;i++)b[p+i]=uint8_t(v>>(i*8));}
void put64(std::vector<uint8_t>& b,size_t p,uint64_t v){for(int i=0;i<8;i++)b[p+i]=uint8_t(v>>(i*8));}
void imm32(std::vector<uint8_t>& c,uint32_t v){for(int i=0;i<4;i++)c.push_back(uint8_t(v>>(i*8)));}

enum class OptLevel { O0, O1, O2, O3 };

struct OptimizationConfig {
    bool constantFolding = true;
    bool deadCodeElimination = true;
    bool functionInlining = true;
    bool loopOptimizations = true;
};

OptimizationConfig optimizationConfig(OptLevel level) {
    switch (level) {
        case OptLevel::O0: return {false, false, false, false};
        case OptLevel::O1: return {true, true, false, false};
        case OptLevel::O2: return {true, true, true, true};
        case OptLevel::O3: return {true, true, true, true};
    }
    return {true, true, true, true};
}

class Compiler {
    std::map<std::string,Value> vars;
    OptimizationConfig optimizations;
    std::vector<std::string> output;

    static std::set<std::string> identifiers(const std::string& text) {
        std::set<std::string> found;
        bool quoted=false; char quote=0; bool escaped=false;
        for(size_t i=0;i<text.size();) {
            const char c=text[i];
            if(quoted) {
                if(escaped) escaped=false;
                else if(c=='\\') escaped=true;
                else if(c==quote) quoted=false;
                ++i; continue;
            }
            if(c=='"'||c=='\'') { quoted=true; quote=c; ++i; continue; }
            if(std::isalpha((unsigned char)c)||c=='_') {
                size_t j=i+1;
                while(j<text.size()&&(std::isalnum((unsigned char)text[j])||text[j]=='_')) ++j;
                const std::string id=text.substr(i,j-i);
                if(id!="num"&&id!="word"&&id!="say"&&id!="sqrt") found.insert(id);
                i=j; continue;
            }
            ++i;
        }
        return found;
    }

    std::vector<Line> eliminateDeadAssignments(const std::vector<Line>& source) const {
        std::set<std::string> live;
        std::vector<bool> keep(source.size(),true);
        for(size_t n=source.size();n>0;--n) {
            const std::string s=trim(source[n-1].text);
            if(s.empty()||starts(s,"//")) continue;
            if(starts(s,"say ")) {
                auto refs=identifiers(s.substr(4));
                live.insert(refs.begin(),refs.end());
                continue;
            }
            if(starts(s,"num ")||starts(s,"word ")) {
                const size_t sp=s.find(' '),eq=s.find('=');
                const std::string name=trim(s.substr(sp+1,eq==std::string::npos?std::string::npos:eq-sp-1));
                if(!live.count(name)) { keep[n-1]=false; continue; }
                live.erase(name);
                if(eq!=std::string::npos) {
                    auto refs=identifiers(s.substr(eq+1));
                    live.insert(refs.begin(),refs.end());
                }
                continue;
            }
            const size_t eq=s.find('=');
            if(eq!=std::string::npos) {
                const std::string name=trim(s.substr(0,eq));
                if(name.find_first_of(" +-*/%!<>")==std::string::npos &&
                   !name.empty()&&(std::isalpha((unsigned char)name[0])||name[0]=='_')) {
                    if(!live.count(name)) { keep[n-1]=false; continue; }
                    live.erase(name);
                    auto refs=identifiers(s.substr(eq+1));
                    live.insert(refs.begin(),refs.end());
                }
            }
        }
        std::vector<Line> result;
        result.reserve(source.size());
        for(size_t i=0;i<source.size();++i) if(keep[i]) result.push_back(source[i]);
        return result;
    }
    void statement(const Line& ln) {
        std::string s=trim(ln.text); if(s.empty()||starts(s,"//"))return;
        if(starts(s,"num ")||starts(s,"word ")) {
            size_t sp=s.find(' '),eq=s.find('=');
            std::string name=trim(s.substr(sp+1,eq==std::string::npos?std::string::npos:eq-sp-1));
            if(name.empty()||!(std::isalpha((unsigned char)name[0])||name[0]=='_'))throw std::runtime_error("line "+std::to_string(ln.number)+": invalid variable name");
            for(char c:name)if(!(std::isalnum((unsigned char)c)||c=='_'))throw std::runtime_error("line "+std::to_string(ln.number)+": invalid variable name");
            if(vars.count(name))throw std::runtime_error("line "+std::to_string(ln.number)+": duplicate variable '"+name+"'");
            std::string rhs=eq==std::string::npos?"0":trim(s.substr(eq+1));
            if(starts(s,"word ")) {
                if(rhs.size()<2||(rhs.front()!='"'&&rhs.front()!='\'')||rhs.back()!=rhs.front())throw std::runtime_error("line "+std::to_string(ln.number)+": native word initializer must be quoted");
                vars[name]=decodeQuoted(rhs);
            } else vars[name]=Expr(rhs,vars).run();
            return;
        }
        if(starts(s,"say ")) {
            std::string v=trim(s.substr(4));
            if(v.size()>=2&&(v.front()=='"'||v.front()=='\'')&&v.back()==v.front()) output.push_back(decodeQuoted(v));
            else {
                auto it=vars.find(v);
                if(it!=vars.end()&&std::holds_alternative<std::string>(it->second)) output.push_back(std::get<std::string>(it->second));
                else output.push_back(numberText(Expr(v,vars).run()));
            }
            return;
        }
        size_t eq=s.find('=');
        if(eq!=std::string::npos) {
            std::string name=trim(s.substr(0,eq));
            auto it=vars.find(name); if(it==vars.end())throw std::runtime_error("line "+std::to_string(ln.number)+": assignment to undeclared variable '"+name+"'");
            std::string rhs=trim(s.substr(eq+1));
            if(std::holds_alternative<std::string>(it->second)) {
                if(rhs.size()<2||(rhs.front()!='"'&&rhs.front()!='\'')||rhs.back()!=rhs.front())throw std::runtime_error("line "+std::to_string(ln.number)+": text assignment must be quoted");
                it->second=decodeQuoted(rhs);
            } else it->second=Expr(rhs,vars).run();
            return;
        }
        throw std::runtime_error("line "+std::to_string(ln.number)+": unsupported native statement: "+s);
    }
public:
    explicit Compiler(OptimizationConfig config) : optimizations(config) {}
    bool compile(const std::string& input,const std::string& outputPath,bool arm64) {
        std::ifstream in(input); if(!in)throw std::runtime_error("cannot open input file");
        std::string line; int n=0; std::vector<Line> lines;
        while(std::getline(in,line)) lines.push_back({line,++n});
        if(optimizations.deadCodeElimination) lines=eliminateDeadAssignments(lines);
        // Constant folding is performed by Expr during compilation. The current
        // native frontend has no function or loop syntax, so those two passes
        // have no eligible IR nodes and unsupported constructs remain diagnostics.
        for(const auto& item:lines) statement(item);
        (void)optimizations.constantFolding;
        (void)optimizations.functionInlining;
        (void)optimizations.loopOptimizations;
        std::vector<uint8_t> code;
        std::vector<std::string> data=output;
        if (arm64) {
            // AArch64 Linux/Android syscall ABI: write=64, exit=93.
            auto word = [&](uint32_t v) { for (int n=0;n<4;++n) code.push_back(uint8_t(v>>(n*8))); };
            std::vector<size_t> adrPositions;
            for (const auto& msg : data) {
                word(0xD2800808u); word(0xD2800020u);
                adrPositions.push_back(code.size()); word(0x10000001u);
                if (msg.size()+1 > 65535) throw std::runtime_error("Android ARM64 say text exceeds 65535 bytes");
                word(0x52800002u | (uint32_t(msg.size()+1)<<5)); word(0xD4000001u);
            }
            word(0xD2800BA8u); word(0xD2800000u); word(0xD4000001u);
            const uint64_t base=0x400000, codeOff=0x1000;
            const uint64_t dataOff=(codeOff+code.size()+15)&~uint64_t(15);
            uint64_t total=dataOff; for(const auto& x:data) total+=x.size()+1;
            uint64_t dp=dataOff;
            for(size_t n=0;n<adrPositions.size();++n) {
                const int64_t delta=int64_t(dp)-int64_t(codeOff+adrPositions[n]);
                if(delta < -(1<<20) || delta >= (1<<20)) throw std::runtime_error("ARM64 ADR target is out of range");
                const uint32_t imm=uint32_t(delta)&0x1fffff;
                const uint32_t adr=0x10000001u | ((imm&3u)<<29) | (((imm>>2)&0x7ffffu)<<5);
                const size_t p=adrPositions[n]; for(int b=0;b<4;++b) code[p+b]=uint8_t(adr>>(b*8));
                dp+=data[n].size()+1;
            }
            std::vector<uint8_t> file(size_t(total),0);
            file[0]=0x7f;file[1]='E';file[2]='L';file[3]='F';file[4]=2;file[5]=1;file[6]=1;
            put16(file,16,2);put16(file,18,183);put32(file,20,1);put64(file,24,base+codeOff);
            put64(file,32,64);put16(file,52,64);put16(file,54,56);put16(file,56,1);
            put32(file,64,1);put32(file,68,5);put64(file,72,0);put64(file,80,base);
            put64(file,88,base);put64(file,96,total);put64(file,104,total);put64(file,112,0x1000);
            std::copy(code.begin(),code.end(),file.begin()+codeOff);
            size_t pos=size_t(dataOff);for(const auto& msg:data){std::copy(msg.begin(),msg.end(),file.begin()+pos);pos+=msg.size();file[pos++]='\n';}
            std::ofstream out(outputPath,std::ios::binary);if(!out)throw std::runtime_error("cannot create output file");
            out.write(reinterpret_cast<const char*>(file.data()),std::streamsize(file.size()));if(!out)throw std::runtime_error("failed writing ARM64 ELF output");
            return true;
        }
        // Linux x86-64 write(1, message, length) syscall for every say.
        size_t dataOffset=0;
        for(const auto& msg:data) {
            code.insert(code.end(),{0xb8,1,0,0,0,0xbf,1,0,0,0,0x48,0x8d,0x35});
            size_t dispAt=code.size(); imm32(code,0);
            code.push_back(0xba);imm32(code,(uint32_t)(msg.size()+1));code.insert(code.end(),{0x0f,0x05});
            (void)dispAt;(void)dataOffset;
        }
        code.insert(code.end(),{0xb8,60,0,0,0,0x31,0xff,0x0f,0x05});
        const uint64_t base=0x400000, codeOff=0x1000;
        uint64_t dataOff=(codeOff+code.size()+15)&~uint64_t(15);
        uint64_t total=dataOff;for(const auto& x:data)total+=x.size()+1;
        size_t ci=0;uint64_t dp=dataOff;
        for(const auto& msg:data) {
            // lea rsi,[rip+disp32], RIP points just after the displacement.
            int64_t rel=(int64_t)(dp-(codeOff+ci+17));
            if(rel<INT32_MIN||rel>INT32_MAX)throw std::runtime_error("output section too large");
            put32(code,ci+13,(uint32_t)(int32_t)rel);
            ci+=24;dp+=msg.size()+1;
        }
        std::vector<uint8_t> file((size_t)total,0);
        // ELF64 little-endian executable, one identity-mapped PT_LOAD segment.
        file[0]=0x7f;file[1]='E';file[2]='L';file[3]='F';file[4]=2;file[5]=1;file[6]=1;
        put16(file,16,2);put16(file,18,62);put32(file,20,1);put64(file,24,base+codeOff);
        put64(file,32,64);put16(file,52,64);put16(file,54,56);put16(file,56,1);
        put32(file,64,1);put32(file,68,5);put64(file,72,0);put64(file,80,base);
        put64(file,88,base);put64(file,96,total);put64(file,104,total);put64(file,112,0x1000);
        std::copy(code.begin(),code.end(),file.begin()+codeOff);
        size_t pos=(size_t)dataOff;for(const auto& msg:data){std::copy(msg.begin(),msg.end(),file.begin()+pos);pos+=msg.size();file[pos++]= '\n';}
        std::ofstream out(outputPath,std::ios::binary);if(!out)throw std::runtime_error("cannot create output file");
        out.write((const char*)file.data(),(std::streamsize)file.size());if(!out)throw std::runtime_error("failed writing ELF output");
        return true;
    }
};
}
int main(int argc,char** argv) {
    bool arm64=false; int first=1; OptLevel level=OptLevel::O2;
    auto usage=[] { std::cerr << "Usage: trg-native [-O0|-O1|-O2|-O3] [--target x86_64-linux|arm64-android] <input.trg> <output.elf>\\n"; };
    while(first<argc) {
        const std::string arg=argv[first];
        if(arg=="-O0"||arg=="-O1"||arg=="-O2"||arg=="-O3") {
            level=arg=="-O0"?OptLevel::O0:arg=="-O1"?OptLevel::O1:arg=="-O2"?OptLevel::O2:OptLevel::O3;
            ++first;
        } else if(arg=="--target") {
            if(first+1>=argc){usage();return 2;}
            const std::string target=argv[first+1];
            if(target=="arm64-android") arm64=true;
            else if(target=="x86_64-linux") arm64=false;
            else {std::cerr<<"Unsupported target: "<<target<<"\\n";return 2;}
            first+=2;
        } else break;
    }
    if(argc-first!=2){usage();return 2;}
    try {
        Compiler c(optimizationConfig(level));
        c.compile(argv[first],argv[first+1],arm64);
        const char* opt=level==OptLevel::O0?"-O0":level==OptLevel::O1?"-O1":level==OptLevel::O2?"-O2":"-O3";
        std::cout<<(arm64?"Native Android ARM64 ELF generated: ":"Native x86-64 ELF generated: ")<<argv[first+1]<<" ("<<opt<<")\\n";
        return 0;
    } catch(const std::exception& e){std::cerr<<"TRG native compiler: "<<e.what()<<"\\n";return 1;}
}
