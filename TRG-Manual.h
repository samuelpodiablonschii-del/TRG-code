#ifndef TRG_MANUAL_H
#define TRG_MANUAL_H

// Portable assembly-style virtual machine for TRG's manual library.
// This is a bounded virtual CPU, not unrestricted host-process inline assembly.
#include <array>
#include <cstdint>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace trg::manual {
struct Flags { bool zero=false,negative=false,carry=false,overflow=false; };

class Machine {
public:
    static constexpr std::size_t RegisterCount=16;
    static constexpr std::size_t MemorySize=1024u*1024u;
    static constexpr std::size_t MaxStack=4096;
private:
    std::array<std::uint64_t,RegisterCount> r_{};
    std::vector<std::uint8_t> memory_=std::vector<std::uint8_t>(MemorySize,0);
    std::vector<std::uint64_t> stack_;
    Flags flags_{};
    std::uint64_t pc_=0;
    bool halted_=false;
    static std::string lower(std::string s){for(char&c:s)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s;}
    static std::uint64_t parseNumber(const std::string& s){
        std::size_t used=0; auto v=std::stoull(s,&used,0);
        if(used!=s.size())throw std::runtime_error("invalid immediate: "+s); return v;
    }
    static std::uint64_t signedValue(std::uint64_t v){return v;}
    std::size_t reg(const std::string& name) const {
        if(name.size()<2||name[0]!='r')throw std::runtime_error("expected register r0-r15: "+name);
        std::size_t used=0;auto n=std::stoul(name.substr(1),&used);
        if(used!=name.size()-1||n>=RegisterCount)throw std::runtime_error("register out of range: "+name);
        return n;
    }
    std::uint64_t operand(const std::string& s) const {return s.size()>1&&s[0]=='r'?r_[reg(s)]:parseNumber(s);}
    void setResult(std::size_t d,std::uint64_t v){r_[d]=v;flags_.zero=(v==0);flags_.negative=(v>>63)!=0;}
    void checkMemory(std::uint64_t address,std::size_t width) const {
        if(address>memory_.size()||width>memory_.size()-static_cast<std::size_t>(address))
            throw std::runtime_error("manual memory access is outside the 1 MiB virtual memory");
    }
    bool condition(const std::string& op) const {
        if(op=="jmp")return true;
        if(op=="je"||op=="jz")return flags_.zero;
        if(op=="jne"||op=="jnz")return !flags_.zero;
        if(op=="jc")return flags_.carry;
        if(op=="jnc")return !flags_.carry;
        if(op=="jl")return flags_.negative!=flags_.overflow;
        if(op=="jge")return flags_.negative==flags_.overflow;
        if(op=="jg")return !flags_.zero&&flags_.negative==flags_.overflow;
        if(op=="jle")return flags_.zero||flags_.negative!=flags_.overflow;
        return false;
    }
public:
    std::uint64_t get(std::size_t n) const {if(n>=RegisterCount)throw std::out_of_range("register index");return r_[n];}
    void set(std::size_t n,std::uint64_t v){if(n>=RegisterCount)throw std::out_of_range("register index");r_[n]=v;}
    const Flags& flags() const noexcept{return flags_;}
    std::uint64_t programCounter() const noexcept{return pc_;}
    bool halted() const noexcept{return halted_;}
    void reset(){r_.fill(0);std::fill(memory_.begin(),memory_.end(),0);stack_.clear();flags_={};pc_=0;halted_=false;}
    void mov(const std::string& dst,const std::string& src){setResult(reg(dst),operand(src));}
    void add(const std::string& dst,const std::string& src){
        const auto d=reg(dst);const std::uint64_t a=r_[d],b=operand(src),v=a+b;flags_.carry=v<a;
        flags_.overflow=((~(a^b)&(a^v))>>63)!=0;setResult(d,v);flags_.carry=(v<a);
    }
    void sub(const std::string& dst,const std::string& src){
        const auto d=reg(dst);const std::uint64_t a=r_[d],b=operand(src),v=a-b;flags_.carry=a>=b;
        flags_.overflow=(((a^b)&(a^v))>>63)!=0;setResult(d,v);flags_.carry=(a>=b);
    }
    void mul(const std::string& dst,const std::string& src){const auto d=reg(dst);setResult(d,r_[d]*operand(src));}
    void div(const std::string& dst,const std::string& src){const auto d=reg(dst);const auto v=operand(src);if(!v)throw std::runtime_error("manual division by zero");setResult(d,r_[d]/v);}
    void bitAnd(const std::string& dst,const std::string& src){auto d=reg(dst);setResult(d,r_[d]&operand(src));}
    void bitOr(const std::string& dst,const std::string& src){auto d=reg(dst);setResult(d,r_[d]|operand(src));}
    void bitXor(const std::string& dst,const std::string& src){auto d=reg(dst);setResult(d,r_[d]^operand(src));}
    void shiftLeft(const std::string& dst,const std::string& src){const auto d=reg(dst);const auto n=operand(src);if(n>=64){setResult(d,0);flags_.carry=false;}else{flags_.carry=n?((r_[d]>>(64-n))&1)!=0:false;setResult(d,r_[d]<<n);}}
    void shiftRight(const std::string& dst,const std::string& src){const auto d=reg(dst);const auto n=operand(src);if(n>=64){setResult(d,0);flags_.carry=false;}else{flags_.carry=n?((r_[d]>>(n-1))&1)!=0:false;setResult(d,r_[d]>>n);}}
    void compare(const std::string& a,const std::string& b){auto x=operand(a),y=operand(b),v=x-y;flags_.zero=x==y;flags_.negative=(v>>63)!=0;flags_.carry=x>=y;flags_.overflow=(((x^y)&(x^v))>>63)!=0;}
    void push(const std::string& src){if(stack_.size()>=MaxStack)throw std::runtime_error("manual stack limit exceeded");stack_.push_back(operand(src));}
    void pop(const std::string& dst){if(stack_.empty())throw std::runtime_error("manual stack underflow");setResult(reg(dst),stack_.back());stack_.pop_back();}
    std::uint64_t load(std::uint64_t address,std::size_t width){
        if(width!=1&&width!=2&&width!=4&&width!=8)throw std::runtime_error("load width must be 8, 16, 32, or 64 bits");
        checkMemory(address,width);std::uint64_t v=0;std::memcpy(&v,memory_.data()+address,width);return v;
    }
    void store(std::uint64_t address,std::uint64_t value,std::size_t width){
        if(width!=1&&width!=2&&width!=4&&width!=8)throw std::runtime_error("store width must be 8, 16, 32, or 64 bits");
        checkMemory(address,width);std::memcpy(memory_.data()+address,&value,width);
    }

