#define _XOPEN_SOURCE 700
#include "trg_vm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <limits.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#endif
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static void cli_output(void *context, const char *text, size_t length) {
    (void)context;
    if (length) (void)fwrite(text, 1, length, stdout);
}

static bool cli_input(void *context, const char *prompt, size_t prompt_length,
                      char *buffer, size_t capacity, size_t *written) {
    (void)context;
    if (!buffer || !written || capacity == 0) return false;
    if (prompt && prompt_length) (void)fwrite(prompt, 1, prompt_length, stdout);
    (void)fflush(stdout);

    size_t count = 0;
    int ch;
    while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
        if (ch == '\r') continue;
        if (count >= capacity) {
            while (ch != EOF && ch != '\n') ch = fgetc(stdin);
            return false;
        }
        buffer[count++] = (char)ch;
    }
    if (ch == EOF && count == 0) return false;
    if (count && buffer[count - 1] == '\r') count--;
    buffer[count] = '\0';
    *written = count;
    return true;
}

static void cli_set_project_directory(const char *program_path) {
    if (!program_path) return;
    const char *slash = strrchr(program_path, '/');
#ifdef _WIN32
    const char *backslash = strrchr(program_path, '\\');
    if (!slash || (backslash && backslash > slash)) slash = backslash;
#endif
    if (!slash) return;
    size_t length = (size_t)(slash - program_path);
    if (length == 0) length = 1;
#ifdef _WIN32
    if (length == 2 && program_path[1] == ':') length = 3;
#endif
    char *directory = (char *)malloc(length + 1);
    if (!directory) return;
    memcpy(directory, program_path, length);
    directory[length] = '\0';
#ifdef _WIN32
    (void)_chdir(directory);
#else
    (void)chdir(directory);
#endif
    free(directory);
}

static char *report_source;
static size_t report_source_length;
static char report_filename[256];
static void report_set_source(const char *source,size_t length,const char *filename) {
    char *copy=(char*)malloc(length+1);
    if(!copy)return;
    memcpy(copy,source,length);copy[length]=0;
    free(report_source);report_source=copy;report_source_length=length;
    snprintf(report_filename,sizeof(report_filename),"%s",filename&&*filename?filename:"program.trg");
}
static size_t report_token(const trg_diagnostic *d,char *out,size_t cap) {
    if(!report_source||!cap||!d->line)return 0;
    size_t pos=0,line=1;
    while(pos<report_source_length&&line<d->line){if(report_source[pos++]=='\n')line++;}
    size_t column=1;
    while(pos<report_source_length&&column<d->column&&report_source[pos]!='\n'){pos++;column++;}
    while(pos<report_source_length&&(report_source[pos]==' '||report_source[pos]=='\t'))pos++;
    size_t n=0;
    while(pos<report_source_length&&n+1<cap){
        unsigned char ch=(unsigned char)report_source[pos];
        if(!(isalnum(ch)||ch=='_'||ch>=0x80))break;
        out[n++]=(char)ch;pos++;
    }
    out[n]=0;return n;
}
static unsigned report_distance(const char *a,const char *b) {
    size_t n=strlen(a),m=strlen(b);if(n>48||m>48)return 99;
    unsigned row[50],next[50];for(size_t j=0;j<=m;j++)row[j]=(unsigned)j;
    for(size_t i=1;i<=n;i++){
        next[0]=(unsigned)i;
        for(size_t j=1;j<=m;j++){
            unsigned cost=tolower((unsigned char)a[i-1])==tolower((unsigned char)b[j-1])?0u:1u;
            unsigned x=row[j]+1,y=next[j-1]+1,z=row[j-1]+cost;
            next[j]=x<y?(x<z?x:z):(y<z?y:z);
        }
        memcpy(row,next,(m+1)*sizeof(unsigned));
    }
    return row[m];
}
static const char *report_suggestion(const char *word) {
    static const char *const words[]={
        "say","ask","word","num","bool","toggle","color","list","dict","set",
        "if","else","while","loop","for","each","repeat","break","continue",
        "return","define","lambda","new","struct","import","add","use","try",
        "catch","throw","assert","test","increase","decrease","wait","stop",
        "file","data","math","string","binary","bit","checksum","compress",
        "ai","ui","audio","art","web","print","pixel_buffer","safety","strict",
        "export","from","as","is","in","not","and","or","true","false","sqrt",
        "length","append","remove","sort","reverse","unique","contains","replace",
        "split","join","trim","starts_with","ends_with","substring","index_of",
        "count","head","filter","group","pivot","save","load","write","read",
        "exists","copy","move","delete","mkdir","rmdir","size","rename","set",
        "show","print_text","println","format","type_of","assert_equal","throw"
    };
    const char *best=NULL;unsigned score=99;size_t length=strlen(word);
    if(length<2||length>32)return NULL;
    for(size_t i=0;i<sizeof(words)/sizeof(words[0]);i++){
        unsigned d=report_distance(word,words[i]);
        if(d<score){score=d;best=words[i];}
    }
    return best&&score>0&&score<=2?best:NULL;
}
static const char *report_category(trg_error_code code) {
    switch(code){
        case TRG_ERROR_SYNTAX:return "syntax";
        case TRG_ERROR_TYPE:return "type";
        case TRG_ERROR_RUNTIME:return "runtime";
        case TRG_ERROR_IO:return "io";
        case TRG_ERROR_OUT_OF_MEMORY:return "memory";
        case TRG_ERROR_OVERFLOW:return "overflow";
        case TRG_ERROR_INVALID_ARGUMENT:return "argument";
        case TRG_ERROR_UNSUPPORTED:return "unsupported";
        default:return "error";
    }
}
static int report(const trg_diagnostic *diagnostic) {
    char token[96]={0};
    size_t n=report_token(diagnostic,token,sizeof(token));
    const char *suggestion=(diagnostic->code==TRG_ERROR_SYNTAX||diagnostic->code==TRG_ERROR_UNSUPPORTED||diagnostic->code==TRG_ERROR_RUNTIME)&&n?report_suggestion(token):NULL;
    const char *category=suggestion&&diagnostic->code==TRG_ERROR_RUNTIME?"syntax":report_category(diagnostic->code);
    fprintf(stderr,"%s | %s error | line %zu | column %zu",
            diagnostic->source[0]&&strcmp(diagnostic->source,"TRGVM")!=0?diagnostic->source:(report_filename[0]?report_filename:"program.trg"),
            category,diagnostic->line,diagnostic->column);
    if(n)fprintf(stderr," | \"%s\"",token);
    if(suggestion)fprintf(stderr," | try %s",suggestion);
    else if(diagnostic->message[0])fprintf(stderr," | %s",diagnostic->message);
    fputc('\n',stderr);
    return 1;
}

