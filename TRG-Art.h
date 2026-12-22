#ifndef TRG_ART_H
#define TRG_ART_H

// TRG Art: resolution-independent vector scene model and SVG interchange.
// Header-only and platform-neutral; renderers consume Scene::items()/definitions().
#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cstddef>
#include <iomanip>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace trg::art {

enum class Kind : std::uint8_t {
    Group, Rectangle, Circle, Ellipse, Line, Polygon, Polyline, Star,
    Rocket, Sprite, Text, Path, Image, Use, ForeignObject, ParticleEmitter
};
enum class PaintKind : std::uint8_t { None, Solid, LinearGradient, RadialGradient, Pattern };
enum class FillRule : std::uint8_t { NonZero, EvenOdd };
enum class LineCap : std::uint8_t { Butt, Round, Square };
enum class LineJoin : std::uint8_t { Miter, Round, Bevel };
enum class Units : std::uint8_t { UserSpace, ObjectBoundingBox };

struct Point { double x=0, y=0; };
struct Stop { double offset=0; std::string color="#FFFFFFFF"; double opacity=1; };
struct Paint {
    PaintKind kind=PaintKind::Solid;
    std::string color="#FFFFFFFF", reference;
    Units units=Units::ObjectBoundingBox;
    double x1=0,y1=0,x2=1,y2=0,cx=.5,cy=.5,r=.5,fx=.5,fy=.5;
    std::vector<Stop> stops;
};
struct Transform {
    double translateX=0, translateY=0, rotate=0, scaleX=1, scaleY=1;
    double skewX=0, skewY=0, originX=0, originY=0;
    std::string matrix;
};
struct Filter {
    std::string type, input="SourceGraphic", result;
    double x=0,y=0,width=0,height=0, stdDeviation=0, dx=0,dy=0;
    double radius=0, angle=0;
    std::string color="#000000", mode="normal";
    double opacity=1;
};
struct Animation {
    std::string property, from, to, values, easing="linear";
    double duration=1, delay=0, repeat=1;
    double elapsed=0; // Accumulated update time, including the configured delay.
    bool indefinite=false, alternate=false, enabled=true;
};
struct TextStyle {
    std::string family="sans-serif", weight="normal", style="normal";
    std::string anchor="start", decoration="none", direction="ltr";
    double size=16, letterSpacing=0, wordSpacing=0, lineHeight=1.2;
};
struct Art {
    std::string name, id, kindName, parent, href, text, pathData;
    Kind kind = Kind::Rectangle;
    Paint fill, stroke;
    std::string color="#FFFFFFFF"; // Backwards-compatible solid fill.
    std::string strokeColor="#00000000", blendMode="normal", filterRef, clipRef, maskRef;
    std::string markerStart, markerMid, markerEnd, className, role, ariaLabel;
    std::vector<Point> points;
    std::vector<Animation> animations;
    TextStyle textStyle;
    Transform transform;
    FillRule fillRule=FillRule::NonZero;
    LineCap lineCap=LineCap::Butt;
    LineJoin lineJoin=LineJoin::Miter;
    double x=0,y=0,width=10,height=10,rotation=0,opacity=1,scaleX=1,scaleY=1;
    double radius=0,rx=0,ry=0,strokeWidth=0,miterLimit=4;
    double dashOffset=0, fontSize=16, baseline=0;
    std::vector<double> dashArray;
    bool visible=true, looping=false, closed=true, preserveAspectRatio=true;
    double animationTime=0,animationDuration=0,fromX=0,fromY=0,toX=0,toY=0;
};
struct Definition {
    std::string id, type, content, href;
    Paint paint;
    std::vector<Stop> stops;
    std::vector<Filter> filters;
    std::vector<Point> points;
    double x=0,y=0,width=0,height=0;
    bool userSpace=false;
};

