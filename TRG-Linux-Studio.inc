// Native Linux TRG Studio editor. Included by TRG.cpp after the SDL2 runtime.
#ifdef __linux__

namespace trg_linux_studio {

struct EditorState {
    std::string source;
    std::filesystem::path path;
    bool dirty=false;
    bool pathPrompt=false;
    bool promptSave=false;
    std::string pathText;
    std::string status="Ready";
    std::string output="TRG Studio ready.  F5 runs the current source.";
    std::size_t cursor=0;
    std::size_t anchor=0;
    int firstLine=0;
    int horizontalOffset=0;
    int outputScroll=0;
    int fontSize=16;
    int theme=0;
    int debugStep=0;
    std::size_t debugStepDepth=0;
    std::size_t currentLine=1;
    bool debugActive=false;
    bool completionVisible=false;
    std::vector<std::string> completions;
    std::unordered_set<std::size_t> breakpoints;
    std::vector<std::string> undo;
    std::vector<std::string> redo;
};

static void drawEditor(SDL_Renderer*,EditorState&,int,int,TTF_Font*,TTF_Font*);

static std::vector<std::string> linesOf(const std::string& s) {
    std::vector<std::string> out;
    std::istringstream in(s);
    std::string line;
    while(std::getline(in,line)) out.push_back(line);
    if(out.empty() || (!s.empty() && s.back()=='\n')) out.push_back("");
    return out;
}
static std::size_t lineStart(const std::string& s,std::size_t p) {
    p=std::min(p,s.size());
    if(p==0)return 0;
    const auto n=s.rfind('\n',p==0?0:p-1);
    return n==std::string::npos?0:n+1;
}
static std::size_t lineEnd(const std::string& s,std::size_t p) {
    const auto n=s.find('\n',std::min(p,s.size()));
    return n==std::string::npos?s.size():n;
}
static int lineNumber(const std::string& s,std::size_t p) {
    return 1+static_cast<int>(std::count(s.begin(),s.begin()+static_cast<std::ptrdiff_t>(std::min(p,s.size())),'\n'));
}
static int columnNumber(const std::string& s,std::size_t p) {
    return 1+static_cast<int>(std::min(p,s.size())-lineStart(s,p));
}
static std::size_t previousUtf8(const std::string& s,std::size_t p) {
    if(!p) return 0;
    --p;
    while(p>0 && (static_cast<unsigned char>(s[p])&0xC0)==0x80) --p;
    return p;
}
static std::size_t nextUtf8(const std::string& s,std::size_t p) {
    if(p>=s.size()) return s.size();
    ++p;
    while(p<s.size() && (static_cast<unsigned char>(s[p])&0xC0)==0x80) ++p;
    return p;
}
static void remember(EditorState& e) {
    if(e.undo.empty() || e.undo.back()!=e.source) e.undo.push_back(e.source);
    if(e.undo.size()>80) e.undo.erase(e.undo.begin());
    e.redo.clear();
}
static void eraseSelection(EditorState& e) {
    if(e.cursor==e.anchor) return;
    const auto a=std::min(e.cursor,e.anchor),b=std::max(e.cursor,e.anchor);
    e.source.erase(a,b-a); e.cursor=e.anchor=a;
}
static void insertText(EditorState& e,const std::string& value) {
    if(value.empty()) return;
    remember(e); eraseSelection(e);
    e.source.insert(e.cursor,value); e.cursor+=value.size(); e.anchor=e.cursor; e.dirty=true;
}
static bool load(EditorState& e,const std::filesystem::path& path) {
    std::ifstream in(path,std::ios::binary);
    if(!in){e.status="Cannot open: "+path.string();return false;}
    std::ostringstream data; data<<in.rdbuf();
    e.source=data.str(); e.path=std::filesystem::absolute(path);
    e.cursor=e.anchor=0;e.firstLine=0;e.dirty=false;e.undo.clear();e.redo.clear();
    e.status="Opened "+e.path.filename().string();return true;
}
static bool save(EditorState& e,const std::filesystem::path& target={}) {
    const auto path=target.empty()?e.path:target;
    if(path.empty()){e.pathPrompt=true;e.promptSave=true;e.pathText="";e.status="Enter a file path to save.";return false;}
    std::error_code ec;
    if(!path.parent_path().empty()) std::filesystem::create_directories(path.parent_path(),ec);
    auto temp=path; temp += ".trg-tmp";
    { std::ofstream out(temp,std::ios::binary|std::ios::trunc);
      if(!out){e.status="Cannot write: "+temp.string();return false;}
      out.write(e.source.data(),static_cast<std::streamsize>(e.source.size()));
      if(!out){e.status="Write failed.";return false;} }
    std::filesystem::rename(temp,path,ec);
    if(ec){std::filesystem::remove(path,ec);ec.clear();std::filesystem::rename(temp,path,ec);}
    if(ec){e.status="Save failed: "+ec.message();return false;}
    e.path=std::filesystem::absolute(path);e.dirty=false;
    e.status="Saved "+e.path.filename().string();return true;
}
static void openPrompt(EditorState& e,bool saving) {
    if(!saving && e.dirty){e.status="Save current changes first (Ctrl+S) before opening another file.";return;}
    e.pathPrompt=true;e.promptSave=saving;e.pathText=saving?"":(e.path.empty()?"":e.path.string());
    e.status=saving?"Save as — enter a path":"Open — enter a .trg path";
}
static void finishPrompt(EditorState& e) {
    const auto p=std::filesystem::u8path(e.pathText);
    if(e.pathText.empty()){e.pathPrompt=false;return;}
    if(e.promptSave) save(e,p); else load(e,p);
    e.pathPrompt=false;
}
static void runSource(EditorState& e,const std::string& source,const std::string& labelText,SDL_Window* window,SDL_Renderer* renderer,TTF_Font* font,TTF_Font* small) {
    e.debugActive = (labelText == "Run finished");
    const auto previous=currentSourcePath;
    const auto previousRoot=projectRoot;
    if(!e.path.empty()){currentSourcePath=std::filesystem::absolute(e.path);projectRoot=currentSourcePath.parent_path();}
    else {currentSourcePath.clear();projectRoot=std::filesystem::current_path();}
    std::ostringstream captured;
    auto* old=std::cout.rdbuf(captured.rdbuf());
    try {
        std::istringstream in(source);
        trgStudioLineHook = [&](std::size_t line, const Vars& variables) {
            e.currentLine = line;
            e.debugActive = true;
            const std::size_t depth = trgCallStack.size();
            const bool stepPause = e.debugStep == 2 || (e.debugStep == 1 && depth <= e.debugStepDepth) || (e.debugStep == 3 && depth < e.debugStepDepth);
            if (!e.breakpoints.count(line) && !stepPause) return;
            e.debugStep = 0;
            e.status = "Debugger paused at line " + std::to_string(line) + " — F5 continue, F10 over, F11 into, Shift+F11 out";
            std::cout << "\n[DEBUG] Paused at line " << line << "\n";
            std::vector<std::string> names;
            for (const auto& item : variables) names.push_back(item.first);
            std::sort(names.begin(), names.end());
            std::ostringstream debugView;
            debugView << "[DEBUG] Paused at line " << line << "\n";
            for (std::size_t n = 0; n < names.size() && n < 40; ++n) {
                auto found = variables.find(names[n]);
                if (found != variables.end()) {
                    const std::string value = static_cast<std::string>(found->second);
                    std::cout << "  " << names[n] << " = " << value << "\n";
                    debugView << "  " << names[n] << " = " << value << "\n";
                }
            }
            debugView << "F5 continue | F10 step over | F11 step into | Shift+F11 step out\n";
            e.output = debugView.str();
            std::cout << "F5 continue | F10 step over | F11 step into | Shift+F11 step out\n";
            bool paused = true;
            while (paused) {
                SDL_Event debugEvent;
                while (SDL_PollEvent(&debugEvent)) {
                    if (debugEvent.type == SDL_QUIT) { paused = false; }
                    else if (debugEvent.type == SDL_KEYDOWN) {
                        const SDL_Keycode key = debugEvent.key.keysym.sym;
                        const bool shift = (debugEvent.key.keysym.mod & KMOD_SHIFT) != 0;
                        if (key == SDLK_F5) { e.debugStep = 0; paused = false; }
                        else if (key == SDLK_F10) { e.debugStep = 1; e.debugStepDepth = trgCallStack.size(); paused = false; }
                        else if (key == SDLK_F11) { e.debugStep = shift ? 3 : 2; e.debugStepDepth = trgCallStack.size(); paused = false; }
                        else if (key == SDLK_ESCAPE) { e.debugStep = 0; paused = false; }
                    }
                }
                if(window && renderer && font && small) {
                    int width=1,height=1;SDL_GetWindowSize(window,&width,&height);
                    drawEditor(renderer,e,width,height,font,small);
                    SDL_RenderPresent(renderer);
                }
                SDL_Delay(8);
            }
            e.status = "Resumed — execution line " + std::to_string(line);
        };
        executeProgram(readProgram(in));
        trgStudioLineHook = {};
    } catch(const std::exception& ex) {
        trgStudioLineHook = {};
        captured<<"ERROR: "<<ex.what()<<"\n";
    } catch(...) {
        trgStudioLineHook = {};
        captured<<"ERROR: Unknown runtime exception\n";
    }
    std::cout.rdbuf(old);
    e.output=captured.str();
    if(e.output.empty()) e.output="Program finished with no console output.";
    e.status=labelText+" — close the preview window to return to Studio.";
    trgStudioLineHook = {};
    currentSourcePath=previous;projectRoot=previousRoot;
}
static void run(EditorState& e,SDL_Window* window,SDL_Renderer* renderer,TTF_Font* font,TTF_Font* small) {
    if(e.dirty && !e.path.empty()) save(e);
    runSource(e,e.source,"Run finished",window,renderer,font,small);
}
static SDL_Color syntaxColor(const std::string& token,bool comment=false) {
    if(comment) return {125,137,154,255};
    const std::string t=lower(token);
    static const std::unordered_set<std::string> keywords={
        "add","say","ask","if","else","while","loop","repeat","for","each","in","function","return","stop",
        "break","continue","try","catch","throw","num","word","var","toggle","list","map","art","physics","audio","and","or","not","color","background",
        "button","block","text","circle","sprite","style","ui","animate","every","studio"
    };
    if(keywords.count(t)) return {190,150,255,255};
    if(token.size()>=2 && token.front()=='"' && token.back()=='"') return {156,210,164,255};
    if(!token.empty() && std::isdigit(static_cast<unsigned char>(token[0]))) return {235,184,126,255};
    return {222,218,234,255};
}
static TTF_Font* monoFont(int size) {
    const char* paths[]={"/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationMono-Regular.ttf"};
    for(const char* p:paths){TTF_Font* f=TTF_OpenFont(p,size);if(f)return f;}
    return trg_linux_ui::openFont(size,false);
}
static void fill(SDL_Renderer* r,int x,int y,int w,int h,SDL_Color c) {
    SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);SDL_Rect a{x,y,w,h};SDL_RenderFillRect(r,&a);
}
static void label(SDL_Renderer* r,TTF_Font* f,const std::string& s,int x,int y,SDL_Color c) {
    if(!f||s.empty())return;SDL_Color cc=c;SDL_Surface* sf=TTF_RenderUTF8_Blended(f,s.c_str(),cc);
    if(!sf)return;SDL_Texture* tx=SDL_CreateTextureFromSurface(r,sf);
    if(tx){SDL_Rect d{x,y,sf->w,sf->h};SDL_RenderCopy(r,tx,nullptr,&d);SDL_DestroyTexture(tx);}
    SDL_FreeSurface(sf);
}
static int textWidth(TTF_Font* f,const std::string& s) {
    int w=0,h=0;if(f)TTF_SizeUTF8(f,s.c_str(),&w,&h);return w;
}
static void drawButton(SDL_Renderer* r,TTF_Font* f,int x,int y,int w,int h,const std::string& text,bool primary=false) {
    fill(r,x,y,w,h,primary?SDL_Color{105,66,164,255}:SDL_Color{48,37,65,255});
    label(r,f,text,x+12,y+(h-(f?TTF_FontHeight(f):16))/2,{245,239,255,255});
}
static void drawEditor(SDL_Renderer* r,EditorState& e,int w,int h,TTF_Font* font,TTF_Font* small) {
    const SDL_Color bg = e.theme==1 ? SDL_Color{246,244,250,255} : (e.theme==2 ? SDL_Color{9,25,34,255} : SDL_Color{15,12,23,255});
    const SDL_Color panel = e.theme==1 ? SDL_Color{231,226,240,255} : (e.theme==2 ? SDL_Color{14,39,50,255} : SDL_Color{25,19,37,255});
    const SDL_Color editorBg = e.theme==1 ? SDL_Color{255,255,255,255} : (e.theme==2 ? SDL_Color{7,20,28,255} : SDL_Color{18,15,27,255});
    fill(r,0,0,w,h,bg);
    fill(r,0,0,w,54,panel);fill(r,0,52,w,2,{153,103,238,255});
    label(r,small,"TRG",18,12,{184,145,255,255});
    label(r,font,"STUDIO",62,10,{247,241,255,255});
    label(r,small,e.path.empty()?"Untitled.trg":e.path.filename().string()+(e.dirty?" *":""),160,17,{177,165,196,255});
    drawButton(r,small,w-420,10,80,34,"2D SCENE");
    drawButton(r,small,w-330,10,78,34,"OPEN");
    drawButton(r,small,w-244,10,78,34,"SAVE");
    drawButton(r,small,w-158,10,78,34,"RUN",true);
    drawButton(r,small,w-72,10,54,34,e.theme==0?"DARK":(e.theme==1?"LIGHT":"OCEAN"));
    const int bottom=112;
    const int outputY=h-bottom;
    fill(r,0,54,172,outputY-54,panel);
    label(r,small,"WORKSPACE",16,70,{170,151,204,255});
    drawButton(r,small,12,96,148,34,"NEW FILE");
    drawButton(r,small,12,138,148,34,"OPEN FILE");
    label(r,small,"PROJECT",16,198,{170,151,204,255});
    label(r,small,e.path.empty()?"No file opened":e.path.filename().string(),16,224,{231,222,247,255});
    label(r,small,"SHORTCUTS",16,278,{170,151,204,255});
    label(r,small,"F5  Run",16,302,{188,176,208,255});
    label(r,small,"Ctrl+S  Save",16,326,{188,176,208,255});
    label(r,small,"Ctrl+O  Open",16,350,{188,176,208,255});
    label(r,small,"Ctrl+N  New",16,374,{188,176,208,255});
    label(r,small,"Ctrl+Z / Y  Undo / Redo",16,398,{188,176,208,255});
    drawButton(r,small,12,430,148,30,e.theme==0?"THEME: DARK":(e.theme==1?"THEME: LIGHT":"THEME: OCEAN"));
    label(r,small,"F9  Breakpoint",16,468,{188,176,208,255});
    label(r,small,"F10 / F11  Step",16,490,{188,176,208,255});
    label(r,small,"Ctrl+Space / Tab  Complete",16,512,{188,176,208,255});
    fill(r,172,54,w-172,outputY-54,editorBg);
    fill(r,172,54,w-172,32,panel);
    label(r,small,"SOURCE",190,62,{191,165,238,255});
    label(r,small,"TRG",w-78,62,{151,132,180,255});
    const int lineHeight=std::max(17,TTF_FontHeight(font)+5);
    const int gutter=62;
    auto lines=linesOf(e.source);
    const int visible=std::max(1,(outputY-104)/lineHeight);
    e.firstLine=std::clamp(e.firstLine,0,std::max(0,static_cast<int>(lines.size())-visible));
    for(int row=0;row<visible && e.firstLine+row<static_cast<int>(lines.size());++row){
        const int li=e.firstLine+row, y=94+row*lineHeight;
        if(li+1==lineNumber(e.source,e.cursor)) fill(r,172,y-2,w-172,lineHeight,e.theme==1?SDL_Color{237,232,246,255}:SDL_Color{28,23,42,255});
        if(e.debugActive && li+1==static_cast<int>(e.currentLine)) fill(r,172,y-2,w-172,lineHeight,e.theme==1?SDL_Color{255,239,190,255}:SDL_Color{75,55,31,255});
        if(e.breakpoints.count(static_cast<std::size_t>(li+1))) fill(r,172,y-2,5,lineHeight,{235,92,112,255});
        label(r,small,std::to_string(li+1),184,y+2,e.breakpoints.count(static_cast<std::size_t>(li+1))?SDL_Color{255,112,130,255}:SDL_Color{111,101,132,255});
        const std::string& ln=lines[li];
        int x=172+gutter-e.horizontalOffset;
        std::size_t p=0;
        while(p<ln.size()){
            if(std::isspace(static_cast<unsigned char>(ln[p]))){x+=textWidth(font," ");++p;continue;}
            std::size_t q=p;
            if(ln[p]=='/' && p+1<ln.size() && ln[p+1]=='/') q=ln.size();
            else if(ln[p]=='"'){q=p+1;while(q<ln.size() && (ln[q]!='"'||ln[q-1]=='\\'))++q;if(q<ln.size())++q;}
            else if(std::isalnum(static_cast<unsigned char>(ln[p]))||ln[p]=='_'){
                q=p+1;while(q<ln.size()&&(std::isalnum(static_cast<unsigned char>(ln[q]))||ln[q]=='_'||ln[q]=='-'))++q;
            } else q=p+1;
            const std::string token=ln.substr(p,q-p);
            label(r,font,token,x,y,syntaxColor(token,token.rfind("//",0)==0));
            x+=textWidth(font,token);p=q;
        }
    }
    if(e.completionVisible && !e.completions.empty()) {
        const int boxX=172+70, boxY=std::min(outputY-132,94+(lineNumber(e.source,e.cursor)-1-e.firstLine)*lineHeight+lineHeight);
        fill(r,boxX,boxY,245,std::min(7,static_cast<int>(e.completions.size()))*22+8,e.theme==1?SDL_Color{248,246,252,255}:SDL_Color{39,30,55,255});
        for(std::size_t n=0;n<e.completions.size()&&n<7;++n)
            label(r,small,e.completions[n],boxX+9,boxY+5+static_cast<int>(n)*22,e.theme==1?SDL_Color{65,48,90,255}:SDL_Color{224,211,247,255});
    }
    const int caretLine=lineNumber(e.source,e.cursor);
    const int caretCol=columnNumber(e.source,e.cursor);
    const int caretY=94+(caretLine-1-e.firstLine)*lineHeight;
    if(caretY>=94 && caretY<outputY-4){
        const std::string prefix=e.source.substr(lineStart(e.source,e.cursor),e.cursor-lineStart(e.source,e.cursor));
        const int cx=172+gutter+textWidth(font,prefix)-e.horizontalOffset;
        fill(r,cx,caretY,2,lineHeight-2,{220,190,255,255});
    }
    fill(r,0,outputY,w,bottom,{23,18,34,255});fill(r,0,outputY,w,1,{68,54,88,255});
    label(r,small,"OUTPUT",16,outputY+12,{185,155,234,255});
    std::string out=e.output;auto outLines=linesOf(out);
    int oy=outputY+36;
    for(std::size_t i=0;i<outLines.size() && oy<h-28;i++,oy+=18)
        label(r,small,outLines[i].substr(0,220),16,oy,{196,190,210,255});
    fill(r,0,h-25,w,25,{12,10,18,255});
    label(r,small,e.status,14,h-20,{161,146,184,255});
    label(r,small,"Ln "+std::to_string(caretLine)+", Col "+std::to_string(caretCol),w-145,h-20,{161,146,184,255});
    if(e.pathPrompt){
        fill(r,0,0,w,h,{0,0,0,170});
        const int pw=std::min(700,w-50),px=(w-pw)/2,py=h/2-76;
        fill(r,px,py,pw,152,{35,27,51,255});
        label(r,font,e.promptSave?"SAVE FILE":"OPEN FILE",px+22,py+18,{244,235,255,255});
        fill(r,px+18,py+60,pw-36,42,{17,14,26,255});
        label(r,small,e.pathText+"_",px+28,py+72,{220,211,239,255});
        label(r,small,"Enter = confirm     Escape = cancel",px+22,py+119,{167,151,190,255});
    }
}
static void ensureCursorVisible(EditorState& e,int h,TTF_Font* f) {
    const int line=lineNumber(e.source,e.cursor)-1;
    const int visible=std::max(1,(h-112-104)/std::max(17,TTF_FontHeight(f)+5));
    if(line<e.firstLine)e.firstLine=line;
    if(line>=e.firstLine+visible)e.firstLine=line-visible+1;
}
static void updateCompletions(EditorState& e) {
    static const std::vector<std::string> words={"3d","add","all","and","animate","art","ask","assert","audio","background","bend","binary","bit","block","bold","box","break","button","call","camera","case","catch","circle","clear","color","connect","continue","convert","copy","create","curve","database","data","decrease","default","delete","dictionary","divide","each","else","enum","every","exists","file","filter","for","format","from","function","get","glow","gradient","gradient_angle","grid","grid_color","group","h","hat","if","import","increase","input","insert","json","joke","joke_summon_tiny_chaos","joke_declare_potato_supreme","joke_check_brain_battery","joke_open_invisible_fridge","joke_count_unnecessary_dramas","joke_request_permission_from_toast","joke_activate_spare_spoon","joke_measure_moon_cheese","joke_enable_goose_protocol","joke_disable_common_sense","joke_find_missing_sock","joke_run_pigeon_diagnostics","joke_install_more_ram_in_potato","joke_launch_spaghetti_satellite","joke_calibrate_wobbly_table","joke_ask_cloud_for_wifi","joke_start_emergency_nap","joke_summon_confused_duck","joke_activate_fake_update","joke_rotate_the_universe_slightly","joke_check_if_penguin_is_employed","joke_enable_taco_stealth_mode","joke_request_a_second_monday","joke_compile_ancient_meme","joke_make_keyboard_sneeze","joke_overclock_a_carrot","joke_send_email_to_mars","joke_activate_emotional_support_brick","joke_uninstall_the_concept_of_laundry","joke_check_taco_alignment","joke_enable_suspiciously_loud_silence","joke_summon_the_backup_backup_plan","joke_count_invisible_penguins","joke_request_refund_from_gravity","joke_activate_legendary_crouton","joke_make_a_very_small_fanfare","joke_check_tuesday_version","joke_launch_a_single_confetti","joke_end_world_domination_early","add_463839_but_sercretly_eating_tocos_in_hot_weather_v2.2.2.2.2.0","kick","label","length","line","line_width","linux","list","load","loop","lower","map","math","move","multiply","name","no_clip","noclip","not","num","opacity","open","or","particle","physics","pixel","plane","pop","push","query","random","read_file","rectangle","remove","rename","repeat","return","rotate","rotation","save","say","scale","set","set_color","set_text","shadow","shadow_blur","shadow_x","shadow_y","size","sort","sound","spawn","sphere","sprite","stack","stop","stroke-width","style","subtract","table","tempo","text","time","toggle","to","tone","try","ui","unique","upper","var","visible","volume","w","wait","wave","while","word","write_file","x","y","z","z-index","layer","radius","border-radius","background-color","text-color","font-family","font-size","font-weight","bold","opacity","drum","snare","rest","step","chord","note","from","each","catch","case","default","else","for","if","return","function","continue","break","and","or","not","square","cube","factorial","is_even","is_odd","is_prime","is_whole","sign","reciprocal","radians","degrees","logarithm","log10","exponential","sine","cosine","tangent","asin","acos","atan","sinh","cosh","tanh","cube_root","round_down","round_up","round_nearest","absolute","percentage","percent_of","power","remainder","midpoint","distance_3d","clamp_number","round_to","minimum","maximum","is_positive","is_negative","is_zero","is_finite","to_binary","to_octal","to_hex","capitalize","title_case","reverse_text","trim_text","starts_with","ends_with","count_words","count_lines","first_word","last_word","remove_spaces","count_chars","is_empty","is_number","is_uppercase","is_lowercase","repeat_text","pad_left","pad_right","char_at","word_at","find_text","before_text","after_text","remove_text","replace_first","reverse_words","normalize_spaces","add_prefix","add_suffix","strip_quotes","remove_digits","remove_letters","keep_digits","keep_letters","remove_punctuation","slugify","snake_case","camel_case","kebab_case","initials","count_vowels","count_consonants","is_palindrome","duplicate_text","sqrt_number","log2","exp2","average_of","add_numbers","subtract_numbers","multiply_numbers","divide_numbers","larger_number","smaller_number","difference","sum_to","product_to","percentage_change","ratio","fraction_to_percent","percent_to_fraction","is_between","is_multiple","is_divisible","is_close","is_integer","is_not_zero","is_nonnegative","is_nonpositive","is_power_of_two","next_even","next_odd","previous_even","previous_odd","hypotenuse","distance_2d","circle_area","circle_circumference","sphere_volume","rectangle_area","rectangle_perimeter","triangle_area","fahrenheit_to_celsius","celsius_to_fahrenheit","km_to_miles","miles_to_km","hours_to_minutes","minutes_to_seconds","seconds_to_minutes","lowercase","uppercase","swap_case","count_letters","count_digits","count_spaces","count_punctuation","contains_text","contains_word","replace_all","remove_first","remove_last","take_left","take_right","drop_left","drop_right","substring","insert_text","remove_at","trim_start","trim_end","first_char","last_char","remove_first_char","remove_last_char","pad_center","remove_newlines","add_line_break","remove_duplicate_spaces","clean_text","mask_text","remove_vowels","keep_vowels","reverse_lines","sort_words","unique_words","is_email","is_url","is_alpha","is_digits","is_alphanumeric","count_sentences","sentence_at","remove_word","replace_word","video_text_length","video_text_words","video_text_upper","video_text_lower","video_text_trim","video_text_reverse","video_text_contains","video_text_starts_with","video_text_ends_with","video_text_replace","video_path_safe","video_path_name","video_path_extension","camera_text_length","camera_text_words","camera_text_upper","camera_text_lower","camera_text_trim","camera_text_reverse","camera_text_contains","camera_text_starts_with","camera_text_ends_with","camera_text_replace","camera_path_safe","camera_path_name","camera_path_extension","speech_text_length","speech_text_words","speech_text_upper","speech_text_lower","speech_text_trim","speech_text_reverse","speech_text_contains","speech_text_starts_with","speech_text_ends_with","speech_text_replace","speech_path_safe","speech_path_name","speech_path_extension","midi_text_length","midi_text_words","midi_text_upper","midi_text_lower","midi_text_trim","midi_text_reverse","midi_text_contains","midi_text_starts_with","midi_text_ends_with","midi_text_replace","midi_path_safe","midi_path_name","midi_path_extension","microphone_text_length","microphone_text_words","microphone_text_upper","microphone_text_lower","microphone_text_trim","microphone_text_reverse","microphone_text_contains","microphone_text_starts_with","microphone_text_ends_with","microphone_text_replace","microphone_path_safe","microphone_path_name","microphone_path_extension","bluetooth_text_length","bluetooth_text_words","bluetooth_text_upper","bluetooth_text_lower","bluetooth_text_trim","bluetooth_text_reverse","bluetooth_text_contains","bluetooth_text_starts_with","bluetooth_text_ends_with","bluetooth_text_replace","bluetooth_path_safe","bluetooth_path_name","bluetooth_path_extension","gps_text_length","gps_text_words","gps_text_upper","gps_text_lower","gps_text_trim","gps_text_reverse","gps_text_contains","gps_text_starts_with","gps_text_ends_with","gps_text_replace","gps_path_safe","gps_path_name","gps_path_extension","sensors_text_length","sensors_text_words","sensors_text_upper","sensors_text_lower","sensors_text_trim","sensors_text_reverse","sensors_text_contains","sensors_text_starts_with","sensors_text_ends_with","sensors_text_replace","sensors_path_safe","sensors_path_name","sensors_path_extension","maps_text_length","maps_text_words","maps_text_upper","maps_text_lower","maps_text_trim","maps_text_reverse","maps_text_contains","maps_text_starts_with","maps_text_ends_with","maps_text_replace","maps_path_safe","maps_path_name","maps_path_extension","pdf_text_length","pdf_text_words","pdf_text_upper","pdf_text_lower","pdf_text_trim","pdf_text_reverse","pdf_text_contains","pdf_text_starts_with","pdf_text_ends_with","pdf_text_replace","pdf_path_safe","pdf_path_name","pdf_path_extension","email_text_length","email_text_words","email_text_upper","email_text_lower","email_text_trim","email_text_reverse","email_text_contains","email_text_starts_with","email_text_ends_with","email_text_replace","email_path_safe","email_path_name","email_path_extension","websocket_text_length","websocket_text_words","websocket_text_upper","websocket_text_lower","websocket_text_trim","websocket_text_reverse","websocket_text_contains","websocket_text_starts_with","websocket_text_ends_with","websocket_text_replace","websocket_path_safe","websocket_path_name","websocket_path_extension","server_text_length","server_text_words","server_text_upper","server_text_lower","server_text_trim","server_text_reverse","server_text_contains","server_text_starts_with","server_text_ends_with","server_text_replace","server_path_safe","server_path_name","server_path_extension","image_text_length","image_text_words","image_text_upper","image_text_lower","image_text_trim","image_text_reverse","image_text_contains","image_text_starts_with","image_text_ends_with","image_text_replace","image_path_safe","image_path_name","image_path_extension","spreadsheet_text_length","spreadsheet_text_words","spreadsheet_text_upper","spreadsheet_text_lower","spreadsheet_text_trim","spreadsheet_text_reverse","spreadsheet_text_contains","spreadsheet_text_starts_with","spreadsheet_text_ends_with","spreadsheet_text_replace","spreadsheet_path_safe","spreadsheet_path_name","spreadsheet_path_extension","markdown_text_length","markdown_text_words","markdown_text_upper","markdown_text_lower","markdown_text_trim","markdown_text_reverse","markdown_text_contains","markdown_text_starts_with","markdown_text_ends_with","markdown_text_replace","markdown_path_safe","markdown_path_name","markdown_path_extension","fonts_text_length","fonts_text_words","fonts_text_upper","fonts_text_lower","fonts_text_trim","fonts_text_reverse","fonts_text_contains","fonts_text_starts_with","fonts_text_ends_with","fonts_text_replace","fonts_path_safe","fonts_path_name","fonts_path_extension","clipboard_text_length","clipboard_text_words","clipboard_text_upper","clipboard_text_lower","clipboard_text_trim","clipboard_text_reverse","clipboard_text_contains","clipboard_text_starts_with","clipboard_text_ends_with","clipboard_text_replace","clipboard_path_safe","clipboard_path_name","clipboard_path_extension","notifications_text_length","notifications_text_words","notifications_text_upper","notifications_text_lower","notifications_text_trim","notifications_text_reverse","notifications_text_contains","notifications_text_starts_with","notifications_text_ends_with","notifications_text_replace","notifications_path_safe","notifications_path_name","notifications_path_extension","archive_text_length","archive_text_words","archive_text_upper","archive_text_lower","archive_text_trim","archive_text_reverse","archive_text_contains","archive_text_starts_with","archive_text_ends_with","archive_text_replace","archive_path_safe","archive_path_name","archive_path_extension"};
    const std::size_t start=lineStart(e.source,e.cursor);
    std::size_t token=e.cursor;
    while(token>start && (std::isalnum(static_cast<unsigned char>(e.source[token-1]))||e.source[token-1]=='_'))--token;
    const std::string prefix=lower(e.source.substr(token,e.cursor-token));
    e.completions.clear();
    if(prefix.size()<2){e.completionVisible=false;return;}
    for(const auto& word:words)if(word.rfind(prefix,0)==0)e.completions.push_back(word);
    e.completionVisible=!e.completions.empty();
}
static void acceptCompletion(EditorState& e) {
    if(!e.completionVisible||e.completions.empty())return;
    const std::size_t start=lineStart(e.source,e.cursor);
    std::size_t token=e.cursor;
    while(token>start && (std::isalnum(static_cast<unsigned char>(e.source[token-1]))||e.source[token-1]=='_'))--token;
    remember(e);e.source.replace(token,e.cursor-token,e.completions.front());
    e.cursor=e.anchor=token+e.completions.front().size();e.dirty=true;e.completionVisible=false;
}
static void handleKey(EditorState& e,const SDL_KeyboardEvent& k) {
    const SDL_Keycode key=k.keysym.sym;
    const SDL_Keymod mod=static_cast<SDL_Keymod>(k.keysym.mod);
    const bool ctrl=(mod&KMOD_CTRL)!=0,shift=(mod&KMOD_SHIFT)!=0;
    if(e.pathPrompt){
        if(key==SDLK_ESCAPE)e.pathPrompt=false;
        else if(key==SDLK_RETURN)finishPrompt(e);
        else if(key==SDLK_BACKSPACE){if(!e.pathText.empty())e.pathText.pop_back();}
        return;
    }
    if(ctrl && shift && key==SDLK_s){openPrompt(e,true);return;}
    if(ctrl && key==SDLK_s){save(e);return;}
    if(ctrl && key==SDLK_SPACE){updateCompletions(e);e.completionVisible=!e.completions.empty();return;}
    if(ctrl && key==SDLK_t){e.theme=(e.theme+1)%3;return;}
    if(key==SDLK_F9){const std::size_t line=static_cast<std::size_t>(lineNumber(e.source,e.cursor));if(e.breakpoints.erase(line)==0)e.breakpoints.insert(line);return;}
    if((key==SDLK_RETURN || key==SDLK_TAB) && e.completionVisible){acceptCompletion(e);return;}
    if(ctrl && key==SDLK_o){openPrompt(e,false);return;}
    if(ctrl && key==SDLK_n){if(e.dirty)e.status="Save first (Ctrl+S) before creating a new file.";else{e.source.clear();e.path.clear();e.cursor=e.anchor=0;e.dirty=false;e.undo.clear();e.redo.clear();e.status="New file";}return;}
    if(ctrl && key==SDLK_z){if(!e.undo.empty()){e.redo.push_back(e.source);e.source=e.undo.back();e.undo.pop_back();e.cursor=e.anchor=std::min(e.cursor,e.source.size());e.dirty=true;}return;}
    if(ctrl && key==SDLK_y){if(!e.redo.empty()){e.undo.push_back(e.source);e.source=e.redo.back();e.redo.pop_back();e.cursor=e.anchor=std::min(e.cursor,e.source.size());e.dirty=true;}return;}
    if(ctrl && key==SDLK_a){e.anchor=0;e.cursor=e.source.size();return;}
    if(ctrl && key==SDLK_c){const auto a=std::min(e.cursor,e.anchor),b=std::max(e.cursor,e.anchor);if(a!=b)SDL_SetClipboardText(e.source.substr(a,b-a).c_str());return;}
    if(ctrl && key==SDLK_x){const auto a=std::min(e.cursor,e.anchor),b=std::max(e.cursor,e.anchor);if(a!=b){SDL_SetClipboardText(e.source.substr(a,b-a).c_str());remember(e);eraseSelection(e);e.dirty=true;}return;}
    if(ctrl && key==SDLK_v){char* clip=SDL_GetClipboardText();if(clip){insertText(e,clip);SDL_free(clip);}return;}
    if(key==SDLK_LEFT){e.cursor=shift?previousUtf8(e.source,e.cursor):previousUtf8(e.source,e.cursor);if(!shift)e.anchor=e.cursor;}
    else if(key==SDLK_RIGHT){e.cursor=nextUtf8(e.source,e.cursor);if(!shift)e.anchor=e.cursor;}
    else if(key==SDLK_HOME){e.cursor=lineStart(e.source,e.cursor);if(!shift)e.anchor=e.cursor;}
    else if(key==SDLK_END){e.cursor=lineEnd(e.source,e.cursor);if(!shift)e.anchor=e.cursor;}
    else if(key==SDLK_UP||key==SDLK_DOWN){
        const auto start=lineStart(e.source,e.cursor);const int col=static_cast<int>(e.cursor-start);
        if(key==SDLK_UP&&start>0){const auto prevEnd=start-1;const auto prevStart=lineStart(e.source,prevEnd);e.cursor=std::min(prevStart+col,prevEnd);}
        if(key==SDLK_DOWN){const auto end=lineEnd(e.source,e.cursor);if(end<e.source.size()){const auto nextStart=end+1;e.cursor=std::min(nextStart+col,lineEnd(e.source,nextStart));}}
        if(!shift)e.anchor=e.cursor;
    }
    else if(key==SDLK_BACKSPACE){e.completionVisible=false;if(e.cursor!=e.anchor){remember(e);eraseSelection(e);e.dirty=true;}else if(e.cursor){remember(e);auto p=previousUtf8(e.source,e.cursor);e.source.erase(p,e.cursor-p);e.cursor=e.anchor=p;e.dirty=true;}}
    else if(key==SDLK_DELETE){e.completionVisible=false;if(e.cursor!=e.anchor){remember(e);eraseSelection(e);e.dirty=true;}else if(e.cursor<e.source.size()){remember(e);auto n=nextUtf8(e.source,e.cursor);e.source.erase(e.cursor,n-e.cursor);e.dirty=true;}}
    else if(key==SDLK_RETURN){
        const auto start=lineStart(e.source,e.cursor);std::size_t n=start;while(n<e.source.size()&&(e.source[n]==' '||e.source[n]=='\t'))++n;
        insertText(e,"\n"+e.source.substr(start,n-start));
    }
    else if(key==SDLK_TAB)insertText(e,"    ");
}
static bool hit(int x,int y,int bx,int by,int bw,int bh){return x>=bx&&x<bx+bw&&y>=by&&y<by+bh;}
static int runStudio(const std::filesystem::path& initial={}) {
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)!=0){std::cerr<<"SDL init failed: "<<SDL_GetError()<<"\n";return 1;}
    if(TTF_Init()!=0){std::cerr<<"SDL_ttf init failed: "<<TTF_GetError()<<"\n";SDL_Quit();return 1;}
    SDL_Window* window=SDL_CreateWindow("TRG Studio",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1280,820,
        SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
    if(!window){std::cerr<<"Could not create TRG Studio: "<<SDL_GetError()<<"\n";TTF_Quit();SDL_Quit();return 1;}
    SDL_SetWindowMinimumSize(window,760,520);
    SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!renderer)renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer){SDL_DestroyWindow(window);TTF_Quit();SDL_Quit();return 1;}
    EditorState e;
    if(!initial.empty())load(e,initial);
    if(e.source.empty()&&e.path.empty())e.source="// Welcome to TRG Studio\n// Open a .trg file or start writing TRG code.\n\nadd (ui)\n\ntext heading \"Hello from TRG\" x 10 y 80 size 5 color #FFFFFF\nbutton name demo label \"Run this program\" x 10 y 60 w 30 h 10 color #7043BE (\n    say \"TRG Studio is running your code.\"\n)\n";
    TTF_Font* font=monoFont(16);TTF_Font* small=trg_linux_ui::openFont(14,false);TTF_Font* title=trg_linux_ui::openFont(18,true);
    if(!font)font=title;
    if(!small)small=title;
    SDL_StartTextInput();
    bool running=true;
    while(running){
        SDL_Event ev;
        while(SDL_PollEvent(&ev)){
            if(ev.type==SDL_QUIT)running=false;
            else if(ev.type==SDL_TEXTINPUT){
                if(e.pathPrompt)e.pathText+=ev.text.text;
                else {insertText(e,ev.text.text);updateCompletions(e);}
            }
            else if(ev.type==SDL_KEYDOWN){
                if(!e.pathPrompt && ev.key.keysym.sym==SDLK_F5)run(e,window,renderer,font,small);
                else handleKey(e,ev.key);
            }
            else if(ev.type==SDL_MOUSEWHEEL){
                if(ev.wheel.y>0)e.firstLine=std::max(0,e.firstLine-3);
                else if(ev.wheel.y<0)e.firstLine+=3;
            }
            else if(ev.type==SDL_MOUSEBUTTONDOWN && ev.button.button==SDL_BUTTON_LEFT){
                int w=1,h=1;SDL_GetWindowSize(window,&w,&h);const int x=ev.button.x,y=ev.button.y;
                if(e.pathPrompt)continue;
                if(hit(x,y,w-420,10,80,34))runSource(e,trg_builtin::editor2D,"2D editor closed",window,renderer,font,small);
                else if(hit(x,y,w-330,10,78,34))openPrompt(e,false);
                else if(hit(x,y,w-244,10,78,34))save(e);
                else if(hit(x,y,w-158,10,78,34))run(e);
                else if(hit(x,y,w-72,10,54,34))e.theme=(e.theme+1)%3;
                else if(hit(x,y,12,430,148,30))e.theme=(e.theme+1)%3;
                else if(x>=172 && x<234 && y>=94 && y<h-112){const int row=std::max(0,(y-94)/std::max(17,TTF_FontHeight(font)+5));const std::size_t line=static_cast<std::size_t>(e.firstLine+row+1);if(e.breakpoints.erase(line)==0)e.breakpoints.insert(line);}
                else if(hit(x,y,12,96,148,34)){e.source.clear();e.path.clear();e.cursor=e.anchor=0;e.dirty=false;e.undo.clear();e.redo.clear();e.status="New file";}
                else if(hit(x,y,12,138,148,34))openPrompt(e,false);
                else if(y>=94 && y<h-112 && x>=234){
                    const int row=std::max(0,(y-94)/std::max(17,TTF_FontHeight(font)+5));
                    const int li=e.firstLine+row;
                    auto ls=linesOf(e.source);
                    if(li<static_cast<int>(ls.size())){
                        const int charX=x-(172+62)+e.horizontalOffset;
                        int pos=0;std::size_t n=0;
                        while(n<ls[li].size() && pos< charX){std::string c(1,ls[li][n]);int cw=textWidth(font,c);if(pos+cw/2>=charX)break;pos+=cw;++n;}
                        const auto starts=lineStart(e.source,[&](){std::size_t p=0;for(int z=0;z<li;z++){auto q=e.source.find('\n',p);if(q==std::string::npos)return e.source.size();p=q+1;}return p;}());
                        e.cursor=e.anchor=std::min(starts+n,e.source.size());
                    }
                }
            }
        }
        int w=1,h=1;SDL_GetWindowSize(window,&w,&h);
        ensureCursorVisible(e,h,font);
        drawEditor(renderer,e,w,h,font,small);
        SDL_RenderPresent(renderer);
        SDL_Delay(8);
    }
    SDL_StopTextInput();
    if(font && font!=title)TTF_CloseFont(font);
    if(small && small!=title && small!=font)TTF_CloseFont(small);
    if(title)TTF_CloseFont(title);
    SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);TTF_Quit();SDL_Quit();
    return 0;
}

} // namespace trg_linux_studio

int runLinuxStudio(const std::filesystem::path& initial) {
    return trg_linux_studio::runStudio(initial);
}

#endif
