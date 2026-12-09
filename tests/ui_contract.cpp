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

    button.label = "Save changes";
    assert(tree.upsert(button, &error));
    assert(tree.size() == 1 && tree.find("save")->label == "Save changes");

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
    assert(tree.erase("save") && tree.size() == 0);
}
