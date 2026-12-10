#include "../TRG-Art.h"
#include <cassert>
#include <cmath>

int main() {
    using namespace trg::art;
    Scene scene;
    Art group; group.name="hud"; group.kind=Kind::Group;
    Art rocket; rocket.name="rocket"; rocket.kind=Kind::Rocket; rocket.x=10; rocket.y=20;
    Art flame; flame.name="flame"; flame.kind=Kind::Circle; flame.x=8; flame.y=24;
    assert(scene.put(group)); assert(scene.put(rocket)); assert(scene.put(flame));
    assert(scene.setParent("rocket","hud")); assert(scene.setParent("flame","hud"));
    assert(scene.moveGroup("hud",5,7));
    assert(scene.find("rocket")->x==15 && scene.find("rocket")->y==27);
    assert(scene.find("flame")->x==13 && scene.find("flame")->y==31);
    assert(scene.setGroupVisible("hud",false));
    assert(!scene.find("rocket")->visible && !scene.find("flame")->visible);
    assert(scene.setGroupVisible("hud",true));
    scene.animateTo("hud",15,17,2);
    scene.update(1);
    assert(std::abs(scene.find("hud")->x-10)<1e-9);
    assert(std::abs(scene.find("rocket")->x-20)<1e-9);
    scene.animateTo("rocket",35,47,2);
    scene.update(1);
    assert(std::abs(scene.find("rocket")->x-27.5)<1e-9);
    Emitter emitter; emitter.rate=30; emitter.lifetime=1.5; emitter.update(0.5);
    assert(!emitter.particles.empty());
    emitter.update(2.0); assert(emitter.particles.empty());
    Joystick stick; stick.centerX=50; stick.centerY=50; stick.radius=10;
    stick.set(70,50); assert(std::abs(stick.valueX-1.0)<1e-9);
    stick.release(); assert(!stick.active && stick.valueX==0 && stick.valueY==0);
}
