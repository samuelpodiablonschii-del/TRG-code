#include "trg_runtime.h"
#include <string.h>
trg_value trg_value_nil(void){trg_value v;memset(&v,0,sizeof(v));v.type=TRG_VALUE_NIL;return v;}
trg_value trg_value_boolean(bool x){trg_value v=trg_value_nil();v.type=TRG_VALUE_BOOLEAN;v.as.boolean=x;return v;}
trg_value trg_value_number(double x){trg_value v=trg_value_nil();v.type=TRG_VALUE_NUMBER;v.as.number=x;return v;}
trg_value trg_value_color(uint32_t x){trg_value v=trg_value_nil();v.type=TRG_VALUE_COLOR;v.as.color=x;return v;}
bool trg_value_make_string(trg_value*v,const char*t,const trg_allocator*a){if(!v||!t)return false;*v=trg_value_nil();if(!trg_string_from_cstr(&v->as.string,t,a))return false;v->type=TRG_VALUE_STRING;return true;}
bool trg_value_copy(trg_value*d,const trg_value*s){if(!d||!s)return false;if(d==s)return true;*d=trg_value_nil();if(s->type==TRG_VALUE_STRING){if(!trg_string_clone(&d->as.string,&s->as.string))return false;}else d->as=s->as;d->type=s->type;return true;}
void trg_value_destroy(trg_value*v){if(!v)return;if(v->type==TRG_VALUE_STRING)trg_string_destroy(&v->as.string);*v=trg_value_nil();}
const char *trg_value_type_name(trg_value_type t){switch(t){case TRG_VALUE_NIL:return "nil";case TRG_VALUE_BOOLEAN:return "boolean";case TRG_VALUE_NUMBER:return "number";case TRG_VALUE_STRING:return "word";case TRG_VALUE_COLOR:return "color";default:return "invalid";}}
