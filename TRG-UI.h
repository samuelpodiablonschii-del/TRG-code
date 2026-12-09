#ifndef TRG_UI_H
#define TRG_UI_H

#include <algorithm>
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
    Spacer, ResizablePanel
};

enum class EventType : std::uint8_t {
    Click, Change, Submit, Focus, Blur, Select, Open, Close, DragStart, Drag,
    DragEnd, KeyDown, KeyUp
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
    double x = 0.0, y = 0.0, width = 20.0, height = 10.0;
    double minWidth = 0.0, minHeight = 0.0;
    double maxWidth = 100.0, maxHeight = 100.0;
    double radius = 0.0, opacity = 1.0, fontSize = 1.0, padding = 0.0;
    double minimum = 0.0, maximum = 100.0, step = 1.0;
    int zIndex = 0, tabIndex = 0;
    bool visible = true, enabled = true, bold = false, focusable = false;
    std::vector<std::string> options;

    bool valid(std::string* reason = nullptr) const {
        auto fail = [&](const char* message) { if (reason) *reason = message; return false; };
        if (name.empty()) return fail("widget name is required");
        if (label.empty()) return fail("widget label is required");
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(width) || !std::isfinite(height))
            return fail("widget geometry must be finite");
        if (width < 0 || height < 0 || minWidth < 0 || minHeight < 0 || maxWidth < minWidth || maxHeight < minHeight)
            return fail("widget dimensions or constraints are invalid");
        if (!std::isfinite(opacity) || opacity < 0 || opacity > 1)
            return fail("opacity must be between 0 and 1");
        if (!std::isfinite(minimum) || !std::isfinite(maximum) || !std::isfinite(step) || maximum < minimum || step <= 0)
            return fail("value range or step is invalid");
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
        if (!widget.valid(reason)) return false;
        auto found = index_.find(widget.name);
        if (found == index_.end()) {
            index_.emplace(widget.name, widgets_.size());
            widgets_.push_back(std::move(widget));
        } else {
            widgets_[found->second] = std::move(widget);
        }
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
            if (!widget.visible || (requireEnabled && !widget.enabled)) continue;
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

private:
    std::vector<Widget> widgets_;
    std::unordered_map<std::string, std::size_t> index_;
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

} // namespace trg::ui
#endif // TRG_UI_H