class Scene {
public:
    bool put(Art item) {
        if(item.name.empty() || !finite(item.x)||!finite(item.y)||!finite(item.width)||
           !finite(item.height)||!finite(item.rotation)||!finite(item.opacity)||
           !finite(item.scaleX)||!finite(item.scaleY)||item.width<0||item.height<0||
           item.opacity<0||item.opacity>1) return false;
        auto it=index_.find(item.name);
        if(it==index_.end()){index_[item.name]=items_.size();items_.push_back(std::move(item));}
        else items_[it->second]=std::move(item);
        return true;
    }
    Art* find(const std::string& name){auto i=index_.find(name);return i==index_.end()?nullptr:&items_[i->second];}
    const Art* find(const std::string& name)const{auto i=index_.find(name);return i==index_.end()?nullptr:&items_[i->second];}
    bool erase(const std::string& name){
        auto i=index_.find(name);if(i==index_.end())return false;
        items_.erase(items_.begin()+static_cast<std::ptrdiff_t>(i->second));reindex();return true;
    }
    void clear(){items_.clear();index_.clear();definitions.clear();viewBox={0,0,100,100};}
    bool setParent(const std::string& child,const std::string& parent){
        Art*c=find(child);if(!c||child==parent)return false;
        if(!parent.empty()){const Art*p=find(parent);if(!p||p->kind!=Kind::Group)return false;}
        std::string cursor=parent;while(!cursor.empty()){if(cursor==child)return false;const Art*p=find(cursor);if(!p)return false;cursor=p->parent;}
        c->parent=parent;return true;
    }
    bool moveGroup(const std::string& name,double dx,double dy){
        Art*r=find(name);if(!r||r->kind!=Kind::Group||!finite(dx)||!finite(dy))return false;
        r->x+=dx;r->y+=dy;for(auto&i:items_)if(descendantOf(i,name)){i.x+=dx;i.y+=dy;}return true;
    }
    bool setGroupVisible(const std::string& name,bool visible){
        Art*r=find(name);if(!r||r->kind!=Kind::Group)return false;r->visible=visible;
        for(auto&i:items_){if(descendantOf(i,name))i.visible=visible;}
        return true;
    }
    void animateTo(const std::string& name,double x,double y,double seconds,bool loop=false){
        Art*a=find(name);if(!a||!finite(x)||!finite(y)||!finite(seconds)||seconds<=0)return;
        a->fromX=a->x;a->fromY=a->y;a->toX=x;a->toY=y;a->animationTime=0;a->animationDuration=seconds;a->looping=loop;
    }
    bool animateProperty(const std::string& name, Animation animation) {
        Art* item=find(name);
        if(!item || animation.property.empty() || !finite(animation.duration) ||
           animation.duration<=0 || !finite(animation.delay) || animation.delay<0 ||
           !finite(animation.repeat) || animation.repeat<=0) return false;
        const std::string property=lower(animation.property);
        const bool numeric=property=="x"||property=="y"||property=="width"||property=="height"||
            property=="rotation"||property=="rotate"||property=="scalex"||property=="scale_x"||
            property=="scaley"||property=="scale_y"||property=="opacity"||property=="radius"||
            property=="strokewidth"||property=="stroke_width"||property=="fontsize"||property=="font_size";
        const bool paint=property=="color"||property=="fill"||property=="stroke"||property=="strokecolor";
        if(!numeric&&!paint)return false;
        if(numeric){double from=0,to=0;if(!parseNumber(animation.from,from)||!parseNumber(animation.to,to))return false;}
        else {unsigned a=0,b=0;if(!parseColor(animation.from,a)||!parseColor(animation.to,b))return false;}
        animation.elapsed=0;animation.enabled=true;item->animations.push_back(std::move(animation));return true;
    }
    void update(double dt){
        if(!finite(dt)||dt<=0)return;
        for(auto&a:items_){
            if(a.animationDuration>0){
                a.animationTime+=dt;
                double t=a.looping?std::fmod(a.animationTime/a.animationDuration,1.0):std::min(a.animationTime/a.animationDuration,1.0);
                double ox=a.x,oy=a.y;a.x=a.fromX+(a.toX-a.fromX)*t;a.y=a.fromY+(a.toY-a.fromY)*t;
                if(a.kind==Kind::Group){double dx=a.x-ox,dy=a.y-oy;if(dx||dy)for(auto&c:items_)if(descendantOf(c,a.name)){c.x+=dx;c.y+=dy;}}
                if(!a.looping&&t>=1)a.animationDuration=0;
            }
            for(Animation& animation:a.animations){
                if(!animation.enabled)continue;
                animation.elapsed+=dt;
                if(animation.elapsed<animation.delay)continue;
                const double local=animation.elapsed-animation.delay;
                const double cycle=std::max(0.001,animation.duration);
                const double total=cycle*std::max(1.0,animation.repeat);
                const bool finished=!animation.indefinite&&local>=total;
                double t=finished?1.0:std::fmod(local,cycle)/cycle;
                const auto cycleIndex=static_cast<unsigned long long>(local/cycle);
                if(animation.alternate&&(cycleIndex&1ULL))t=1.0-t;
                t=ease(t,animation.easing);
                const double oldX=a.x, oldY=a.y;
                const std::string property=lower(animation.property);
                if(property=="color"||property=="fill"||property=="stroke"||property=="strokecolor"){
                    unsigned from=0,to=0;
                    if(parseColor(animation.from,from)&&parseColor(animation.to,to)){
                        const unsigned color=interpolateColor(from,to,t);
                        const std::string value=colorString(color);
                        if(property=="stroke"||property=="strokecolor"){a.strokeColor=value;a.stroke.color=value;}
                        else {a.color=value;a.fill.color=value;}
                    }
                }else{
                    double from=0,to=0;
                    if(parseNumber(animation.from,from)&&parseNumber(animation.to,to)){
                        const double value=from+(to-from)*t;
                        if(property=="x")a.x=value;
                        else if(property=="y")a.y=value;
                        else if(property=="width")a.width=std::max(0.0,value);
                        else if(property=="height")a.height=std::max(0.0,value);
                        else if(property=="rotation"||property=="rotate")a.rotation=value;
                        else if(property=="scalex"||property=="scale_x")a.scaleX=value;
                        else if(property=="scaley"||property=="scale_y")a.scaleY=value;
                        else if(property=="opacity")a.opacity=std::clamp(value,0.0,1.0);
                        else if(property=="radius")a.radius=std::max(0.0,value);
                        else if(property=="strokewidth"||property=="stroke_width")a.strokeWidth=std::max(0.0,value);
                        else if(property=="fontsize"||property=="font_size")a.fontSize=std::max(0.0,value);
                    }
                }
                if(a.kind==Kind::Group && (a.x!=oldX || a.y!=oldY))
                    for(auto& child:items_) if(descendantOf(child,a.name)){
                        child.x+=a.x-oldX;child.y+=a.y-oldY;
                    }
                if(finished)animation.enabled=false;
            }
        }
    }
    const std::vector<Art>& items()const{return items_;}
    std::vector<Art>& items(){return items_;}
    bool addDefinition(Definition d){if(d.id.empty())return false;definitions[d.id]=std::move(d);return true;}
    const Definition* definition(const std::string&id)const{auto i=definitions.find(id);return i==definitions.end()?nullptr:&i->second;}
    std::array<double,4> viewBox{0,0,100,100};
    double width=100,height=100;
    std::string title,description;
    std::unordered_map<std::string,Definition> definitions;
private:
    static bool parseNumber(const std::string& text,double& value){
        try{std::size_t used=0;value=std::stod(text,&used);return used==text.size()&&std::isfinite(value);}catch(...){return false;}
    }
    static bool parseColor(const std::string& text,unsigned& value){
        if(text.size()!=7&&text.size()!=9)return false;
        if(text[0]!='#')return false;
        try{
            const unsigned raw=static_cast<unsigned>(std::stoul(text.substr(1),nullptr,16));
            if(text.size()==9) value=((raw&0xFFu)<<24)|(((raw>>24)&0xFFu)<<16)|
                (((raw>>16)&0xFFu)<<8)|((raw>>8)&0xFFu);
            else value=0xFF000000u|raw;
            return true;
        }catch(...){return false;}
    }
    static std::string lower(std::string text){
        for(char& c:text)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return text;
    }
    static unsigned interpolateColor(unsigned a,unsigned b,double t){
        const unsigned alphaA=(a>>24)&255,alphaB=(b>>24)&255;
        const unsigned redA=(a>>16)&255,redB=(b>>16)&255;
        const unsigned greenA=(a>>8)&255,greenB=(b>>8)&255;
        const unsigned blueA=a&255,blueB=b&255;
        auto mix=[&](unsigned x,unsigned y){return static_cast<unsigned>(std::lround(x+(static_cast<double>(y)-x)*t));};
        return (mix(alphaA,alphaB)<<24)|(mix(redA,redB)<<16)|(mix(greenA,greenB)<<8)|mix(blueA,blueB);
    }
    static std::string colorString(unsigned value){
        const unsigned rgba=(((value>>16)&0xFFu)<<24)|(((value>>8)&0xFFu)<<16)|
            ((value&0xFFu)<<8)|((value>>24)&0xFFu);
        std::ostringstream out;out<<'#'<<std::uppercase<<std::hex<<std::setw(8)<<std::setfill('0')<<rgba;return out.str();
    }
    static double ease(double t,const std::string& name){
        if(name=="ease-in")return t*t;
        if(name=="ease-out")return 1.0-(1.0-t)*(1.0-t);
        if(name=="ease-in-out")return t<0.5?2.0*t*t:1.0-std::pow(-2.0*t+2.0,2.0)/2.0;
        return t;
    }
    static bool finite(double v){return std::isfinite(v);}
    bool descendantOf(const Art&i,const std::string&a)const{
        std::string p=i.parent;while(!p.empty()){if(p==a)return true;const Art*q=find(p);if(!q)break;p=q->parent;}return false;
    }
    void reindex(){index_.clear();for(std::size_t i=0;i<items_.size();++i)index_[items_[i].name]=i;}
    std::vector<Art> items_;
    std::unordered_map<std::string,std::size_t> index_;
};

