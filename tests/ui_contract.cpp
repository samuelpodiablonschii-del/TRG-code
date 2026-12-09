#include "../TRG-UI.h"
#include <cassert>
#include <limits>
#include <string>

int main() {
    trg::ui::WidgetTree tree;
    trg::ui::Widget button;
    button.name = "save";
    button.label = "Save";
    button.type = trg::ui::WidgetType::Button;
    std::string error;
    assert(tree.upsert(button, &error));
    assert(tree.size() == 1);
    assert(tree.find("save") && tree.find("save")->label == "Save");

    button.x = 10; button.y = 10; button.width = 30; button.height = 20;
    button.zIndex = 1; button.focusable = true; button.tabIndex = 2;
    assert(tree.upsert(button, &error));
    trg::ui::Widget overlay = button;
    overlay.name = "overlay"; overlay.label = "Overlay";
    overlay.zIndex = 5; overlay.enabled = false; overlay.tabIndex = 1;
    assert(tree.upsert(overlay, &error));
    assert(tree.hitTest(15, 15) && tree.hitTest(15, 15)->name == "save");
    assert(tree.hitTest(15, 15, false) && tree.hitTest(15, 15, false)->name == "overlay");
    assert(tree.hitTest(100, 100) == nullptr);
    assert(tree.hitTest(15, 15) == tree.hitTest(15, 15));
    const auto draw = tree.drawOrder();
    assert(draw.size() == 2 && draw.front()->name == "save" && draw.back()->name == "overlay");
    const auto focus = tree.focusOrder();
    assert(focus.size() == 1 && focus.front()->name == "save");

    assert(tree.nextFocusable("") && tree.nextFocusable("")->name == "save");
    assert(tree.nextFocusable("save") && tree.nextFocusable("save")->name == "save");
    assert(tree.nextFocusable("missing", true) && tree.nextFocusable("missing", true)->name == "save");

    button.label = "Save changes";
    assert(tree.upsert(button, &error));
    assert(tree.size() == 2 && tree.find("save")->label == "Save changes");

    trg::ui::Widget invalid;
    assert(!tree.upsert(invalid, &error) && !error.empty());
    invalid.name = "nan_geometry"; invalid.label = "Invalid geometry";
    invalid.x = std::numeric_limits<double>::quiet_NaN();
    assert(!tree.upsert(invalid, &error));
    invalid.x = 0; invalid.padding = -1;
    assert(!tree.upsert(invalid, &error));
    invalid.padding = 0; invalid.fontSize = 0;
    assert(!tree.upsert(invalid, &error));

    trg::ui::EventQueue queue(2);
    assert(queue.push({"save", trg::ui::EventType::Click, "", "", "", 0}));
    assert(queue.push({"save", trg::ui::EventType::Submit, "ok", "", "Enter", 0}));
    assert(!queue.push({"save", trg::ui::EventType::Click, "", "", "", 0}));
    auto first = queue.pop();
    auto second = queue.pop();
    assert(first && second && first->sequence < second->sequence);
    assert(queue.empty());

    trg::ui::Widget field;
    field.name = "username"; field.label = "Username";
    field.type = trg::ui::WidgetType::TextField; field.value = "old";
    field.focusable = true; field.tabIndex = 3;
    assert(tree.upsert(field, &error));
    trg::ui::Widget choice;
    choice.name = "mode"; choice.label = "Mode";
    choice.type = trg::ui::WidgetType::Dropdown;
    choice.options = {"basic", "advanced"};
    assert(tree.upsert(choice, &error));

    trg::ui::EventDispatcher dispatcher(3);
    assert(dispatcher.dispatch(tree, {"save", trg::ui::EventType::Click}));
    auto click = dispatcher.pop();
    assert(click && click->type == trg::ui::EventType::Click && click->widgetName == "save");
    assert(dispatcher.dispatch(tree, {"username", trg::ui::EventType::Change, "new"}));
    assert(tree.find("username")->value == "new");
    auto change = dispatcher.pop();
    assert(change && change->previousValue == "old" && change->value == "new");
    assert(dispatcher.dispatch(tree, {"username", trg::ui::EventType::Submit, "", "", "Enter"}));
    auto submit = dispatcher.pop();
    assert(submit && submit->type == trg::ui::EventType::Submit);
    assert(change->sequence < submit->sequence);
    assert(!dispatcher.dispatch(tree, {"mode", trg::ui::EventType::Select, "unknown"}));
    assert(tree.find("mode")->value.empty());
    assert(dispatcher.dispatch(tree, {"mode", trg::ui::EventType::Select, "advanced"}));
    assert(tree.find("mode")->value == "advanced");
    auto selection = dispatcher.pop();
    assert(selection && selection->previousValue.empty() && selection->value == "advanced");
    assert(submit->sequence < selection->sequence);
    assert(!dispatcher.dispatch(tree, {"username", trg::ui::EventType::Click}));
    assert(!dispatcher.dispatch(tree, {"mode", trg::ui::EventType::Submit}));
    assert(!dispatcher.dispatch(tree, {"missing", trg::ui::EventType::Change}));
    tree.find("username")->enabled = false;
    assert(!dispatcher.dispatch(tree, {"username", trg::ui::EventType::Change, "blocked"}));
    assert(tree.find("username")->value == "new");
    tree.find("username")->enabled = true;
    assert(dispatcher.dispatch(tree, {"username", trg::ui::EventType::Focus}));
    assert(dispatcher.dispatch(tree, {"username", trg::ui::EventType::Blur}));
    assert(dispatcher.pop() && dispatcher.pop() && dispatcher.empty());

    trg::ui::EventDispatcher bounded(1);
    assert(bounded.dispatch(tree, {"username", trg::ui::EventType::Change, "queued"}));
    assert(!bounded.dispatch(tree, {"username", trg::ui::EventType::Change, "overflow"}));
    assert(tree.find("username")->value == "queued");
    assert(bounded.pop());

    assert(tree.erase("overlay") && tree.erase("save") && tree.size() == 2);
    assert(tree.erase("username") && tree.erase("mode") && tree.size() == 0);
}