static void usage(const char *program) {
    fprintf(stderr, "TRG C runtime (experimental core)\n");
    fprintf(stderr, "Usage: %s run <program.trg|program.trgc>\n", program);
    fprintf(stderr, "       %s compile <program.trg> -o <program.trgc>\n", program);
    fprintf(stderr, "       %s build <program.trg> -o <program.exe>\n", program);
    fprintf(stderr, "       %s <program.trg>\n", program);
    fprintf(stderr, "       %s --version\n", program);
}

static bool cli_executable_path(const char *argv0,char *buffer,size_t capacity){
#ifdef _WIN32
    (void)argv0;DWORD n=GetModuleFileNameA(NULL,buffer,(DWORD)capacity);if(!n||n>=capacity)return false;buffer[n]='\0';return true;
#else
    ssize_t n=readlink("/proc/self/exe",buffer,capacity-1);if(n>0&&(size_t)n<capacity){buffer[n]='\0';return true;}
    if(!argv0||!realpath(argv0,buffer))return false;return true;
#endif
}
static char *cli_absolute_path(const char *path){
    if(!path)return NULL;
#ifdef _WIN32
    char buffer[PATH_MAX];if(!_fullpath(buffer,path,sizeof(buffer)))return NULL;
    size_t n=strlen(buffer);char *copy=(char*)malloc(n+1);if(copy)memcpy(copy,buffer,n+1);return copy;
#else
    if(path[0]=='/'){size_t n=strlen(path);char *copy=(char*)malloc(n+1);if(copy)memcpy(copy,path,n+1);return copy;}
    char cwd[PATH_MAX];if(!getcwd(cwd,sizeof(cwd)))return NULL;size_t a=strlen(cwd),b=strlen(path);if(a>SIZE_MAX-b-2)return NULL;
    char *copy=(char*)malloc(a+b+2);if(!copy)return NULL;memcpy(copy,cwd,a);copy[a]='/';memcpy(copy+a+1,path,b+1);return copy;
#endif
}
static bool cli_write_u64(FILE *f,uint64_t value){unsigned char bytes[8];for(unsigned i=0;i<8;i++)bytes[i]=(unsigned char)(value>>(i*8));return fwrite(bytes,1,8,f)==8;}
static bool cli_read_u64(FILE *f,uint64_t *value){unsigned char bytes[8];if(fread(bytes,1,8,f)!=8)return false;*value=0;for(unsigned i=0;i<8;i++)*value|=(uint64_t)bytes[i]<<(i*8);return true;}
static bool cli_copy_stream(FILE *input,FILE *output){
    unsigned char buffer[65536];for(;;){size_t n=fread(buffer,1,sizeof(buffer),input);if(n&&fwrite(buffer,1,n,output)!=n)return false;if(n<sizeof(buffer))return !ferror(input);} 
}
static bool cli_build_executable(const char *self,const char *source_path,const char *output_path,trg_diagnostic *diagnostic){
    if(!self||!source_path||!output_path){trg_diagnostic_set(diagnostic,TRG_ERROR_INVALID_ARGUMENT,output_path,1,1,"invalid standalone executable paths");return false;}
    char *absolute_output=cli_absolute_path(output_path);if(!absolute_output){trg_diagnostic_set(diagnostic,TRG_ERROR_INVALID_ARGUMENT,output_path,1,1,"unable to resolve standalone output path");return false;}
    if(strcmp(self,absolute_output)==0){free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_INVALID_ARGUMENT,output_path,1,1,"output path refers to the running executable");return false;}