struct Particle {double x=0,y=0,vx=0,vy=0,life=1,age=0,size=3;std::string color="#FFFFFFFF";};
struct Emitter {
    double x=0,y=0,rate=24,spread=0,speed=40,lifetime=1,size=3,accumulator=0;
    std::size_t maxParticles=512;std::string color="#FFFFFFFF";std::vector<Particle> particles;
    void update(double dt){
        if(!std::isfinite(dt)||dt<=0)return;
        accumulator+=dt*std::max(0.0,rate);
        std::size_t available=particles.size()>=maxParticles?0:maxParticles-particles.size();
        std::size_t count=std::min<std::size_t>(static_cast<std::size_t>(accumulator),available);accumulator-=count;
        for(std::size_t i=0;i<count;++i){double a=i*2.399963229728653+spread*.017453292519943295;
            particles.push_back({x,y,std::cos(a)*speed,std::sin(a)*speed,std::max(.001,lifetime),0,size,color});}
        for(auto&p:particles){p.age+=dt;p.x+=p.vx*dt;p.y+=p.vy*dt;}
        particles.erase(std::remove_if(particles.begin(),particles.end(),[](const Particle&p){return p.age>=p.life;}),particles.end());
    }
};
struct Joystick {
    double centerX=0,centerY=0,radius=48,valueX=0,valueY=0;bool active=false;
    void set(double px,double py){double dx=px-centerX,dy=py-centerY,len=std::sqrt(dx*dx+dy*dy);
        if(radius<=0){valueX=valueY=0;return;}if(len>radius){dx*=radius/len;dy*=radius/len;}
        valueX=dx/radius;valueY=dy/radius;active=true;}
    void release(){valueX=valueY=0;active=false;}
};

