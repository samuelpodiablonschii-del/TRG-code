#include <cctype>
#include <cstring>
#include "TRG-VM.h"
// TRG Virtual Machine - portable bytecode compiler and runtime.
// C++17, standard-library only. Bytecode is architecture-neutral and little-endian.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <limits>
#include <mutex>
#include <string>
#include <variant>
#include <vector>

namespace trgvm {
using Value = std::variant<double, bool, std::string>;
using InputCallback = int (*)(const char*, char*, std::size_t, void*);
static InputCallback inputCallback = nullptr;
static void* inputContext = nullptr;
using OutputCallback = void (*)(const char*, std::size_t, void*);
static OutputCallback outputCallback = nullptr;
static void* outputContext = nullptr;
static std::mutex inputCallbackMutex;
enum class Op : std::uint8_t { PushNumber=1, PushString, PushBool, Load, Store, DeclareWord, DeclareNum, DeclareVar, Add, Sub, Mul, Div, Mod, Neg, Not, Eq, Ne, Lt, Le, Gt, Ge, And, Or, Say, Pop, Jump, JumpFalse, Halt, Ask, Pow, Sqrt, JumpFalseKeep, JumpTrueKeep, DeclareToggle, DeclareColor };
struct Instruction { Op op{}; std::uint32_t line=0; std::string text; double number=0; std::uint32_t slot=0; std::uint32_t jumpTarget=0; };
struct Program { std::vector<Instruction> code; std::uint32_t slotCount=0; };
struct Token { enum Kind { End, Newline, Identifier, Number, String, Symbol } kind=End; std::string text; std::uint32_t line=1; double number=0; };
static std::string lower(std::string s){for(char&c:s)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s;}
static std::string valueText(const Value&v){if(auto p=std::get_if<std::string>(&v))return *p;if(auto p=std::get_if<bool>(&v))return *p?"true":"false";std::ostringstream o;o<<std::setprecision(15)<<std::get<double>(v);return o.str();}
static double number(const Value&v){double d=0;if(auto p=std::get_if<double>(&v))d=*p;else if(auto p=std::get_if<bool>(&v))d=*p?1.0:0.0;else{const std::string text=std::get<std::string>(v);char*e=nullptr;d=std::strtod(text.c_str(),&e);if(!e||e==text.c_str()||*e)throw std::runtime_error("value is not numeric: "+valueText(v));}if(!std::isfinite(d))throw std::runtime_error("numeric value must be finite: "+valueText(v));return d;}
static bool truth(const Value&v){if(auto p=std::get_if<bool>(&v))return *p;if(auto p=std::get_if<double>(&v))return *p!=0;if(auto p=std::get_if<std::string>(&v))return !p->empty()&&*p!="false"&&*p!="0";return false;}
static double finiteResult(double value,const char* operation){if(!std::isfinite(value))throw std::runtime_error(std::string(operation)+" produced a non-finite number");return value;}

class Lexer {
 std::string src; std::size_t p=0; std::uint32_t line=1;
public: explicit Lexer(std::string s):src(std::move(s)){}
 Token next(){while(p<src.size()){
  char c=src[p]; if(c==' '||c=='\t'||c=='\r'){++p;continue;} if(c=='\n'){++p;return {Token::Newline,"\n",line++};}
  if(c=='/'&&p+1<src.size()&&src[p+1]=='/'){while(p<src.size()&&src[p]!='\n')++p;continue;}
  if(c=='#'){std::size_t a=p++;while(p<src.size()&&std::isxdigit(static_cast<unsigned char>(src[p])))++p;std::string color=src.substr(a,p-a);if(color.size()!=7&&color.size()!=9)throw std::runtime_error("line "+std::to_string(line)+": color must use #RRGGBB or #RRGGBBAA");return {Token::String,color,line};}
  if(c=='"'){const std::uint32_t startLine=line;++p;std::string v;bool closed=false;while(p<src.size()){char q=src[p++];if(q=='"'){closed=true;break;}if(q=='\\'&&p<src.size()){char e=src[p++];switch(e){case 'n':v+='\n';break;case 't':v+='\t';break;case 'r':v+='\r';break;default:v+=e;}}else{if(q=='\n')++line;v+=q;}}if(!closed)throw std::runtime_error("line "+std::to_string(startLine)+": unterminated string");return {Token::String,v,startLine};}
  if(std::isdigit(static_cast<unsigned char>(c))||(c=='.'&&p+1<src.size()&&std::isdigit(static_cast<unsigned char>(src[p+1])))){std::size_t a=p++;while(p<src.size()&&(std::isdigit(static_cast<unsigned char>(src[p]))||src[p]=='.'))++p;std::string n=src.substr(a,p-a);char*e=nullptr;double d=std::strtod(n.c_str(),&e);if(!e||*e)throw std::runtime_error("line "+std::to_string(line)+": invalid number");return {Token::Number,n,line,d};}
  if(std::isalpha(static_cast<unsigned char>(c))||c=='_'){std::size_t a=p++;while(p<src.size()&&(std::isalnum(static_cast<unsigned char>(src[p]))||src[p]=='_'))++p;return {Token::Identifier,src.substr(a,p-a),line};}
  ++p;std::string s(1,c);if(p<src.size()){std::string two=s+src[p];if(two=="=="||two=="!="||two=="<="||two==">="||two=="&&"||two=="||"){s=two;++p;}}
  if(std::string("()+-*/%^=<>!,&|").find(c)==std::string::npos) throw std::runtime_error("line "+std::to_string(line)+": unsupported character '"+s+"'");
  return {Token::Symbol,s,line};
 }return {Token::End,"",line};}
};

class Compiler {
 std::vector<Token> t;std::size_t p=0;Program out;std::vector<std::string> symbols;std::unordered_map<std::string,std::uint32_t> symbolSlots;std::unordered_map<std::string,std::string> symbolTypes;
 std::uint32_t slotFor(const std::string&name){auto found=symbolSlots.find(name);if(found!=symbolSlots.end())return found->second;if(symbolSlots.size()>=10000000)throw std::runtime_error("VM variable slot limit exceeded");const auto slot=static_cast<std::uint32_t>(symbolSlots.size());symbolSlots.emplace(name,slot);symbols.push_back(name);return slot;}
 void emitVariable(Op op,const Token&at,const std::string&name){emit(op,at,name);out.code.back().slot=slotFor(name);}
 struct LoopContext { std::vector<std::size_t> breaks, continues; };
 std::vector<LoopContext> loops;
 const Token& cur()const{return t[std::min(p,t.size()-1)];}
 Token take(){return t[p++];}
 bool is(const std::string&s)const{return lower(cur().text)==s;}
 bool accept(const std::string&s){if(cur().text==s||lower(cur().text)==s){++p;return true;}return false;}
 void need(const std::string&s){if(!accept(s))fail("expected '"+s+"'");}
 [[noreturn]] void fail(const std::string&m)const{throw std::runtime_error("line "+std::to_string(cur().line)+": "+m);}
 void emit(Op op,const Token&at,std::string text={},double n=0){out.code.push_back({op,at.line,std::move(text),n});}
 int precedence(bool allowSlash=true)const{if(is("or")||cur().text=="||")return 1;if(is("and")||cur().text=="&&")return 2;if(cur().text=="="||cur().text=="=="||cur().text=="!="||cur().text=="<"||cur().text=="<="||cur().text==">"||cur().text==">=")return 3;if(cur().text=="+"||cur().text=="-")return 4;if(cur().text=="*"||(allowSlash&&cur().text=="/")||cur().text=="%")return 5;if(cur().text=="^")return 6;return 0;}
 void expr(int min=1,bool allowSlash=true){Token at=cur();if(accept("!")||accept("not")){expr(6,allowSlash);emit(Op::Not,at);}
  else if(accept("-")){expr(6,allowSlash);emit(Op::Neg,at);}else if(accept("(")){expr(1,allowSlash);need(")");}
  else if(cur().kind==Token::Number){auto x=take();emit(Op::PushNumber,x,{},x.number);}else if(cur().kind==Token::String){auto x=take();emit(Op::PushString,x,x.text);}else if(is("true")||is("false")){auto x=take();emit(Op::PushBool,x,lower(x.text));}
  else if(is("sqrt")){auto x=take();need("(");expr(1,allowSlash);need(")");emit(Op::Sqrt,x);}else if(cur().kind==Token::Identifier){auto x=take();if(symbolSlots.count(x.text))emitVariable(Op::Load,x,x.text);else emit(Op::PushString,x,x.text);}else fail("expected an expression");
  while(precedence(allowSlash)>=min){Token op=take();int prec=op.text=="^"?6:(op.text=="+"||op.text=="-"?4:op.text=="*"||op.text=="/"||op.text=="%"?5:((lower(op.text)=="and"||op.text=="&&")?2:((lower(op.text)=="or"||op.text=="||")?1:3)));std::string k=lower(op.text);if(k=="&&")k="and";if(k=="||")k="or";if(k=="and"||k=="or"){const auto branch=jump(k=="and"?Op::JumpFalseKeep:Op::JumpTrueKeep,op);expr(prec+1,allowSlash);patchJump(branch,out.code.size());}else{expr(prec+(op.text=="^"?0:1),allowSlash);Op code=k=="+"?Op::Add:k=="-"?Op::Sub:k=="*"?Op::Mul:k=="/"?Op::Div:k=="%"?Op::Mod:k=="^"?Op::Pow:(k=="="||k=="==")?Op::Eq:k=="!="?Op::Ne:k=="<"?Op::Lt:k=="<="?Op::Le:k==">"?Op::Gt:k==">="?Op::Ge:Op::Or;emit(code,op);}}
 }
 void textSequence(){expr(1,false);while(cur().kind!=Token::Newline&&cur().kind!=Token::End){if(cur().text=="/")take();else if(cur().kind!=Token::Identifier&&cur().kind!=Token::String&&cur().kind!=Token::Number&&cur().text!="("&&cur().text!="-"&&cur().text!="!")fail("expected another value");Token space=cur();emit(Op::PushString,space," ");emit(Op::Add,space);expr(1,false);emit(Op::Add,space);}}
 void endLine(){if(cur().kind!=Token::Newline&&cur().kind!=Token::End)fail("unexpected token '"+cur().text+"'");if(cur().kind==Token::Newline)++p;}
 void skipLines(){while(cur().kind==Token::Newline)++p;}
 void block(){skipLines();while(cur().kind!=Token::End&&!is(")")){statement();skipLines();}need(")");}
 std::size_t jump(Op op,const Token&at){emit(op,at);return out.code.size()-1;}
  void patchJump(std::size_t instruction,std::size_t target){if(target>std::numeric_limits<std::uint32_t>::max())fail("jump target exceeds bytecode range");out.code[instruction].jumpTarget=static_cast<std::uint32_t>(target);out.code[instruction].text=std::to_string(target);}
 void ifStatement(const Token&at){expr();auto jf=jump(Op::JumpFalse,at);need("(");block();endLine();skipLines();if(accept("else")){auto done=jump(Op::Jump,at);patchJump(jf,out.code.size());if(accept("if")){Token nested=t[p-1];ifStatement(nested);}else{need("(");block();endLine();}patchJump(done,out.code.size());}else patchJump(jf,out.code.size());}
 void statement(){Token at=cur();if(cur().kind==Token::End)return;if(accept("(")){block();return;}if(accept(")"))fail("unexpected closing block");
  if(is("word")||is("num")||is("var")||is("toggle")||is("color")){std::string type=lower(take().text);if(cur().kind!=Token::Identifier)fail("expected variable name");Token name=take();slotFor(name.text);if(accept("=")){if(type=="word"||type=="var"||type=="color")textSequence();else expr();}else if(type=="word"||type=="var"){Token empty{Token::String,"",name.line};emit(Op::PushString,empty,"");}else if(type=="toggle"){emit(Op::PushBool,name,"false");}else if(type=="color"){emit(Op::PushString,name,"#FFFFFFFF");}else{emit(Op::PushNumber,name,{},0);}Op declaration=type=="word"?Op::DeclareWord:type=="num"?Op::DeclareNum:type=="toggle"?Op::DeclareToggle:type=="color"?Op::DeclareColor:Op::DeclareVar;symbolTypes[name.text]=type;emitVariable(declaration,name,name.text);endLine();return;}
  if(accept("say")){if(cur().kind==Token::Newline||cur().kind==Token::End)fail("say needs a value");textSequence();emit(Op::Say,at);endLine();return;}\n  if(cur().kind==Token::Identifier&&p+1<t.size()&&t[p+1].text=="="&&symbolSlots.count(cur().text)){Token name=take();need("=");const auto type=symbolTypes[name.text];if(type=="word"||type=="var"||type=="color")textSequence();else expr();emitVariable(Op::Store,name,name.text);endLine();return;}
  if(accept("set")){if(cur().kind!=Token::Identifier)fail("set needs a variable name");Token n=take();if(!symbolSlots.count(n.text))fail("set target '"+n.text+"' must be declared before assignment");if(accept("=")){}if(cur().kind==Token::Identifier&&std::find(symbols.begin(),symbols.end(),cur().text)==symbols.end())textSequence();else expr();emitVariable(Op::Store,n,n.text);endLine();return;}
  if(is("increase")||is("decrease")){bool inc=is("increase");take();if(cur().kind!=Token::Identifier)fail("expected a numeric variable");Token n=take();emitVariable(Op::Load,n,n.text);if(cur().kind==Token::Newline||cur().kind==Token::End){emit(Op::PushNumber,n,{},1);}else expr();if(!inc)emit(Op::Neg,n);emit(Op::Add,n);emitVariable(Op::Store,n,n.text);endLine();return;}
  if(accept("ask")){std::vector<Token> parts;while(cur().kind!=Token::Newline&&cur().kind!=Token::End)parts.push_back(take());if(parts.size()<2||parts.back().kind!=Token::Identifier)fail("ask needs prompt words followed by a destination variable");std::string prompt;for(std::size_t n=0;n+1<parts.size();++n){if(!prompt.empty())prompt+=' ';prompt+=parts[n].text;}Token target=parts.back();emit(Op::PushString,at,prompt);emitVariable(Op::Ask,target,target.text);endLine();return;}
  if(accept("break")||accept("continue")){bool isBreak=lower(at.text)=="break";if(loops.empty())fail(at.text+" is only valid inside a loop");auto index=jump(Op::Jump,at);if(isBreak)loops.back().breaks.push_back(index);else loops.back().continues.push_back(index);endLine();return;}
  if(accept("if")){ifStatement(at);return;}if(accept("while")){std::size_t conditionStart=out.code.size();expr();auto jf=jump(Op::JumpFalse,at);need("(");loops.push_back({{}, {}});block();endLine();{auto back=jump(Op::Jump,at);patchJump(back,conditionStart);}std::size_t end=out.code.size();patchJump(jf,end);for(auto j:loops.back().breaks)patchJump(j,end);for(auto j:loops.back().continues)patchJump(j,conditionStart);loops.pop_back();return;}
  if(accept("repeat")){expr();Token counter=at;std::string hidden="__trgvm_repeat_"+std::to_string(out.code.size());emitVariable(Op::DeclareNum,counter,hidden);auto start=out.code.size();emitVariable(Op::Load,counter,hidden);emit(Op::PushNumber,counter,{},0);emit(Op::Gt,counter);auto jf=jump(Op::JumpFalse,counter);need("(");loops.push_back({{}, {}});block();std::size_t decrement=out.code.size();for(auto j:loops.back().continues)patchJump(j,decrement);emitVariable(Op::Load,counter,hidden);emit(Op::PushNumber,counter,{},1);emit(Op::Sub,counter);emitVariable(Op::Store,counter,hidden);{auto back=jump(Op::Jump,counter);patchJump(back,start);}std::size_t end=out.code.size();patchJump(jf,end);for(auto j:loops.back().breaks)patchJump(j,end);loops.pop_back();endLine();return;}
  if(is("stop")||is("exit")){take();emit(Op::Halt,at);endLine();return;}
  fail("instruction '"+cur().text+"' is not supported by TRGVM yet");
 }
public: explicit Compiler(const std::string&s){Lexer l(s);for(;;){Token x=l.next();t.push_back(x);if(x.kind==Token::End)break;}}
 Program compile(){skipLines();while(cur().kind!=Token::End){statement();skipLines();}emit(Op::Halt,cur());out.slotCount=static_cast<std::uint32_t>(symbolSlots.size());return out;}
};

static void writeU32(std::ostream&o,std::uint32_t v){for(int i=0;i<4;++i)o.put(static_cast<char>((v>>(i*8))&255));}
static std::uint32_t readU32(std::istream&i){std::uint32_t v=0;for(int n=0;n<4;++n){int c=i.get();if(c==EOF)throw std::runtime_error("truncated bytecode file");v|=static_cast<std::uint32_t>(static_cast<unsigned char>(c))<<(n*8);}return v;}
static void writeU64(std::ostream&o,std::uint64_t v){for(int i=0;i<8;++i)o.put(static_cast<char>((v>>(i*8))&255));}
static std::uint64_t readU64(std::istream&i){std::uint64_t v=0;for(int n=0;n<8;++n){int c=i.get();if(c==EOF)throw std::runtime_error("truncated bytecode file");v|=static_cast<std::uint64_t>(static_cast<unsigned char>(c))<<(n*8);}return v;}
static void save(const Program&p,const std::string&path){static_assert(sizeof(double)==8 && std::numeric_limits<double>::is_iec559,"TRG bytecode requires IEEE-754 binary64");std::ofstream o(path,std::ios::binary);if(!o)throw std::runtime_error("cannot create bytecode file: "+path);o.write("TRGBYTE1",8);writeU32(o,6);writeU32(o,static_cast<std::uint32_t>(p.code.size()));writeU32(o,p.slotCount);for(const auto&i:p.code){o.put(static_cast<char>(i.op));writeU32(o,i.line);writeU32(o,i.slot);writeU32(o,i.jumpTarget);writeU32(o,static_cast<std::uint32_t>(i.text.size()));o.write(i.text.data(),static_cast<std::streamsize>(i.text.size()));std::uint64_t bits=0;static_assert(sizeof(bits)==sizeof(i.number));std::memcpy(&bits,&i.number,8);writeU64(o,bits);}if(!o)throw std::runtime_error("failed writing bytecode file");}
static Program load(const std::string&path){std::ifstream i(path,std::ios::binary);if(!i)throw std::runtime_error("cannot open bytecode file: "+path);i.seekg(0,std::ios::end);const auto fileSize=i.tellg();if(fileSize<16||fileSize>static_cast<std::streamoff>(256)*1024*1024)throw std::runtime_error("bytecode file size is outside the supported 16-byte..256-MiB range");i.seekg(0);char magic[8];i.read(magic,8);if(!i||std::string(magic,8)!="TRGBYTE1")throw std::runtime_error("not a TRG bytecode file");auto version=readU32(i);if(version!=1&&version!=2&&version!=3&&version!=4&&version!=5&&version!=6)throw std::runtime_error("unsupported TRG bytecode version "+std::to_string(version));auto count=readU32(i);if(count>10000000)throw std::runtime_error("bytecode instruction limit exceeded");Program p;if(version>=3){p.slotCount=readU32(i);if(p.slotCount>10000000)throw std::runtime_error("bytecode variable slot limit exceeded");}std::unordered_map<std::string,std::uint32_t> legacySlots;for(std::uint32_t n=0;n<count;++n){int op=i.get();if(op<1||op>(version>=6?static_cast<int>(Op::DeclareColor):(version>=4?static_cast<int>(Op::JumpTrueKeep):(version>=2?static_cast<int>(Op::Sqrt):static_cast<int>(Op::Halt)))))throw std::runtime_error("invalid bytecode opcode");Instruction x;x.op=static_cast<Op>(op);x.line=readU32(i);if(version>=3)x.slot=readU32(i);if(version>=5)x.jumpTarget=readU32(i);auto len=readU32(i);if(len>16*1024*1024)throw std::runtime_error("bytecode string too large");x.text.resize(len);i.read(x.text.data(),len);if(!i)throw std::runtime_error("truncated bytecode string");auto bits=readU64(i);std::memcpy(&x.number,&bits,8);if(version<3&&(x.op==Op::Load||x.op==Op::Store||x.op==Op::DeclareWord||x.op==Op::DeclareNum||x.op==Op::DeclareVar||x.op==Op::DeclareToggle||x.op==Op::DeclareColor||x.op==Op::Ask)){auto found=legacySlots.find(x.text);if(found==legacySlots.end()){const auto slot=static_cast<std::uint32_t>(legacySlots.size());legacySlots.emplace(x.text,slot);x.slot=slot;}else x.slot=found->second;}if(version>=3&&(x.op==Op::Load||x.op==Op::Store||x.op==Op::DeclareWord||x.op==Op::DeclareNum||x.op==Op::DeclareVar||x.op==Op::DeclareToggle||x.op==Op::DeclareColor||x.op==Op::Ask)&&x.slot>=p.slotCount)throw std::runtime_error("variable slot outside table at instruction "+std::to_string(n));if(version<5&&(x.op==Op::Jump||x.op==Op::JumpFalse||x.op==Op::JumpFalseKeep||x.op==Op::JumpTrueKeep)){std::size_t used=0;unsigned long long target=0;try{target=std::stoull(x.text,&used);}catch(...){throw std::runtime_error("invalid jump target at instruction "+std::to_string(n));}if(used!=x.text.size()||target>p.code.size()||target>std::numeric_limits<std::uint32_t>::max())throw std::runtime_error("jump target outside bytecode at instruction "+std::to_string(n));x.jumpTarget=static_cast<std::uint32_t>(target);}p.code.push_back(std::move(x));}if(version<3)p.slotCount=static_cast<std::uint32_t>(legacySlots.size());if(i.peek()!=EOF)throw std::runtime_error("unexpected trailing data in bytecode");
 for(std::size_t n=0;n<p.code.size();++n){const auto&x=p.code[n];if(x.op==Op::PushNumber&&!std::isfinite(x.number))throw std::runtime_error("invalid non-finite numeric constant at instruction "+std::to_string(n));if((x.op==Op::Load||x.op==Op::Store||x.op==Op::DeclareWord||x.op==Op::DeclareNum||x.op==Op::DeclareVar||x.op==Op::DeclareToggle||x.op==Op::DeclareColor||x.op==Op::Ask)&&x.text.empty())throw std::runtime_error("missing variable operand at instruction "+std::to_string(n));if(x.op==Op::Jump||x.op==Op::JumpFalse||x.op==Op::JumpFalseKeep||x.op==Op::JumpTrueKeep){std::size_t used=0;unsigned long long target=0;try{target=std::stoull(x.text,&used);}catch(...){throw std::runtime_error("invalid jump target at instruction "+std::to_string(n));}if(used!=x.text.size()||target>p.code.size())throw std::runtime_error("jump target outside bytecode at instruction "+std::to_string(n));if(version>=5&&x.jumpTarget>p.code.size())throw std::runtime_error("jump target outside bytecode at instruction "+std::to_string(n));}}
 return p;}

class VM {
 Program p;InputCallback vmInputCallback=nullptr;void* vmInputContext=nullptr;OutputCallback vmOutputCallback=nullptr;void* vmOutputContext=nullptr;std::vector<Value> stack;std::vector<Value> vars;std::vector<std::string> types;std::vector<std::uint8_t> initialized;std::size_t pc=0;std::uint64_t steps=0;std::uint64_t limit=100000000;
 void push(Value v){if(stack.size()>=1000000)throw std::runtime_error("operand stack limit exceeded");stack.emplace_back(std::move(v));}
 Value pop(){if(stack.empty())throw std::runtime_error("bytecode stack underflow");Value v=std::move(stack.back());stack.pop_back();return v;}
 void store(std::uint32_t slot,const std::string&name,Value v,bool declaration=false){if(slot>=vars.size())throw std::runtime_error("variable slot outside table for '"+name+"'");const std::string&type=types[slot];if(!declaration&&!type.empty()){if(type=="num")v=number(v);else if(type=="word"||type=="color")v=valueText(v);else if(type=="toggle")v=truth(v);}vars[slot]=std::move(v);initialized[slot]=1;}
 bool compare(const Value&a,const Value&b,Op op){if(op==Op::Eq)return valueText(a)==valueText(b);if(op==Op::Ne)return valueText(a)!=valueText(b);if(std::holds_alternative<std::string>(a)&&std::holds_alternative<std::string>(b)){auto x=valueText(a),y=valueText(b);if(op==Op::Lt)return x<y;if(op==Op::Le)return x<=y;if(op==Op::Gt)return x>y;if(op==Op::Ge)return x>=y;}double x=number(a),y=number(b);if(op==Op::Lt)return x<y;if(op==Op::Le)return x<=y;if(op==Op::Gt)return x>y;return x>=y;}
public:explicit VM(Program x):p(std::move(x)),vars(p.slotCount),types(p.slotCount),initialized(p.slotCount,0){std::lock_guard<std::mutex> lock(inputCallbackMutex);vmInputCallback=inputCallback;vmInputContext=inputContext;vmOutputCallback=outputCallback;vmOutputContext=outputContext;}
 void run(){while(pc<p.code.size()){if(++steps>limit)throw std::runtime_error("instruction limit exceeded (possible infinite loop)");const auto&i=p.code[pc++];try{switch(i.op){case Op::PushNumber:push(i.number);break;case Op::PushString:push(i.text);break;case Op::PushBool:push(i.text=="true");break;case Op::Load:{if(i.slot>=vars.size()||!initialized[i.slot])throw std::runtime_error("unknown variable '"+i.text+"'");push(vars[i.slot]);break;}case Op::Store:store(i.slot,i.text,pop());break;case Op::DeclareWord:case Op::DeclareNum:case Op::DeclareVar:case Op::DeclareToggle:case Op::DeclareColor:{Value v=pop();std::string ty=i.op==Op::DeclareWord?"word":i.op==Op::DeclareNum?"num":i.op==Op::DeclareToggle?"toggle":i.op==Op::DeclareColor?"color":"var";if(i.slot>=types.size())throw std::runtime_error("variable slot outside table");types[i.slot]=ty;if(ty=="word"||ty=="color")v=valueText(v);if(ty=="num")v=number(v);if(ty=="toggle")v=truth(v);store(i.slot,i.text,std::move(v),true);break;}case Op::Add:{Value b=pop(),a=pop();if(std::holds_alternative<std::string>(a)||std::holds_alternative<std::string>(b))push(valueText(a)+valueText(b));else push(finiteResult(number(a)+number(b),"addition"));break;}case Op::Sub:{auto b=number(pop()),a=number(pop());push(finiteResult(a-b,"subtraction"));break;}case Op::Mul:{auto b=number(pop()),a=number(pop());push(finiteResult(a*b,"multiplication"));break;}case Op::Div:{auto b=number(pop()),a=number(pop());if(b==0)throw std::runtime_error("division by zero");push(finiteResult(a/b,"division"));break;}case Op::Mod:{auto b=number(pop()),a=number(pop());if(b==0)throw std::runtime_error("modulo by zero");push(finiteResult(std::fmod(a,b),"modulo"));break;}case Op::Pow:{auto b=number(pop()),a=number(pop());push(finiteResult(std::pow(a,b),"exponentiation"));break;}case Op::Sqrt:{double value=number(pop());if(value<0)throw std::runtime_error("square root of a negative number");push(finiteResult(std::sqrt(value),"square root"));break;}case Op::Neg:push(finiteResult(-number(pop()),"negation"));break;case Op::Not:push(!truth(pop()));break;case Op::Eq:case Op::Ne:case Op::Lt:case Op::Le:case Op::Gt:case Op::Ge:{Value b=pop(),a=pop();push(compare(a,b,i.op));break;}case Op::And:{Value b=pop(),a=pop();push(truth(a)&&truth(b));break;}case Op::Or:{Value b=pop(),a=pop();push(truth(a)||truth(b));break;}case Op::Say:{const std::string text=valueText(pop())+"\n";if(vmOutputCallback)vmOutputCallback(text.data(),text.size(),vmOutputContext);else std::cout<<text;break;}case Op::Pop:pop();break;case Op::Jump:{std::size_t target=i.jumpTarget;if(target>p.code.size())throw std::runtime_error("invalid jump target");pc=target;break;}case Op::JumpFalse:{if(!truth(pop())){std::size_t target=i.jumpTarget;if(target>p.code.size())throw std::runtime_error("invalid jump target");pc=target;}break;}case Op::JumpFalseKeep:case Op::JumpTrueKeep:{if(stack.empty())throw std::runtime_error("bytecode stack underflow");const bool condition=truth(stack.back());const bool shouldJump=i.op==Op::JumpFalseKeep?!condition:condition;if(shouldJump){std::size_t target=i.jumpTarget;if(target>p.code.size())throw std::runtime_error("invalid jump target");pc=target;}else pop();break;}case Op::Ask:{std::string prompt=valueText(pop());std::string shownPrompt=prompt;if(!shownPrompt.empty()&&shownPrompt.back()!=' '&&shownPrompt.back()!='\n')shownPrompt+=' ';if(vmOutputCallback)vmOutputCallback(shownPrompt.data(),shownPrompt.size(),vmOutputContext);else{std::cout<<shownPrompt;std::cout.flush();}std::string answer;if(vmInputCallback){std::vector<char> buffer(1024*1024+1,0);if(vmInputCallback(prompt.c_str(),buffer.data(),buffer.size()-1,vmInputContext)!=0)throw std::runtime_error("input request was cancelled or failed");buffer.back()='\0';answer.assign(buffer.data());}else if(!std::getline(std::cin,answer))throw std::runtime_error("input is unavailable (stdin is closed)");store(i.slot,i.text,answer);break;}case Op::Halt:return;}}catch(const std::exception&e){throw std::runtime_error("line "+std::to_string(i.line)+": "+e.what());}}}
};
static std::string readSource(const std::string&path){std::ifstream f(path,std::ios::binary);if(!f)throw std::runtime_error("cannot open source file: "+path);f.seekg(0,std::ios::end);auto size=f.tellg();if(size<0||size>static_cast<std::streamoff>(64)*1024*1024)throw std::runtime_error("source file exceeds the 64-MiB compiler limit");f.seekg(0);std::ostringstream s;s<<f.rdbuf();return s.str();}
}

