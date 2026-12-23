#include "TRG-UI.h"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace trg::ui;

static Widget make(const char* name, const char* parent, double w=10, double h=5) {
    Widget widget;
    widget.name=name;
    widget.label=name;
    widget.parent=parent;
    widget.width=w;
    widget.height=h;
    widget.minWidth=1;
    widget.minHeight=1;
    widget.maxWidth=100;
    widget.maxHeight=100;
    return widget;
}

int main() {
    WidgetTree tree;
    Widget root=make("root","",100,60);
    assert(tree.upsert(root));
    assert(tree.upsert(make("a","root")));
    assert(tree.upsert(make("b","root")));
    assert(tree.upsert(make("c","root")));

    LayoutEngine::GeometryMap geometry;
    LayoutSpec row;
    row.parent="root";
    row.mode=LayoutMode::Horizontal;
    row.gap=5;
    row.paddingLeft=5;
    row.paddingRight=5;
    auto result=LayoutEngine::apply(tree,{row},geometry);
    assert(result.ok && result.placed==3);
    assert(std::abs(geometry.at("a").x-5.0)<1e-9);
    assert(std::abs(geometry.at("b").x-36.6666666667)<1e-6);
    assert(std::abs(geometry.at("c").x-68.3333333333)<1e-6);
    assert(geometry.at("a").width>0);

    LayoutSpec grid;
    grid.parent="root";
    grid.mode=LayoutMode::Grid;
    grid.columns=2;
    grid.gap=4;
    result=LayoutEngine::apply(tree,{grid},geometry);
    assert(result.ok && result.placed==3);
    assert(geometry.at("a").x < geometry.at("b").x);
    assert(geometry.at("c").y < geometry.at("a").y);

    LayoutSpec invalid;
    invalid.parent="missing";
    result=LayoutEngine::apply(tree,{invalid},geometry);
    assert(!result.ok);

    invalid.parent="root";
    invalid.mode=LayoutMode::Grid;
    invalid.columns=0;
    result=LayoutEngine::apply(tree,{invalid},geometry);
    assert(!result.ok);

    LayoutSpec duplicate=row;
    result=LayoutEngine::apply(tree,{row,duplicate},geometry);
    assert(!result.ok);

    // Responsive grids reflow from four columns to two as their parent narrows.
    LayoutSpec responsive;
    responsive.parent="root";
    responsive.mode=LayoutMode::ResponsiveGrid;
    responsive.minColumnWidth=45;
    responsive.maxColumns=4;
    responsive.gap=2;
    result=LayoutEngine::apply(tree,{responsive},geometry);
    assert(result.ok && result.placed==3);
    assert(geometry.at("a").x < geometry.at("b").x);
    assert(geometry.at("c").y < geometry.at("a").y);

    // Anchors retain edge offsets and stretch between opposing anchors.
    WidgetTree anchoredTree;
    Widget anchorParent=make("anchor_parent","",100,60);
    anchorParent.x=10; anchorParent.y=20;
    assert(anchoredTree.upsert(anchorParent));
    Widget anchored=make("anchored","anchor_parent",20,10);
    anchored.anchorLeft=true; anchored.anchorRight=true;
    anchored.anchorLeftOffset=5; anchored.anchorRightOffset=7;
    anchored.anchorTop=true; anchored.anchorTopOffset=4;
    assert(anchoredTree.upsert(anchored));
    LayoutSpec absolute;
    absolute.parent="anchor_parent";
    absolute.mode=LayoutMode::Absolute;
    result=LayoutEngine::apply(anchoredTree,{absolute},geometry);
    assert(result.ok && result.placed==1);
    assert(std::abs(geometry.at("anchored").x-15.0)<1e-9);
    assert(std::abs(geometry.at("anchored").width-88.0)<1e-9);
    assert(std::abs(geometry.at("anchored").y-66.0)<1e-9);

    // Hover and press states are tracked independently from value changes.
    Widget hoverButton=make("hover_button","",20,10);
    hoverButton.type=WidgetType::Button;
    hoverButton.focusable=true;
    assert(tree.upsert(hoverButton));
    Event hoverIn;
    hoverIn.widgetName="hover_button";
    hoverIn.type=EventType::HoverEnter;
    assert(events.dispatch(tree,hoverIn));
    assert(tree.find("hover_button")->hovered);
    Event press;
    press.widgetName="hover_button";
    press.type=EventType::Press;
    assert(events.dispatch(tree,press));
    assert(tree.find("hover_button")->pressed);
    Event hoverOut;
    hoverOut.widgetName="hover_button";
    hoverOut.type=EventType::HoverLeave;
    assert(events.dispatch(tree,hoverOut));
    assert(!tree.find("hover_button")->hovered);
    Event unpress;
    unpress.widgetName="hover_button";
    unpress.type=EventType::Release;
    assert(events.dispatch(tree,unpress));
    assert(!tree.find("hover_button")->pressed);

    Widget joystick;
    joystick.name="move";
    joystick.label="Movement";
    joystick.type=WidgetType::Joystick;
    joystick.width=20;
    joystick.height=20;
    assert(tree.upsert(joystick));
    EventDispatcher events;
    Event drag;
    drag.widgetName="move";
    drag.type=EventType::Drag;
    drag.value="0.6,-0.4";
    assert(events.dispatch(tree,drag));
    const Widget* activeStick=tree.find("move");
    assert(activeStick && activeStick->joystickActive);
    assert(std::abs(activeStick->joystickX-0.6)<1e-9);
    assert(std::abs(activeStick->joystickY+0.4)<1e-9);
    Event release;
    release.widgetName="move";
    release.type=EventType::DragEnd;
    assert(events.dispatch(tree,release));
    const Widget* releasedStick=tree.find("move");
    assert(releasedStick && !releasedStick->joystickActive);
    assert(releasedStick->joystickX==0 && releasedStick->joystickY==0);

    std::cout << "TRG UI layout tests passed\n";
    return 0;
}
