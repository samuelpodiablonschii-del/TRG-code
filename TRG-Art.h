#ifndef TRG_ART_H
#define TRG_ART_H

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace trg::art {

enum class Kind : std::uint8_t { Group, Rectangle, Circle, Ellipse, Line, Polygon, Star, Rocket, Sprite, Text, Path, ParticleEmitter };

struct Art {
    std::string name;
    Kind kind = Kind::Rectangle;
    std::string color = "#FFFFFFFF";
    std::string parent;
    double x=0, y=0, width=10, height=10, rotation=0, opacity=1, scaleX=1, scaleY=1;
    double radius=0, strokeWidth=0;
    bool visible=true, looping=false;
    double animationTime=0, animationDuration=0;
    double fromX=0, fromY=0, toX=0, toY=0;
};

class Scene {
public:
    bool put(Art item) {
        if(item.name.empty() || !finite(item.x) || !finite(item.y) ||
           !finite(item.width) || !finite(item.height) || !finite(item.rotation) ||
           !finite(item.opacity) || item.width<0 || item.height<0 ||
           item.opacity<0 || item.opacity>1 || item.scaleX<0 || item.scaleY<0)
            return false;
        auto it=index_.find(item.name);
        if(it==index_.end()){ index_[item.name]=items_.size(); items_.push_back(std::move(item)); }
        else items_[it->second]=std::move(item);
        return true;
    }
    Art* find(const std::string& name) {
        auto it=index_.find(name); return it==index_.end()?nullptr:&items_[it->second];
    }
    const Art* find(const std::string& name) const {
        auto it=index_.find(name); return it==index_.end()?nullptr:&items_[it->second];
    }
    bool erase(const std::string& name) {
        auto it=index_.find(name); if(it==index_.end()) return false;
        items_.erase(items_.begin()+static_cast<std::ptrdiff_t>(it->second));
        index_.clear(); for(std::size_t i=0;i<items_.size();++i) index_[items_[i].name]=i;
        return true;
    }
    bool setParent(const std::string& child,const std::string& parent) {
        Art* c=find(child); if(!c || child==parent) return false;
        if(!parent.empty()){ const Art* p=find(parent); if(!p || p->kind!=Kind::Group) return false; }
        std::string cursor=parent;
        while(!cursor.empty()){ if(cursor==child) return false; const Art* p=find(cursor); if(!p) return false; cursor=p->parent; }
        c->parent=parent; return true;
    }
    bool moveGroup(const std::string& name,double dx,double dy) {
        Art* root=find(name); if(!root || root->kind!=Kind::Group || !finite(dx)||!finite(dy)) return false;
        root->x+=dx; root->y+=dy;
        for(auto& item:items_) if(descendantOf(item,name)){ item.x+=dx; item.y+=dy; }
        return true;
    }
    bool setGroupVisible(const std::string& name,bool visible) {
        Art* root=find(name); if(!root || root->kind!=Kind::Group) return false;
        root->visible=visible; for(auto& item:items_) if(descendantOf(item,name)) item.visible=visible;
        return true;
    }
    void animateTo(const std::string& name,double x,double y,double seconds,bool loop=false) {
        Art* a=find(name); if(!a || !finite(x)||!finite(y)||!finite(seconds)||seconds<=0) return;
        a->fromX=a->x; a->fromY=a->y; a->toX=x; a->toY=y;
        a->animationTime=0; a->animationDuration=seconds; a->looping=loop;
    }
    void update(double dt) {
        if(!finite(dt)||dt<=0) return;
        for(auto& a:items_){
            if(a.animationDuration<=0) continue;
            a.animationTime+=dt;
            double t=a.animationTime/a.animationDuration;
            if(a.looping) t=std::fmod(t,1.0); else t=std::min(t,1.0);
            const double oldX=a.x, oldY=a.y;
            a.x=a.fromX+(a.toX-a.fromX)*t; a.y=a.fromY+(a.toY-a.fromY)*t;
            if(a.kind==Kind::Group){
                const double dx=a.x-oldX, dy=a.y-oldY;
                if(dx!=0 || dy!=0) for(auto& child:items_)
                    if(descendantOf(child,a.name)){ child.x+=dx; child.y+=dy; }
            }
            if(!a.looping && t>=1) a.animationDuration=0;
        }
    }
    const std::vector<Art>& items() const { return items_; }
private:
    static bool finite(double v){ return std::isfinite(v); }
    bool descendantOf(const Art& item,const std::string& ancestor) const {
        std::string p=item.parent;
        while(!p.empty()){ if(p==ancestor) return true; const Art* a=find(p); if(!a) break; p=a->parent; }
        return false;
    }
    std::vector<Art> items_;
    std::unordered_map<std::string,std::size_t> index_;
};

struct Particle {
    double x=0,y=0,vx=0,vy=0,life=1,age=0,size=3;
    std::string color="#FFFFFFFF";
};
struct Emitter {
    double x=0,y=0,rate=24,spread=0,speed=40,lifetime=1,size=3,accumulator=0;
    std::size_t maxParticles=512;
    std::string color="#FFFFFFFF";
    std::vector<Particle> particles;
    void update(double dt) {
        if(!std::isfinite(dt)||dt<=0) return;
        accumulator+=dt*std::max(0.0,rate);
        const std::size_t available=particles.size()>=maxParticles?0:maxParticles-particles.size();
        const auto count=std::min<std::size_t>(static_cast<std::size_t>(accumulator),available);
        accumulator-=static_cast<double>(count);
        for(std::size_t i=0;i<count;++i){
            const double a=(static_cast<double>(i)*2.399963229728653)+spread*0.017453292519943295;
            particles.push_back({x,y,std::cos(a)*speed,std::sin(a)*speed,std::max(.001,lifetime),0,size,color});
        }
        for(auto& p:particles){ p.age+=dt; p.x+=p.vx*dt; p.y+=p.vy*dt; }
        particles.erase(std::remove_if(particles.begin(),particles.end(),[](const Particle& p){return p.age>=p.life;}),particles.end());
    }
};

struct Joystick {
    double centerX=0,centerY=0,radius=48,valueX=0,valueY=0;
    bool active=false;
    void set(double px,double py) {
        double dx=px-centerX,dy=py-centerY;
        const double len=std::sqrt(dx*dx+dy*dy);
        if(radius<=0){valueX=valueY=0;return;}
        if(len>radius){dx*=radius/len;dy*=radius/len;}
        valueX=dx/radius; valueY=dy/radius; active=true;
    }
    void release(){valueX=valueY=0;active=false;}
};

} // namespace trg::art
#endif
