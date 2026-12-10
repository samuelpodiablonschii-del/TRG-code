#include "trg_vm.h"
#include <stdlib.h>
#include <string.h>

typedef struct net_request {char *id;char *response;char *status;} net_request;
struct trg_vm_network_state {net_request *items;size_t count,capacity,serial;};
static char *net_copy(const char *s){size_t n=strlen(s);char *p=(char*)malloc(n+1);if(p)memcpy(p,s,n+1);return p;}
static char *net_next(char **cursor){while(**cursor==' '||**cursor=='\t')(*cursor)++;if(!**cursor)return NULL;char *start=*cursor;if(**cursor=='"'){(*cursor)++;start=*cursor;while(**cursor&&**cursor!='"'){if(**cursor=='\\'&&(*cursor)[1])(*cursor)++;(*cursor)++;}size_t n=(size_t)(*cursor-start);char *out=(char*)malloc(n+1);if(!out)return NULL;memcpy(out,start,n);out[n]=0;if(**cursor=='"')(*cursor)++;return out;}while(**cursor&&**cursor!=' '&&**cursor!='\t')(*cursor)++;size_t n=(size_t)(*cursor-start);char *out=(char*)malloc(n+1);if(!out)return NULL;memcpy(out,start,n);out[n]=0;return out;}
static net_request *net_find(trg_vm_network_state *state,const char *id){for(size_t i=0;i<state->count;i++)if(strcmp(state->items[i].id,id)==0)return &state->items[i];return NULL;}
static bool net_set(const trg_vm_host_api *host,const char *name,const char *text){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_WORD;v.text=text;v.text_length=strlen(text);return host&&host->set&&host->set(host->context,name,strlen(name),&v);}
static bool net_get(const trg_vm_host_api *host,const char *name,char **text){trg_vm_host_value v={0};if(!host||!host->get||!host->get(host->context,name,strlen(name),&v)||v.kind!=TRG_VM_HOST_WORD)return false;*text=(char*)malloc(v.text_length+1);if(!*text)return false;memcpy(*text,v.text?v.text:"",v.text_length);(*text)[v.text_length]=0;return true;}
static bool net_valid_url(const char *url){const char *host=NULL;if(strncmp(url,"http://",7)==0)host=url+7;else if(strncmp(url,"https://",8)==0)host=url+8;else return false;if(!*host||*host=='/'||*host=='?'||*host=='#')return false;for(const char *p=host;*p&&*p!='/'&&*p!='?'&&*p!='#';p++)if(*p==' ')return false;return true;}
void trg_vm_network_destroy(trg_vm_network_state **state){if(!state||!*state)return;for(size_t i=0;i<(*state)->count;i++){free((*state)->items[i].id);free((*state)->items[i].response);free((*state)->items[i].status);}free((*state)->items);free(*state);*state=NULL;}
/* 1 = handled locally, 0 = delegate to the host transport, -1 = invalid command/state. */
int trg_vm_network_command(trg_vm_network_state **state,const char *source,const trg_vm_host_api *host){
 if(!state||!source)return -1;char *line=net_copy(source);if(!line)return -1;char *cursor=line,*command=net_next(&cursor),*first=net_next(&cursor),*second=NULL,*third=NULL;int result=-1;
 if(!command)goto done;
 if(strcmp(command,"http_get_async")==0){
  second=net_next(&cursor);if(!first||!second)goto done;
  if(net_valid_url(first)){result=0;goto done;}
  if(!*state){*state=(trg_vm_network_state*)calloc(1,sizeof(**state));if(!*state)goto done;}
  trg_vm_network_state *s=*state;if(s->count>=128)goto done;
  if(s->count==s->capacity){size_t cap=s->capacity?s->capacity*2:8;net_request *items=(net_request*)realloc(s->items,cap*sizeof(*items));if(!items)goto done;s->items=items;s->capacity=cap;}
  char id[48];snprintf(id,sizeof(id),"trg-http-%zu",++s->serial);char *id_copy=net_copy(id),*response=net_copy(""),*status=net_copy("error");if(!id_copy||!response||!status){free(id_copy);free(response);free(status);goto done;}
  s->items[s->count++]=(net_request){id_copy,response,status};result=net_set(host,second,id)?1:-1;
 }else if(strcmp(command,"http_result")==0){
  second=net_next(&cursor);third=net_next(&cursor);char *status_name=net_next(&cursor);if(!first||!second||!third||!status_name){free(status_name);goto done;}
  char *id=NULL;if(!net_get(host,first,&id)){free(status_name);goto done;}net_request *request=*state?net_find(*state,id):NULL;free(id);
  if(request){bool a=net_set(host,second,request->response),b=net_set(host,status_name,request->status);result=a&&b?1:-1;}else result=0;free(status_name);
 }else if(strcmp(command,"http_forget")==0){
  if(!first)goto done;char *id=NULL;if(!net_get(host,first,&id))goto done;
  if(*state){for(size_t i=0;i<(*state)->count;i++)if(strcmp((*state)->items[i].id,id)==0){free((*state)->items[i].id);free((*state)->items[i].response);free((*state)->items[i].status);if(i+1<(*state)->count)memmove(&(*state)->items[i],&(*state)->items[i+1],((*state)->count-i-1)*sizeof(net_request));(*state)->count--;result=1;break;}}
  free(id);if(result<0)result=0;
 }
done:free(command);free(first);free(second);free(third);free(line);return result;
}