namespace {
void copyApiText(const std::string&text,char*buffer,std::size_t capacity){if(!buffer||capacity==0)return;const std::size_t count=std::min(text.size(),capacity-1);std::memcpy(buffer,text.data(),count);buffer[count]='\0';}
}

extern "C" void trgvm_set_input_callback(trgvm_input_callback callback, void* context){
 std::lock_guard<std::mutex> lock(trgvm::inputCallbackMutex);
 trgvm::inputCallback=callback;
 trgvm::inputContext=context;
}

extern "C" void trgvm_set_output_callback(trgvm_output_callback callback,void* context){std::lock_guard<std::mutex> lock(trgvm::inputCallbackMutex);trgvm::outputCallback=callback;trgvm::outputContext=context;}

extern "C" int trgvm_compile_file(const char*sourcePath,const char*bytecodePath,char*error,std::size_t errorCapacity){
 try{if(!sourcePath||!bytecodePath)throw std::runtime_error("source and bytecode paths are required");trgvm::Compiler compiler(trgvm::readSource(sourcePath));auto program=compiler.compile();trgvm::save(program,bytecodePath);copyApiText({},error,errorCapacity);return 0;}
 catch(const std::exception&e){copyApiText(e.what(),error,errorCapacity);return 1;}
}

extern "C" int trgvm_run_file(const char*bytecodePath,char*output,std::size_t outputCapacity,char*error,std::size_t errorCapacity){
 static std::mutex outputMutex;std::lock_guard<std::mutex> lock(outputMutex);std::ostringstream captured;std::streambuf* previous=std::cout.rdbuf(captured.rdbuf());
 try{if(!bytecodePath)throw std::runtime_error("bytecode path is required");auto program=trgvm::load(bytecodePath);trgvm::VM vm(std::move(program));vm.run();std::cout.rdbuf(previous);copyApiText(captured.str(),output,outputCapacity);copyApiText({},error,errorCapacity);return 0;}
 catch(const std::exception&e){std::cout.rdbuf(previous);copyApiText(captured.str(),output,outputCapacity);copyApiText(e.what(),error,errorCapacity);return 1;}
}

#ifndef TRGVM_EMBEDDED
int main(int argc,char**argv){try{if(argc<3){std::cerr<<"TRGVM - portable TRG bytecode runtime\nUsage:\n  TRGVM compile input.trg [-o output.trgb]\n  TRGVM run program.trgb\n";return 2;}std::string mode=argv[1];if(mode=="compile"){std::string input=argv[2],output;for(int i=3;i<argc;++i){if(std::string(argv[i])=="-o"&&i+1<argc)output=argv[++i];else throw std::runtime_error("unknown compile option: "+std::string(argv[i]));}if(output.empty()){output=input;auto dot=output.find_last_of('.');if(dot!=std::string::npos)output.resize(dot);output+=".trgb";}trgvm::Compiler c(trgvm::readSource(input));auto p=c.compile();trgvm::save(p,output);std::cout<<"Compiled "<<input<<" -> "<<output<<" ("<<p.code.size()<<" bytecode instructions)\n";return 0;}if(mode=="run"){auto p=trgvm::load(argv[2]);trgvm::VM vm(std::move(p));vm.run();return 0;}throw std::runtime_error("unknown command: "+mode);}catch(const std::exception&e){std::cerr<<"TRGVM error: "<<e.what()<<'\n';return 1;}}
#endif