#ifdef _WIN32
    char self_full[PATH_MAX];if(_fullpath(self_full,self,sizeof(self_full))&&_stricmp(self_full,absolute_output)==0){free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_INVALID_ARGUMENT,output_path,1,1,"output path refers to the running executable");return false;}
#else
    struct stat self_info,output_info;if(stat(self,&self_info)==0&&stat(absolute_output,&output_info)==0&&self_info.st_dev==output_info.st_dev&&self_info.st_ino==output_info.st_ino){free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_INVALID_ARGUMENT,output_path,1,1,"output path refers to the running executable");return false;}
#endif
    trg_string source;if(!trg_platform_read_file(source_path,&source,NULL,diagnostic)){free(absolute_output);return false;}
    if(source.length>64u*1024u*1024u){trg_string_destroy(&source);free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_INVALID_ARGUMENT,source_path,1,1,"standalone source exceeds the 64 MiB limit");return false;}
    cli_set_project_directory(source_path);report_set_source(source.data,source.length,source_path);trg_vm_program *check=NULL;bool compiled=trg_vm_compile(source.data,source.length,source_path,&check,diagnostic);if(!compiled){trg_string_destroy(&source);free(absolute_output);return false;}trg_vm_program_destroy(check);
    FILE *input=fopen(self,"rb");if(!input){trg_string_destroy(&source);free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_IO,self,1,1,"cannot open the current TRG-C executable");return false;}
    FILE *output=fopen(absolute_output,"wb");if(!output){fclose(input);trg_string_destroy(&source);free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_IO,output_path,1,1,"cannot create standalone executable");return false;}
    static const unsigned char magic[8]={'T','R','G','E','X','E','0','1'};
    bool ok=cli_copy_stream(input,output)&&(!source.length||fwrite(source.data,1,source.length,output)==source.length)&&fwrite(magic,1,8,output)==8&&cli_write_u64(output,(uint64_t)source.length);
    if(fflush(output)!=0)ok=false;if(fclose(input)!=0)ok=false;if(fclose(output)!=0)ok=false;
#ifndef _WIN32
    if(ok){struct stat info;if(stat(self,&info)==0)(void)chmod(absolute_output,info.st_mode&0777);}
