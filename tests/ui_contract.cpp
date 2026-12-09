#include "../TRG-UI.h"
#include <cassert>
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

    trg::ui::EventQueue queue(2);
    assert(queue.push({"save", trg::ui::EventType::Click, "", "", "", 0}));
    assert(queue.push({"save", trg::ui::EventType::Submit, "ok", "", "Enter", 0}));
    assert(!queue.push({"save", trg::ui::EventType::Click, "", "", "", 0}));
    auto first = queue.pop();
    auto second = queue.pop();
    assert(first && second && first->sequence < second->sequence);
    assert(queue.empty());
    assert(tree.erase("overlay") && tree.erase("save") && tree.size() == 0);
}
