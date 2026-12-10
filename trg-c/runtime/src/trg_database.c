#include "trg_vm.h"
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct db_table {char *name;char **columns;size_t column_count;char ***rows;size_t row_count,row_capacity;} db_table;
struct trg_vm_database {db_table *tables;size_t count,capacity;char *path;bool opened;};
static char *db_copy(const char *s){size_t n=strlen(s);char *p=(char*)malloc(n+1);if(p)memcpy(p,s,n+1);return p;}
static char *db_next(char **cursor){
 while(**cursor==' '||**cursor=='\t')(*cursor)++;if(!**cursor)return NULL;
 if(**cursor=='"'){(*cursor)++;size_t cap=strlen(*cursor)+1;char *out=(char*)malloc(cap);if(!out)return NULL;size_t n=0;while(**cursor&&**cursor!='"'){char ch=*(*cursor)++;if(ch=='\\'&&**cursor){char e=*(*cursor)++;if(e=='n')ch='\n';else if(e=='t')ch='\t';else if(e=='r')ch='\r';else ch=e;}out[n++]=ch;}if(**cursor=='"')(*cursor)++;out[n]=0;return out;}
 char *start=*cursor;while(**cursor&&**cursor!=' '&&**cursor!='\t')(*cursor)++;size_t n=(size_t)(*cursor-start);char *out=(char*)malloc(n+1);if(!out)return NULL;memcpy(out,start,n);out[n]=0;return out;
}
static void db_table_destroy(db_table *t){if(!t)return;free(t->name);for(size_t i=0;i<t->column_count;i++)free(t->columns[i]);free(t->columns);for(size_t i=0;i<t->row_count;i++){for(size_t j=0;j<t->column_count;j++)free(t->rows[i][j]);free(t->rows[i]);}free(t->rows);memset(t,0,sizeof(*t));}
void trg_vm_database_destroy(trg_vm_database **state){if(!state||!*state)return;trg_vm_database *db=*state;for(size_t i=0;i<db->count;i++)db_table_destroy(&db->tables[i]);free(db->tables);free(db->path);free(db);*state=NULL;}
static db_table *db_find(trg_vm_database *db,const char *name){for(size_t i=0;i<db->count;i++)if(strcmp(db->tables[i].name,name)==0)return &db->tables[i];return NULL;}
static int db_col(db_table *t,const char *name){for(size_t i=0;i<t->column_count;i++)if(strcmp(t->columns[i],name)==0)return (int)i;return -1;}
static bool db_u32_read(FILE *f,uint32_t *v){unsigned char b[4];if(fread(b,1,4,f)!=4)return false;*v=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);return true;}
static bool db_u32_write(FILE *f,uint32_t v){unsigned char b[4]={(unsigned char)v,(unsigned char)(v>>8),(unsigned char)(v>>16),(unsigned char)(v>>24)};return fwrite(b,1,4,f)==4;}
static bool db_text_read(FILE *f,char **out){uint32_t n;if(!db_u32_read(f,&n)||n>16u*1024u*1024u)return false;char *s=(char*)malloc((size_t)n+1);if(!s)return false;if(n&&fread(s,1,n,f)!=n){free(s);return false;}s[n]=0;*out=s;return true;}
static bool db_text_write(FILE *f,const char *s){size_t n=strlen(s);return n<=UINT32_MAX&&db_u32_write(f,(uint32_t)n)&&(!n||fwrite(s,1,n,f)==n);}
static bool db_load(trg_vm_database *db){
 FILE *f=fopen(db->path,"rb");if(!f)return errno==ENOENT;unsigned char magic[8];uint32_t count=0;bool ok=fread(magic,1,8,f)==8&&!memcmp(magic,"TRGDB001",8)&&db_u32_read(f,&count)&&count<=64;
 for(uint32_t i=0;ok&&i<count;i++){db_table t={0};uint32_t cols=0,rows=0;if(!db_text_read(f,&t.name)||!db_u32_read(f,&cols)||!db_u32_read(f,&rows)||cols==0||cols>128||rows>1000000u){db_table_destroy(&t);ok=false;break;}
  t.columns=(char**)calloc(cols,sizeof(char*));if(!t.columns){db_table_destroy(&t);ok=false;break;}t.column_count=cols;
  for(uint32_t j=0;ok&&j<cols;j++)ok=db_text_read(f,&t.columns[j]);
  for(uint32_t j=0;ok&&j<rows;j++){char **row=(char**)calloc(cols,sizeof(char*));if(!row){ok=false;break;}for(uint32_t k=0;ok&&k<cols;k++)ok=db_text_read(f,&row[k]);if(ok){if(t.row_count==t.row_capacity){size_t next=t.row_capacity?t.row_capacity*2:8;char ***grown=(char***)realloc(t.rows,next*sizeof(char**));if(!grown){ok=false;}else{t.rows=grown;t.row_capacity=next;}}if(ok)t.rows[t.row_count++]=row;}if(!ok){for(uint32_t k=0;k<cols;k++)free(row[k]);free(row);}}
  if(ok){if(db->count==db->capacity){size_t next=db->capacity?db->capacity*2:4;db_table *grown=(db_table*)realloc(db->tables,next*sizeof(db_table));if(!grown)ok=false;else{db->tables=grown;db->capacity=next;}}if(ok)db->tables[db->count++]=t;}
  if(!ok)db_table_destroy(&t);
 }
 if(fgetc(f)!=EOF)ok=false;fclose(f);return ok;
}
static bool db_save(trg_vm_database *db){
 if(!db||!db->opened||!db->path)return false;size_t n=strlen(db->path);char *tmp=(char*)malloc(n+5);if(!tmp)return false;memcpy(tmp,db->path,n);memcpy(tmp+n,".tmp",5);FILE *f=fopen(tmp,"wb");if(!f){free(tmp);return false;}
 bool ok=fwrite("TRGDB001",1,8,f)==8&&db_u32_write(f,(uint32_t)db->count);
 for(size_t i=0;ok&&i<db->count;i++){db_table *t=&db->tables[i];ok=db_text_write(f,t->name)&&db_u32_write(f,(uint32_t)t->column_count)&&db_u32_write(f,(uint32_t)t->row_count);for(size_t j=0;ok&&j<t->column_count;j++)ok=db_text_write(f,t->columns[j]);for(size_t j=0;ok&&j<t->row_count;j++)for(size_t k=0;ok&&k<t->column_count;k++)ok=db_text_write(f,t->rows[j][k]?t->rows[j][k]:"");}
 if(fflush(f)!=0)ok=false;if(fclose(f)!=0)ok=false;if(ok){remove(db->path);if(rename(tmp,db->path)!=0)ok=false;}if(!ok)remove(tmp);free(tmp);return ok;
}
static bool db_set(const trg_vm_host_api *host,const char *name,trg_vm_host_value_kind kind,const char *text,double number){
 if(!host||!host->set)return false;trg_vm_host_value v={0};v.kind=kind;v.number=number;v.text=text;v.text_length=text?strlen(text):0;return host->set(host->context,name,strlen(name),&v);
}
static bool db_index(const char *s,size_t *out){if(!s||!*s)return false;char *end=NULL;errno=0;unsigned long long n=strtoull(s,&end,10);if(errno||!end||*end||n>SIZE_MAX)return false;*out=(size_t)n;return true;}
static bool db_compare(const char *left,const char *op,const char *right){
 char *aend=NULL,*bend=NULL;double a=strtod(left,&aend),b=strtod(right,&bend);int cmp;
 if(aend&&*aend==0&&bend&&*bend==0&&aend!=left&&bend!=right)cmp=a<b?-1:a>b?1:0;else{int n=strcmp(left,right);cmp=n<0?-1:n>0?1:0;}
 return (!strcmp(op,">")&&cmp>0)||(!strcmp(op,">=")&&cmp>=0)||(!strcmp(op,"<")&&cmp<0)||(!strcmp(op,"<=")&&cmp<=0)||((!strcmp(op,"=")||!strcmp(op,"=="))&&cmp==0)||(!strcmp(op,"!=")&&cmp!=0);
}
bool trg_vm_database_command(trg_vm_database **state,const char *source,const trg_vm_host_api *host){
 if(!state||!source)return false;char *line=db_copy(source);if(!line)return false;char *cursor=line,*root=db_next(&cursor),*op=db_next(&cursor),*name=NULL;bool ok=false;
 if(!root||!op)goto done;
 if(!strcmp(root,"database")){
  if(!strcmp(op,"open")){name=db_next(&cursor);if(!name)goto done;char *path=trg_vm_resolve_project_path(name);if(!path)goto done;trg_vm_database *fresh=(trg_vm_database*)calloc(1,sizeof(*fresh));if(!fresh){free(path);goto done;}fresh->path=path;fresh->opened=true;if(!db_load(fresh)){trg_vm_database_destroy(&fresh);goto done;}trg_vm_database_destroy(state);*state=fresh;ok=true;}
  else if(!strcmp(op,"save"))ok=*state&&db_save(*state);
 }else if(!strcmp(root,"table")){
  name=db_next(&cursor);if(!op||!name||!*state)goto done;trg_vm_database *db=*state;db_table *t=db_find(db,name);
  if(!strcmp(op,"create")&&!t&&db->count<64){db_table created={0};created.name=db_copy(name);char *col;while((col=db_next(&cursor))!=NULL){if(created.column_count>=128){free(col);break;}char **grown=(char**)realloc(created.columns,(created.column_count+1)*sizeof(char*));if(!grown){free(col);break;}created.columns=grown;created.columns[created.column_count++]=col;cap++;}if(created.name&&created.column_count&&db->count<64){db_table *grown=(db_table*)realloc(db->tables,(db->count+1)*sizeof(db_table));if(grown){db->tables=grown;db->tables[db->count++]=created;ok=true;}else db_table_destroy(&created);}else db_table_destroy(&created);}
  else if(!strcmp(op,"count")&&t){char *dest=db_next(&cursor);if(dest)ok=db_set(host,dest,TRG_VM_HOST_NUMBER,NULL,(double)t->row_count);free(dest);}
 }else if(!strcmp(root,"row")||!strcmp(root,"record")){
  name=db_next(&cursor);if(!op||!name||!*state)goto done;db_table *t=db_find(*state,name);if(!t)goto done;
  if(!strcmp(op,"add")){char **row=(char**)calloc(t->column_count,sizeof(char*));if(!row)goto done;bool valid=true;for(size_t i=0;i<t->column_count;i++){row[i]=db_copy("");if(!row[i])valid=false;}char *col;while(valid&&(col=db_next(&cursor))!=NULL){char *value=db_next(&cursor);int ci=db_col(t,col);free(col);if(!value||ci<0){free(value);valid=false;break;}free(row[ci]);row[ci]=value;}if(valid&&t->row_count<1000000u){if(t->row_count==t->row_capacity){size_t cap=t->row_capacity?t->row_capacity*2:8;char ***grown=(char***)realloc(t->rows,cap*sizeof(char**));if(!grown)valid=false;else{t->rows=grown;t->row_capacity=cap;}}if(valid){t->rows[t->row_count++]=row;row=NULL;ok=true;}}if(row){for(size_t i=0;i<t->column_count;i++)free(row[i]);free(row);}}
  else if(!strcmp(op,"get")){char *ix=db_next(&cursor),*col=db_next(&cursor),*dest=db_next(&cursor);size_t index=0;int ci=col?db_col(t,col):-1;if(ix&&dest&&db_index(ix,&index)&&index<t->row_count&&ci>=0)ok=db_set(host,dest,TRG_VM_HOST_WORD,t->rows[index][ci],0);free(ix);free(col);free(dest);}
  else if(!strcmp(op,"update")){char *ix=db_next(&cursor),*col=db_next(&cursor),*value=db_next(&cursor);size_t index=0;int ci=col?db_col(t,col):-1;if(ix&&value&&db_index(ix,&index)&&index<t->row_count&&ci>=0){free(t->rows[index][ci]);t->rows[index][ci]=value;value=NULL;ok=true;}free(ix);free(col);free(value);}
  else if(!strcmp(op,"delete")){char *ix=db_next(&cursor);size_t index=0;if(ix&&db_index(ix,&index)&&index<t->row_count){for(size_t i=0;i<t->column_count;i++)free(t->rows[index][i]);free(t->rows[index]);if(index+1<t->row_count)memmove(&t->rows[index],&t->rows[index+1],(t->row_count-index-1)*sizeof(char**));t->row_count--;ok=true;}free(ix);}
 }else if(!strcmp(root,"query")){
  name=db_copy(op);if(!name)goto done;char *col=db_next(&cursor),*cmp=db_next(&cursor),*target=db_next(&cursor),*dest=db_next(&cursor);db_table *t=*state&&name?db_find(*state,name):NULL;int ci=t&&col?db_col(t,col):-1;
  if(t&&ci>=0&&cmp&&target&&dest){size_t count=0,used=0,cap=1;char *indices=(char*)calloc(1,1);bool valid=indices!=NULL;if(indices){for(size_t i=0;valid&&i<t->row_count;i++)if(db_compare(t->rows[i][ci],cmp,target)){char num[32];int n=snprintf(num,sizeof(num),"%s%zu",count?",":"",i);if(n<0||(size_t)n>SIZE_MAX-used){valid=false;break;}if(used+(size_t)n+1>cap){size_t next=cap;while(next<used+(size_t)n+1){if(next>SIZE_MAX/2){valid=false;break;}next*=2;}if(!valid)break;char *grown=(char*)realloc(indices,next);if(!grown){valid=false;break;}indices=grown;cap=next;}memcpy(indices+used,num,(size_t)n);used+=(size_t)n;indices[used]=0;count++;}if(valid){bool a=db_set(host,"query_count",TRG_VM_HOST_NUMBER,NULL,(double)count);bool b=db_set(host,dest,TRG_VM_HOST_WORD,indices,0);ok=a&&b;}free(indices);}}
  free(col);free(cmp);free(target);free(dest);
 }
done:free(root);free(op);free(name);free(line);return ok;
}