#endif
    trg_string_destroy(&source);
    if(!ok){remove(absolute_output);free(absolute_output);trg_diagnostic_set(diagnostic,TRG_ERROR_IO,output_path,1,1,"failed writing standalone executable");return false;}
    free(absolute_output);return true;
}
static int cli_run_embedded(const char *self,const trg_vm_io *io,trg_diagnostic *diagnostic){
    FILE *file=fopen(self,"rb");if(!file)return -1;if(fseek(file,0,SEEK_END)!=0){fclose(file);return -1;}long end=ftell(file);if(end<16||fseek(file,end-16,SEEK_SET)!=0){fclose(file);return -1;}
    unsigned char magic[8];uint64_t length=0;if(fread(magic,1,8,file)!=8||memcmp(magic,"TRGEXE01",8)!=0){fclose(file);return -1;}
    if(!cli_read_u64(file,&length)||length>64u*1024u*1024u||length>(uint64_t)end-16u){fclose(file);trg_diagnostic_set(diagnostic,TRG_ERROR_IO,self,1,1,"invalid embedded TRG executable footer");return report(diagnostic);}
    uint64_t offset=(uint64_t)end-16u-length;if(offset>(uint64_t)LONG_MAX||fseek(file,(long)offset,SEEK_SET)!=0){fclose(file);trg_diagnostic_set(diagnostic,TRG_ERROR_IO,self,1,1,"invalid embedded TRG source offset");return report(diagnostic);}
    char *source=(char*)malloc((size_t)length+1);if(!source){fclose(file);trg_diagnostic_set(diagnostic,TRG_ERROR_OUT_OF_MEMORY,self,1,1,"out of memory loading embedded TRG source");return report(diagnostic);}
    bool read_ok=!length||fread(source,1,(size_t)length,file)==(size_t)length;fclose(file);if(!read_ok){free(source);trg_diagnostic_set(diagnostic,TRG_ERROR_IO,self,1,1,"failed reading embedded TRG source");return report(diagnostic);}source[length]=0;
    report_set_source(source,(size_t)length,self);trg_vm_program *program=NULL;bool compiled=trg_vm_compile(source,(size_t)length,self,&program,diagnostic);free(source);if(!compiled)return report(diagnostic);
    cli_set_project_directory(self);bool ok=trg_vm_run(program,io,diagnostic);trg_vm_program_destroy(program);return ok?0:report(diagnostic);
}
int main(int argc, char **argv) {
    trg_diagnostic diagnostic;
    trg_vm_program *program = NULL;
    trg_vm_io io = {0};
    io.output = cli_output;
    io.input = cli_input;
    char self_path[PATH_MAX];
    bool have_self=cli_executable_path(argc>0?argv[0]:NULL,self_path,sizeof(self_path));
    if(argc==1&&have_self){int embedded=cli_run_embedded(self_path,&io,&diagnostic);if(embedded>=0)return embedded;}
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        puts("TRG-C 0.4.0 (C11 compiler, bytecode VM, libraries and standalone packager)");
        return 0;
    }
    if (argc == 5 && strcmp(argv[1], "build") == 0 && strcmp(argv[3], "-o") == 0) {
        if(!have_self){trg_diagnostic_set(&diagnostic,TRG_ERROR_IO,argv[0],1,1,"cannot locate the current TRG-C executable");return report(&diagnostic);}
        if(!cli_build_executable(self_path,argv[2],argv[4],&diagnostic))return report(&diagnostic);
        printf("Built standalone TRG executable %s\n",argv[4]);return 0;
    }
    if (argc == 5 && strcmp(argv[1], "compile") == 0 && strcmp(argv[3], "-o") == 0) {
        trg_string source;
        if (!trg_platform_read_file(argv[2], &source, NULL, &diagnostic)) return report(&diagnostic);
        char *output_path=cli_absolute_path(argv[4]);if(!output_path){trg_string_destroy(&source);trg_diagnostic_set(&diagnostic,TRG_ERROR_IO,argv[4],1,1,"cannot resolve bytecode output path");return report(&diagnostic);}
        cli_set_project_directory(argv[2]);
        report_set_source(source.data,source.length,argv[2]);
        bool compiled = trg_vm_compile(source.data, source.length, argv[2], &program, &diagnostic);
        trg_string_destroy(&source);
        if (!compiled){free(output_path);return report(&diagnostic);}
        bool written = trg_vm_program_write(program, output_path, &diagnostic);free(output_path);
        trg_vm_program_destroy(program);
        if (!written) return report(&diagnostic);
        printf("Compiled %s -> %s\n", argv[2], argv[4]);
        return 0;
    }
    const char *path = NULL;
    if (argc == 2) path = argv[1];
    else if (argc == 3 && strcmp(argv[1], "run") == 0) path = argv[2];
    else { usage(argc > 0 ? argv[0] : "trg-c"); return 2; }

    size_t path_length = strlen(path);
    bool bytecode = path_length >= 5 && strcmp(path + path_length - 5, ".trgc") == 0;
    if (bytecode) {
        if (!trg_vm_program_read(path, &program, &diagnostic)) return report(&diagnostic);
    } else {
        trg_string source;
        if (!trg_platform_read_file(path, &source, NULL, &diagnostic)) return report(&diagnostic);
        cli_set_project_directory(path);
        report_set_source(source.data,source.length,path);
        bool compiled = trg_vm_compile(source.data, source.length, path, &program, &diagnostic);
        trg_string_destroy(&source);
        if (!compiled) return report(&diagnostic);
    }
    if(bytecode)cli_set_project_directory(path);
    bool ok = trg_vm_run(program, &io, &diagnostic);
    trg_vm_program_destroy(program);
    return ok ? 0 : report(&diagnostic);
}
