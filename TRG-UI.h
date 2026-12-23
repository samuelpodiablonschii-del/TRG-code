#ifndef TRG_UI_H
#define TRG_UI_H

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace trg::ui {

enum class WidgetType : std::uint8_t {
    Container, Text, Button, TextField, PasswordField, NumberField, SearchField,
    TextArea, Checkbox, RadioGroup, Switch, Slider, RangeSlider, Dropdown,
    Combobox, SegmentedControl, DatePicker, TimePicker, ColorPicker, FilePicker,
    IconButton, Menu, ContextMenu, Navbar, Sidebar, Tabs, Breadcrumbs, Pagination,
    Stepper, Accordion, TreeView, CommandPalette, Table, DataGrid, List, ListItem,
    BarChart, LineChart, AreaChart, PieChart, ScatterChart, Histogram, Gauge,
    ProgressBar, ProgressRing, StatCard, Timeline, Calendar, KanbanBoard, Card,
    Badge, Chip, Tag, Avatar, Tooltip, Alert, Toast, Dialog, Modal, Spinner,
    Skeleton, Divider, Image, ImageGallery, Carousel, VideoPlayer, AudioPlayer,
    MarkdownView, MapView, Grid, Stack, ScrollArea, SplitPanel, ResponsiveColumns,
    Spacer, ResizablePanel, Joystick, Gamepad, VirtualDPad, TouchPad, TriggerButton
};

enum class EventType : std::uint8_t {
    Click, Change, Submit, Focus, Blur, Select, Open, Close, HoverEnter, HoverLeave,
    Press, Release, DragStart, Drag, DragEnd, KeyDown, KeyUp
};

struct Widget {
    std::string name;
    std::string label;
    WidgetType type = WidgetType::Container;
    std::string group = "default";
    std::string parent;
    std::string value;
    std::string placeholder;
    std::string background = "#FFFFFFFF";
    std::string foreground = "#FFFFFFFF";
    std::string font = "sans";
    std::string align = "left";
    std::string role;
    std::string accessibleLabel;
    std::string tooltip;
    double x = 0.0, y = 0.0, width = 20.0, height = 10.0;
    double minWidth = 0.0, minHeight = 0.0;
    double maxWidth = 100.0, maxHeight = 100.0;
    bool anchorLeft = false, anchorRight = false, anchorTop = false, anchorBottom = false;
    double anchorLeftOffset = 0.0, anchorRightOffset = 0.0;
    double anchorTopOffset = 0.0, anchorBottomOffset = 0.0;
    double radius = 0.0, opacity = 1.0, fontSize = 1.0, padding = 0.0;
    double minimum = 0.0, maximum = 100.0, step = 1.0;
    double joystickX = 0.0, joystickY = 0.0, joystickRadius = 48.0;
    bool joystickActive = false;
    int zIndex = 0, tabIndex = 0;
    bool visible = true, enabled = true, bold = false, focusable = false, focused = false, noClip = false;
    bool hovered = false, pressed = false, selected = false;
    std::vector<std::string> options;

    bool valid(std::string* reason = nullptr) const {
        auto fail = [&](const char* message) { if (reason) *reason = message; return false; };

        // A name is the stable key used by WidgetTree::find, event routing,
        // parent links, and layout snapshots. Presentation text is optional.
        if (name.empty()) return fail("widget name is required");
        if (static_cast<unsigned>(type) > static_cast<unsigned>(WidgetType::TriggerButton))
            return fail("widget type is invalid");

        if (!std::isfinite(x) || !std::isfinite(y) ||
            !std::isfinite(width) || !std::isfinite(height) ||
            !std::isfinite(minWidth) || !std::isfinite(minHeight) ||
            !std::isfinite(maxWidth) || !std::isfinite(maxHeight) ||
            !std::isfinite(anchorLeftOffset) || !std::isfinite(anchorRightOffset) ||
            !std::isfinite(anchorTopOffset) || !std::isfinite(anchorBottomOffset))
            return fail("widget geometry and constraints must be finite");
        if (width < 0 || height < 0 || minWidth < 0 || minHeight < 0 ||
            maxWidth < minWidth || maxHeight < minHeight ||
            anchorLeftOffset < 0 || anchorRightOffset < 0 ||
            anchorTopOffset < 0 || anchorBottomOffset < 0)
            return fail("widget dimensions or constraints are invalid");

        if (!std::isfinite(radius) || radius < 0 ||
            !std::isfinite(opacity) || opacity < 0 || opacity > 1)
            return fail("widget radius or opacity is invalid");
        if (!std::isfinite(fontSize) || fontSize <= 0 ||
            !std::isfinite(padding) || padding < 0)
            return fail("widget font size or padding is invalid");

        if (!std::isfinite(minimum) || !std::isfinite(maximum) ||
            !std::isfinite(step) || maximum < minimum || step <= 0)
            return fail("value range or step is invalid");
        if (!std::isfinite(joystickX) || !std::isfinite(joystickY) ||
            !std::isfinite(joystickRadius) || joystickRadius <= 0 ||
            joystickX < -1 || joystickX > 1 || joystickY < -1 || joystickY > 1)
            return fail("joystick values or radius are invalid");

        if (!font.empty() && font != "sans" && font != "serif" &&
            font != "mono" && font != "monospace")
            return fail("font must be sans, serif, or mono");
        if (!align.empty() && align != "left" && align != "center" && align != "right")
            return fail("alignment must be left, center, or right");

        if (focused && (!visible || !enabled || !(focusable || tabIndex > 0)))
            return fail("only visible, enabled, focusable widgets can hold focus");

        for (std::size_t i = 0; i < options.size(); ++i) {
            if (std::find(options.begin(), options.begin() + static_cast<std::ptrdiff_t>(i),
                          options[i]) != options.begin() + static_cast<std::ptrdiff_t>(i))
                return fail("widget options must be unique");
        }
        const bool usesOptions = type == WidgetType::Dropdown ||
            type == WidgetType::Combobox || type == WidgetType::SegmentedControl ||
            type == WidgetType::RadioGroup || type == WidgetType::Tabs;
        if (usesOptions && !value.empty() && !options.empty() &&
            std::find(options.begin(), options.end(), value) == options.end())
            return fail("widget value must match one of its options");

        if (reason) reason->clear();
        return true;
    }
};

struct Event {
    std::string widgetName;
    EventType type = EventType::Click;
    std::string value;
    std::string previousValue;
    std::string key;
    std::uint64_t sequence = 0;
};

class WidgetTree {
public:
    bool upsert(Widget widget, std::string* reason = nullptr) {
        // Source-level declarations may omit a name. Give those widgets an
        // internal stable identity so events and layout can still address them.
        if (widget.name.empty()) {
            do {
                widget.name = "__trg_widget_" + std::to_string(nextAutoName_++);
            } while (index_.find(widget.name) != index_.end());
        }
        if (!widget.valid(reason)) return false;
        auto found = index_.find(widget.name);
        if (found == index_.end()) {
            const std::size_t position = widgets_.size();
            widgets_.push_back(std::move(widget));
            index_.emplace(widgets_.back().name, position);
        } else {
            widgets_[found->second] = std::move(widget);
        }
        if (reason) reason->clear();
        return true;
    }

    const Widget* find(const std::string& name) const {
        auto it = index_.find(name);
        return it == index_.end() ? nullptr : &widgets_[it->second];
    }
    Widget* find(const std::string& name) {
        auto it = index_.find(name);
        return it == index_.end() ? nullptr : &widgets_[it->second];
    }
    bool erase(const std::string& name) {
        auto it = index_.find(name);
        if (it == index_.end()) return false;
        widgets_.erase(widgets_.begin() + static_cast<std::ptrdiff_t>(it->second));
        index_.erase(it);
        for (std::size_t i = 0; i < widgets_.size(); ++i) index_[widgets_[i].name] = i;
        return true;
    }
    // Stable draw order: lower z-index first; insertion order breaks ties.
    std::vector<const Widget*> drawOrder() const {
        std::vector<const Widget*> ordered;
        ordered.reserve(widgets_.size());
        for (const Widget& widget : widgets_) ordered.push_back(&widget);
        std::stable_sort(ordered.begin(), ordered.end(), [](const Widget* a, const Widget* b) {
            return a->zIndex < b->zIndex;
        });
        return ordered;
    }

    // Hit testing follows reverse draw order so the visually topmost widget wins.
    const Widget* hitTest(double px, double py, bool requireEnabled = true) const {
        if (!std::isfinite(px) || !std::isfinite(py)) return nullptr;
        const auto ordered = drawOrder();
        for (auto it = ordered.rbegin(); it != ordered.rend(); ++it) {
            const Widget& widget = **it;
            if (!widget.visible || widget.noClip || (requireEnabled && !widget.enabled)) continue;
            if (widget.width <= 0 || widget.height <= 0) continue;
            if (px >= widget.x && py >= widget.y &&
                px < widget.x + widget.width && py < widget.y + widget.height)
                return &widget;
        }
        return nullptr;
    }

    // Focus order is ascending tabIndex, with stable insertion order for ties.
    std::vector<const Widget*> focusOrder() const {
        std::vector<const Widget*> ordered;
        for (const Widget& widget : widgets_)
            if (widget.visible && widget.enabled && (widget.focusable || widget.tabIndex > 0))
                ordered.push_back(&widget);
        std::stable_sort(ordered.begin(), ordered.end(), [](const Widget* a, const Widget* b) {
            return a->tabIndex < b->tabIndex;
        });
        return ordered;
    }

    // Move focus with wraparound. An unknown current name starts at the
    // first item (or last item when moving backwards).
    const Widget* nextFocusable(const std::string& currentName, bool backwards = false) const {
        const auto ordered = focusOrder();
        if (ordered.empty()) return nullptr;
        auto current = std::find_if(ordered.begin(), ordered.end(), [&](const Widget* widget) {
            return widget->name == currentName;
        });
        if (current == ordered.end()) return backwards ? ordered.back() : ordered.front();
        if (backwards)
            return current == ordered.begin() ? ordered.back() : *(current - 1);
        return current + 1 == ordered.end() ? ordered.front() : *(current + 1);
    }

    const std::vector<Widget>& all() const { return widgets_; }
    std::size_t size() const { return widgets_.size(); }

    bool setFocused(const std::string& name) {
        Widget* target = find(name);
        if (!target || !target->visible || !target->enabled ||
            !(target->focusable || target->tabIndex > 0)) return false;
        for (Widget& widget : widgets_) widget.focused = widget.name == name;
        return true;
    }

    bool clearFocus(const std::string& name) {
        Widget* target = find(name);
        if (!target || !target->focused) return false;
        target->focused = false;
        return true;
    }

    std::string focusedName() const {
        for (const Widget& widget : widgets_)
            if (widget.focused) return widget.name;
        return {};
    }

    // Every parent must exist and be a layout-capable container. Validate the
    // complete tree, not only branches that happen to have a layout spec.
    bool validateHierarchy(std::string* reason = nullptr) const {
        auto fail = [&](const char* message) {
            if (reason) *reason = message;
            return false;
        };
        for (const Widget& widget : widgets_) {
            if (widget.parent.empty()) continue;
            const Widget* parent = find(widget.parent);
            if (!parent) return fail("widget parent does not exist");
            switch (parent->type) {
                case WidgetType::Container: case WidgetType::Card:
                case WidgetType::Grid: case WidgetType::Stack:
                case WidgetType::ScrollArea: case WidgetType::SplitPanel:
                case WidgetType::ResponsiveColumns: case WidgetType::ResizablePanel:
                case WidgetType::Sidebar:
                    break;
                default:
                    return fail("widget parent is not a layout container");
            }
        }
        for (const Widget& widget : widgets_) {
            std::unordered_map<std::string, bool> seen;
            const Widget* current = &widget;
            while (current && !current->parent.empty()) {
                if (!seen.emplace(current->name, true).second)
                    return fail("cyclic widget parent hierarchy");
                current = find(current->parent);
            }
            if (current && !seen.emplace(current->name, true).second)
                return fail("cyclic widget parent hierarchy");
        }
        if (reason) reason->clear();
        return true;
    }

private:
    std::vector<Widget> widgets_;
    std::unordered_map<std::string, std::size_t> index_;
    std::uint64_t nextAutoName_ = 1;
};

class EventQueue {
public:
    explicit EventQueue(std::size_t capacity = 4096) : capacity_(std::max<std::size_t>(1, capacity)) {}
    bool push(Event event) {
        if (events_.size() >= capacity_) return false;
        event.sequence = nextSequence_++;
        events_.push_back(std::move(event));
        return true;
    }
    std::optional<Event> pop() {
        if (events_.empty()) return std::nullopt;
        Event event = std::move(events_.front());
        events_.pop_front();
        return event;
    }
    std::size_t size() const { return events_.size(); }
    bool empty() const { return events_.empty(); }
    void clear() { events_.clear(); }
private:
    std::deque<Event> events_;
    std::size_t capacity_;
    std::uint64_t nextSequence_ = 1;
};

// Validates event/widget compatibility, queues accepted events, and applies
// value-bearing events to the shared widget snapshot.
class EventDispatcher {
public:
    explicit EventDispatcher(std::size_t capacity = 4096) : queue_(capacity) {}

    bool dispatch(WidgetTree& tree, Event event) {
        Widget* widget = tree.find(event.widgetName);
        if (!widget || !widget->visible || !widget->enabled || !supports(*widget, event.type))
            return false;

        const bool changesValue = event.type == EventType::Change || event.type == EventType::Select ||
            ((event.type == EventType::Drag || event.type == EventType::DragStart) &&
             (widget->type == WidgetType::Joystick ||
             widget->type == WidgetType::Gamepad || widget->type == WidgetType::VirtualDPad ||
             widget->type == WidgetType::TouchPad));
        if (changesValue && !validValue(*widget, event.value)) return false;
        if (changesValue &&
            (widget->type == WidgetType::Checkbox || widget->type == WidgetType::Switch)) {
            std::transform(event.value.begin(), event.value.end(), event.value.begin(),
                [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            if (event.value == "1" || event.value == "on") event.value = "true";
            else if (event.value == "0" || event.value == "off") event.value = "false";
        }
        event.previousValue = widget->value;
        const std::string newValue = event.value;
        const EventType acceptedType = event.type;
        const std::string acceptedName = event.widgetName;
        if (!queue_.push(std::move(event))) return false;
        if (changesValue) {
            widget->value = newValue;
            if (widget->type == WidgetType::Joystick || widget->type == WidgetType::Gamepad ||
                widget->type == WidgetType::VirtualDPad || widget->type == WidgetType::TouchPad) {
                const std::size_t separator = newValue.find(',');
                double axisX = 0, axisY = 0;
                parseNumber(newValue.substr(0, separator), axisX);
                parseNumber(newValue.substr(separator + 1), axisY);
                widget->joystickX = axisX;
                widget->joystickY = axisY;
                widget->joystickActive = acceptedType == EventType::Drag ||
                    acceptedType == EventType::DragStart;
            }
        }
        if (acceptedType == EventType::DragEnd &&
            (widget->type == WidgetType::Joystick || widget->type == WidgetType::Gamepad ||
             widget->type == WidgetType::VirtualDPad || widget->type == WidgetType::TouchPad)) {
            widget->joystickX = 0;
            widget->joystickY = 0;
            widget->joystickActive = false;
            widget->value = "0,0";
        }
        if (acceptedType == EventType::Focus) tree.setFocused(acceptedName);
        else if (acceptedType == EventType::Blur) tree.clearFocus(acceptedName);
        else if (acceptedType == EventType::HoverEnter) widget->hovered = true;
        else if (acceptedType == EventType::HoverLeave) widget->hovered = false;
        else if (acceptedType == EventType::Press) widget->pressed = true;
        else if (acceptedType == EventType::Release) widget->pressed = false;
        return true;
    }

    std::optional<Event> pop() { return queue_.pop(); }
    std::size_t size() const { return queue_.size(); }
    bool empty() const { return queue_.empty(); }

private:
    static bool parseNumber(const std::string& text, double& result) {
        if (text.empty()) return false;
        errno = 0;
        char* end = nullptr;
        const char* begin = text.c_str();
        result = std::strtod(begin, &end);
        if (end == begin || errno == ERANGE || !std::isfinite(result)) return false;
        while (*end && std::isspace(static_cast<unsigned char>(*end))) ++end;
        return *end == '\0';
    }

    static bool validValue(const Widget& widget, const std::string& value) {
        switch (widget.type) {
            case WidgetType::Checkbox:
            case WidgetType::Switch: {
                std::string normalized = value;
                std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                    [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                return normalized == "true" || normalized == "false" ||
                    normalized == "1" || normalized == "0" ||
                    normalized == "on" || normalized == "off";
            }
            case WidgetType::NumberField:
            case WidgetType::Slider: {
                double number = 0.0;
                return parseNumber(value, number) &&
                    number >= widget.minimum && number <= widget.maximum;
            }
            case WidgetType::Joystick:
            case WidgetType::Gamepad:
            case WidgetType::VirtualDPad:
            case WidgetType::TouchPad: {
                const std::size_t separator = value.find(',');
                if (separator == std::string::npos ||
                    value.find(',', separator + 1) != std::string::npos) return false;
                double x = 0.0, y = 0.0;
                return parseNumber(value.substr(0, separator), x) &&
                    parseNumber(value.substr(separator + 1), y) &&
                    x >= -1.0 && x <= 1.0 && y >= -1.0 && y <= 1.0;
            }
            case WidgetType::RangeSlider: {
                const std::size_t separator = value.find(',');
                if (separator == std::string::npos ||
                    value.find(',', separator + 1) != std::string::npos) return false;
                double lower = 0.0, upper = 0.0;
                return parseNumber(value.substr(0, separator), lower) &&
                    parseNumber(value.substr(separator + 1), upper) &&
                    lower >= widget.minimum && upper <= widget.maximum && lower <= upper;
            }
            case WidgetType::Dropdown:
            case WidgetType::Combobox:
            case WidgetType::SegmentedControl:
            case WidgetType::RadioGroup:
            case WidgetType::Tabs:
                return widget.options.empty() ||
                    std::find(widget.options.begin(), widget.options.end(), value) != widget.options.end();
            default:
                return true;
        }
    }

    static bool supports(const Widget& widget, EventType event) {
        switch (event) {
            case EventType::Click:
                return widget.type == WidgetType::Button || widget.type == WidgetType::IconButton;
            case EventType::Change:
                switch (widget.type) {
                    case WidgetType::TextField: case WidgetType::PasswordField:
                    case WidgetType::NumberField: case WidgetType::SearchField:
                    case WidgetType::TextArea: case WidgetType::Checkbox:
                    case WidgetType::Switch: case WidgetType::Slider:
                    case WidgetType::RangeSlider: case WidgetType::Dropdown:
                    case WidgetType::Combobox: case WidgetType::SegmentedControl:
                    case WidgetType::DatePicker: case WidgetType::TimePicker:
                    case WidgetType::ColorPicker: case WidgetType::FilePicker:
                        return true;
                    default: return false;
                }
            case EventType::Submit:
                return widget.type == WidgetType::TextField ||
                    widget.type == WidgetType::PasswordField ||
                    widget.type == WidgetType::NumberField ||
                    widget.type == WidgetType::SearchField ||
                    widget.type == WidgetType::TextArea;
            case EventType::Select:
                return widget.type == WidgetType::RadioGroup ||
                    widget.type == WidgetType::Dropdown ||
                    widget.type == WidgetType::Combobox ||
                    widget.type == WidgetType::SegmentedControl ||
                    widget.type == WidgetType::Tabs ||
                    widget.type == WidgetType::ListItem;
            case EventType::Focus: case EventType::Blur:
                return widget.focusable || widget.tabIndex > 0;
            case EventType::HoverEnter: case EventType::HoverLeave:
                return true;
            case EventType::Press: case EventType::Release:
                return widget.focusable || widget.type == WidgetType::Button ||
                    widget.type == WidgetType::Checkbox || widget.type == WidgetType::Switch;
            case EventType::Open: case EventType::Close:
                return widget.type == WidgetType::Menu ||
                    widget.type == WidgetType::ContextMenu ||
                    widget.type == WidgetType::Dropdown ||
                    widget.type == WidgetType::Combobox ||
                    widget.type == WidgetType::Accordion ||
                    widget.type == WidgetType::Dialog ||
                    widget.type == WidgetType::Modal;
            case EventType::DragStart: case EventType::Drag: case EventType::DragEnd:
                return widget.type == WidgetType::Joystick ||
                    widget.type == WidgetType::Gamepad ||
                    widget.type == WidgetType::VirtualDPad ||
                    widget.type == WidgetType::TouchPad ||
                    widget.type == WidgetType::Slider ||
                    widget.type == WidgetType::RangeSlider ||
                    widget.type == WidgetType::Image ||
                    widget.type == WidgetType::ImageGallery ||
                    widget.type == WidgetType::Carousel ||
                    widget.type == WidgetType::ResizablePanel;
            case EventType::KeyDown: case EventType::KeyUp:
                return widget.focusable || widget.tabIndex > 0;
        }
        return false;
    }

    EventQueue queue_;
};

enum class LayoutMode : std::uint8_t { Absolute, Horizontal, Vertical, Grid, ResponsiveGrid };
enum class LayoutAlign : std::uint8_t { Start, Center, End, Stretch };

struct LayoutSpec {
    std::string parent;
    LayoutMode mode = LayoutMode::Absolute;
    double paddingLeft = 0.0, paddingTop = 0.0;
    double paddingRight = 0.0, paddingBottom = 0.0;
    double gap = 0.0;
    unsigned columns = 1;
    double minColumnWidth = 24.0;
    unsigned maxColumns = 6;
    LayoutAlign horizontal = LayoutAlign::Stretch;
    LayoutAlign vertical = LayoutAlign::Stretch;
};

struct LayoutResult {
    bool ok = true;
    std::string error;
    std::size_t placed = 0;
};

// Deterministic layout snapshot. Child positions include their parent offset;
// source widget declarations remain unchanged.
class LayoutEngine {
public:
    using GeometryMap = std::unordered_map<std::string, Widget>;

    static LayoutResult apply(const WidgetTree& tree,
                              const std::vector<LayoutSpec>& layouts,
                              GeometryMap& output) {
        std::string hierarchyError;
        if (!tree.validateHierarchy(&hierarchyError))
            return {false, hierarchyError, 0};
        output.clear();
        for (const Widget& widget : tree.all()) output.emplace(widget.name, widget);
        std::unordered_map<std::string, const LayoutSpec*> byParent;
        for (const LayoutSpec& spec : layouts) {
            if (spec.parent.empty() || !tree.find(spec.parent))
                return {false, "layout parent does not exist", 0};
            if (!std::isfinite(spec.gap) || spec.gap < 0 ||
                !std::isfinite(spec.paddingLeft) || !std::isfinite(spec.paddingTop) ||
                !std::isfinite(spec.paddingRight) || !std::isfinite(spec.paddingBottom) ||
                spec.paddingLeft < 0 || spec.paddingTop < 0 ||
                spec.paddingRight < 0 || spec.paddingBottom < 0)
                return {false, "layout spacing must be finite and non-negative", 0};
            if (spec.mode == LayoutMode::Grid && spec.columns == 0)
                return {false, "grid layout requires at least one column", 0};
            if (spec.mode == LayoutMode::ResponsiveGrid &&
                (!std::isfinite(spec.minColumnWidth) || spec.minColumnWidth <= 0 || spec.maxColumns == 0))
                return {false, "responsive grid requires a positive minimum column width and maximum columns", 0};
            if (!byParent.emplace(spec.parent, &spec).second)
                return {false, "duplicate layout specification for parent", 0};
        }
        std::unordered_map<std::string, bool> assigned;
        for (const auto& entry : byParent) {
            for (const Widget& child : tree.all()) {
                if (child.parent != entry.first) continue;
                if (!assigned.emplace(child.name, true).second)
                    return {false, "widget is assigned to multiple layouts", 0};
            }
        }

        std::vector<std::pair<std::string, const LayoutSpec*>> ordered;
        ordered.reserve(byParent.size());
        for (const auto& entry : byParent) ordered.push_back(entry);
        auto depthOf = [&](const std::string& name, std::size_t& depth) {
            depth = 0;
            std::string current = name;
            std::unordered_map<std::string, bool> seen;
            while (true) {
                if (!seen.emplace(current, true).second) return false;
                const Widget* node = tree.find(current);
                if (!node || node->parent.empty()) break;
                current = node->parent;
                ++depth;
            }
            return true;
        };
        std::unordered_map<std::string, std::size_t> depths;
        for (const auto& entry : ordered) {
            std::size_t depth = 0;
            if (!depthOf(entry.first, depth))
                return {false, "cyclic widget parent hierarchy", 0};
            depths[entry.first] = depth;
        }
        std::stable_sort(ordered.begin(), ordered.end(), [&](const auto& a, const auto& b) {
            return depths[a.first] < depths[b.first];
        });

        std::size_t placed = 0;
        for (const auto& entry : ordered) {
            const Widget& parent = output.at(entry.first);
            const LayoutSpec& spec = *entry.second;
            if (spec.mode == LayoutMode::Absolute) {
                for (const Widget& source : tree.all()) {
                    if (source.parent != parent.name) continue;
                    Widget& child = output.at(source.name);
                    const double originalW = child.width, originalH = child.height;
                    if (child.anchorLeft && child.anchorRight)
                        child.width = std::clamp(parent.width-child.anchorLeftOffset-child.anchorRightOffset,
                            child.minWidth, child.maxWidth);
                    else if (child.anchorLeft) child.x = parent.x+child.anchorLeftOffset;
                    else if (child.anchorRight) child.x = parent.x+parent.width-child.anchorRightOffset-child.width;
                    if (child.anchorTop && child.anchorBottom)
                        child.height = std::clamp(parent.height-child.anchorTopOffset-child.anchorBottomOffset,
                            child.minHeight, child.maxHeight);
                    else if (child.anchorTop) child.y = parent.y+parent.height-child.anchorTopOffset-child.height;
                    else if (child.anchorBottom) child.y = parent.y+child.anchorBottomOffset;
                    if (child.anchorLeft && child.anchorRight) child.x = parent.x+child.anchorLeftOffset;
                    if (child.anchorTop && child.anchorBottom) child.y = parent.y+child.anchorBottomOffset;
                    if (child.width != originalW || child.height != originalH ||
                        child.x != source.x || child.y != source.y) ++placed;
                }
                continue;
            }
            std::vector<Widget*> children;
            for (const Widget& source : tree.all()) {
                auto found = output.find(source.name);
                if (found != output.end() && found->second.parent == parent.name &&
                    found->second.visible) children.push_back(&found->second);
            }
            std::stable_sort(children.begin(), children.end(), [](const Widget* a, const Widget* b) {
                return a->tabIndex < b->tabIndex;
            });
            if (children.empty()) continue;
            const double innerW = std::max(0.0, parent.width-spec.paddingLeft-spec.paddingRight);
            const double innerH = std::max(0.0, parent.height-spec.paddingTop-spec.paddingBottom);
            const std::size_t count = children.size();
            const std::size_t columns = spec.mode == LayoutMode::Grid
                ? std::min<std::size_t>(spec.columns, count)
                : (spec.mode == LayoutMode::ResponsiveGrid
                    ? std::min<std::size_t>({spec.maxColumns, count,
                        std::max<std::size_t>(1, static_cast<std::size_t>(std::floor((innerW+spec.gap)/(spec.minColumnWidth+spec.gap))))})
                    : (spec.mode == LayoutMode::Vertical ? 1 : count));
            const std::size_t rows = (spec.mode == LayoutMode::Grid || spec.mode == LayoutMode::ResponsiveGrid)
                ? (count+columns-1)/columns : (spec.mode == LayoutMode::Vertical ? count : 1);
            const double gapX = spec.mode == LayoutMode::Vertical ? 0.0 : spec.gap;
            const double gapY = spec.mode == LayoutMode::Horizontal ? 0.0 : spec.gap;
            const double cellW = std::max(0.0,(innerW-gapX*(columns-1))/columns);
            const double cellH = std::max(0.0,(innerH-gapY*(rows-1))/rows);
            for (std::size_t i=0;i<count;++i) {
                Widget& child=*children[i];
                const std::size_t col=spec.mode==LayoutMode::Vertical?0:
                    (spec.mode==LayoutMode::Horizontal?i:i%columns);
                const std::size_t row=spec.mode==LayoutMode::Horizontal?0:
                    (spec.mode==LayoutMode::Vertical?i:i/columns);
                const double slotX=spec.paddingLeft+col*(cellW+gapX);
                const double slotY=spec.paddingTop+row*(cellH+gapY);
                const double w=std::clamp(spec.horizontal==LayoutAlign::Stretch?cellW:child.width,
                    child.minWidth,std::max(child.minWidth,std::min(child.maxWidth,cellW)));
                const double h=std::clamp(spec.vertical==LayoutAlign::Stretch?cellH:child.height,
                    child.minHeight,std::max(child.minHeight,std::min(child.maxHeight,cellH)));
                child.width=w; child.height=h;
                child.x=parent.x+slotX; child.y=parent.y+parent.height-slotY-h;
                if(spec.horizontal==LayoutAlign::Center) child.x+=(cellW-w)/2;
                else if(spec.horizontal==LayoutAlign::End) child.x+=cellW-w;
                if(spec.vertical==LayoutAlign::Center) child.y+=(cellH-h)/2;
                else if(spec.vertical==LayoutAlign::End) child.y-=cellH-h;
                ++placed;
            }
        }
        return {true, {}, placed};
    }
};

} // namespace trg::ui
#endif // TRG_UI_H