inline std::string escapeXml(const std::string&s){
    std::string o;for(char c:s)switch(c){case '&':o+="&amp;";break;case '<':o+="&lt;";break;case '>':o+="&gt;";break;case '"':o+="&quot;";break;case '\'':o+="&apos;";break;default:o+=c;}return o;
}
inline const char* kindTag(Kind k){
    switch(k){case Kind::Group:return "g";case Kind::Rectangle:return "rect";case Kind::Circle:return "circle";
    case Kind::Ellipse:return "ellipse";case Kind::Line:return "line";case Kind::Polygon:return "polygon";
    case Kind::Polyline:return "polyline";case Kind::Text:return "text";case Kind::Path:return "path";
    case Kind::Image:return "image";case Kind::Use:return "use";default:return "g";}
}
inline std::string number(double v){std::ostringstream s;s<<std::setprecision(12)<<v;return s.str();}

// SVG export is deliberately explicit: unsupported external resources are preserved
// as references rather than silently embedded or executed.
inline std::string toSvg(const Scene& scene){
    std::ostringstream o;o<<"<svg xmlns=\"http://www.w3.org/2000/svg\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\""<<number(scene.width)<<"\" height=\""<<number(scene.height)<<"\" viewBox=\"";
    for(double v:scene.viewBox)o<<number(v)<<' ';
    o<<"\" version=\"1.1\">";
    if(!scene.title.empty())o<<"<title>"<<escapeXml(scene.title)<<"</title>";
    if(!scene.description.empty())o<<"<desc>"<<escapeXml(scene.description)<<"</desc>";
    if(!scene.definitions.empty()){
        o<<"<defs>";for(const auto&entry:scene.definitions){const auto&d=entry.second;
            if(d.type=="linearGradient"||d.type=="radialGradient"){o<<'<'<<d.type<<" id=\""<<escapeXml(d.id)<<"\"";if(!d.href.empty())o<<" href=\"#"<<escapeXml(d.href)<<"\"";
                o<<">";for(const auto&s:d.stops)o<<"<stop offset=\""<<number(s.offset)<<"\" stop-color=\""<<escapeXml(s.color)<<"\" stop-opacity=\""<<number(s.opacity)<<"\"/>";o<<"</"<<d.type<<">";}
            else if(d.type=="raw") o<<d.content;
            else if(d.type=="clipPath"||d.type=="mask"||d.type=="pattern"||d.type=="symbol"||d.type=="marker"||d.type=="filter")
                o<<"<"<<d.type<<" id=\""<<escapeXml(d.id)<<"\">"<<d.content<<"</"<<d.type<<">";
        }o<<"</defs>";
    }
    for(const auto&a:scene.items()){
        if(!a.visible)continue;
        const char*tag=kindTag(a.kind);o<<'<'<<tag;
        if(!a.id.empty())o<<" id=\""<<escapeXml(a.id)<<"\"";else o<<" id=\""<<escapeXml(a.name)<<"\"";
        if(a.kind==Kind::Rectangle)o<<" x=\""<<number(a.x)<<"\" y=\""<<number(a.y)<<"\" width=\""<<number(a.width)<<"\" height=\""<<number(a.height)<<"\" rx=\""<<number(a.rx?a.rx:a.radius)<<"\" ry=\""<<number(a.ry?a.ry:a.radius)<<"\"";
        else if(a.kind==Kind::Circle)o<<" cx=\""<<number(a.x)<<"\" cy=\""<<number(a.y)<<"\" r=\""<<number(a.radius)<<"\"";
        else if(a.kind==Kind::Ellipse)o<<" cx=\""<<number(a.x)<<"\" cy=\""<<number(a.y)<<"\" rx=\""<<number(a.rx)<<"\" ry=\""<<number(a.ry)<<"\"";
        else if(a.kind==Kind::Line)o<<" x1=\""<<number(a.x)<<"\" y1=\""<<number(a.y)<<"\" x2=\""<<number(a.x+a.width)<<"\" y2=\""<<number(a.y+a.height)<<"\"";
        else if(a.kind==Kind::Path)o<<" d=\""<<escapeXml(a.pathData)<<"\"";
        else if(a.kind==Kind::Text)o<<" x=\""<<number(a.x)<<"\" y=\""<<number(a.y)<<"\"";
        else if(a.kind==Kind::Image)o<<" x=\""<<number(a.x)<<"\" y=\""<<number(a.y)<<"\" width=\""<<number(a.width)<<"\" height=\""<<number(a.height)<<"\"";
        else if(a.kind==Kind::Polygon||a.kind==Kind::Polyline){o<<" points=\"";for(auto p:a.points)o<<number(p.x)<<','<<number(p.y)<<' ';o<<"\"";}
        if(!a.parent.empty())o<<" data-trg-parent=\""<<escapeXml(a.parent)<<"\"";
        if(a.kind==Kind::Image||a.kind==Kind::Use){if(!a.href.empty())o<<" href=\""<<escapeXml(a.href)<<"\"";}
        const std::string fill=a.fill.kind==PaintKind::None?"none":a.fill.kind==PaintKind::Solid?(a.fill.color=="#FFFFFFFF"?a.color:a.fill.color):a.fill.reference.empty()?a.color:"url(#"+a.fill.reference+")";
        const std::string stroke=a.stroke.kind==PaintKind::None?"none":a.stroke.kind==PaintKind::Solid?a.stroke.color:a.stroke.reference.empty()?a.strokeColor:"url(#"+a.stroke.reference+")";
        o<<" fill=\""<<escapeXml(fill)<<"\" stroke=\""<<escapeXml(stroke)<<"\" stroke-width=\""<<number(a.strokeWidth)<<"\" opacity=\""<<number(a.opacity)<<"\"";
        if(a.fillRule==FillRule::EvenOdd)o<<" fill-rule=\"evenodd\"";
        if(a.lineCap==LineCap::Round)o<<" stroke-linecap=\"round\"";else if(a.lineCap==LineCap::Square)o<<" stroke-linecap=\"square\"";
        if(a.lineJoin==LineJoin::Round)o<<" stroke-linejoin=\"round\"";else if(a.lineJoin==LineJoin::Bevel)o<<" stroke-linejoin=\"bevel\"";
        if(!a.dashArray.empty()){o<<" stroke-dasharray=\"";for(double d:a.dashArray)o<<number(d)<<' ';o<<"\"";}
        if(!a.filterRef.empty())o<<" filter=\"url(#"<<escapeXml(a.filterRef)<<")\"";
        if(!a.clipRef.empty())o<<" clip-path=\"url(#"<<escapeXml(a.clipRef)<<")\"";
        if(!a.maskRef.empty())o<<" mask=\"url(#"<<escapeXml(a.maskRef)<<")\"";
        if(!a.className.empty())o<<" class=\""<<escapeXml(a.className)<<"\"";
        if(a.transform.translateX||a.transform.translateY||a.transform.rotate||a.transform.scaleX!=1||a.transform.scaleY!=1||!a.transform.matrix.empty()){
            o<<" transform=\"";if(!a.transform.matrix.empty())o<<escapeXml(a.transform.matrix);
            else {if(a.transform.translateX||a.transform.translateY)o<<"translate("<<number(a.transform.translateX)<<' '<<number(a.transform.translateY)<<") ";
                if(a.transform.rotate)o<<"rotate("<<number(a.transform.rotate)<<' '<<number(a.transform.originX)<<' '<<number(a.transform.originY)<<") ";
                if(a.transform.scaleX!=1||a.transform.scaleY!=1)o<<"scale("<<number(a.transform.scaleX)<<' '<<number(a.transform.scaleY)<<") ";}o<<"\"";
        }
        if(a.kind==Kind::Text){o<<" font-family=\""<<escapeXml(a.textStyle.family)<<"\" font-size=\""<<number(a.textStyle.size)<<"\" font-weight=\""<<escapeXml(a.textStyle.weight)<<"\" text-anchor=\""<<escapeXml(a.textStyle.anchor)<<"\"";
            o<<'>'<<escapeXml(a.text)<<"</text>";}
        else o<<"/>";
    }
    o<<"</svg>";return o.str();
}

