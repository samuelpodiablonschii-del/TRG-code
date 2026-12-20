#include "trg_vm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static bool compiles(const char *source,trg_diagnostic *d){
    trg_vm_program *program=NULL;
    bool ok=trg_vm_compile(source,strlen(source),"strict-safety.trg",&program,d);
    trg_vm_program_destroy(program);
    return ok;
}
int main(void){
    trg_diagnostic d;
    const char valid[]=
        "safety strict\n"
        "num score = 10\n"
        "score = score + 5\n"
        "word title = \"TRG\"\n"
        "title = title + \" safe\"\n"
        "toggle enabled = true\n"
        "enabled = false\n";
    assert(compiles(valid,&d));

    const char bad_initializer[]="safety strict\nnum score = \"ten\"\n";
    assert(!compiles(bad_initializer,&d));
    assert(d.code==TRG_ERROR_TYPE);
    assert(strstr(d.message,"initializer type")!=NULL);

    const char bad_assignment[]="safety strict\nnum score = 10\nscore = \"ten\"\n";
    assert(!compiles(bad_assignment,&d));
    assert(d.code==TRG_ERROR_TYPE);
    assert(strstr(d.message,"assignment changes")!=NULL);

    const char bad_boolean[]="safety strict\ntoggle enabled = 1\n";
    assert(!compiles(bad_boolean,&d));

    const char bad_parameter[]=
        "safety strict\n"
        "define set_score num value (\n"
        " value = \"invalid\"\n"
        " return value\n"
        ")\n";
    assert(!compiles(bad_parameter,&d));
    assert(d.code==TRG_ERROR_TYPE);

    const char scoped[]=
        "safety strict\n"
        "num score = 1\n"
        "if true (\n"
        " word score = \"local\"\n"
        ")\n"
        "score = score + 1\n";
    assert(compiles(scoped,&d));

    const char mixed_arithmetic[]="safety strict\nnum total = 1 + \"two\"\n";
    assert(!compiles(mixed_arithmetic,&d));
    assert(d.code==TRG_ERROR_TYPE);
    assert(strstr(d.message,"incompatible operand types")!=NULL);

    const char mixed_word_concat[]="safety strict\nword title = \"TRG\" + 1\n";
    assert(!compiles(mixed_word_concat,&d));
    assert(d.code==TRG_ERROR_TYPE);

    const char mixed_boolean[]="safety strict\ntoggle ready = true and 1\n";
    assert(!compiles(mixed_boolean,&d));
    assert(d.code==TRG_ERROR_TYPE);

    const char mixed_comparison[]="safety strict\ntoggle valid = 1 == \"one\"\n";
    assert(!compiles(mixed_comparison,&d));
    assert(d.code==TRG_ERROR_TYPE);

    const char compatibility[]="num score = 1\nscore = \"legacy dynamic assignment\"\n";
    assert(compiles(compatibility,&d));
    puts("TRG strict safety type-check tests passed.");
    return 0;
}
