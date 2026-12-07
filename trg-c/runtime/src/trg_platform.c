#include "trg_runtime.h"
#include <stdio.h>
char trg_platform_path_separator(void){
#ifdef _WIN32
return '\\';
#else
return '/';
#endif
}
bool trg_platform_read_file(const char*path,trg_string*out,const trg_allocator*a,trg_diagnostic*d){
    if(!path||!out){trg_diagnostic_set(d,TRG_ERROR_INVALID_ARGUMENT,path,0,0,"path and output are required");return false;}
    FILE*f=fopen(path,"rb");if(!f){trg_diagnostic_set(d,TRG_ERROR_IO,path,0,0,"could not open file for reading");return false;}
    if(!trg_string_init(out,a)){fclose(f);trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,path,0,0,"could not initialize file buffer");return false;}
    unsigned char buffer[8192];bool ok=true;
    for(;;){size_t n=fread(buffer,1,sizeof(buffer),f);if(n&&!trg_string_append_n(out,(const char*)buffer,n)){ok=false;break;}if(n<sizeof(buffer)){if(ferror(f))ok=false;break;}}
    if(fclose(f)!=0)ok=false;if(!ok){trg_string_destroy(out);trg_diagnostic_set(d,TRG_ERROR_IO,path,0,0,"failed while reading file");return false;}
    trg_diagnostic_clear(d);return true;
}
bool trg_platform_write_file(const char*path,const void*bytes,size_t n,trg_diagnostic*d){
    if(!path||(!bytes&&n)){trg_diagnostic_set(d,TRG_ERROR_INVALID_ARGUMENT,path,0,0,"path and byte buffer are required");return false;}
    FILE*f=fopen(path,"wb");if(!f){trg_diagnostic_set(d,TRG_ERROR_IO,path,0,0,"could not open file for writing");return false;}
    bool ok=!n||fwrite(bytes,1,n,f)==n;if(fclose(f)!=0)ok=false;
    if(!ok){trg_diagnostic_set(d,TRG_ERROR_IO,path,0,0,"failed while writing file");return false;}trg_diagnostic_clear(d);return true;
}