// Small dependency-free SVG importer for common vector elements. Unknown SVG elements
// are retained as Definition fragments, allowing a richer platform renderer to handle them.
inline bool fromSvg(const std::string& svg,Scene& scene,std::string* error=nullptr){
    if(svg.find("<svg")==std::string::npos){if(error)*error="missing svg root";return false;}
    Scene parsed;auto attr=[](const std::string&t,const std::string&key)->std::string{
        std::string k=key+"=\"";auto p=t.find(k);if(p==std::string::npos)return {};p+=k.size();auto e=t.find('"',p);return e==std::string::npos?std::string():t.substr(p,e-p);};
    auto val=[&](const std::string&t,const std::string&k,double fallback=0.0){auto s=attr(t,k);if(s.empty())return fallback;try{return std::stod(s);}catch(...){return fallback;}};
    auto root=svg.find("<svg");auto end=svg.find('>',root);if(end!=std::string::npos){auto t=svg.substr(root,end-root+1);parsed.width=val(t,"width",100);parsed.height=val(t,"height",100);
        std::string vb=attr(t,"viewBox");if(!vb.empty()){std::istringstream in(vb);for(double&v:parsed.viewBox)in>>v;}}
    const std::array<std::pair<const char*,Kind>,9> tags={{{"rect",Kind::Rectangle},{"circle",Kind::Circle},{"ellipse",Kind::Ellipse},{"line",Kind::Line},{"path",Kind::Path},{"polygon",Kind::Polygon},{"polyline",Kind::Polyline},{"text",Kind::Text},{"image",Kind::Image}}};
    std::size_t serial=0;
    for(const auto&entry:tags){std::string needle="<"+std::string(entry.first);std::size_t p=0;
        while((p=svg.find(needle,p))!=std::string::npos){auto q=svg.find('>',p);if(q==std::string::npos)break;std::string t=svg.substr(p,q-p+1);Art a;a.kind=entry.second;a.name=attr(t,"id");if(a.name.empty())a.name="svg_item_"+std::to_string(++serial);a.id=attr(t,"id");
            a.x=val(t,"x",val(t,"cx",val(t,"x1")));a.y=val(t,"y",val(t,"cy",val(t,"y1")));a.width=val(t,"width",val(t,"x2")-a.x);a.height=val(t,"height",val(t,"y2")-a.y);
            a.radius=val(t,"r");a.rx=val(t,"rx");a.ry=val(t,"ry");a.strokeWidth=val(t,"stroke-width");a.opacity=val(t,"opacity",1);
            a.color=attr(t,"fill");if(a.color.empty())a.color="#000000";a.fill.color=a.color;a.strokeColor=attr(t,"stroke");a.stroke.color=a.strokeColor;
            a.pathData=attr(t,"d");a.href=attr(t,"href");if(a.href.empty())a.href=attr(t,"xlink:href");
            a.textStyle.family=attr(t,"font-family");if(a.textStyle.family.empty())a.textStyle.family="sans-serif";a.textStyle.size=val(t,"font-size",16);
            a.textStyle.weight=attr(t,"font-weight");a.className=attr(t,"class");a.filterRef=attr(t,"filter");a.clipRef=attr(t,"clip-path");a.maskRef=attr(t,"mask");
            auto idref=[](const std::string&s){auto b=s.find("#"),e=s.find(')',b);return b==std::string::npos?std::string():s.substr(b+1,e==std::string::npos?std::string::npos:e-b-1);};
            a.filterRef=idref(a.filterRef);a.clipRef=idref(a.clipRef);a.maskRef=idref(a.maskRef);
            if(a.kind==Kind::Path)a.pathData=attr(t,"d");
            if(a.kind==Kind::Text){auto close=svg.find("</text>",q);if(close!=std::string::npos)a.text=svg.substr(q+1,close-q-1);}
            if(a.kind==Kind::Polygon||a.kind==Kind::Polyline){std::istringstream in(attr(t,"points"));Point pt;char comma;while(in>>pt.x){if(in.peek()==',')in>>comma;if(!(in>>pt.y))break;a.points.push_back(pt);}}
            if(!parsed.put(std::move(a))){if(error)*error="invalid SVG element";return false;}p=q+1;
        }
    }
    // Preserve defs verbatim for filters, masks, clipping, patterns, markers and symbols.
    auto defs=svg.find("<defs>");if(defs!=std::string::npos){auto de=svg.find("</defs>",defs);if(de!=std::string::npos){Definition d;d.id="__svg_defs";d.type="raw";d.content=svg.substr(defs+6,de-defs-6);parsed.addDefinition(std::move(d));}}
    auto title=svg.find("<title>");if(title!=std::string::npos){auto e=svg.find("</title>",title);if(e!=std::string::npos)parsed.title=svg.substr(title+7,e-title-7);}
    auto desc=svg.find("<desc>");if(desc!=std::string::npos){auto e=svg.find("</desc>",desc);if(e!=std::string::npos)parsed.description=svg.substr(desc+6,e-desc-6);}
    scene=std::move(parsed);return true;
}

} // namespace trg::art
#endif