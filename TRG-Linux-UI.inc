// Linux SDL2 renderer for TRG's shared UI model.
// This file is included by TRG.cpp after executeBlock has been defined.
#ifdef __linux__

namespace trg_linux_ui {

struct Color { Uint8 r=255, g=255, b=255, a=255; };

static Color colorFromString(const std::string& value, Uint8 opacity=255) {
    Color c; c.a=opacity;
    std::string s=trim(value);
    if (!s.empty() && s[0]=='#') s.erase(s.begin());
    if (s.size()==8) {
        try {
            unsigned long v=std::stoul(s,nullptr,16);
            c.r=static_cast<Uint8>((v>>24)&255);
            c.g=static_cast<Uint8>((v>>16)&255);
            c.b=static_cast<Uint8>((v>>8)&255);
            c.a=static_cast<Uint8>(((v&255)*opacity)/255);
            return c;
        } catch (...) {}
    }
    if (s.size()==6) {
        try {
            unsigned long v=std::stoul(s,nullptr,16);
            c.r=static_cast<Uint8>((v>>16)&255);
            c.g=static_cast<Uint8>((v>>8)&255);
            c.b=static_cast<Uint8>(v&255);
            return c;
        } catch (...) {}
    }
    const std::string name=lower(s);
    if(name=="purple"){c={139,92,246,opacity};}
    else if(name=="black"){c={0,0,0,opacity};}
    else if(name=="white"){c={255,255,255,opacity};}
    else if(name=="red"){c={239,68,68,opacity};}
    else if(name=="green"){c={34,197,94,opacity};}
    else if(name=="blue"){c={59,130,246,opacity};}
    else if(name=="transparent"){c={0,0,0,0};}
    return c;
}

static void setColor(SDL_Renderer* renderer, const Color& c) {
    SDL_SetRenderDrawColor(renderer,c.r,c.g,c.b,c.a);
}

static SDL_Rect area(double x,double y,double w,double h,int width,int height) {
    const double px=(x-viewportX)*width/100.0;
    const double py=(100.0-(y-viewportY)-h)*height/100.0;
    return {static_cast<int>(std::lround(px)),static_cast<int>(std::lround(py)),
            std::max(1,static_cast<int>(std::lround(w*width/100.0))),
            std::max(1,static_cast<int>(std::lround(h*height/100.0)))};
}

static void drawText(SDL_Renderer* renderer, TTF_Font* font, const std::string& value,
                     Color color, int x, int y, int maxWidth, bool centered=false, bool rightAligned=false) {
    if(!font || value.empty()) return;
    SDL_Color tint{color.r,color.g,color.b,color.a};
    (void)maxWidth;
    SDL_Surface* surface=TTF_RenderUTF8_Blended(font,value.c_str(),tint);
    if(!surface) return;
    SDL_Texture* texture=SDL_CreateTextureFromSurface(renderer,surface);
    if(texture) {
        SDL_Rect target{x,y,surface->w,surface->h};
        if(centered) target.x-=surface->w/2;
        else if(rightAligned) target.x-=surface->w;
        SDL_RenderCopy(renderer,texture,nullptr,&target);
        SDL_DestroyTexture(texture);
    }
    SDL_FreeSurface(surface);
}

static TTF_Font* openFont(int pixelSize, bool bold=false) {
    const char* candidates[]={
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf"
    };
    if(const char* custom=std::getenv("TRG_FONT")) {
        TTF_Font* f=TTF_OpenFont(custom,std::max(8,pixelSize));
        if(f) { if(bold) TTF_SetFontStyle(f,TTF_STYLE_BOLD); return f; }
    }
    const int first=bold?0:1;
    for(int i=first;i<4;++i) {
        TTF_Font* f=TTF_OpenFont(candidates[i],std::max(8,pixelSize));
        if(f) { if(bold) TTF_SetFontStyle(f,TTF_STYLE_BOLD); return f; }
    }
    return nullptr;
}


struct Projected3DPoint { double x=0, y=0, depth=0; };
static Projected3DPoint project3D(double x,double y,double z,int width,int height) {
    const double scale=std::min(width,height)*0.115;
    return {width*0.5+(x-z*0.48)*scale,
            height*0.53-(y-(x+z)*0.27)*scale,z};
}
static void fill3DPolygon(SDL_Renderer* renderer,const std::array<SDL_Point,4>& points,Color color) {
    setColor(renderer,color);
    int minY=points[0].y,maxY=points[0].y;
    for(const auto& p:points){minY=std::min(minY,p.y);maxY=std::max(maxY,p.y);}
    for(int y=minY;y<=maxY;++y) {
        double intersections[8];int count=0;
        for(int i=0;i<4;++i) {
            const SDL_Point& a=points[i];const SDL_Point& b=points[(i+1)%4];
            if(a.y==b.y) continue;
            const int low=std::min(a.y,b.y),high=std::max(a.y,b.y);
            if(y<low || y>=high) continue;
            const double t=static_cast<double>(y-a.y)/(b.y-a.y);
            if(count<8) intersections[count++]=a.x+(b.x-a.x)*t;
        }
        if(count>=2) {
            std::sort(intersections,intersections+count);
            SDL_RenderDrawLine(renderer,static_cast<int>(std::ceil(intersections[0])),y,
                               static_cast<int>(std::floor(intersections[count-1])),y);
        }
    }
}
static void render3DScene(SDL_Renderer* renderer,int width,int height) {
    if(ui3DObjects.empty() || width<2 || height<2) return;
    // Subtle ground grid gives the scene a stable depth reference.
    const auto project=[&](double x,double y,double z){return project3D(x,y,z,width,height);};
    SDL_SetRenderDrawColor(renderer,74,60,98,90);
    for(int n=-10;n<=10;++n) {
        auto a=project(n,-1.15,-10),b=project(n,-1.15,10);
        auto c=project(-10,-1.15,n),d=project(10,-1.15,n);
        SDL_RenderDrawLine(renderer,static_cast<int>(a.x),static_cast<int>(a.y),static_cast<int>(b.x),static_cast<int>(b.y));
        SDL_RenderDrawLine(renderer,static_cast<int>(c.x),static_cast<int>(c.y),static_cast<int>(d.x),static_cast<int>(d.y));
    }
    const std::array<std::array<int,4>,6> faces={{
        {{0,1,2,3}},{{4,5,6,7}},{{0,3,7,4}},
        {{1,2,6,5}},{{0,1,5,4}},{{3,2,6,7}}
    }};
    const std::array<double,6> light={{0.58,1.0,0.68,0.78,0.52,0.90}};
    for(const Ui3DObject& model:ui3DObjects) {
        if(!model.visible || !uiGroupIsVisible(model.group)) continue;
        Color base=colorFromString(model.color,static_cast<Uint8>(std::clamp(model.opacity,0.0,1.0)*255));
        const double rx=model.rotateX*3.14159265358979323846/180.0;
        const double ry=model.rotateY*3.14159265358979323846/180.0;
        const double rz=model.rotateZ*3.14159265358979323846/180.0;
        const double cx=std::cos(rx),sx=std::sin(rx),cy=std::cos(ry),sy=std::sin(ry),cz=std::cos(rz),sz=std::sin(rz);
        const double hw=std::max(0.01,model.width*0.5),hh=std::max(0.01,model.height*0.5),hd=std::max(0.01,model.depth*0.5);
        const std::array<std::array<double,3>,8> local={{
            {{-hw,-hh,-hd}},{{hw,-hh,-hd}},{{hw,hh,-hd}},{{-hw,hh,-hd}},
            {{-hw,-hh,hd}},{{hw,-hh,hd}},{{hw,hh,hd}},{{-hw,hh,hd}}
        }};
        std::array<Projected3DPoint,8> transformed{};
        std::array<SDL_Point,8> screen{};
        for(std::size_t i=0;i<local.size();++i) {
            const double x=local[i][0];
            const double y=local[i][1]*cx-local[i][2]*sx;
            const double z=local[i][1]*sx+local[i][2]*cx;
            const double x2=x*cy+z*sy;
            const double z2=-x*sy+z*cy;
            const double x3=x2*cz-y*sz+model.x;
            const double y3=y*cz+x2*sz+model.y;
            const double z3=z2+model.z;
            transformed[i]={x3,y3,z3};
            const auto p=project(x3,y3,z3);
            screen[i]={static_cast<int>(std::lround(p.x)),static_cast<int>(std::lround(p.y))};
        }
        const std::string shape=lower(model.shape);
        if(shape=="sphere") {
            const auto center=project(model.x,model.y,model.z);
            const int rxp=std::max(2,static_cast<int>(hw*std::min(width,height)*0.115));
            const int ryp=std::max(2,static_cast<int>(hh*std::min(width,height)*0.115*0.82));
            for(int dy=-ryp;dy<=ryp;++dy) {
                const double t=static_cast<double>(dy)/ryp;
                const int dx=static_cast<int>(rxp*std::sqrt(std::max(0.0,1.0-t*t)));
                const double shade=0.58+0.42*std::sqrt(std::max(0.0,1.0-t*t));
                SDL_SetRenderDrawColor(renderer,static_cast<Uint8>(base.r*shade),static_cast<Uint8>(base.g*shade),
                    static_cast<Uint8>(base.b*shade),base.a);
                SDL_RenderDrawLine(renderer,static_cast<int>(center.x)-dx,static_cast<int>(center.y)+dy,
                    static_cast<int>(center.x)+dx,static_cast<int>(center.y)+dy);
            }
            SDL_SetRenderDrawColor(renderer,35,27,49,220);
            SDL_Rect outline{static_cast<int>(center.x)-rxp,static_cast<int>(center.y)-ryp,rxp*2,ryp*2};
            SDL_RenderDrawRect(renderer,&outline);
            continue;
        }
        std::array<int,6> order={{0,1,2,3,4,5}};
        std::stable_sort(order.begin(),order.end(),[&](int a,int b) {
            double da=0,db=0;
            for(int v:faces[a])da+=transformed[v].depth;
            for(int v:faces[b])db+=transformed[v].depth;
            return da<db;
        });
        for(int face:order) {
            std::array<SDL_Point,4> polygon{};
            for(int c=0;c<4;++c)polygon[c]=screen[faces[face][c]];
            const double shade=light[face];
            fill3DPolygon(renderer,polygon,{static_cast<Uint8>(base.r*shade),static_cast<Uint8>(base.g*shade),
                static_cast<Uint8>(base.b*shade),base.a});
            SDL_SetRenderDrawColor(renderer,25,20,36,230);
            SDL_RenderDrawLines(renderer,polygon.data(),4);
            SDL_RenderDrawLine(renderer,polygon[3].x,polygon[3].y,polygon[0].x,polygon[0].y);
        }
    }
}

static void render(SDL_Renderer* renderer,int width,int height,TTF_Font* fallbackFont) {
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer,17,12,27,255);
    SDL_RenderClear(renderer);
    render3DScene(renderer,width,height);

