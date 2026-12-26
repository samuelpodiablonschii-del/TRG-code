#include "TRG-Memory-Objects.h"
#include "TRG-Manual.h"
#include <cassert>
#include <string>
int main(){
    trg::memory::Vector<int> v; v.push(4); v.push(8); assert(v.size()==2&&*v.get(1)==8);
    trg::memory::Map<std::string,int> m; m.set("x",7); assert(m.get("x")&&*m.get("x")==7);
    trg::memory::Object o; o.set("n",42); assert(o.get<int>("n")&&*o.get<int>("n")==42); assert(!o.get<std::string>("n"));
    auto ok=trg::memory::Result<int>::success(9); assert(ok.ok()&&*ok.value()==9);
    trg::manual::Machine cpu;
    cpu.run("mov r0 10\nmov r1 20\nadd r0 r1\ncmp r0 30\nje done\nmov r2 999\ndone:\npush r0\npop r3\nhalt\n");
    assert(cpu.get(0)==30&&cpu.get(2)==0&&cpu.get(3)==30);
    cpu.store(8,0x12345678,4); assert(cpu.load(8,4)==0x12345678);
    return 0;
}
