#include "trg_vm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct output { char text[2048]; size_t length; } output;
static void write_out(void *ctx,const char *s,size_t n){output *o=(output*)ctx;if(o->length+n<sizeof(o->text)){memcpy(o->text+o->length,s,n);o->length+=n;o->text[o->length]=0;}}
static bool read_in(void *ctx,const char *prompt,size_t pn,char *buf,size_t cap,size_t *written){(void)ctx;(void)prompt;(void)pn;const char *s="TRG";size_t n=strlen(s);if(n>cap)return false;memcpy(buf,s,n);*written=n;return true;}
static trg_vm_program *compile(const char *source){trg_vm_program *p=NULL;trg_diagnostic d;if(!trg_vm_compile(source,strlen(source),"vm-smoke.trg",&p,&d)){fprintf(stderr,"COMPILE %d line %zu: %s\n",d.code,d.line,d.message);return NULL;}return p;}
static bool load_module(void *ctx,const char *name,size_t n){output *o=(output*)ctx;if(!((n==3&&!memcmp(name,"all",3))||(n==4&&!memcmp(name,"math",4))||(n==6&&!memcmp(name,"string",6))||(n==4&&!memcmp(name,"data",4))))return false;o->length=(size_t)snprintf(o->text,sizeof(o->text),"module:%.*s",(int)n,name);return true;}
static bool execute_command(void *ctx,const char *source,size_t n,const trg_vm_host_api *host){output *o=(output*)ctx;o->length=(size_t)snprintf(o->text,sizeof(o->text),"command:%.*s ",(int)n,source);trg_vm_host_value current={0},width={TRG_VM_HOST_NUMBER,800.0,NULL,0,false};return host&&host->get&&host->set&&host->get(host->context,"window_width",12,&current)&&current.kind==TRG_VM_HOST_NUMBER&&current.number==0.0&&host->set(host->context,"window_width",12,&width);}
int main(void){
 output o={{0},0};trg_vm_io io={write_out,read_in,&o,NULL,NULL};trg_diagnostic d;trg_vm_program *p=NULL;
 const char serialized_source[]="define multiply num value (\n return value * 7\n)\nnum value = 6\nmultiply value -> result\nsay result\n";
 p=compile(serialized_source);assert(p);assert(trg_vm_program_write(p,"trg-c-smoke.trgc",&d));trg_vm_program_destroy(p);p=NULL;assert(trg_vm_program_read("trg-c-smoke.trgc",&p,&d));memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"42")==0);trg_vm_program_destroy(p);remove("trg-c-smoke.trgc");
 FILE *file_fixture=fopen("trg-c-file-source.txt","wb");assert(file_fixture);fputs("alpha",file_fixture);fclose(file_fixture);
 const char directory_commands[]="file is_directory \".\" root_dir\nfile list \".\" entries\nlength entries entry_count\nfile mkdir \"trg-c-smoke-dir\"\nfile is_directory \"trg-c-smoke-dir\" made_dir\nfile rmdir \"trg-c-smoke-dir\"\ntest assert root_dir = true\ntest assert made_dir = true\ntest assert entry_count > 0\n";
 p=compile(directory_commands);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));trg_vm_program_destroy(p);
 const char file_commands[]="file read \"trg-c-file-source.txt\" initial\nfile append \"trg-c-file-source.txt\" \" beta\"\nfile size \"trg-c-file-source.txt\" bytes\nfile exists \"trg-c-file-source.txt\" present\nfile copy \"trg-c-file-source.txt\" \"trg-c-file-copy.txt\"\nfile read \"trg-c-file-copy.txt\" copied\nfile write \"trg-c-file-written.txt\" \"done\"\nfile move \"trg-c-file-written.txt\" \"trg-c-file-moved.txt\"\nfile delete \"trg-c-file-moved.txt\"\nsay initial / bytes / present / copied\n";
 p=compile(file_commands);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"alpha 10 true alpha beta")==0);trg_vm_program_destroy(p);remove("trg-c-file-source.txt");remove("trg-c-file-copy.txt");
 const char src[]="var n = 2\nloop n < 5 (\n say n\n n = n + 1\n)\nif n = 4 (\n say \"bad\"\n) else if n = 5 (\n say \"done\"\n) else (\n say \"fallback\"\n)\nword name = \"Sam\"\nsay \"name:\" / name\nask \"Input name:\" answer\nsay answer\nsay (2 + 3 * 4)\n";
 FILE *csv=fopen("trg-c-data-smoke.csv","wb");assert(csv);fputs("name,score,grade\nAda,90,A\nBen,75,B\nCy,80,A\nDee,95,A\n",csv);fclose(csv);
 csv=fopen("trg-c-departments-smoke.csv","wb");assert(csv);fputs("grade,room\nA,101\nB,202\nC,303\n",csv);fclose(csv);
 const char ai_commands[]="add (ai)\nai network gate 2;4;1\nai teach gate 0;0 0\nai teach gate 0;1 1\nai teach gate 1;0 1\nai teach gate 1;1 1\nai train gate 4000 0.4\ntoggle positive\ntoggle negative\ntoggle restored_positive\nai classify gate 1;0 positive\nai classify gate 0;0 negative\nai save gate trg-c-ai-smoke.bin\nai load trg-c-ai-smoke.bin restored\nai classify restored 1;0 restored_positive\nnum accuracy\nnum mse\nai evaluate gate accuracy mse\nsay positive / negative / restored_positive\n";
 p=compile(ai_commands);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"true false true")==0);trg_vm_program_destroy(p);remove("trg-c-ai-smoke.bin");
 const char dataframe_commands[]="data load \"trg-c-data-smoke.csv\" scores\ndata rows scores row_count\ndata columns scores column_count\ndata mean scores score average\ndata median scores score median_score\ndata std scores score deviation\ndata sum scores score total_score\ndata min scores score minimum_score\ndata max scores score maximum_score\ndata filter scores score > 80 high\ndata rows high high_count\ndata sort scores score asc\ndata unique scores grade grades\ndata group scores grade grade_counts\ndict_get grade_counts \"A\" a_count\ndict_get grade_counts \"B\" b_count\ndata aggregate scores grade score sum grade_totals\ndata aggregate scores grade score mean grade_averages\ndata aggregate scores grade score count grade_sizes\ndict_get grade_totals \"A\" a_total\ndict_get grade_totals \"B\" b_total\ndict_get grade_averages \"A\" a_average\ndict_get grade_sizes \"A\" a_size\ndict_get grade_sizes \"B\" b_size\ndata pivot scores grade name score pivoted\ndata rows pivoted pivot_rows\ndata columns pivoted pivot_columns\ndata load \"trg-c-departments-smoke.csv\" departments\ndata join scores departments grade grade joined\ndata rows joined joined_count\nsay row_count / column_count / average / median_score / total_score / minimum_score / maximum_score / high_count / grades / a_count / b_count / a_total / b_total / a_average / a_size / b_size / pivot_rows / pivot_columns / joined_count\ndata save high \"trg-c-data-output.csv\"\ndata show high\ndata show pivoted\n";
 p=compile(dataframe_commands);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));const char expected_dataframe[]="4 3 85 85 340 75 95 2 A, B 3 1 265 75 88.3333333333333 3 1 2 5 4";assert(strncmp(o.text,expected_dataframe,strlen(expected_dataframe))==0);assert(strstr(o.text,"name | score | grade")!=NULL);assert(strstr(o.text,"grade | Ada | Ben | Cy | Dee")!=NULL);assert(strstr(o.text,"A | 90 | 0 | 80 | 95")!=NULL);trg_vm_program_destroy(p);
 csv=fopen("trg-c-data-output.csv","rb");assert(csv);fclose(csv);remove("trg-c-data-smoke.csv");remove("trg-c-departments-smoke.csv");remove("trg-c-data-output.csv");
 p=compile(src);assert(p&&trg_vm_instruction_count(p)>10);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"234donename: SamTRG14")==0);trg_vm_program_destroy(p);
 const char loops[]="num i = 0\nloop i < 10 (\n i = i + 1\n if i = 2 (\n  continue\n )\n if i = 5 (\n  break\n )\n say i\n)\n";
 p=compile(loops);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"134")==0);trg_vm_program_destroy(p);
 const char for_each[]="list values = 2, 4, 6\nfor each item in values (\n say item\n)\n";
 p=compile(for_each);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"246")==0);trg_vm_program_destroy(p);
 const char defaults[]="num count\nword title\nbool ready\nsay count / ready\n";
 p=compile(defaults);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"0 false")==0);trg_vm_program_destroy(p);
 const char undeclared[]="num value = missing\n";p=NULL;assert(!trg_vm_compile(undeclared,strlen(undeclared),"undeclared.trg",&p,&d));assert(p==NULL);
 const char duplicate[]="num total\nword total\n";p=NULL;assert(!trg_vm_compile(duplicate,strlen(duplicate),"duplicate.trg",&p,&d));assert(p==NULL);
 const char wrong_type[]="num total = \"not a number\"\n";p=compile(wrong_type);assert(p);assert(!trg_vm_run(p,&io,&d));assert(d.code==TRG_ERROR_TYPE);trg_vm_program_destroy(p);
 const char short_circuit[]="bool no = false and (1 / 0 = 0)\nbool yes = true or (1 / 0 = 0)\nsay no / yes\n";p=compile(short_circuit);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"false true")==0);trg_vm_program_destroy(p);
 const char nonfinite[]="say 1e308 ^ 2\n";p=compile(nonfinite);assert(p);assert(!trg_vm_run(p,&io,&d));assert(d.code==TRG_ERROR_RUNTIME);trg_vm_program_destroy(p);
 const char commands[]="num count = 9\nincrease count\ndecrease count 2\nset count = 5\nsay sqrt(81) / count\n";p=compile(commands);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"9 5")==0);trg_vm_program_destroy(p);
 const char stop_program[]="say \"A\"\nstop\nsay \"B\"\n";p=compile(stop_program);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"A")==0);trg_vm_program_destroy(p);
 const char word_toggle[]="word title = Portable TRG VM\ntoggle ready\ntoggle enabled = true\nsay title / ready / enabled\n";
 p=compile(word_toggle);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"Portable TRG VM false true")==0);trg_vm_program_destroy(p);
 const char repeat_loop[]="num total = 0\nrepeat 3 (\n increase total\n say total\n)\nnum while_count = 0\nwhile while_count < 2 (\n increase while_count\n)\nsay while_count\n";
 p=compile(repeat_loop);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"1232")==0);trg_vm_program_destroy(p);
 const char repeat_bounds[]="num total = 0\nrepeat 0 (\n increase total\n)\nrepeat 1 (\n increase total\n)\nsay total\n";
 p=compile(repeat_bounds);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"1")==0);trg_vm_program_destroy(p);
 const char repeat_continue[]="num total = 0\nrepeat 3 (\n increase total\n continue\n)\nsay total\n";
 p=compile(repeat_continue);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"3")==0);trg_vm_program_destroy(p);
 const char try_continue[]="num index = 0\nloop index < 2 (\n try (\n  increase index\n  continue\n )\n catch failure (\n  say failure\n )\n)\nsay error_count\n";
 p=compile(try_continue);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"0")==0);trg_vm_program_destroy(p);
 const char function_try[]="define safe_divide num n (\n try (\n  return 10 / n\n )\n catch problem (\n  return -1\n )\n)\nsafe_divide 0 -> result\nsay result\n";
 p=compile(function_try);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"-1")==0);trg_vm_program_destroy(p);
 const char exceptions[]="try (\n throw \"boom\"\n)\ncatch failure (\n num observed = error_count\n say failure / observed\n)\n";
 p=compile(exceptions);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"boom 1")==0);trg_vm_program_destroy(p);
 const char caught_division[]="try (\n num bad = 1 / 0\n)\ncatch problem (\n say problem\n)\n";
 p=compile(caught_division);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"division by zero")==0);trg_vm_program_destroy(p);
 const char factorial[]="define factorial num n (\n if n <= 1 (\n  return 1\n )\n return n * factorial(n - 1)\n)\nnum answer = factorial(5)\nsay answer\n";
 p=compile(factorial);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"120")==0);trg_vm_program_destroy(p);
 const char function_alias[]="define multiply num a num b (\n return a * b\n)\nfunction product = multiply\nproduct 3 4 -> result\nsay result\n";
 p=compile(function_alias);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"12")==0);trg_vm_program_destroy(p);
 const char diagnostics[]="num value = 12\nassert value > 0\nassert_equal value 12\ntype_of value kind\nformat_number value rendered\nsay kind / rendered\n";
 p=compile(diagnostics);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"number 12")==0);trg_vm_program_destroy(p);
 const char failed_assert[]="assert false\n";p=compile(failed_assert);assert(p);assert(!trg_vm_run(p,&io,&d));assert(d.code==TRG_ERROR_RUNTIME);trg_vm_program_destroy(p);
 const char text_queries[]="word phrase = \"hello hello\"\nstarts_with phrase \"he\" begins\nends_with phrase \"lo\" ends\ncount_text phrase \"hello\" occurrences\nsay begins / ends / occurrences\n";
 p=compile(text_queries);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"true true 2")==0);trg_vm_program_destroy(p);
 const char split_join[]="split \"red,green,blue\" \",\" parts\njoin parts \"|\" combined\nsay combined\n";
 p=compile(split_join);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"red|green|blue")==0);trg_vm_program_destroy(p);
 const char string_tools[]="word text = \"  hello  \"\ntrim text cleaned\ncontains cleaned \"ell\" has\nindex_of cleaned \"l\" position\nsubstring cleaned 1 3 middle\nreplace cleaned \"ell\" \"ipp\" changed\nsay cleaned / has / position / middle / changed\n";
 p=compile(string_tools);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"hello true 2 ell hippo")==0);trg_vm_program_destroy(p);
 const char map_filter[]="define double num n (\n return n * 2\n)\ndefine is_even num n (\n return n % 2 = 0\n)\nlist values = 1, 2, 3, 4\nmap values double doubled\nfilter values is_even evens\nsay doubled / evens\n";
 p=compile(map_filter);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"2, 4, 6, 8 2, 4")==0);trg_vm_program_destroy(p);
 const char list_algorithms[]="list numbers = 3, 1, 2, 2\nsort numbers\nunique numbers\ninsert numbers 1 9\nsay numbers\n";
 p=compile(list_algorithms);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"1, 9, 2, 3")==0);trg_vm_program_destroy(p);
 const char stack_queue[]="stack values\nstack_push values \"a\"\nstack_push values \"b\"\nstack_peek values top\nstack_pop values popped\nqueue pending\nqueue_enqueue pending \"x\"\nqueue_enqueue pending \"y\"\nqueue_peek pending first\nqueue_dequeue pending removed\nsay top / popped / first / removed\n";
 p=compile(stack_queue);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"b b x x")==0);trg_vm_program_destroy(p);
 const char dictionaries[]="dictionary inventory\ndict_set inventory \"apples\" 4\ndict_get inventory \"apples\" count\ndict_has inventory \"oranges\" exists\ndict_set inventory \"pears\" 8\ndict_remove inventory \"pears\"\ndict_set inventory display.theme \"purple\"\ndict_get inventory display.theme theme\ndict_count inventory size\nset_create tags\nset_add tags \"one\"\nset_add tags \"two\"\nset_add tags \"one\"\nset_has tags \"two\" has_two\nset_count tags tag_count\nsay count / exists / size / has_two / tag_count / theme\n";
 p=compile(dictionaries);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"4 false 2 true 2 purple")==0);trg_vm_program_destroy(p);
 const char import_source[]="add (all)\n";
 p=compile(import_source);assert(p);memset(&o,0,sizeof(o));assert(!trg_vm_run(p,&io,&d));assert(strstr(d.message,"module loader")!=NULL);trg_vm_program_destroy(p);
 const char extension_source[]="window_open Main\n";
 p=compile(extension_source);assert(p);memset(&o,0,sizeof(o));assert(!trg_vm_run(p,&io,&d));assert(strstr(d.message,"command handler")!=NULL);trg_vm_program_destroy(p);
 io.load_module=load_module;io.execute_command=execute_command;
 const char import_success[]="add (all)\n";
 p=compile(import_success);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"module:all")==0);trg_vm_program_destroy(p);
 const char use_success[]="use math\n";
 p=compile(use_success);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"module:math")==0);trg_vm_program_destroy(p);
 const char command_success[]="window_open Main\n";
 p=compile(command_success);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"command:window_open Main 800")==0);trg_vm_program_destroy(p);
 io.load_module=NULL;io.execute_command=NULL;
 const char colors[]="color background\ncolor accent = #FF00FF80\nboolean ready\ntype_of accent kind\nsay background / accent / ready / kind\n";
 p=compile(colors);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"#FFFFFFFF #FF00FF80 false color")==0);trg_vm_program_destroy(p);
 const char lists[]="list inventory = 1, 2, 3\nappend inventory 4\nget inventory 1 second\nlength inventory count\nreverse inventory\nsay inventory / second / count\n";
 p=compile(lists);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"4, 3, 2, 1 2 4")==0);trg_vm_program_destroy(p);
 const char nested_lists[]="list inner = 2, 3\nlist outer = 1\nappend outer inner\nsay outer\n";
 p=compile(nested_lists);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"1, 2, 3")==0);trg_vm_program_destroy(p);
 const char list_pop[]="list values = 7, 8\npop values last\nsay last\n";
 p=compile(list_pop);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"8")==0);trg_vm_program_destroy(p);
 const char foreach_list[]="list names = \"A\", \"B\", \"C\"\nfor each item in names (\n say item\n)\n";
 p=compile(foreach_list);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"ABC")==0);trg_vm_program_destroy(p);
 const char forward_closures[]="forward_add 5 -> forward_result\nsay forward_result\ndefine forward_add value (\n return value + 2\n)\nnum private_value = 7\ndefine add_bonus amount (\n num private_value = 100\n return amount + 5\n)\nadd_bonus 3 -> bonus\nsay bonus\nsay private_value\ndefine double_value value (\n return value * 2\n)\ndefine compute_value value (\n double_value value -> intermediate\n return intermediate + 1\n)\ncompute_value 4 -> computed\nsay computed\ndefine factorial n (\n if n <= 1 (\n  return 1\n )\n decrease n\n factorial n -> partial\n return partial * (n + 1)\n)\nfactorial 5 -> factorial_result\nsay factorial_result\nnum closure_offset = 7\nlambda add_offset value (\n return value + closure_offset\n)\nadd_offset 5 -> closure_result\nfunction add_offset_alias = add_offset\nadd_offset_alias 3 -> alias_result\nsay closure_result\nsay alias_result\nnum closure_counter = 0\nlambda increment_counter amount (\n closure_counter = closure_counter + amount\n return closure_counter\n)\nincrement_counter 2 -> first_count\nincrement_counter 3 -> second_count\nsay first_count\nsay second_count\n";
 p=compile(forward_closures);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"7 8 7 9 120 12 10 2 5")==0);trg_vm_program_destroy(p);
 const char functions[]="define sum_two num a num b (\n return a + b\n)\nsum_two 4 5 -> total\nsay total\n";
 p=compile(functions);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"9")==0);trg_vm_program_destroy(p);
 const char recursion[]="define sum num n (\n if n <= 0 (\n  return 0\n )\n num prior = n - 1\n sum prior -> subtotal\n return n + subtotal\n)\nsum 5 -> answer\nsay answer\n";
 p=compile(recursion);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"15")==0);trg_vm_program_destroy(p);
 const char math_commands[]="math sin 0 sine\nmath cos 0 cosine\nmath abs -4 absolute\nmath floor 3.9 down\nmath ceil 3.1 up\nmath min 9 2 minimum\nmath max 9 2 maximum\nmath clamp 12 0 10 bounded\nmath distance 0 0 3 4 distance_value\nmath add 2 3 added_math\nmath subtract 9 4 subtracted_math\nmath multiply 3 4 multiplied_math\nmath divide 12 3 divided_math\nadd_numbers 4 5 added\nsquare_root 81 root\nfind \"alphabet\" \"pha\" found\nreplace_text \"hello world\" \"world\" \"TRG\" replaced\nsay sine / cosine / absolute / down / up / minimum / maximum / bounded / distance_value / added_math / subtracted_math / multiplied_math / divided_math / added / root / found / replaced\n";
 p=compile(math_commands);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"0 1 4 3 4 2 9 10 5 5 5 12 4 9 9 true hello TRG")==0);trg_vm_program_destroy(p);
 const char test_helpers[]="num present = 3\nexists present does_exist\nexists absent does_not_exist\nformat_number 12.345 2 rounded\ntest begin \"helpers\"\ntest assert does_exist = true\ntest assert does_not_exist = false\ntest equal rounded \"12.35\"\nsay does_exist / does_not_exist / rounded\ntest summary\n";
 p=compile(test_helpers);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"true false 12.35 All tests passed")==0);trg_vm_program_destroy(p);
 const char dynamic_code[]="num shared = 1\ncode snippet = \"shared = shared + 4\\nnum local = 8\\nsay shared / local\"\nrun snippet\nsay shared\n";
 p=compile(dynamic_code);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"5 85")==0);trg_vm_program_destroy(p);
 const char interpolation[]="word user = \"Ada\"\nword greeting\nformat \"Welcome, ${user}!\" greeting\nsay greeting\nsay \"Hello, ${user}\"\n";
 p=compile(interpolation);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"Welcome, Ada! Hello, Ada")==0);trg_vm_program_destroy(p);
 const char unquoted[]="say Hello from TRG\nword name = \"Sam\"\nsay Welcome / name\n";
 p=compile(unquoted);assert(p);memset(&o,0,sizeof(o));assert(trg_vm_run(p,&io,&d));assert(strcmp(o.text,"Hello from TRG Welcome Sam")==0);trg_vm_program_destroy(p);
 puts("TRG C bytecode VM smoke tests passed.");return 0;
}