    const double elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-uiStart).count();
    const trg::ui::WidgetTree sharedUi = buildSharedUiTree();
    std::vector<const UiBlock*> ordered;
    for(const trg::ui::Widget* widget : sharedUi.drawOrder()) {
        if(widget->type != trg::ui::WidgetType::Container) continue;
        auto found=std::find_if(uiBlocks.begin(),uiBlocks.end(),
            [&](const UiBlock& item){return item.name==widget->name;});
        if(found!=uiBlocks.end()) ordered.push_back(&*found);
    }
    for(const UiBlock* block:ordered) {
        if(!block->visible || !uiGroupIsVisible(block->group)) continue;
        double x=block->x,y=block->y;
        for(const UiAnimation& a:uiAnimations) if(a.name==block->name && elapsed>=a.startTime) {
            const double p=a.duration>0?std::clamp((elapsed-a.startTime)/a.duration,0.0,1.0):1.0;
            x=a.startX+a.dx*p; y=a.startY+a.dy*p;
        }
        const double visualWidth=block->width*block->visualScaleX;
        const double visualHeight=block->height*block->visualScaleY;
        x-=(visualWidth-block->width)*0.5;
        y-=(visualHeight-block->height)*0.5;
        SDL_Rect r=area(x,y,visualWidth,visualHeight,width,height);
        Color c=colorFromString(block->color,static_cast<Uint8>(std::clamp(block->opacity,0.0,1.0)*255));
        setColor(renderer,c);
        if(lower(block->shape)=="curve") {
            const SDL_Rect start=area(block->curveStartX,block->curveStartY,0,0,width,height);
            const SDL_Rect finish=area(block->curveEndX,block->curveEndY,0,0,width,height);
            SDL_Point points[33]; const double bend=block->curveBend*height/100.0;
            for(int k=0;k<=32;++k) {
                const double t=k/32.0,u=1.0-t;
                points[k].x=static_cast<int>(u*start.x+t*finish.x);
                points[k].y=static_cast<int>(u*u*start.y+2*u*t*((start.y+finish.y)/2.0-bend)+t*t*finish.y);
            }
            SDL_SetRenderDrawColor(renderer,c.r,c.g,c.b,c.a);
            const int thickness=std::clamp(static_cast<int>(std::round(block->lineWidth*height/100.0)),1,32);
            for(int offset=0;offset<thickness;++offset) {
                SDL_Point thickPoints[33];
                for(int k=0;k<=32;++k) { thickPoints[k]=points[k]; thickPoints[k].y+=offset-thickness/2; }
                SDL_RenderDrawLines(renderer,thickPoints,33);
            }
        } else if(lower(block->shape)=="circle") {
            const int radius=std::max(1,std::min(r.w,r.h)/2);
            const int cx=r.x+r.w/2,cy=r.y+r.h/2;
            for(int dy=-radius;dy<=radius;++dy) {
                const int dx=static_cast<int>(std::sqrt(std::max(0,radius*radius-dy*dy)));
                SDL_RenderDrawLine(renderer,cx-dx,cy+dy,cx+dx,cy+dy);
            }
        } else SDL_RenderFillRect(renderer,&r);
        const std::string& visibleLabel=block->label.empty()?block->name:block->label;
        if(lower(block->shape)!="curve" && !visibleLabel.empty()) {
            const int fontSize=std::clamp(static_cast<int>(r.h*0.42),8,96);
            TTF_Font* labelFont=openFont(fontSize,true);
            if(!labelFont) labelFont=fallbackFont;
            drawText(renderer,labelFont,visibleLabel,Color{255,255,255,
                static_cast<Uint8>(std::clamp(block->opacity,0.0,1.0)*255)},
                r.x+r.w/2,r.y+(r.h-fontSize)/2,r.w-12,true);
            if(labelFont && labelFont!=fallbackFont) TTF_CloseFont(labelFont);
        }
    }

    for(const UiPixelBuffer& buffer:uiPixelBuffers) {
        if(!buffer.visible || !uiGroupIsVisible(buffer.group) || buffer.width<=0 || buffer.height<=0 || buffer.pixels.empty()) continue;
        SDL_Texture* texture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STATIC,buffer.width,buffer.height);
        if(texture) {
            SDL_UpdateTexture(texture,nullptr,buffer.pixels.data(),buffer.width*static_cast<int>(sizeof(std::uint32_t)));
            SDL_Rect dest=area(buffer.x,buffer.y,buffer.displayWidth,buffer.displayHeight,width,height);
            SDL_RenderCopy(renderer,texture,nullptr,&dest);
            SDL_DestroyTexture(texture);
        }
    }

    for(const UiSprite& sprite:uiSprites) {
        if(!sprite.visible || !uiGroupIsVisible(sprite.group) || sprite.path.empty()) continue;
        std::filesystem::path path=std::filesystem::u8path(sprite.path);
        if(path.is_relative()) path=projectRoot/path;
        SDL_Surface* surface=SDL_LoadBMP(path.u8string().c_str());
        if(!surface) continue;
        SDL_Texture* texture=SDL_CreateTextureFromSurface(renderer,surface);
        if(texture) {
            SDL_Rect dest=area(sprite.x,sprite.y,sprite.width,sprite.height,width,height);
            SDL_RenderCopy(renderer,texture,nullptr,&dest);
            SDL_DestroyTexture(texture);
        }
        SDL_FreeSurface(surface);
    }

    for(const UiText& text:uiTexts) {
        if(!text.visible || !uiGroupIsVisible(text.group)) continue;
        const int fontSize=std::clamp(static_cast<int>(text.size*height/100.0),8,160);
        TTF_Font* font=openFont(fontSize,text.bold);
        if(!font) font=fallbackFont;
        Color c=colorFromString(text.color,static_cast<Uint8>(std::clamp(text.opacity,0.0,1.0)*255));
        const int x=static_cast<int>((text.x-viewportX)*width/100.0);
        const int y=static_cast<int>((100.0-(text.y-viewportY))*height/100.0-fontSize);
        if(text.isInput) {
            SDL_Rect inputRect=area(text.x,text.y,text.width,text.height,width,height);
            setColor(renderer,colorFromString(text.background,static_cast<Uint8>(std::clamp(text.opacity,0.0,1.0)*255)));
            SDL_RenderFillRect(renderer,&inputRect);
            SDL_SetRenderDrawColor(renderer,130,110,160,255);
            SDL_RenderDrawRect(renderer,&inputRect);
            const std::string shown=text.value.empty()?text.placeholder:text.value;
            drawText(renderer,font,shown,c,inputRect.x+8,inputRect.y+(inputRect.h-fontSize)/2,inputRect.w-16,false);
        } else {
            drawText(renderer,font,text.value,c,x,y,width-x,lower(text.align)=="center",lower(text.align)=="right");
        }
        if(font && font!=fallbackFont) TTF_CloseFont(font);
    }

    for(const UiButton& button:uiButtons) {
        if(!button.visible || !uiGroupIsVisible(button.group)) continue;
        SDL_Rect r=area(button.x,button.y,button.width,button.height,width,height);
        Color bg=colorFromString(button.color,static_cast<Uint8>(std::clamp(button.opacity,0.0,1.0)*255));
        setColor(renderer,bg);
        SDL_RenderFillRect(renderer,&r);
        const int fontSize=std::clamp(static_cast<int>(button.textSize*r.h),8,96);
        TTF_Font* font=openFont(fontSize,button.textBold);
        if(!font) font=fallbackFont;
        Color fg=colorFromString(button.textColor);
        drawText(renderer,font,button.label,fg,r.x+r.w/2,r.y+(r.h-fontSize)/2,r.w-12,true);
        if(valueFor("focused_widget",uiVariables)==button.name) {
            SDL_SetRenderDrawColor(renderer,196,181,253,255);
            SDL_Rect outline{r.x+2,r.y+2,std::max(1,r.w-4),std::max(1,r.h-4)};
            SDL_RenderDrawRect(renderer,&outline);
        }
        if(font && font!=fallbackFont) TTF_CloseFont(font);
    }

    SDL_RenderPresent(renderer);
}