    // Assemble and execute a deliberately small, architecture-neutral instruction set.
    // Syntax: one instruction per line; labels end in ':'; commas are optional.
    // Instructions: mov/add/sub/mul/div/and/or/xor/shl/shr/cmp, push/pop,
    // load8/16/32/64, store8/16/32/64, jmp/je/jne/jg/jge/jl/jle/jc/jnc, halt.
    void run(const std::string& source,std::uint64_t instructionLimit=1000000){
        struct Ins{std::string op,a,b;std::size_t line=0;};
        std::vector<Ins> code;std::unordered_map<std::string,std::size_t> labels;
        std::istringstream input(source);std::string line;std::size_t lineNo=0;
        while(std::getline(input,line)){++lineNo;auto comment=line.find(';');if(comment!=std::string::npos)line.erase(comment);
            for(char&c:line)if(c==',')c=' ';std::istringstream words(line);std::string first;if(!(words>>first))continue;
            if(first.back()==':'){first.pop_back();if(first.empty()||labels.count(first))throw std::runtime_error("duplicate/empty label at line "+std::to_string(lineNo));labels[first]=code.size();continue;}
            Ins in;in.op=lower(first);in.line=lineNo;words>>in.a>>in.b;std::string extra;if(words>>extra)throw std::runtime_error("too many operands at line "+std::to_string(lineNo));code.push_back(std::move(in));
        }
        pc_=0;halted_=false;std::uint64_t steps=0;
        while(pc_<code.size()&&!halted_){
            if(++steps>instructionLimit)throw std::runtime_error("manual instruction limit exceeded");
            const auto in=code[static_cast<std::size_t>(pc_++)];
            try{
                if(in.op=="halt"){halted_=true;continue;}
                if(in.op=="mov")mov(in.a,in.b);
                else if(in.op=="add")add(in.a,in.b);else if(in.op=="sub")sub(in.a,in.b);
                else if(in.op=="mul")mul(in.a,in.b);else if(in.op=="div")div(in.a,in.b);
                else if(in.op=="and")bitAnd(in.a,in.b);else if(in.op=="or")bitOr(in.a,in.b);
                else if(in.op=="xor")bitXor(in.a,in.b);else if(in.op=="shl")shiftLeft(in.a,in.b);else if(in.op=="shr")shiftRight(in.a,in.b);
                else if(in.op=="cmp")compare(in.a,in.b);
                else if(in.op=="push")push(in.a);else if(in.op=="pop")pop(in.a);
                else if(in.op=="load8"||in.op=="load16"||in.op=="load32"||in.op=="load64"){auto w=static_cast<std::size_t>(std::stoul(in.op.substr(4))/8);setResult(reg(in.a),load(operand(in.b),w));}
                else if(in.op=="store8"||in.op=="store16"||in.op=="store32"||in.op=="store64"){auto w=static_cast<std::size_t>(std::stoul(in.op.substr(5))/8);store(operand(in.a),operand(in.b),w);}
                else if(in.op=="jmp"||in.op=="je"||in.op=="jz"||in.op=="jne"||in.op=="jnz"||in.op=="jg"||in.op=="jge"||in.op=="jl"||in.op=="jle"||in.op=="jc"||in.op=="jnc"){
                    if(condition(in.op)){auto target=labels.find(in.a);if(target==labels.end())throw std::runtime_error("unknown label: "+in.a);pc_=target->second;}
                }else throw std::runtime_error("unknown instruction: "+in.op);
            }catch(const std::exception& e){throw std::runtime_error("manual line "+std::to_string(in.line)+": "+e.what());}
        }
    }
};
} // namespace trg::manual
#endif