static bool click(double px,double py,int width,int height) {
    const double x=px*100.0/width+viewportX;
    const double y=100.0-py*100.0/height+viewportY;
    uiVariables["pointer_x"]=x;
    uiVariables["pointer_y"]=y;
    uiVariables["pointer_down"]="press";
    uiTypes["pointer_x"]="num"; uiTypes["pointer_y"]="num"; uiTypes["pointer_down"]="word";
    const trg::ui::WidgetTree sharedUi = buildSharedUiTree();
    const trg::ui::Widget* hit = sharedUi.hitTest(x, y);
    if(hit && hit->type==trg::ui::WidgetType::TextField) {
        auto input=std::find_if(uiTexts.begin(),uiTexts.end(),
            [&](const UiText& item){return item.name==hit->name && item.isInput;});
        if(input!=uiTexts.end()) {
            std::string answer;
            if(askForInput(input->label.empty()?input->placeholder:input->label,answer)) {
                input->value=answer;
                uiVariables[input->name]=answer;
                uiTypes[input->name]="word";
                uiVariables[input->name+"_value"]=answer;
                uiTypes[input->name+"_value"]="word";
                dispatchSharedUiEvent(input->name,trg::ui::EventType::Change,answer);
            }
            uiVariables["pointer_down"]="released";
            refreshCollisionWatches(uiVariables,uiTypes);
            return true;
        }
    }
    if(hit && hit->type==trg::ui::WidgetType::Button) {
        auto button=std::find_if(uiButtons.begin(),uiButtons.end(),
            [&](const UiButton& item){return item.name==hit->name;});
        if(button!=uiButtons.end()) {
            uiVariables["focused_widget"]=button->name;
            uiTypes["focused_widget"]="word";
            dispatchSharedUiEvent(button->name,trg::ui::EventType::Click);
            appendOutput("--- "+button->label+" ---\n");
            Flow flow;
            executeBlock(button->body,0,button->body.size(),uiVariables,uiTypes,uiDefaults,
                         flow,button->manualMode,true,button->blockIndex.get());
            uiVariables["pointer_down"]="released";
            refreshCollisionWatches(uiVariables,uiTypes);
            if(flow.stopped) everyTasks.clear();
            return true;
        }
    }
    return false;
}

} // namespace trg_linux_ui

int runLinuxUi() {
    const bool ownSDL = (SDL_WasInit(SDL_INIT_VIDEO|SDL_INIT_EVENTS)==0);
    if(ownSDL && SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)!=0) {
        appendOutput(std::string("ERROR: SDL could not initialise: ")+SDL_GetError()+"\n");
        return 1;
    }
    const bool ownTTF = (TTF_WasInit()==0);
    if(ownTTF && TTF_Init()!=0) {
        appendOutput(std::string("ERROR: SDL_ttf could not initialise: ")+TTF_GetError()+"\n");
        if(ownSDL) SDL_Quit();
        return 1;
    }
    SDL_Window* window=SDL_CreateWindow("TRG Application",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
        std::max(640,trgScreenWidth),std::max(480,trgScreenHeight),SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
    if(!window) {
        appendOutput(std::string("ERROR: Could not create the TRG window: ")+SDL_GetError()+"\n");
        if(ownTTF) TTF_Quit(); if(ownSDL) SDL_Quit(); return 1;
    }
    SDL_SetWindowMinimumSize(window,420,300);
    SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!renderer) renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer) {
        appendOutput(std::string("ERROR: Could not create the TRG renderer: ")+SDL_GetError()+"\n");
        SDL_DestroyWindow(window); if(ownTTF) TTF_Quit(); if(ownSDL) SDL_Quit(); return 1;
    }
    TTF_Font* fallback=trg_linux_ui::openFont(16,true);
    if(!fallback) appendOutput("WARNING: No system font found; install fonts-dejavu-core for readable UI text.\n");
    SDL_SetWindowTitle(window,currentSourcePath.empty()?"TRG Application":("TRG - "+currentSourcePath.filename().u8string()).c_str());
    bool running=true;
    auto lastFrame=std::chrono::steady_clock::now();
    while(running) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if(event.type==SDL_QUIT) running=false;
            else if(event.type==SDL_KEYDOWN && event.key.keysym.sym==SDLK_ESCAPE) running=false;
            else if(event.type==SDL_KEYDOWN && event.key.keysym.sym==SDLK_TAB) {
                const trg::ui::WidgetTree sharedUi=buildSharedUiTree();
                const std::string current=valueFor("focused_widget",uiVariables);
                const bool backwards=(event.key.keysym.mod & KMOD_SHIFT)!=0;
                const trg::ui::Widget* next=sharedUi.nextFocusable(current,backwards);
                if(next) {
                    uiVariables["focused_widget"]=next->name;
                    uiTypes["focused_widget"]="word";
                }
            }
            else if(event.type==SDL_KEYDOWN &&
                    (event.key.keysym.sym==SDLK_RETURN || event.key.keysym.sym==SDLK_KP_ENTER ||
                     event.key.keysym.sym==SDLK_SPACE)) {
                const trg::ui::WidgetTree sharedUi=buildSharedUiTree();
                const std::string current=valueFor("focused_widget",uiVariables);
                const trg::ui::Widget* focused=sharedUi.find(current);
                if(focused && focused->type==trg::ui::WidgetType::Button) {
                    int w=1,h=1; SDL_GetWindowSize(window,&w,&h);
                    const double px=(focused->x+focused->width*0.5-viewportX)*w/100.0;
                    const double py=(100.0-(focused->y+focused->height*0.5-viewportY))*h/100.0;
                    trg_linux_ui::click(px,py,w,h);
                }
            }
            else if(event.type==SDL_MOUSEMOTION) {
                int w=1,h=1; SDL_GetWindowSize(window,&w,&h);
                uiVariables["pointer_x"]=event.motion.x*100.0/w+viewportX;
                uiVariables["pointer_y"]=100.0-event.motion.y*100.0/h+viewportY;
                uiTypes["pointer_x"]="num"; uiTypes["pointer_y"]="num";
            }
            else if(event.type==SDL_MOUSEBUTTONUP && event.button.button==SDL_BUTTON_LEFT) {
                int w=1,h=1; SDL_GetWindowSize(window,&w,&h);
                trg_linux_ui::click(event.button.x,event.button.y,w,h);
            }
        }
        const auto now=std::chrono::steady_clock::now();
        const double delta=std::chrono::duration<double>(now-lastFrame).count();
        lastFrame=now;
        if(!everyTasks.empty()) {
            for(std::size_t i=0;i<everyTasks.size();) {
                if(now<everyTasks[i].nextRun) {++i;continue;}
                EveryTask task=everyTasks[i];
                everyTasks[i].nextRun=now+task.interval;
                Flow flow;
                executeBlock(task.body,0,task.body.size(),uiVariables,uiTypes,uiDefaults,
                             flow,task.manualMode,task.uiMode,task.blockIndex.get());
                if(flow.stopped) {everyTasks.clear();break;}
                ++i;
            }
        }
        if(!physicsBodies.empty()) physicsStep(std::clamp(delta,0.0,0.05),uiVariables,uiTypes);
        refreshCollisionWatches(uiVariables,uiTypes);
        int width=1,height=1;
        SDL_GetWindowSize(window,&width,&height);
        SDL_RenderSetLogicalSize(renderer,width,height);
        trgScreenWidth=width; trgScreenHeight=height;
        trg_linux_ui::render(renderer,width,height,fallback);
        SDL_Delay(1);
    }
    if(fallback) TTF_CloseFont(fallback);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    if(ownTTF) TTF_Quit();
    if(ownSDL) SDL_Quit();
    return 0;
}

#endif
