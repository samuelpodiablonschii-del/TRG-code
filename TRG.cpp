#if !defined(TRG_INTERPRETER_ONLY) && !defined(__ANDROID__)
#include "EditorSources.h"
#endif
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <functional>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <map>
#include <numeric>
#include <ctime>
#include <system_error>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <variant>
#include <thread>
#include <condition_variable>
#include <atomic>
#include <mutex>
#include <stdexcept>
#include <memory>
#include <array>
#include <deque>
#include <regex>
#include <cerrno>
#include "TRG-AI.h"
#include "TRG-UI.h"
#include "TRG-Art.h"
#include "TRG-Audio.h"
#if defined(__linux__) && !defined(__ANDROID__) && !defined(TRG_TEST_CONSOLE)
#include <SDL.h>
#include <SDL_ttf.h>
#endif
#ifndef _WIN32
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
#ifdef __linux__
#include <sys/utsname.h>
#endif

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <tlhelp32.h>
#include <oleacc.h>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "oleacc.lib")
#endif

// The current runtime exposes Bluetooth extension declarations but does not
// call platform Bluetooth APIs directly. Avoid requiring platform-specific
// Bluetooth development headers just to build the interpreter.

#if defined(_WIN32)
#define TRG_NETWORK_DLL_EXPORT __declspec(dllexport)
#define TRG_BLUETOOTH_DLL_EXPORT __declspec(dllexport)
#else
#define TRG_NETWORK_DLL_EXPORT __attribute__((visibility("default")))
#define TRG_BLUETOOTH_DLL_EXPORT __attribute__((visibility("default")))
#endif

#include <string>

TRG_NETWORK_DLL_EXPORT std::string httpGet(const std::string& url, std::string& error);
TRG_NETWORK_DLL_EXPORT std::string httpPost(const std::string& url, const std::string& body, std::string& error);
extern TRG_NETWORK_DLL_EXPORT bool networkEnabled;

TRG_BLUETOOTH_DLL_EXPORT bool bluetoothConnect(std::string deviceAddress);
TRG_BLUETOOTH_DLL_EXPORT int bluetoothSend(std::string data);
TRG_BLUETOOTH_DLL_EXPORT std::string bluetoothReceive();
TRG_BLUETOOTH_DLL_EXPORT bool bluetoothAvailable();
TRG_BLUETOOTH_DLL_EXPORT std::string bluetoothGetLocalAddress();
TRG_BLUETOOTH_DLL_EXPORT bool bluetoothEnabled = false;
TRG_BLUETOOTH_DLL_EXPORT std::vector<std::string> bluetoothDevices;

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <gdiplus.h>
#include <richedit.h>
#include "resource.h"
#elif defined(__ANDROID__)
#include <jni.h>
#define VK_SPACE 0x20
#define VK_RETURN 0x0D
#define VK_ESCAPE 0x1B
#define VK_TAB 0x09
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_F1 0x70
#define VK_NUMPAD0 0x60
#define VK_BACK 0x08
#define VK_DELETE 0x2E
#define VK_INSERT 0x2D
#define VK_HOME 0x24
#define VK_END 0x23
#define VK_PRIOR 0x21
#define VK_NEXT 0x22
#define VK_CAPITAL 0x14
#define VK_NUMLOCK 0x90
#define VK_SCROLL 0x91
#define VK_SNAPSHOT 0x2C
#define VK_PAUSE 0x13
#define VK_LWIN 0x5B
#define VK_RWIN 0x5C
#define VK_APPS 0x5D
#define VK_ADD 0x6B
#define VK_SUBTRACT 0x6D
#define VK_MULTIPLY 0x6A
#define VK_DIVIDE 0x6F
#define VK_DECIMAL 0x6E
#define VK_OEM_1 0xBA
#define VK_OEM_PLUS 0xBB
#define VK_OEM_COMMA 0xBC
#define VK_OEM_MINUS 0xBD
#define VK_OEM_PERIOD 0xBE
#define VK_OEM_2 0xBF
#define VK_OEM_3 0xC0
#define VK_OEM_4 0xDB
#define VK_OEM_5 0xDC
#define VK_OEM_6 0xDD
#define VK_OEM_7 0xDE
#endif

// Keep the interpreter's named keyboard constants available to non-Windows
// desktop builds too. These values follow the Windows virtual-key convention
// used by TRG scripts, so cross-platform scripts keep the same key identifiers.
#if !defined(_WIN32) && !defined(__ANDROID__)
#define VK_SPACE 0x20
#define VK_RETURN 0x0D
#define VK_ESCAPE 0x1B
#define VK_TAB 0x09
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_F1 0x70
#define VK_NUMPAD0 0x60
#define VK_BACK 0x08
#define VK_DELETE 0x2E
#define VK_INSERT 0x2D
#define VK_HOME 0x24
#define VK_END 0x23
#define VK_PRIOR 0x21
#define VK_NEXT 0x22
#define VK_CAPITAL 0x14
#define VK_NUMLOCK 0x90
#define VK_SCROLL 0x91
#define VK_SNAPSHOT 0x2C
#define VK_PAUSE 0x13
#define VK_LWIN 0x5B
#define VK_RWIN 0x5C
#define VK_APPS 0x5D
#define VK_ADD 0x6B
#define VK_SUBTRACT 0x6D
#define VK_MULTIPLY 0x6A
#define VK_DIVIDE 0x6F
#define VK_DECIMAL 0x6E
#define VK_OEM_1 0xBA
#define VK_OEM_PLUS 0xBB
#define VK_OEM_COMMA 0xBC
#define VK_OEM_MINUS 0xBD
#define VK_OEM_PERIOD 0xBE
#define VK_OEM_2 0xBF
#define VK_OEM_3 0xC0
#define VK_OEM_4 0xDB
#define VK_OEM_5 0xDC
#define VK_OEM_6 0xDD
#define VK_OEM_7 0xDE
#endif

struct VariableValue;
struct DictionaryData;
struct QueueData;
class ProgramBlockIndex;
using VariableList = std::vector<std::shared_ptr<VariableValue>>;
struct QueueData { VariableList items; std::size_t head = 0; };
struct VariableValue {
    std::variant<float, double, bool, std::string, std::vector<std::string>, std::vector<double>, std::shared_ptr<DictionaryData>, std::shared_ptr<QueueData>, VariableList> value = std::string();
    VariableValue() = default;
    VariableValue(const std::string& text) : value(text) {}
    VariableValue(std::string&& text) : value(std::move(text)) {}
    VariableValue(const char* text) : value(std::string(text)) {}
    // Store values as float only when conversion is exactly reversible.
    // Values requiring any additional precision remain binary64 doubles.
    VariableValue(double number) {
        if (std::isfinite(number) && static_cast<double>(static_cast<float>(number)) == number)
            value = static_cast<float>(number);
        else
            value = number;
    }
    VariableValue(bool flag) : value(flag) {}
    VariableValue(const std::vector<std::string>& items) : value(items) {}
    VariableValue(std::vector<std::string>&& items) : value(std::move(items)) {}
    VariableValue(const std::shared_ptr<DictionaryData>& dictionary) : value(dictionary) {}
    VariableValue(const VariableList& items) : value(items) {}
    VariableValue(VariableList&& items) : value(std::move(items)) {}
    VariableValue& operator=(const VariableList& items) { value = items; return *this; }
    VariableValue& operator=(VariableList&& items) { value = std::move(items); return *this; }
    VariableValue& operator=(const std::string& text) { value = text; return *this; }
    VariableValue& operator=(std::string&& text) { value = std::move(text); return *this; }
    VariableValue& operator=(const char* text) { value = std::string(text); return *this; }
    VariableValue& operator=(double number) {
        if (std::isfinite(number) && static_cast<double>(static_cast<float>(number)) == number)
            value = static_cast<float>(number);
        else
            value = number;
        return *this;
    }
    VariableValue& operator=(bool flag) { value = flag; return *this; }
    VariableValue& operator=(const std::vector<std::string>& items) { value = items; return *this; }
    VariableValue& operator=(std::vector<std::string>&& items) { value = std::move(items); return *this; }
    operator std::string() const {
        if (const auto* text = std::get_if<std::string>(&value)) return *text;
        if (const auto* number = std::get_if<float>(&value)) { std::ostringstream out; out << std::setprecision(std::numeric_limits<float>::max_digits10) << *number; return out.str(); }
        if (const auto* number = std::get_if<double>(&value)) { std::ostringstream out; out << std::setprecision(15) << *number; return out.str(); }
        if (const auto* flag = std::get_if<bool>(&value)) return *flag ? "true" : "false";
        if (const auto* numbers = std::get_if<std::vector<double>>(&value)) { std::string joined; for (double item : *numbers) { if (!joined.empty()) joined += ", "; std::ostringstream out; out << std::setprecision(15) << item; joined += out.str(); } return joined; }
        if (const auto* items = std::get_if<std::vector<std::string>>(&value)) {
            std::string joined;
            for (const auto& item : *items) {
                if (!joined.empty()) joined += ", ";
                joined += item;
            }
            return joined;
        }
        if (const auto* queue = std::get_if<std::shared_ptr<QueueData>>(&value)) { std::string joined; if (*queue) for (std::size_t index = (*queue)->head; index < (*queue)->items.size(); ++index) { const auto& item = (*queue)->items[index]; if (!joined.empty()) joined += ", "; if (item) joined += static_cast<std::string>(*item); } return joined; }
        if (const auto* list = std::get_if<VariableList>(&value)) {
            std::string joined;
            for (const auto& item : *list) {
                if (!joined.empty()) joined += ", ";
                if (item) joined += static_cast<std::string>(*item);
            }
            return joined;
        }
        return "{dictionary}";
    }
    void clear() { value = std::string(); }
};
bool isNumericValue(const VariableValue& value) {
    return std::holds_alternative<float>(value.value) ||
           std::holds_alternative<double>(value.value);
}

double numericValue(const VariableValue& value) {
    if (const auto* number = std::get_if<float>(&value.value)) return static_cast<double>(*number);
    if (const auto* number = std::get_if<double>(&value.value)) return *number;
    throw std::runtime_error("value is not numeric");
}

struct DictionaryData {
    std::unordered_map<std::string, VariableValue> values;
};

std::vector<std::string> splitDictionaryPath(const std::string& path) {
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (start <= path.size()) {
        const std::size_t dot = path.find('.', start);
        const std::string part = path.substr(start,
            dot == std::string::npos ? std::string::npos : dot - start);
        if (part.empty() || !(std::isalpha(static_cast<unsigned char>(part.front())) || part.front() == '_'))
            return {};
        for (char ch : part)
            if (!(std::isalnum(static_cast<unsigned char>(ch)) || ch == '_')) return {};
        parts.push_back(part);
        if (dot == std::string::npos) break;
        start = dot + 1;
    }
    return parts;
}

bool dictionarySetPath(const std::shared_ptr<DictionaryData>& root,
                       const std::string& path, const VariableValue& value) {
    if (!root) return false;
    const auto parts = splitDictionaryPath(path);
    if (parts.empty()) return false;
    std::shared_ptr<DictionaryData> current = root;
    for (std::size_t index = 0; index + 1 < parts.size(); ++index) {
        auto found = current->values.find(parts[index]);
        if (found == current->values.end()) {
            auto child = std::make_shared<DictionaryData>();
            current->values[parts[index]] = child;
            current = std::move(child);
        } else {
            auto* child = std::get_if<std::shared_ptr<DictionaryData>>(&found->second.value);
            if (!child || !*child) return false;
            current = *child;
        }
    }
    current->values[parts.back()] = value;
    return true;
}

bool dictionaryGetPath(const std::shared_ptr<DictionaryData>& root,
                       const std::string& path, VariableValue& result) {
    if (!root) return false;
    const auto parts = splitDictionaryPath(path);
    if (parts.empty()) return false;
    std::shared_ptr<DictionaryData> current = root;
    for (std::size_t index = 0; index < parts.size(); ++index) {
        const auto found = current->values.find(parts[index]);
        if (found == current->values.end()) return false;
        if (index + 1 == parts.size()) { result = found->second; return true; }
        const auto* child = std::get_if<std::shared_ptr<DictionaryData>>(&found->second.value);
        if (!child || !*child) return false;
        current = *child;
    }
    return false;
}

bool dictionaryRemovePath(const std::shared_ptr<DictionaryData>& root, const std::string& path) {
    if (!root) return false;
    const auto parts = splitDictionaryPath(path);
    if (parts.empty()) return false;
    std::shared_ptr<DictionaryData> current = root;
    for (std::size_t index = 0; index + 1 < parts.size(); ++index) {
        const auto found = current->values.find(parts[index]);
        if (found == current->values.end()) return false;
        const auto* child = std::get_if<std::shared_ptr<DictionaryData>>(&found->second.value);
        if (!child || !*child) return false;
        current = *child;
    }
    return current->values.erase(parts.back()) != 0;
}
using Vars = std::unordered_map<std::string, VariableValue>;
using Types = std::unordered_map<std::string, std::string>;

// Optional source-line callback installed by TRG Studio while debugging.
std::function<void(std::size_t, const Vars&)> trgStudioLineHook;
std::mutex trgStudioDebugMutex;
std::condition_variable trgStudioDebugCondition;
std::unordered_set<std::size_t> trgStudioBreakpoints;
std::unordered_map<std::string, std::string> trgStudioDebugVariables;
bool trgStudioDebugPaused = false;
std::size_t trgStudioDebugCurrentLine = 0;
std::size_t trgStudioDebugStepDepth = 0;
int trgStudioDebugStepMode = 0;
bool trgStudioDebugEnabled = false;

// Used by the shared UI helpers before its interpreter implementation below.
std::string valueFor(const std::string& word, const Vars& variables);

struct TrgFunctionClosure {
    Vars values;
    Types types;
};

struct Flow {
    bool broke = false;
    bool continued = false;
    bool stopped = false;
    bool returned = false;
    VariableValue returnValue;
};
struct TrgCallFrame {
    std::string functionName;
    std::size_t callLine = 0;
    std::size_t definitionLine = 0;
};
std::vector<TrgCallFrame> trgCallStack;
constexpr std::size_t MaximumFunctionCallDepth = 128;

struct TrgCallStackGuard {
    explicit TrgCallStackGuard(TrgCallFrame frame) {
        trgCallStack.push_back(std::move(frame));
    }
    ~TrgCallStackGuard() {
        if (!trgCallStack.empty()) trgCallStack.pop_back();
    }
    TrgCallStackGuard(const TrgCallStackGuard&) = delete;
    TrgCallStackGuard& operator=(const TrgCallStackGuard&) = delete;
};

struct TrgFunctionScopeFrame {
    std::unordered_set<std::string> localNames;
    Vars outerValues;
    Types outerTypes;
};
std::vector<TrgFunctionScopeFrame> trgFunctionScopes;

struct TrgFunctionScopeGuard {
    explicit TrgFunctionScopeGuard(TrgFunctionScopeFrame frame) {
        trgFunctionScopes.push_back(std::move(frame));
    }
    ~TrgFunctionScopeGuard() {
        if (!trgFunctionScopes.empty()) trgFunctionScopes.pop_back();
    }
    TrgFunctionScopeGuard(const TrgFunctionScopeGuard&) = delete;
    TrgFunctionScopeGuard& operator=(const TrgFunctionScopeGuard&) = delete;
};


struct EveryTask {
    std::vector<std::string> body;
    std::shared_ptr<ProgramBlockIndex> blockIndex;
    std::chrono::milliseconds interval{1000};
    std::chrono::steady_clock::time_point nextRun;
    bool manualMode = false;
    bool uiMode = false;
};

struct CollisionWatch { std::string first; std::string second; std::string result; };

struct PhysicsBody {
    std::string name;
    double vx = 0;
    double vy = 0;
    double gravity = 0;
    double drag = 0;
    double restitution = 1.0;
    bool dynamic = true;
    bool solid = true;
    bool trigger = false;
    bool frozen = false;
    bool dragLaunch = false;
    bool dragLaunching = false;
    bool launched = false;
    double launchSpeedLimit = 70.0;
    double dragStartX = 0;
    double dragStartY = 0;
    std::string gravityDirection = "none";
    double speedMultiplier = 1.0;
    bool midAirLaunch = false;
    double angle = 0;
    bool stopsMomentum = false;
    bool noClip = false;
    bool isFlipped = false;
    bool isCircle = false;
    bool squishy = false;
    double squishStrength = 0.5;
    double squishSpeed = 8.0;
    double squishBounce = 0.4;
    double squishScaleX = 1.0;
    double squishScaleY = 1.0;
    double squishVelocityX = 0.0;
    double squishVelocityY = 0.0;
};


enum class PhysicsConstraintKind { Distance, Rope, Spring };
struct PhysicsConstraint {
    std::string name;
    std::string first;
    std::string second;
    PhysicsConstraintKind kind = PhysicsConstraintKind::Distance;
    double restLength = 0.0;
    double stiffness = 80.0;
    double damping = 8.0;
};

struct AiSample { std::vector<double> inputs; double expected = 0; };
struct AiDenseLayer {
    std::size_t inputCount = 0;
    std::size_t outputCount = 0;
    // Row-major matrix: weights[output * inputCount + input].
    std::vector<double> weights;
    std::vector<double> biases;
};
struct AiModel {
    std::vector<double> weights;
    double bias = 0;
    std::vector<AiSample> samples;
    std::vector<AiDenseLayer> layers;
};

struct HblNeuron {
    double activation = 0.0;
    double threshold = 0.5;
    double potential = 0.0;
    double bias = 0.0;
};
struct HblConnection {
    std::string from;
    std::string to;
    double weight = 0.0;
};
struct HblModel {
    std::unordered_map<std::string, HblNeuron> neurons;
    std::vector<HblConnection> connections;
    std::string neuroProfile;
    double decay = 0.15;
    std::size_t steps = 0;
    std::size_t sleepCycles = 0;
    std::size_t evaluations = 0;
    double lastEvaluation = 0.0;
};
struct NeuroProfile {
    std::unordered_map<std::string, double> values;
};
struct AiTextModel {
    std::vector<std::string> corpusTokens;
    // Context keys contain up to order previous tokens, separated by 0x1f.
    // The empty key stores unigram fallbacks.
    std::unordered_map<std::string, std::unordered_map<std::string, std::size_t>> transitions;
    std::size_t order = 3;
    std::size_t topK = 0;
    double temperature = 1.0;
    std::size_t vocabularySize = 0;
    bool trained = false;
};

std::vector<std::string> aiTextTokenize(const std::string& text) {
    std::vector<std::string> result;
    std::istringstream input(text);
    std::string token;
    while (input >> token && result.size() < 1024) result.push_back(token);
    return result;
}

std::string aiTextContextKey(const std::vector<std::string>& tokens,
                             std::size_t end, std::size_t contextLength) {
    const std::size_t begin = end > contextLength ? end - contextLength : 0;
    std::string key;
    for (std::size_t index = begin; index < end; ++index) {
        if (!key.empty()) key.push_back('\x1f');
        key += tokens[index];
    }
    return key;
}

template <typename RandomEngine>
bool aiTextSampleNext(const AiTextModel& model,
                      const std::vector<std::string>& history,
                      RandomEngine& engine, std::string& nextToken) {
    if (!model.trained || model.transitions.empty()) return false;
    const std::size_t maximumContext = std::min(model.order, history.size());
    const std::unordered_map<std::string, std::size_t>* choices = nullptr;
    for (std::size_t context = maximumContext + 1; context-- > 0;) {
        const std::string key = aiTextContextKey(history, history.size(), context);
        auto found = model.transitions.find(key);
        if (found != model.transitions.end() && !found->second.empty()) {
            choices = &found->second;
            break;
        }
    }
    if (!choices) return false;

    std::vector<std::pair<std::string, std::size_t>> candidates(choices->begin(), choices->end());
    std::sort(candidates.begin(), candidates.end(), [](const auto& left, const auto& right) {
        if (left.second != right.second) return left.second > right.second;
        return left.first < right.first;
    });
    if (model.topK > 0 && candidates.size() > model.topK) candidates.resize(model.topK);

    std::vector<double> weights;
    weights.reserve(candidates.size());
    const double inverseTemperature = 1.0 / std::clamp(model.temperature, 0.1, 5.0);
    for (const auto& candidate : candidates)
        weights.push_back(std::pow(static_cast<double>(candidate.second), inverseTemperature));
    std::discrete_distribution<std::size_t> distribution(weights.begin(), weights.end());
    nextToken = candidates[distribution(engine)].first;
    return true;
}

std::vector<std::vector<double>> aiForwardPass(
    const AiModel& model, const std::vector<double>& inputs) {
    std::vector<std::vector<double>> activations;
    activations.push_back(inputs);
    for (const AiDenseLayer& layer : model.layers) {
        const std::vector<double>& previous = activations.back();
        if (previous.size() != layer.inputCount) return {};
        std::vector<double> current(layer.outputCount, 0.0);
        for (std::size_t output = 0; output < layer.outputCount; ++output) {
            double total = layer.biases[output];
            const std::size_t row = output * layer.inputCount;
            for (std::size_t input = 0; input < layer.inputCount; ++input)
                total += layer.weights[row + input] * previous[input];
            total = std::clamp(total, -30.0, 30.0);
            current[output] = 1.0 / (1.0 + std::exp(-total));
        }
        activations.push_back(std::move(current));
    }
    return activations;
}

double aiNetworkPrediction(const AiModel& model, const std::vector<double>& inputs) {
    const auto activations = aiForwardPass(model, inputs);
    return activations.empty() || activations.back().empty() ? 0.0 : activations.back().front();
}

void aiTrainNetwork(AiModel& model, int epochs, double learningRate) {
    const std::size_t layerCount = model.layers.size();
    if (!layerCount) return;
    for (int epoch = 0; epoch < epochs; ++epoch) {
        for (const AiSample& sample : model.samples) {
            const auto activations = aiForwardPass(model, sample.inputs);
            if (activations.size() != layerCount + 1 || activations.back().size() != 1) continue;

            std::vector<std::vector<double>> deltas(layerCount);
            const double output = activations.back().front();
            deltas.back().resize(1);
            deltas.back()[0] = (output - sample.expected) * output * (1.0 - output);

            for (std::size_t reverse = 1; reverse < layerCount; ++reverse) {
                const std::size_t layerIndex = layerCount - 1 - reverse;
                const AiDenseLayer& nextLayer = model.layers[layerIndex + 1];
                const std::vector<double>& layerActivation = activations[layerIndex + 1];
                deltas[layerIndex].resize(model.layers[layerIndex].outputCount);
                for (std::size_t neuron = 0; neuron < model.layers[layerIndex].outputCount; ++neuron) {
                    double propagated = 0.0;
                    for (std::size_t next = 0; next < nextLayer.outputCount; ++next)
                        propagated += nextLayer.weights[next * nextLayer.inputCount + neuron] * deltas[layerIndex + 1][next];
                    const double activation = layerActivation[neuron];
                    deltas[layerIndex][neuron] = propagated * activation * (1.0 - activation);
                }
            }

            // Apply all gradients only after deltas are calculated from the
            // pre-update weights, avoiding a layer-order-dependent backprop step.
            for (std::size_t layerIndex = 0; layerIndex < layerCount; ++layerIndex) {
                AiDenseLayer& layer = model.layers[layerIndex];
                const std::vector<double>& previous = activations[layerIndex];
                for (std::size_t outputIndex = 0; outputIndex < layer.outputCount; ++outputIndex) {
                    const double delta = deltas[layerIndex][outputIndex];
                    const std::size_t row = outputIndex * layer.inputCount;
                    for (std::size_t inputIndex = 0; inputIndex < layer.inputCount; ++inputIndex)
                        layer.weights[row + inputIndex] -= learningRate * delta * previous[inputIndex];
                    layer.biases[outputIndex] -= learningRate * delta;
                }
            }
        }
    }
}

struct UserFunction {
    std::string name;
    std::vector<std::string> params;
    std::vector<std::string> body;
    std::size_t sourceLine = 0;
    std::shared_ptr<ProgramBlockIndex> blockIndex;
    std::unordered_set<std::string> declaredLocals;
    std::shared_ptr<TrgFunctionClosure> closure;
    std::string modulePrefix;
};

struct UiBlock {
    std::string name;
    std::string label;
    std::string group;
    std::string parent;
    std::string color = "#FFFFFFFF";
    std::string shape = "square";
    std::string glowColor = "";
    double glowIntensity = 0;
    std::string gradientColor = "";
    double gradientAngle = 90;
    std::string shadowColor = "";
    double shadowBlur = 0;
    double shadowX = 0, shadowY = 0;
    double gridSize = 0;
    std::string gridColor = "#FFFFFF18";
    int z = 0;
    double x = 0;
    double y = 0;
    double width = 100;
    double height = 100;
    double cornerRadius = 0;
    double opacity = 1.0;
    double angle = 0;
    double lineWidth = 1.0;
    double curveStartX = 0, curveStartY = 0, curveEndX = 0, curveEndY = 0, curveBend = 0;
    bool stopsMomentum = false;
    bool noClip = false;
    bool isFlipped = false;
    bool visible = true;
    double visualScaleX = 1.0;
    double visualScaleY = 1.0;
};

struct UiJoystick {
    std::string name;
    std::string group;
    double x = 12, y = 18, radius = 9;
    double valueX = 0, valueY = 0;
    std::string color = "#29334AFF";
    std::string thumbColor = "#FFFFFFFF";
    int pointerId = -1;
    int z = 200000;
    bool active = false;
    bool visible = true;
};

struct Ui3DObject {
    std::string name;
    std::string group;
    std::string shape = "box";
    std::string color = "#FFFFFFFF";
    double x = 0, y = 0, z = 0;
    double width = 2, height = 2, depth = 2;
    double rotateX = 0, rotateY = 0, rotateZ = 0;
    double opacity = 1.0;
    bool visible = true;
    std::string texture = "smooth";
};

struct UiSprite {
    std::string name;
    std::string group;
    std::string parent;
    std::string path;
    double x = 0;
    double y = 0;
    double width = 10;
    double height = 10;
    double opacity = 1.0;
    int z = 0;
    bool widthAuto = true;
    bool heightAuto = true;
    bool visible = true;
    bool noClip = false;
};

// Contiguous ARGB32 memory, equivalent to a uint32_t* surface such as QImage::bits().
struct UiPixelBuffer {
    std::string name;
    std::string group;
    int width = 0;
    int height = 0;
    std::vector<std::uint32_t> pixels;
    double x = 0, y = 0, displayWidth = 100, displayHeight = 100;
    bool visible = false;
    bool dirty = true;
};
constexpr std::size_t MaximumPixelBufferPixels = 262144;
constexpr int MaximumPixelBufferDimension = 2048;


struct StructField { std::string type; std::string initial; };
using StructDefinition = std::unordered_map<std::string, StructField>;

struct UiAnimation {
    std::string name;
    double startX = 0;
    double startY = 0;
    double dx = 0;
    double dy = 0;
    double startTime = 0;
    double duration = 0;
    int fps = 60;
    bool loop = false;
    double phase = 0;
};

struct UiButton {
    std::string name;
    std::string group;
    std::string parent;
    std::string label;
    double x = 0;
    double y = 0;
    double width = 20;
    double height = 10;
    bool autoLayout = true;
    std::string color = "#FFFFFF";
    std::string textColor = "#FFFFFF";
    std::string gradientColor;
    double gradientAngle = 90;
    std::string shadowColor;
    double shadowBlur = 0, shadowX = 0, shadowY = 0;
    std::string font = "sans";
    double opacity = 1.0;
    double cornerRadius = 7;
    double textSize = 0.34;
    bool textBold = true;
    bool visible = true;
    bool noClip = false;
    bool manualMode = false;
    std::vector<std::string> body;
    std::shared_ptr<ProgramBlockIndex> blockIndex;
};

struct UiText {
    std::string name;
    std::string label;
    std::string group;
    std::string parent;
    std::string value;
    std::string color = "#FFFFFFFF";
    std::string font = "sans";
    std::string align = "left";
    std::string placeholder;
    std::string background = "#FFFFFFFF";
    double x = 0;
    double y = 0;
    double size = 5;
    double width = 30;
    double height = 8;
    double opacity = 1.0;
    int z = 300000;
    bool bold = true;
    bool visible = true;
    bool isInput = false;
    bool noClip = false;
};

struct UiStyle {
    bool hasBackground = false;
    bool hasText = false;
    bool hasGlow = false;
    bool hasRadius = false;
    bool hasOpacity = false;
    bool hasFont = false;
    bool hasSize = false;
    bool hasBold = false;
    bool hasAlign = false;
    bool hasLabel = false;
    bool hasX = false;
    bool hasY = false;
    bool hasWidth = false;
    bool hasHeight = false;
    bool hasGradient = false;
    bool hasGradientAngle = false;
    bool hasShadow = false;
    bool hasShadowBlur = false;
    bool hasShadowX = false;
    bool hasShadowY = false;
    bool hasGrid = false;
    bool hasGridColor = false;
    bool hasZ = false, hasAngle = false, hasLineWidth = false, hasVisible = false, hasNoClip = false;
    std::string background;
    std::string text;
    std::string label;
    double x = 0;
    double y = 0;
    double width = 20;
    double height = 10;
    std::string glow;
    double glowIntensity = 0.5;
    std::string gradient;
    double gradientAngle = 90;
    std::string shadow;
    double shadowBlur = 0;
    double shadowX = 0, shadowY = 0;
    double gridSize = 0;
    std::string gridColor = "#FFFFFF18";
    int z = 0;
    double angle = 0, lineWidth = 1;
    bool visible = true, noClip = false;
    double radius = 0;
    double opacity = 1.0;
    std::string font = "sans";
    double size = 5;
    bool bold = true;
    std::string align = "left";
};

struct UiGroup { std::string name; bool visible = true; std::string parent = "default"; };

using Defaults = std::unordered_map<std::string, std::string>;

struct TrgModuleExportState {
    std::unordered_set<std::string> values;
    std::unordered_set<std::string> functions;
};
thread_local TrgModuleExportState* activeModuleExportState = nullptr;
thread_local std::unordered_set<std::string> activeModulePaths;
std::unordered_map<std::string, std::unordered_set<std::string>> trgModuleFunctionExports;

std::unordered_map<std::string, UserFunction> userFunctions;
std::vector<UiBlock> uiBlocks;
std::vector<UiJoystick> uiJoysticks;
std::vector<Ui3DObject> ui3DObjects;
int uiAutoNameCounter = 1;
int threeDAutoNameCounter = 1;
std::vector<UiSprite> uiSprites;
std::vector<UiPixelBuffer> uiPixelBuffers;
std::vector<UiAnimation> uiAnimations;
std::vector<EveryTask> everyTasks;
std::vector<CollisionWatch> collisionWatches;
std::unordered_map<std::string, PhysicsBody> physicsBodies;
std::unordered_map<std::string, PhysicsConstraint> physicsConstraints;
std::unordered_map<std::string, AiModel> aiModels;
std::unordered_map<std::string, trg::ai::Tensor> aiTensors;
std::unordered_map<std::string, HblModel> aiHblModels;
std::unordered_map<std::string, NeuroProfile> aiNeuroProfiles;
std::unordered_map<std::string, AiTextModel> aiTextModels;
std::vector<UiButton> uiButtons;
std::vector<UiText> uiTexts;
std::vector<trg::ui::LayoutSpec> uiLayouts;
std::unordered_map<std::string, UiStyle> uiStyles;
std::vector<UiGroup> uiGroups;
std::string currentUiGroup = "default";
std::unordered_map<std::string, StructDefinition> userStructs;
std::vector<std::string> uiProgram;
std::vector<std::string> preparedLaunchProgram;
bool preparedLaunchProgramReady = false;
std::filesystem::path projectRoot = std::filesystem::current_path();
bool filesEnabled = false;
bool jsonEnabled = false;
struct TrgDatabaseTable { std::vector<std::string> columns; std::vector<std::string> columnTypes; std::vector<std::vector<std::string>> rows; };
struct TrgDataFrame { std::vector<std::string> columns; std::vector<std::vector<std::string>> rows; };
std::unordered_map<std::string, TrgDataFrame> trgDataFrames;
std::unordered_map<std::string, TrgDatabaseTable> trgDatabaseTables;
std::unordered_map<std::string, std::unordered_map<std::string, std::vector<std::size_t>>> trgDatabaseIndexes;
std::filesystem::path trgDatabasePath;
bool databaseEnabled = false;
bool trgDatabaseTransactionActive = false;
std::unordered_map<std::string, TrgDatabaseTable> trgDatabaseTransactionSnapshot;
std::filesystem::path trgDatabaseTransactionPathSnapshot;
std::vector<std::string> groupStack;
std::vector<std::unordered_set<std::string>> groupSnapshots;
std::unordered_map<std::string, std::vector<std::string>> variableGroups;
std::unordered_set<std::string> executedFileKeys;
std::unordered_set<std::string> activeRunFiles;
Vars uiVariables;
Types uiTypes;
Defaults uiDefaults;
int trgScreenWidth = 1280;
int trgScreenHeight = 720;
#if defined(__linux__) && !defined(__ANDROID__)
int runLinuxUi();
int runLinuxStudio(const std::filesystem::path& initial={});
#endif
#ifdef _WIN32
extern HWND mainWindow;
#endif
void refreshDisplayVariables(Vars& variables, Types& types) {
#ifdef _WIN32
    if (mainWindow) {
        RECT client = {};
        if (GetClientRect(mainWindow, &client)) {
            trgScreenWidth = std::max(1L, client.right - client.left);
            trgScreenHeight = std::max(1L, client.bottom - client.top);
        }
    }
#endif
    const int width = std::max(1, trgScreenWidth);
    const int height = std::max(1, trgScreenHeight);
    const int divisor = std::max(1, std::gcd(width, height));
    const int ratioWidth = width / divisor;
    const int ratioHeight = height / divisor;
    const std::string orientation = width > height ? "landscape" :
        (height > width ? "portrait" : "square");
    const std::string ratio = std::to_string(ratioWidth) + ":" + std::to_string(ratioHeight);
    variables["screen_width"] = static_cast<double>(width);
    variables["screen_height"] = static_cast<double>(height);
    variables["orientation"] = orientation;
    variables["screen_orientation"] = orientation;
    variables["landscape"] = width > height;
    variables["portrait"] = height > width;
    variables["is_landscape"] = width > height;
    variables["is_portrait"] = height > width;
    variables["aspect_width"] = static_cast<double>(ratioWidth);
    variables["aspect_height"] = static_cast<double>(ratioHeight);
    variables["aspect_ratio"] = ratio;
    types["screen_width"] = "num";
    types["screen_height"] = "num";
    types["orientation"] = "word";
    types["screen_orientation"] = "word";
    types["landscape"] = "toggle";
    types["portrait"] = "toggle";
    types["is_landscape"] = "toggle";
    types["is_portrait"] = "toggle";
    types["aspect_width"] = "num";
    types["aspect_height"] = "num";
    types["aspect_ratio"] = "word";
}
std::unordered_map<std::string, int> keyboardControls;
std::unordered_map<std::string, unsigned> controllerControls;
double controlsDeadzone = 0.18;
bool controlsEnabled = false;
bool webEnabled = false;
bool collisionEnabled = false;
bool physicsEnabled = false;
bool aiEnabled = false;
bool audioEnabled = false;
trg::audio::Project trgAudioProject;
std::unordered_map<std::string, trg::audio::Project> trgSounds;
std::string trgActiveSound;
bool trgSoundRecording = false;
bool trgSoundModeUsed = false;
bool trgAudioExplicitPlayback = false;
#ifdef __ANDROID__
bool trgStudioAudioAndroid(const std::vector<std::int16_t>& samples);
#endif

bool playTrgAudioProject(const trg::audio::Project& project, std::string& error) {
    std::vector<std::int16_t> pcm;
    if (!project.renderPcm(pcm, error)) return false;
#ifdef __ANDROID__
    if (!trgStudioAudioAndroid(pcm)) { error = "Android AudioTrack playback failed"; return false; }
    return true;
#elif defined(_WIN32)
    struct TrgWaveFormatEx {
        WORD formatTag; WORD channels; DWORD samplesPerSecond; DWORD averageBytesPerSecond;
        WORD blockAlign; WORD bitsPerSample; WORD extraSize;
    };
    struct TrgWaveHeader {
        LPSTR data; DWORD bufferLength; DWORD bytesRecorded; DWORD_PTR user;
        DWORD flags; DWORD loops; TrgWaveHeader* next; DWORD_PTR reserved;
    };
    using TrgWaveOutOpen = UINT (WINAPI*)(HANDLE*, UINT, const TrgWaveFormatEx*, DWORD_PTR, DWORD_PTR, DWORD);
    using TrgWaveOutHeader = UINT (WINAPI*)(HANDLE, TrgWaveHeader*, UINT);
    using TrgWaveOutClose = UINT (WINAPI*)(HANDLE);
    HMODULE winmm = LoadLibraryW(L"winmm.dll");
    if (!winmm) { error = "Windows audio service is unavailable"; return false; }
    const auto openOutput = reinterpret_cast<TrgWaveOutOpen>(GetProcAddress(winmm, "waveOutOpen"));
    const auto prepare = reinterpret_cast<TrgWaveOutHeader>(GetProcAddress(winmm, "waveOutPrepareHeader"));
    const auto write = reinterpret_cast<TrgWaveOutHeader>(GetProcAddress(winmm, "waveOutWrite"));
    const auto unprepare = reinterpret_cast<TrgWaveOutHeader>(GetProcAddress(winmm, "waveOutUnprepareHeader"));
    const auto closeOutput = reinterpret_cast<TrgWaveOutClose>(GetProcAddress(winmm, "waveOutClose"));
    if (!openOutput || !prepare || !write || !unprepare || !closeOutput) {
        FreeLibrary(winmm); error = "Windows real-time audio functions are unavailable"; return false;
    }
    TrgWaveFormatEx format{};
    format.formatTag = 1; format.channels = 2;
    format.samplesPerSecond = trg::audio::Project::sampleRate;
    format.bitsPerSample = 16; format.blockAlign = 4;
    format.averageBytesPerSecond = format.samplesPerSecond * format.blockAlign;
    HANDLE device = nullptr;
    if (openOutput(&device, static_cast<UINT>(-1), &format, 0, 0, 0) != 0) {
        FreeLibrary(winmm); error = "could not open Windows audio output"; return false;
    }
    TrgWaveHeader header{};
    header.data = reinterpret_cast<LPSTR>(pcm.data());
    header.bufferLength = static_cast<DWORD>(pcm.size() * sizeof(std::int16_t));
    if (prepare(device, &header, sizeof(header)) != 0) {
        closeOutput(device); FreeLibrary(winmm); error = "could not prepare Windows audio buffer"; return false;
    }
    if (write(device, &header, sizeof(header)) != 0) {
        unprepare(device, &header, sizeof(header)); closeOutput(device); FreeLibrary(winmm);
        error = "could not start Windows audio playback"; return false;
    }
    while ((header.flags & 1u) == 0) Sleep(5);
    unprepare(device, &header, sizeof(header));
    closeOutput(device);
    FreeLibrary(winmm);
    return true;
#elif defined(__linux__) && !defined(__ANDROID__) && !defined(TRG_TEST_CONSOLE)
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) { error = std::string("could not initialize audio: ") + SDL_GetError(); return false; }
    SDL_AudioSpec wanted{}; wanted.freq = trg::audio::Project::sampleRate; wanted.format = AUDIO_S16SYS; wanted.channels = 2; wanted.samples = 2048;
    SDL_AudioDeviceID device = SDL_OpenAudioDevice(nullptr, 0, &wanted, nullptr, 0);
    if (!device) { error = std::string("could not open audio output: ") + SDL_GetError(); return false; }
    const Uint32 bytes = static_cast<Uint32>(pcm.size() * sizeof(std::int16_t));
    if (SDL_QueueAudio(device, pcm.data(), bytes) != 0) { error = std::string("could not queue audio: ") + SDL_GetError(); SDL_CloseAudioDevice(device); return false; }
    SDL_PauseAudioDevice(device, 0);
    while (SDL_GetQueuedAudioSize(device) > 0) SDL_Delay(8);
    SDL_CloseAudioDevice(device); return true;
#else
    error = "real-time audio playback is not available in this runtime"; return false;
#endif
}
bool dataEnabled = false;
bool cryptoEnabled = false;
bool loggingEnabled = false;
bool profilerEnabled = false;
std::unordered_map<std::string, std::chrono::steady_clock::time_point> trgProfileStarts;
bool mathEnabled = false;
bool binaryEnabled = false;
bool regexEnabled = false;
bool compressionEnabled = false;
bool timeEnabled = false;
bool convertEnabled = false;
bool statsEnabled = false;
bool unitsEnabled = false;
bool styleEnabled = false;
bool artEnabled = false;
// Shared native art scene used by desktop, Android and standalone interpreter builds.
trg::art::Scene trgArtScene;
bool threeDEnabled = false;
std::string webPageHtml;
bool webRowOpen = false;
std::vector<std::string> readProgram(std::istream& source);
std::size_t errorCount = 0;
struct TrgTestRunnerState {
    std::size_t passed = 0;
    std::size_t failed = 0;
    std::string suite;
    bool active = false;
};
TrgTestRunnerState trgTestRunner;
thread_local unsigned trgTryDepth = 0;
class TrgScriptException : public std::runtime_error {
public:
    explicit TrgScriptException(const std::string& message) : std::runtime_error(message) {}
};
struct TrgTryDepthGuard {
    TrgTryDepthGuard() { ++trgTryDepth; }
    ~TrgTryDepthGuard() { if (trgTryDepth) --trgTryDepth; }
    TrgTryDepthGuard(const TrgTryDepthGuard&) = delete;
    TrgTryDepthGuard& operator=(const TrgTryDepthGuard&) = delete;
};
std::chrono::steady_clock::time_point uiStart;
std::mt19937 trgRandomEngine(std::random_device{}());
bool uiEntityBounds(const std::string& name, double& x, double& y, double& width, double& height);
void refreshCollisionWatches(Vars& variables, Types& types);
void physicsStep(double seconds, Vars& variables, Types& types);
bool setUiEntityPosition(const std::string& name, double x, double y);

// ---------------------------------------------------------
// New features: particles, viewport, network, shapes, glows
// ---------------------------------------------------------
struct Particle {
    std::string name;
    double x = 0, y = 0;
    double vx = 0, vy = 0;
    double life = 0;
    double maxLife = 0;
    double startTime = 0;
    std::string color = "#FFFFFF";
    double size = 4;
    bool active = true;
};

std::vector<Particle> particles;
double viewportX = 0;
double viewportY = 0;
bool networkEnabled = false;
bool gitEnabled = false;
bool batchEnabled = false;
std::filesystem::path batchWorkingDirectory;
bool powershellEnabled = false;
bool systemEnabled = false;
bool windowsEnabled = false;
bool linuxEnabled = false;
bool raspberryEnabled = false;
bool accessibilityEnabled = false;
bool androidEnabled = false;
bool adsEnabled = false;
bool purchasesEnabled = false;

struct HttpRequest {
    std::string method;
    std::string url;
    std::string body;
    std::string resultVar;
};

struct AsyncHttpResult {
    bool complete = false;
    std::string response;
    std::string error;
};

std::vector<HttpRequest> pendingHttpRequests;
std::mutex asyncHttpResultsMutex;
std::unordered_map<std::string, AsyncHttpResult> asyncHttpResults;
std::atomic<std::uint64_t> asyncHttpNextId{1};

std::string httpGet(const std::string& url, std::string& error);
std::string httpPost(const std::string& url, const std::string& body, std::string& error);

// Shared by the Windows editor, Android editor bridge, and project-relative commands.
std::filesystem::path currentSourcePath;

bool uiGroupIsVisible(const std::string& name) {
    if (name.empty() || name == "default") return true;
    const auto group = std::find_if(uiGroups.begin(), uiGroups.end(), [&](const UiGroup& item) {
        return item.name == name;
    });
    return group != uiGroups.end() && group->visible && uiGroupIsVisible(group->parent);
}

bool uiNameIsVisible(const std::string& name) {
    for (const UiBlock& item : uiBlocks) if (item.name == name) return item.visible && uiGroupIsVisible(item.group);
    for (const UiSprite& item : uiSprites) if (item.name == name) return item.visible && uiGroupIsVisible(item.group);
    for (const UiButton& item : uiButtons) if (item.name == name) return item.visible && uiGroupIsVisible(item.group);
    for (const UiText& item : uiTexts) if (item.name == name) return item.visible && uiGroupIsVisible(item.group);
    return false;
}

// Convert the established runtime UI vectors into the shared, validated widget model.
// Legacy vectors remain authoritative so existing TRG scripts retain their behaviour.
trg::ui::WidgetTree buildSharedUiTree() {
    trg::ui::WidgetTree tree;
    auto add = [&](trg::ui::Widget widget) {
        if (widget.name.empty()) return;
        if (widget.label.empty()) widget.label = widget.name;
        std::string ignored;
        tree.upsert(std::move(widget), &ignored);
    };
    for (const UiBlock& item : uiBlocks) {
        trg::ui::Widget w; w.name=item.name; w.label=item.label.empty()?item.name:item.label;
        w.type=trg::ui::WidgetType::Container; w.group=item.group; w.parent=item.parent; w.background=item.color;
        w.x=item.x; w.y=item.y; w.width=item.width; w.height=item.height;
        w.radius=item.cornerRadius; w.opacity=item.opacity;
        w.zIndex=std::clamp(item.z,-50000,50000); w.noClip=item.noClip || item.shape == "curve";
        w.visible=item.visible && uiGroupIsVisible(item.group); add(std::move(w));
    }
    for (const UiJoystick& item : uiJoysticks) {
        trg::ui::Widget w;
        w.name = item.name;
        w.label = item.name;
        w.type = trg::ui::WidgetType::Joystick;
        w.group = item.group;
        w.x = item.x - item.radius;
        w.y = item.y - item.radius;
        w.width = item.radius * 2;
        w.height = item.radius * 2;
        w.background = item.color;
        w.joystickX = item.valueX;
        w.joystickY = item.valueY;
        w.joystickRadius = item.radius;
        w.joystickActive = item.active;
        w.value = std::to_string(item.valueX) + "," + std::to_string(item.valueY);
        w.visible = item.visible && uiGroupIsVisible(item.group);
        w.zIndex = std::clamp(item.z, -50000, 50000);
        add(std::move(w));
    }
    for (const UiPixelBuffer& item : uiPixelBuffers) {
        trg::ui::Widget w; w.name=item.name; w.label=item.name;
        w.type=trg::ui::WidgetType::Image; w.group=item.group;
        w.x=item.x; w.y=item.y; w.width=item.displayWidth; w.height=item.displayHeight;
        w.zIndex=100000; w.visible=item.visible && uiGroupIsVisible(item.group); add(std::move(w));
    }
    for (const UiSprite& item : uiSprites) {
        trg::ui::Widget w; w.name=item.name; w.label=item.name;
        w.type=trg::ui::WidgetType::Image; w.group=item.group; w.parent=item.parent;
        w.x=item.x; w.y=item.y; w.width=item.width; w.height=item.height;
        w.opacity=item.opacity; w.zIndex=200000; w.noClip=item.noClip;
        w.visible=item.visible && uiGroupIsVisible(item.group); add(std::move(w));
    }
    for (const UiText& item : uiTexts) {
        trg::ui::Widget w; w.name=item.name; w.label=item.isInput && !item.label.empty() ? item.label : (item.value.empty()?item.name:item.value);
        w.value=item.value;
        w.type=item.isInput ? trg::ui::WidgetType::TextField : trg::ui::WidgetType::Text;
        w.group=item.group; w.parent=item.parent; w.role=item.isInput ? "input" : "text";
        w.placeholder=item.placeholder; w.background=item.background; w.noClip=item.noClip;
        w.foreground=item.color; w.font=item.font; w.align=item.align;
        w.x=item.x; w.y=item.y;
        w.width=item.isInput ? item.width : std::max(0.0,item.size);
        w.height=item.isInput ? item.height : std::max(0.0,item.size);
        w.opacity=item.opacity; w.bold=item.bold; w.zIndex=std::clamp(item.z,-50000,50000);
        w.visible=item.visible && uiGroupIsVisible(item.group); add(std::move(w));
    }
    for (const UiButton& item : uiButtons) {
        trg::ui::Widget w; w.name=item.name; w.label=item.label; w.value=item.label;
        w.type=trg::ui::WidgetType::Button; w.group=item.group; w.parent=item.parent;
        w.background=item.color; w.foreground=item.textColor; w.font=item.font;
        w.x=item.x; w.y=item.y; w.width=item.width; w.height=item.height;
        w.radius=item.cornerRadius; w.opacity=item.opacity; w.fontSize=item.textSize;
        w.bold=item.textBold; w.zIndex=400000; w.focusable=true; w.noClip=item.noClip;
        w.focused=valueFor("focused_widget", uiVariables)==item.name;
        w.role="button"; w.accessibleLabel=item.label.empty() ? item.name : item.label;
        w.visible=item.visible && uiGroupIsVisible(item.group); add(std::move(w));
    }
    if (!uiLayouts.empty()) {
        trg::ui::LayoutEngine::GeometryMap geometry;
        const trg::ui::LayoutResult result = trg::ui::LayoutEngine::apply(tree, uiLayouts, geometry);
        if (result.ok) {
            std::vector<std::string> names;
            names.reserve(tree.size());
            for (const trg::ui::Widget& widget : tree.all()) names.push_back(widget.name);
            for (const std::string& name : names) {
                const auto found = geometry.find(name);
                if (found != geometry.end()) tree.upsert(found->second);
            }
            // Keep the established platform renderers and hit testing on the
            // same computed geometry snapshot.
            for (UiBlock& item : uiBlocks) {
                const auto found = geometry.find(item.name);
                if (found != geometry.end()) {
                    item.x=found->second.x; item.y=found->second.y;
                    item.width=found->second.width; item.height=found->second.height;
                }
            }
            for (UiSprite& item : uiSprites) {
                const auto found = geometry.find(item.name);
                if (found != geometry.end()) {
                    item.x=found->second.x; item.y=found->second.y;
                    item.width=found->second.width; item.height=found->second.height;
                }
            }
            for (UiText& item : uiTexts) {
                const auto found = geometry.find(item.name);
                if (found != geometry.end()) { item.x=found->second.x; item.y=found->second.y; }
            }
            for (UiButton& item : uiButtons) {
                const auto found = geometry.find(item.name);
                if (found != geometry.end()) {
                    item.x=found->second.x; item.y=found->second.y;
                    item.width=found->second.width; item.height=found->second.height;
                }
            }
        }
    }
    return tree;
}

const char* sharedUiEventName(trg::ui::EventType type) {
    switch (type) {
        case trg::ui::EventType::Click: return "click";
        case trg::ui::EventType::Change: return "change";
        case trg::ui::EventType::Submit: return "submit";
        case trg::ui::EventType::Focus: return "focus";
        case trg::ui::EventType::Blur: return "blur";
        case trg::ui::EventType::Select: return "select";
        case trg::ui::EventType::Open: return "open";
        case trg::ui::EventType::Close: return "close";
        case trg::ui::EventType::DragStart: return "drag_start";
        case trg::ui::EventType::Drag: return "drag";
        case trg::ui::EventType::DragEnd: return "drag_end";
        case trg::ui::EventType::KeyDown: return "key_down";
        case trg::ui::EventType::KeyUp: return "key_up";
    }
    return "unknown";
}

// Event values are exposed as ordinary TRG variables before a control's body runs.
bool dispatchSharedUiEvent(const std::string& widgetName, trg::ui::EventType type,
                           const std::string& value = {}, const std::string& key = {}) {
    trg::ui::WidgetTree tree = buildSharedUiTree();
    static trg::ui::EventDispatcher dispatcher(4096);
    if (!dispatcher.dispatch(tree, {widgetName, type, value, {}, key, 0})) return false;
    const auto event = dispatcher.pop();
    if (!event) return false;
    uiVariables["ui_event_widget"] = event->widgetName;
    uiVariables["ui_event_type"] = sharedUiEventName(event->type);
    uiVariables["ui_event_value"] = event->value;
    uiVariables["ui_event_previous_value"] = event->previousValue;
    uiVariables["ui_event_key"] = event->key;
    uiVariables["ui_event_sequence"] = static_cast<double>(event->sequence);
    uiTypes["ui_event_widget"] = "word";
    uiTypes["ui_event_type"] = "word";
    uiTypes["ui_event_value"] = "word";
    uiTypes["ui_event_previous_value"] = "word";
    uiTypes["ui_event_key"] = "word";
    uiTypes["ui_event_sequence"] = "num";
    return true;
}

#ifdef __ANDROID__
extern std::string androidOutput;
extern jobject trgActivity;
extern std::unordered_map<std::string, std::string> androidMobileInputs;
extern std::atomic<bool> androidStopRequested;
extern std::mutex androidInputMutex;
std::string trgAskAndroid(const std::string& prompt, bool& accepted);
void trgStudioActionAndroid(const std::string& action);
std::string trgAndroidQuery(const std::string& query);
#endif

#ifdef _WIN32
HWND mainWindow = nullptr;
HWND inputControl = nullptr;
HFONT openButtonFont = nullptr;
HFONT codeEditorFont = nullptr;
HMODULE richEditModule = nullptr;
bool inputFinished = false;
bool inputAccepted = false;
bool loadingEditorText = false;
bool highlightingEditor = false;
bool editorDirty = false;
bool restoreDesktopStateOnCreate = true;
bool previewMode = false;
bool standaloneAppMode = false;
bool standaloneTerminalMode = false;
std::string inputResult;
constexpr int openButtonId = 101;
constexpr int inputEditId = 201;
constexpr int inputButtonId = 202;
constexpr int saveButtonId = 102;
constexpr int runButtonId = 103;
constexpr int previewButtonId = 104;
constexpr int newButtonId = 105;
constexpr int buildButtonId = 106;
constexpr int dictionaryButtonId = 107;
constexpr int editor2DButtonId = 108;
constexpr int editor3DButtonId = 109;
constexpr int codeEditorId = 301;
constexpr int themeButtonId=111, autocompleteListId=305;
HWND themeButton=nullptr, autocompletePopup=nullptr;
int editorThemeIndex=0; bool applyingAutocomplete=false;
HWND openButton = nullptr;
HWND saveButton = nullptr;
HWND runButton = nullptr;
HWND previewButton = nullptr;
HWND newButton = nullptr;
HWND buildButton = nullptr;
HWND dictionaryButton = nullptr;
HWND editor2DButton = nullptr;
HWND editor3DButton = nullptr;
HWND exportButton = nullptr;
HWND codeEditor = nullptr;
HWND outputControl = nullptr;
HWND terminalInputControl = nullptr;
HWND terminalSendButton = nullptr;
HWND dictionaryWindow = nullptr;
HWND dictionaryEdit = nullptr;
HFONT dictionaryFont = nullptr;
HBRUSH terminalInputBrush = nullptr;
HBRUSH outputControlBrush = nullptr;
HBRUSH dictionaryEditBrush = nullptr;
WNDPROC previousCodeEditorProc = nullptr;
WNDPROC previousTerminalInputProc = nullptr;
WNDPROC previousOutputProc = nullptr;
bool terminalInputActive = false;
std::wstring desktopDictionaryText;
constexpr int outputControlId = 302;
constexpr int terminalInputControlId = 303;
constexpr int terminalSendButtonId = 304;
constexpr int exportButtonId = 110;
constexpr int terminalInputHeight = 32;
std::filesystem::path desktopPreviousPath;
bool desktopPreviousDirty = false;
bool desktopVisualEditorActive = false;
std::wstring inputPrompt;
std::wstring outputBuffer;
ULONG_PTR gdiplusToken = 0;
std::unordered_map<std::string, std::unique_ptr<Gdiplus::Image>> desktopSpriteCache;
bool desktop3DEngineActive = false;
std::string desktop3DSelectedName;
double desktop3DCameraX = 0.0, desktop3DCameraY = 0.0, desktop3DCameraZ = -12.0;
double desktop3DCameraYaw = 0.0, desktop3DCameraPitch = 0.18;
double desktop3DZoom = 1.0;
double desktop3DWorldScale = 1.0;
std::vector<std::pair<std::string, RECT>> desktop3DProjectedHits;
RECT desktop3DViewportRect = {};
bool desktop3DDraggingObject = false;
bool desktop3DDraggingCamera = false;
int desktop3DAssetCandidate = -1;
bool desktop3DAssetDragging = false;
POINT desktop3DMouseDown = {};
double desktop3DDragStartX = 0.0, desktop3DDragStartY = 0.0, desktop3DDragStartZ = 0.0;
double desktop3DDragStartYaw = 0.0, desktop3DDragStartPitch = 0.0;
bool desktop3DContextOpen = false;
bool desktop3DRightClickMoved = false;
int desktop3DHierarchyScroll = 0;
POINT desktop3DContextPoint = {};
POINT desktop3DMouseCurrent = {};
RECT desktop3DContextRect = {};
RECT desktop3DToolbarRect = {};
RECT desktop3DHierarchyRect = {};
RECT desktop3DInspectorRect = {};
RECT desktop3DAssetShelfRect = {};
std::array<RECT, 13> desktop3DToolRects = {};
bool desktop3DPlayMode = false;
double desktop3DEditCameraX = 0.0, desktop3DEditCameraY = 0.0, desktop3DEditCameraZ = -12.0;
double desktop3DEditCameraYaw = 0.0, desktop3DEditCameraPitch = 0.18;
bool desktop3DPlayCameraSaved = false;
int desktop3DActiveTab = 0;
std::array<RECT, 5> desktop3DAssetRects = {};
std::array<RECT, 5> desktop3DTextureRects = {};
int desktop3DToolMode = 1;
bool desktop3DGridVisible = true;
double desktop3DDragStartWidth = 2.0, desktop3DDragStartHeight = 2.0, desktop3DDragStartDepth = 2.0;
double desktop3DDragStartRotX = 0.0, desktop3DDragStartRotY = 0.0;
void applyEditorSyntaxHighlighting();
void updateWindowsAutocomplete(){
 if(!codeEditor||!autocompletePopup||applyingAutocomplete)return;DWORD c=0,e=0;SendMessageW(codeEditor,EM_GETSEL,(WPARAM)&c,(LPARAM)&e);if(c!=e)return;
 int n=GetWindowTextLengthW(codeEditor);if(n<=0||c>(DWORD)n)return;std::wstring src((size_t)n+1,L'\0');GetWindowTextW(codeEditor,src.data(),n+1);src.resize(n);
 size_t p=c;while(p&&(iswalnum(src[p-1])||src[p-1]==L'_'))--p;std::wstring pre=src.substr(p,c-p);if(pre.size()<2){ShowWindow(autocompletePopup,SW_HIDE);return;}
 std::transform(pre.begin(),pre.end(),pre.begin(),[](wchar_t x){return (wchar_t)towlower(x);});
 static const std::vector<std::wstring> words={L"add",L"ai",L"all",L"animate",L"art",L"audio",L"ask",L"bpm",L"sound",L"chord",L"drum",L"hat",L"kick",L"note",L"rest",L"snare",L"tone",L"wave",L"volume",L"render",L"assert",L"background",L"block",L"bold",L"break",L"button",L"backward",L"call",L"camera",L"catch",L"circle",L"clear",L"clip",L"color",L"continue",L"convert",L"copy",L"create",L"curve",L"database",L"delete",L"description",L"duplicate",L"ellipse",L"else",L"every",L"exists",L"export",L"file",L"fill",L"filter",L"font",L"for",L"format",L"function",L"get",L"grad",L"gradient",L"group",L"if",L"image",L"import",L"input",L"insert",L"json",L"label",L"layer",L"length",L"line",L"list",L"load",L"loop",L"mask",L"map",L"marker",L"matmul",L"math",L"mean",L"move",L"name",L"noclip",L"num",L"open",L"opacity",L"particle",L"path",L"pattern",L"physics",L"pixel",L"plane",L"polygon",L"polyline",L"pop",L"push",L"query",L"random",L"radial",L"read_file",L"rectangle",L"relu",L"remove",L"repeat",L"rename",L"return",L"rotate",L"scale",L"say",L"save",L"set",L"shadow",L"sigmoid",L"skew",L"stop",L"stroke",L"style",L"svg",L"symbol",L"table",L"text",L"time",L"toggle",L"transform",L"translate",L"try",L"ui",L"vector",L"visible",L"wait",L"while",L"word",L"write_file",L"zero_grad",L"x",L"y",L"z"};
 SendMessageW(autocompletePopup,LB_RESETCONTENT,0,0);for(auto&w:words){if(w.size()<pre.size())continue;bool ok=true;for(size_t i=0;i<pre.size();++i)if(towlower(w[i])!=pre[i]){ok=false;break;}if(ok)SendMessageW(autocompletePopup,LB_ADDSTRING,0,(LPARAM)w.c_str());}
 int count=(int)SendMessageW(autocompletePopup,LB_GETCOUNT,0,0);if(!count){ShowWindow(autocompletePopup,SW_HIDE);return;}SendMessageW(autocompletePopup,LB_SETCURSEL,0,0);
 POINTL q={};SendMessageW(codeEditor,EM_POSFROMCHAR,(WPARAM)&q,c);POINT pt={q.x,q.y};ClientToScreen(codeEditor,&pt);SetWindowPos(autocompletePopup,HWND_TOPMOST,pt.x,pt.y+22,230,std::min(count,7)*22+4,SWP_NOACTIVATE|SWP_SHOWWINDOW);
}
void applyWindowsAutocomplete(){
 if(!codeEditor||!autocompletePopup||!IsWindowVisible(autocompletePopup))return;int sel=(int)SendMessageW(autocompletePopup,LB_GETCURSEL,0,0);if(sel==LB_ERR)return;
 int n=(int)SendMessageW(autocompletePopup,LB_GETTEXTLEN,sel,0);if(n<=0||n>128)return;std::wstring word((size_t)n+1,L'\0');SendMessageW(autocompletePopup,LB_GETTEXT,sel,(LPARAM)word.data());word.resize(n);
 DWORD c=0,e=0;SendMessageW(codeEditor,EM_GETSEL,(WPARAM)&c,(LPARAM)&e);int len=GetWindowTextLengthW(codeEditor);std::wstring src((size_t)len+1,L'\0');GetWindowTextW(codeEditor,src.data(),len+1);src.resize(len);
 size_t p=c;while(p&&(iswalnum(src[p-1])||src[p-1]==L'_'))--p;applyingAutocomplete=true;SendMessageW(codeEditor,EM_SETSEL,p,e);SendMessageW(codeEditor,EM_REPLACESEL,TRUE,(LPARAM)word.c_str());DWORD next=(DWORD)(p+word.size());SendMessageW(codeEditor,EM_SETSEL,next,next);applyingAutocomplete=false;ShowWindow(autocompletePopup,SW_HIDE);applyEditorSyntaxHighlighting();
}

LRESULT CALLBACK codeEditorWindowProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK terminalInputWindowProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK outputWindowProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK dictionaryWindowProc(HWND, UINT, WPARAM, LPARAM);

bool runSourceFile(const std::filesystem::path& path);
bool loadSourceFile(const std::filesystem::path& path);
bool saveSourceFile();
void saveDesktopAutosave();
void restoreDesktopAutosave();
bool runEditorSource();
bool launchDesktopVisualEditor(const std::string& fileName);
bool returnFromDesktopVisualEditor();
void clearDesktopOutput();

int windowDpi(HWND window) {
    using GetDpiForWindowFunction = UINT (WINAPI*)(HWND);
    static const auto getDpiForWindow = reinterpret_cast<GetDpiForWindowFunction>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    return getDpiForWindow ? static_cast<int>(getDpiForWindow(window)) : 96;
}

int scaleForDpi(HWND window, int value) {
    return MulDiv(value, windowDpi(window), 96);
}

int systemDpi() {
    using GetDpiForSystemFunction = UINT (WINAPI*)();
    static const auto getDpiForSystem = reinterpret_cast<GetDpiForSystemFunction>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForSystem"));
    if (getDpiForSystem) return static_cast<int>(getDpiForSystem());
    HDC screen = GetDC(nullptr);
    if (!screen) return 96;
    const int dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);
    return dpi > 0 ? dpi : 96;
}

void enablePerMonitorDpiAwareness() {
    using SetProcessDpiAwarenessContextFunction = BOOL (WINAPI*)(HANDLE);
    static const auto setAwareness = reinterpret_cast<SetProcessDpiAwarenessContextFunction>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext"));
    if (setAwareness && setAwareness(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4)))) return;
    SetProcessDPIAware();
}

void setOpenButtonFont(HWND window) {
    if (openButtonFont) DeleteObject(openButtonFont);
    openButtonFont = CreateFontW(scaleForDpi(window, 13), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    const HWND buttons[] = {openButton, saveButton, runButton, previewButton, newButton, buildButton, dictionaryButton, editor2DButton, editor3DButton, exportButton, themeButton};
    if (openButtonFont) for (HWND button : buttons) if (button)
        SendMessageW(button, WM_SETFONT, reinterpret_cast<WPARAM>(openButtonFont), TRUE);
    if (codeEditorFont) DeleteObject(codeEditorFont);
    codeEditorFont = CreateFontW(-scaleForDpi(window, 15), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        FIXED_PITCH | FF_MODERN, L"Consolas");
    if (codeEditor && codeEditorFont) SendMessageW(codeEditor, WM_SETFONT,
        reinterpret_cast<WPARAM>(codeEditorFont), TRUE);
}

bool openSourceDialog(std::filesystem::path& path, HWND owner) {
    wchar_t fileName[32768] = {};
    OPENFILENAMEW dialog = {};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = L"TRG files (*.trg)\0*.trg\0All files (*.*)\0*.*\0";
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = static_cast<DWORD>(sizeof(fileName) / sizeof(fileName[0]));
    dialog.lpstrDefExt = L"trg";
    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&dialog)) return false;
    path = std::filesystem::path(fileName);
    return true;
}

bool saveSourceDialog(std::filesystem::path& path, HWND owner) {
    wchar_t fileName[32768] = {};
    if (!path.empty()) {
        std::wcsncpy(fileName, path.c_str(), 32767);
        fileName[32767] = L'\0';
    }
    OPENFILENAMEW dialog = {};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = L"TRG files (*.trg)\0*.trg\0Text files (*.txt)\0*.txt\0All files (*.*)\0*.*\0";
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = static_cast<DWORD>(sizeof(fileName) / sizeof(fileName[0]));
    dialog.lpstrDefExt = L"trg";
    dialog.Flags = OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT;
    if (!GetSaveFileNameW(&dialog)) return false;
    path = std::filesystem::path(fileName);
    return true;
}

void layoutOutputControls(HWND window) {
    RECT client = {};
    GetClientRect(window, &client);
    const LONG width = std::max<LONG>(0, client.right - client.left);
    const LONG height = std::max<LONG>(0, client.bottom - client.top);
    const LONG headerHeight = scaleForDpi(window, 118);
    const LONG gap = scaleForDpi(window, 5);
    const LONG margin = scaleForDpi(window, 12);

    if (standaloneAppMode) {
        const HWND controls[] = {openButton, saveButton, runButton, previewButton,
            newButton, buildButton, dictionaryButton, editor2DButton, editor3DButton,
            exportButton, themeButton, autocompletePopup, codeEditor, outputControl, terminalInputControl, terminalSendButton};
        for (HWND control : controls) if (control) ShowWindow(control, SW_HIDE);
        return;
    }
    if (standaloneTerminalMode) {
        const HWND controls[] = {openButton, saveButton, runButton, previewButton,
            newButton, buildButton, dictionaryButton, editor2DButton, editor3DButton,
            exportButton, themeButton, autocompletePopup, codeEditor};
        for (HWND control : controls) if (control) ShowWindow(control, SW_HIDE);
        const LONG terminalMargin = scaleForDpi(window, 16);
        const LONG header = scaleForDpi(window, 66);
        const LONG inputHeight = terminalInputActive ? scaleForDpi(window, terminalInputHeight + 8) : 0;
        if (outputControl) {
            MoveWindow(outputControl, terminalMargin, header + scaleForDpi(window, 12),
                std::max<LONG>(1, width - terminalMargin * 2),
                std::max<LONG>(1, height - header - terminalMargin - inputHeight - scaleForDpi(window, 12)),
                TRUE);
            ShowWindow(outputControl, SW_SHOW);
        }
        if (terminalInputControl && terminalSendButton) {
            const LONG inputWidth = std::min<LONG>(scaleForDpi(window, 560),
                std::max<LONG>(scaleForDpi(window, 150),
                    width - terminalMargin * 2 - scaleForDpi(window, 90)));
            const LONG inputY = height - terminalMargin - scaleForDpi(window, terminalInputHeight);
            MoveWindow(terminalInputControl, terminalMargin, inputY, inputWidth,
                scaleForDpi(window, 30), TRUE);
            MoveWindow(terminalSendButton, terminalMargin + inputWidth + scaleForDpi(window, 8),
                inputY, scaleForDpi(window, 76), scaleForDpi(window, 30), TRUE);
            ShowWindow(terminalInputControl, terminalInputActive ? SW_SHOW : SW_HIDE);
            ShowWindow(terminalSendButton, terminalInputActive ? SW_SHOW : SW_HIDE);
        }
        return;
    }

    if (previewMode) {
        const HWND controls[] = {openButton, saveButton, runButton, newButton, buildButton,
            dictionaryButton, editor2DButton, editor3DButton, exportButton, themeButton, autocompletePopup};
        for (HWND control : controls) if (control) ShowWindow(control, SW_HIDE);
        if (previewButton) {
            if (standaloneAppMode) {
                ShowWindow(previewButton, SW_HIDE);
            } else {
                SetWindowTextW(previewButton, L"Code");
                const LONG buttonWidth = scaleForDpi(window, 76);
                const LONG buttonHeight = scaleForDpi(window, 34);
                MoveWindow(previewButton, std::max<LONG>(margin, width - margin - buttonWidth),
                    margin, buttonWidth, buttonHeight, TRUE);
                ShowWindow(previewButton, SW_SHOW);
                SetWindowPos(previewButton, HWND_TOP, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
            }
        }
    } else {
        const HWND buttons[] = {openButton, saveButton, runButton, previewButton, newButton,
            buildButton, dictionaryButton, editor2DButton, editor3DButton, exportButton, themeButton, autocompletePopup};
        const LONG toolbarLeft = scaleForDpi(window, 170);
        const LONG usableWidth = std::max<LONG>(scaleForDpi(window, 5 * 58),
            width - toolbarLeft - margin);
        const LONG buttonWidth = std::max<LONG>(scaleForDpi(window, 1),
            (usableWidth - gap * 4) / 5);
        const LONG buttonHeight = scaleForDpi(window, 30);
        const LONG rowGap = scaleForDpi(window, 5);
        for (std::size_t index = 0; index < std::size(buttons); ++index) {
            const LONG row = static_cast<LONG>(index / 5);
            const LONG column = static_cast<LONG>(index % 5);
            const LONG x = toolbarLeft + column * (buttonWidth + gap);
            const LONG y = scaleForDpi(window, 8) + row * (buttonHeight + rowGap);
            if (buttons[index]) {
                MoveWindow(buttons[index], x, y, buttonWidth, buttonHeight, TRUE);
                ShowWindow(buttons[index], SW_SHOW);
            }
        }
        if (previewButton) SetWindowTextW(previewButton, L"Preview");
    }
    if (codeEditor && previewMode) ShowWindow(codeEditor, SW_HIDE);

    LONG panelTop = 0;
    if (previewMode) {
        const LONG outputHeight = std::min<LONG>(
            std::max<LONG>(scaleForDpi(window, 116), height / 5),
            std::max<LONG>(scaleForDpi(window, 90), height / 3));
        panelTop = std::max<LONG>(scaleForDpi(window, 120), height - outputHeight);
    } else {
        const LONG editorMargin = scaleForDpi(window, 10);
        const LONG top = headerHeight + editorMargin;
        const LONG outputMinimum = scaleForDpi(window, 112);
        const LONG canvasMinimum = scaleForDpi(window, 100);
        const LONG panelMinimum = std::min(height, headerHeight + canvasMinimum);
        const LONG panelMaximum = std::max(panelMinimum, height - outputMinimum);
        panelTop = std::clamp<LONG>(height * 65 / 100, panelMinimum, panelMaximum);
        if (codeEditor) {
            const LONG bottom = std::max<LONG>(top + 1, panelTop - editorMargin);
            MoveWindow(codeEditor, editorMargin, top,
                std::max<LONG>(1, width - editorMargin * 2), bottom - top, TRUE);
            ShowWindow(codeEditor, SW_SHOW);
        }
    }
    const LONG outputHeaderHeight = scaleForDpi(window, 25);
    const LONG inputHeight = terminalInputActive ? scaleForDpi(window, terminalInputHeight + 5) : 0;
    const LONG outputTop = panelTop + outputHeaderHeight;
    const LONG outputBottom = std::max<LONG>(outputTop + 1, height - margin - inputHeight);
    if (outputControl) {
        MoveWindow(outputControl, margin, outputTop, std::max<LONG>(1, width - margin * 2),
            outputBottom - outputTop, TRUE);
        ShowWindow(outputControl, SW_SHOW);
    }
    if (terminalInputControl && terminalSendButton) {
        const LONG inputWidth = std::min<LONG>(scaleForDpi(window, 430),
            std::max<LONG>(scaleForDpi(window, 150), width - margin * 2 - scaleForDpi(window, 82)));
        const LONG inputY = height - margin - scaleForDpi(window, terminalInputHeight);
        MoveWindow(terminalInputControl, margin, inputY, inputWidth, scaleForDpi(window, 28), TRUE);
        MoveWindow(terminalSendButton, margin + inputWidth + scaleForDpi(window, 7), inputY,
            scaleForDpi(window, 72), scaleForDpi(window, 28), TRUE);
        ShowWindow(terminalInputControl, terminalInputActive ? SW_SHOW : SW_HIDE);
        ShowWindow(terminalSendButton, terminalInputActive ? SW_SHOW : SW_HIDE);
    }
}

std::wstring wideFromUtf8(const std::string& value) {
    if (value.empty()) return std::wstring();
    const int size = MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), nullptr, 0);
    if (size <= 0) return std::wstring(value.begin(), value.end());
    std::wstring result(static_cast<std::size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), &result[0], size);
    return result;
}

std::string utf8FromWide(const std::wstring& value) {
    if (value.empty()) return std::string();
    const int size = WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (size <= 0) return std::string(value.begin(), value.end());
    std::string result(static_cast<std::size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), &result[0], size, nullptr, nullptr);
    return result;
}


LRESULT CALLBACK codeEditorWindowProc(HWND control, UINT message, WPARAM wParam, LPARAM lParam) {
    if(message==WM_KEYDOWN && wParam==VK_SPACE && (GetKeyState(VK_CONTROL)&0x8000)){updateWindowsAutocomplete();return 0;}
    if(message==WM_KEYDOWN && (wParam==VK_RETURN||wParam==VK_TAB) && autocompletePopup && IsWindowVisible(autocompletePopup)){applyWindowsAutocomplete();return 0;}
    if(message==WM_KEYDOWN && (wParam==VK_UP||wParam==VK_DOWN) && autocompletePopup && IsWindowVisible(autocompletePopup)){int count=(int)SendMessageW(autocompletePopup,LB_GETCOUNT,0,0);if(count>0){int selected=(int)SendMessageW(autocompletePopup,LB_GETCURSEL,0,0);if(selected==LB_ERR)selected=0;else selected=(selected+(wParam==VK_DOWN?1:count-1))%count;SendMessageW(autocompletePopup,LB_SETCURSEL,selected,0);}return 0;}
    if(message==WM_KEYDOWN && wParam==VK_ESCAPE && autocompletePopup && IsWindowVisible(autocompletePopup)){ShowWindow(autocompletePopup,SW_HIDE);return 0;}
    if(message==WM_KEYDOWN && (wParam==VK_F5||wParam==VK_F9||wParam==VK_F10||wParam==VK_F11)){if(mainWindow)SendMessageW(mainWindow,WM_APP+41,wParam,(GetKeyState(VK_SHIFT)&0x8000)!=0);return 0;}
    if (message == WM_KEYDOWN && wParam == VK_TAB) {
        SendMessageW(control, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(L"    "));
        return 0;
    }
    if (message == WM_CHAR) {
        DWORD selectionStart = 0, selectionEnd = 0;
        SendMessageW(control, EM_GETSEL, reinterpret_cast<WPARAM>(&selectionStart),
                     reinterpret_cast<LPARAM>(&selectionEnd));
        const int textLength = GetWindowTextLengthW(control);
        std::wstring text(static_cast<std::size_t>(textLength) + 1, L'\0');
        GetWindowTextW(control, text.data(), textLength + 1);
        text.resize(static_cast<std::size_t>(textLength));
        if (selectionStart == selectionEnd &&
            (wParam == L')' || wParam == L'"' || wParam == L'\'') &&
            selectionStart < text.size() && text[selectionStart] == static_cast<wchar_t>(wParam)) {
            SendMessageW(control, EM_SETSEL, selectionStart + 1, selectionStart + 1);
            return 0;
        }
        if (selectionStart != selectionEnd &&
            (wParam == L'(' || wParam == L'"' || wParam == L'\'')) {
            const std::wstring selected = text.substr(selectionStart, selectionEnd - selectionStart);
            const wchar_t closing = wParam == L'(' ? L')' : static_cast<wchar_t>(wParam);
            std::wstring wrapped;
            wrapped.reserve(selected.size() + 2);
            wrapped.push_back(static_cast<wchar_t>(wParam));
            wrapped += selected;
            wrapped.push_back(closing);
            SendMessageW(control, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(wrapped.c_str()));
            SendMessageW(control, EM_SETSEL, selectionStart + 1,
                selectionStart + 1 + static_cast<DWORD>(selected.size()));
            return 0;
        }
        if (selectionStart == selectionEnd &&
            (wParam == L'(' || wParam == L'"' || wParam == L'\'')) {
            const wchar_t pair[] = {static_cast<wchar_t>(wParam),
                wParam == L'(' ? L')' : static_cast<wchar_t>(wParam), L'\0'};
            SendMessageW(control, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(pair));
            SendMessageW(control, EM_SETSEL, selectionStart + 1, selectionStart + 1);
            return 0;
        }
        if (wParam == L'\r' && selectionStart == selectionEnd) {
            const std::wstring before = text.substr(0, selectionStart);
            const std::size_t lineStart = before.find_last_of(L"\r\n") == std::wstring::npos
                ? 0 : before.find_last_of(L"\r\n") + 1;
            const std::wstring line = before.substr(lineStart);
            std::size_t indent = 0;
            while (indent < line.size() && (line[indent] == L' ' || line[indent] == L'\t'))
                indent += line[indent] == L'\t' ? 4 : 1;
            std::size_t first = indent;
            while (first < line.size() && std::iswspace(line[first])) ++first;
            const std::wstring trimmed = line.substr(first);
            const bool betweenPair = selectionStart > 0 && selectionStart < text.size() &&
                text[selectionStart - 1] == L'(' && text[selectionStart] == L')';
            std::wstring insertion;
            std::size_t caretOffset = 0;
            if (betweenPair) {
                const std::wstring outer(indent, L' ');
                const std::wstring inner(indent + 4, L' ');
                insertion = L"\r\n" + inner + L"\r\n" + outer;
                caretOffset = 2 + inner.size();
            } else {
                std::size_t nextIndent = indent;
                if (!trimmed.empty() && trimmed.back() == L'(') nextIndent += 4;
                else if (trimmed.empty() && selectionStart < text.size() &&
                         text[selectionStart] == L')' && nextIndent >= 4) nextIndent -= 4;
                insertion = L"\r\n" + std::wstring(nextIndent, L' ');
                caretOffset = insertion.size();
            }
            SendMessageW(control, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(insertion.c_str()));
            const DWORD caret = selectionStart + static_cast<DWORD>(caretOffset);
            SendMessageW(control, EM_SETSEL, caret, caret);
            return 0;
        }
    }
    return previousCodeEditorProc
        ? CallWindowProcW(previousCodeEditorProc, control, message, wParam, lParam)
        : DefWindowProcW(control, message, wParam, lParam);
}

LRESULT CALLBACK terminalInputWindowProc(HWND control, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_KEYDOWN && wParam == VK_RETURN) {
        if (mainWindow) SendMessageW(mainWindow, WM_COMMAND,
            MAKEWPARAM(terminalSendButtonId, BN_CLICKED), reinterpret_cast<LPARAM>(terminalSendButton));
        return 0;
    }
    return previousTerminalInputProc
        ? CallWindowProcW(previousTerminalInputProc, control, message, wParam, lParam)
        : DefWindowProcW(control, message, wParam, lParam);
}

LRESULT CALLBACK dictionaryWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        dictionaryEditBrush = CreateSolidBrush(RGB(8, 7, 12));
        dictionaryEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", desktopDictionaryText.c_str(),
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE |
                ES_READONLY | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_NOHIDESEL,
            0, 0, 100, 100, window, nullptr, GetModuleHandleW(nullptr), nullptr);
        dictionaryFont = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            FIXED_PITCH | FF_MODERN, L"Consolas");
        if (dictionaryEdit && dictionaryFont)
            SendMessageW(dictionaryEdit, WM_SETFONT, reinterpret_cast<WPARAM>(dictionaryFont), TRUE);
        return 0;
    }
    if (message == WM_CTLCOLOREDIT && reinterpret_cast<HWND>(lParam) == dictionaryEdit) {
        HDC dc = reinterpret_cast<HDC>(wParam);
        SetTextColor(dc, RGB(243, 238, 250));
        SetBkColor(dc, RGB(8, 7, 12));
        return reinterpret_cast<LRESULT>(dictionaryEditBrush);
    }
    if (message == WM_SIZE) {
        if (dictionaryEdit) MoveWindow(dictionaryEdit, 10, 10,
            std::max(1, LOWORD(lParam) - 20), std::max(1, HIWORD(lParam) - 20), TRUE);
        return 0;
    }
    if (message == WM_CLOSE) {
        DestroyWindow(window);
        return 0;
    }
    if (message == WM_DESTROY) {
        dictionaryWindow = nullptr;
        dictionaryEdit = nullptr;
        if (dictionaryEditBrush) DeleteObject(dictionaryEditBrush);
        if (dictionaryFont) DeleteObject(dictionaryFont);
        dictionaryEditBrush = nullptr;
        dictionaryFont = nullptr;
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

void showDesktopDictionary(HWND owner) {
    desktopDictionaryText =
        L"TRG LANGUAGE REFERENCE\r\n"
        L"=====================\r\n\r\n"
        L"PROGRAM STRUCTURE\r\n"
        L"  TRG executes source from top to bottom. Commands are case-insensitive.\r\n"
        L"  // comment\r\n"
        L"  Blocks use parentheses: if score > 0 ( ... )\r\n"
        L"  Libraries are declared at file scope: add (math), add (ui), add (3d)\r\n\r\n"
        L"OUTPUT AND INPUT\r\n"
        L"  say VALUE...              , = space; . = newline; / = division; adjacent values join\r\n"
        L"  ask PROMPT... VARIABLE    Use every word after ask except the last as the prompt; store input in the last variable\r\n\r\n"
        L"VARIABLES AND TYPES\r\n"
        L"  num NAME = EXPRESSION     Number\r\n"
        L"  word NAME = TEXT          Text\r\n"
        L"  code NAME = EXPRESSION    Store a dynamic expression\r\n"
        L"  code NAME = ( ... )       Store a multiline executable block\r\n"
        L"  toggle NAME = true|false  Boolean\r\n"
        L"  color NAME = #RRGGBB      Color value (default #FFFFFFFF)\r\n"
        L"  error_count               Number of interpreter errors, including caught errors\r\n"
        L"  list NAME                 Create a list\r\n"
        L"  NAME = EXPRESSION         Assign/update an existing variable\r\n"
        L"  x, y = y, x               Multiple assignment; safely swap values\r\n"
        L"  set NAME VALUE            Explicit alternative for updating a variable\r\n"
        L"  increase NAME [AMOUNT]    Add to a number\r\n"
        L"  decrease NAME [AMOUNT]    Subtract from a number\r\n"
        L"  NAME += EXPRESSION         Add to a numeric variable\r\n"
        L"  NAME++                    Add 1 to a numeric variable\r\n"
        L"  NAME.field                Read or update a record field\r\n\r\n"
        L"EXPRESSIONS AND MATH\r\n"
        L"  Operators: +  -  *  /  %  ^  ( )  <  >  <=  >=  ==  !=  &&  ||\r\n"
        L"  random MIN MAX RESULT     Generate a random value\r\n"
        L"  sqrt(VALUE)               Square root\r\n"
        L"  add (math)                Enables sin, cos, tan, asin, acos, atan,\r\n"
        L"                            sqrt, abs, floor, ceil, round, min, max,\r\n"
        L"                            clamp, distance, and related math helpers\r\n\r\n"
        L"FLOW CONTROL\r\n"
        L"  choose VALUE (             Run one matching quoted-value branch\r\n"
        L"    \"north\" ( ... )         Example value branch\r\n"
        L"    otherwise ( ... )       Run when no value matches\r\n"
        L"  if CONDITION ( ... )\r\n"
        L"  else if CONDITION ( ... )\r\n"
        L"  else ( ... )\r\n"
        L"  loop CONDITION ( ... )\r\n"
        L"  repeat COUNT ( ... )      Run a block a fixed whole-number of times\r\n"
        L"  while CONDITION ( ... )  Same behaviour as loop\r\n"
        L"  break | continue | stop\r\n"
        L"  wait 250ms | wait 2s\r\n"
        L"  every 100ms ( ... )      Repeating timer block\r\n"
        L"  group NAME ( ... )       Group variables and UI objects\r\n"
        L"  define NAME PARAMS ( ... )   Define a function\r\n"
        L"  call NAME ARGUMENTS      Call a function\r\n"
        L"  return [VALUE]            Return from a function\r\n\r\n"
        L"LISTS AND COLLECTIONS\r\n"
        L"  num_array NAME            Create contiguous double array\r\n"
        L"  num_array_push NAME VALUE | num_array_get NAME INDEX RESULT\r\n"
        L"  num_array_set NAME INDEX VALUE | num_array_length NAME RESULT\r\n"
        L"  num_array_sum NAME RESULT  Sum all numeric array elements\r\n"
        L"  push LIST VALUE          Append an item\r\n"
        L"  insert LIST INDEX VALUE  Insert an item (zero-based index)\r\n"
        L"  get LIST INDEX RESULT    Read an item\r\n"
        L"  set LIST INDEX VALUE     Replace an item\r\n"
        L"  remove LIST INDEX        Remove an item\r\n"
        L"  pop LIST RESULT          Remove the final item\r\n"
        L"  join LIST SEPARATOR RESULT\r\n"
        L"  split TEXT SEPARATOR RESULT\r\n"
        L"  record TYPE ( ... )      Declare a record type\r\n"
        L"  struct TYPE ( ... )      Alias for record\r\n"
        L"  class TYPE ( ... )       Alias for record\r\n"
        L"  new TYPE VARIABLE        Create a record instance\r\n\r\n"
        L"TEXT HELPERS\r\n"
        L"  upper TEXT RESULT | lower TEXT RESULT | trim TEXT RESULT\r\n"
        L"  length TEXT RESULT | contains TEXT SEARCH RESULT\r\n"
        L"  index_of TEXT SEARCH RESULT\r\n"
        L"  replace TEXT SEARCH WITH RESULT\r\n"
        L"  substring TEXT START COUNT RESULT\r\n"
        L"  starts_with TEXT PREFIX RESULT | ends_with TEXT SUFFIX RESULT\r\n\r\n"
        L"FILES AND PROJECTS  (add (files))\r\n"
        L"  read_file PATH VARIABLE\r\n"
        L"  write_file PATH TEXT... | append_file PATH TEXT...\r\n"
        L"  file_exists PATH VARIABLE | delete_file PATH\r\n"
        L"  add (plugin.trg) | run (file.trg)\r\n"
        L"  add global ( ... ) | add connect (file.trg)\r\n\r\n"
        L"JSON  (add (json))\r\n"
        L"  json GROUP clean RESULT\r\n"
        L"  json GROUP compressed RESULT\r\n"
        L"  json read (PATH)\r\n"
        L"  create FILE (LOCATION) RESULT\r\n\r\n"
        L"DATABASE  (add (database))\r\n"
        L"  database PATH | database save\r\n"
        L"  table NAME field:word field:num field:toggle field:color\r\n"
        L"  store TABLE field value [field value ...]\r\n"
        L"  find TABLE where FIELD OP VALUE into RESULT\r\n"
        L"  change TABLE where FIELD OP VALUE set FIELD VALUE\r\n"
        L"  remove TABLE where FIELD OP VALUE\r\n"
        L"  count TABLE into RESULT | sort TABLE by FIELD ascending|descending\r\n"
        L"  Legacy: table create and record/row add/get/update/delete\r\n\r\n"
        L"UI AND 2D  (add (ui))\r\n"
        L"  text NAME VALUE x X y Y size SIZE color COLOR\r\n"
        L"  input NAME [label LABEL] [placeholder TEXT] [value TEXT] [x X y Y w W h H] [size SIZE] [color COLOR] [background COLOR] [noclip true|false]\r\n"
        L"  button [name NAME] [label LABEL] [x X y Y w W h H] [color COLOR] ( ... )\r\n"
        L"  button style NAME           Create from a style's label and properties\r\n"
        L"  block [name NAME] [label LABEL] [z Z] [x X y Y w W h H] [color COLOR]\r\n"
        L"  sprite NAME FILE x X y Y w W h H\r\n"
        L"  ui create block NAME x X y Y w W h H color COLOR [label LABEL] [shape SHAPE]\r\n"
        L"  ui duplicate SOURCE NAME | ui rename OLD NEW | ui delete NAME\r\n"
        L"  ui move NAME DX DY | ui resize NAME DW DH\r\n"
        L"  ui color NAME COLOR | ui shape NAME SHAPE\r\n"
        L"  animate NAME x DX y DY fps FPS time SECONDS\r\n\r\n"
        L"REUSABLE STYLES  (add (style))\r\n"
        L"  style NAME ( ... )            Define a reusable visual style\r\n"
        L"  style name NAME ( ... )       Legacy spelling for style definition\r\n"
        L"  style apply OBJECT NAME       Apply a style to a UI object\r\n"
        L"  Properties: label, x, y, w, h, z, angle, line_width, visible, noclip\r\n"
        L"  Appearance: background, text, gradient, shadow, glow, grid, radius, opacity\r\n"
        L"  Typography: font, size, bold, align; CSS aliases include background-color,\r\n"
        L"  border-radius, font-family, font-size, font-weight, text-color, z-index\r\n"
        L"  button style NAME uses the style label and a name derived from NAME\r\n\r\n"
        L"3D SCENES  (add (3d))\r\n"
        L"  3d box NAME x X y Y z Z w W h H d D color COLOR\r\n"
        L"  3d sphere NAME x X y Y z Z size SIZE color COLOR\r\n"
        L"  3d camera NAME x X y Y z Z w W h H d D color COLOR\r\n"
        L"  3d spawn NAME x X y Y z Z size SIZE color COLOR\r\n"
        L"  3d plane NAME x X y Y z Z w W h H d D color COLOR\r\n"
        L"  3d duplicate SOURCE NAME | 3d rename OLD NEW | 3d delete NAME\r\n"
        L"  3d move NAME DX DY DZ | 3d rotate NAME RX RY RZ\r\n"
        L"  3d scale NAME FACTOR | 3d color NAME COLOR\r\n"
        L"  3d texture NAME smooth|grid|metal|wood|stone\r\n"
        L"  3d save FILE.trgscene | 3d load FILE.trgscene\r\n"
        L"  Desktop engine: WASD move, Q/E rise/drop, arrow keys look,\r\n"
        L"  drag empty viewport to orbit, drag assets to add scene objects,\r\n"
        L"  drag models to move, right-click a model for its properties.\r\n\r\n"
        L"COLLISION AND CONTROLS\r\n"
        L"  add (collision) | collides A B RESULT | watch_collision A B RESULT\r\n"
        L"  add (controls) | add (animation)\r\n"
        L"  Controls: key_* and controller_* states; mouse_left/right/middle; pointer_x/y/down, pointer_delta_x/y, pointer_moved.\r\n"
        L"  move_ui OBJECT x DX y DY\r\n\r\n"
        L"WEB, MEDIA, AND AI\r\n"
        L"NETWORK  (add (network))\r\n"
        L"  http_get URL RESULT | http_post URL BODY RESULT  (synchronous)\r\n"
        L"  http_get_async URL REQUEST_ID | http_post_async URL BODY REQUEST_ID\r\n"
        L"  http_result REQUEST_ID RESPONSE STATUS  (pending/complete/error/unknown)\r\n"
        L"  http_forget REQUEST_ID  Release a request result\r\n\r\n"
        L"  add (web): web_page, web_heading, web_text, web_button, web_image, web_show\r\n"
        L"  add (audio): audio bpm, wave, volume, tone, note, chord, drum, rest, render, play\r\n"
        L"  play_audio FILE | show_image FILE | play_video FILE\r\n"
        L"  add (ai): ai create, network, teach, train, predict, classify, evaluate, save, load\r\n"
        L"  add (data): data load/save/show, filter, sort, unique, and numeric statistics\r\n"
        L"  add (all) enables the built-in libraries.\r\n\r\n"
        L"DEFAULTS AND MANUAL REGISTERS\r\n"
        L"  default num|word|toggle|color VALUE  Change a type's default value\r\n"
        L"  add (manual): register NAME [num|word|toggle|color]\r\n"
        L"  registry NAME [TYPE]        Alias for register\r\n"
        L"  move NAME VALUE             Assign a manual register\r\n"
        L"  add|subtract|multiply|divide NAME VALUE  Numeric register arithmetic\r\n"
        L"  Arithmetic register commands require add (manual).\r\n\r\n"
        L"FUNCTIONS AND ITERATION\r\n"
        L"  define NAME PARAMS ( ... )  Define a reusable function\r\n"
        L"  call NAME ARGUMENTS         Call a function\r\n"
        L"  return [VALUE]               Return from a function\r\n"
        L"  for each ITEM in LIST ( ... )  Iterate through a list\r\n"
        L"  group NAME ( ... )           Run code in a named UI group\r\n"
        L"  hide NAME | show NAME        Hide or show a UI group\r\n\r\n"
        L"DICTIONARIES\r\n"
        L"  dictionary NAME              Create a key/value dictionary\r\n"
        L"  dict_set NAME KEY VALUE      Set a value\r\n"
        L"  dict_get NAME KEY RESULT     Read a value\r\n"
        L"  dict_has NAME KEY RESULT     Test whether a key exists\r\n"
        L"  dict_remove NAME KEY         Remove a key\r\n"
        L"  dict_keys NAME RESULT        Get all keys\r\n"
        L"  dict_count NAME RESULT      Count entries\r\n\r\n"
        L"MATH AND STATISTICS\r\n"
        L"  add (math): math sin|cos|tan|abs|floor|ceil|round|sqrt VALUE RESULT\r\n"
        L"  math min|max A B RESULT | math clamp VALUE MIN MAX RESULT\r\n"
        L"  math distance X1 Y1 X2 Y2 RESULT\r\n"
        L"  add (stats): stats sum|average|min|max|median|range LIST RESULT\r\n\r\n"
        L"CONVERSIONS AND UNITS\r\n"
        L"  add (convert): convert number|text|bool VALUE RESULT\r\n"
        L"  add (units): units c_to_f|f_to_c|km_to_mi|mi_to_km VALUE RESULT\r\n"
        L"  units m_to_ft|ft_to_m|kg_to_lb|lb_to_kg VALUE RESULT\r\n"
        L"  add (time): time unix|milliseconds|year|month|day|hour|minute|second RESULT\r\n\r\n"
        L"BINARY, BITS AND CHECKSUMS\r\n"
        L"  add (binary): binary to_bin|from_bin|to_hex|from_hex VALUE RESULT\r\n"
        L"  binary base64_encode|base64_decode VALUE RESULT\r\n"
        L"  bit and|or|xor A B RESULT | bit not A RESULT\r\n"
        L"  bit shift_left|shift_right VALUE AMOUNT RESULT\r\n"
        L"  checksum crc32|fnv1a TEXT RESULT\r\n\r\n"
        L"TEXT PATTERNS AND COMPRESSION\r\n"
        L"  add (regex): regex match|search TEXT PATTERN RESULT\r\n"
        L"  regex replace TEXT PATTERN REPLACEMENT RESULT\r\n"
        L"  add (compression): compress encode|decode TEXT RESULT\r\n"
        L"  add (files): read_file PATH RESULT | write_file PATH TEXT...\r\n"
        L"  append_file PATH TEXT... | file_exists PATH RESULT | delete_file PATH\r\n\r\n"
        L"NETWORK AND WEBASSEMBLY\r\n"
        L"  add (network): http_get URL RESULT | http_post URL BODY RESULT\r\n"
        L"  add (web): run_wasm FILE.wasm\r\n"
        L"  web_page TITLE | web_heading TEXT | web_text TEXT | web_color COLOR\r\n"
        L"  web_button LABEL [MESSAGE] | web_image FILE | web_show\r\n\r\n"
        L"PHYSICS AND COLLISION\r\n"
        L"  add (physics) and add (ui) to register UI objects as bodies\r\n"
        L"  physics body|solid|trigger OBJECT\r\n"
        L"  physics velocity BODY VX VY | physics position BODY X Y\r\n"
        L"  physics gravity BODY VALUE | physics drag BODY VALUE | physics bounce BODY VALUE\r\n"
        L"  physics drag_launch BODY MAX_SPEED | physics step SECONDS\r\n"
        L"  physics freeze|unfreeze BODY | physics reset BODY | physics remove BODY\r\n"
        L"  add (collision): collides A B RESULT | watch_collision A B RESULT\r\n\r\n"
        L"PARTICLES, VIEWPORT AND MEDIA\r\n"
        L"  particle NAME X Y COLOR SPEED LIFE [SIZE]\r\n"
        L"  scroll X Y                 Move the UI viewport\r\n"
        L"  set_text NAME VALUE | set_color NAME #RRGGBB\r\n"
        L"  play FILE | play_audio FILE | show_image FILE | play_video FILE\r\n"
        L"  add (audio): audio tone HZ BEATS | note C4 BEATS | drum kick|snare|hat | render FILE.wav\r\n"
        L"  animate NAME x DX y DY fps FPS time SECONDS\r\n"
        L"  image NAME FILE x X y Y w W h H | sprite NAME FILE x X y Y w W h H\r\n"
        L"  run (FILE.trg)              Run another file in the current scope\r\n"
        L"  add global ( ... )          Share declarations across project files\r\n"
        L"  connect (FILE.trg)      Connect variables across project files\r\n"
        L"  add (ai): ai create, network, teach, train, predict, classify\r\n"
        L"  add (data): data load/save/show, filter, sort, unique, and numeric statistics\r\n"
        L"  add (accessibility): enable accessibility helpers\r\n"
        L"  add (powershell): PowerShell integration on supported Windows builds\r\n"
        L"  add (system): portable OS, architecture, home, temp and project path information\r\n"
        L"  add (raspberry): Raspberry Pi integration on supported builds\r\n\r\n"
        L"DESKTOP IDE AND TERMINAL\r\n"
        L"  Tab inserts four spaces. Parentheses and quotes pair automatically.\r\n"
        L"  Enter between () creates a blank body line with four-space indentation;\r\n"
        L"  the matching ) stays on its own line at the parent indentation level.\r\n"
        L"  Typing a closing bracket or quote skips over its existing pair.\r\n"
        L"  Select text and type (, \" or ' to wrap the selected text.\r\n"
        L"  The code editor highlights comments, strings, numbers and TRG commands.\r\n"
        L"  Build EXE creates a self-contained Windows TRG runtime package.\r\n"
        L"  Export TRG saves the current source as a .trg file.\r\n"
        L"  Program output has vertical/horizontal scrollbars; select text and use\r\n"
        L"  Ctrl+C or right-click for Copy, Select All and Clear Output.\r\n"
        L"  ask PROMPT... VARIABLE writes all prompt words before the final variable and accepts the answer in\r\n"
        L"  the terminal input line at the bottom of the output panel.\r\n\r\n"
        L"DESKTOP 3D ENGINE CONTROLS\r\n"
        L"  Drag BOX, SPHERE, CAMERA, SPAWN or PLANE from the Content Browser.\r\n"
        L"  Click an asset card to create it in front of the editor camera.\r\n"
        L"  Select, Move, Rotate and Scale choose the active transform tool.\r\n"
        L"  WASD moves the editor camera; hold Shift to move faster.\r\n"
        L"  Q/E move vertically; arrow keys look around; right-drag orbits.\r\n"
        L"  Mouse wheel zooms the viewport; wheel over the hierarchy scrolls it.\r\n"
        L"  Right-click an object for Rename, Duplicate, Delete, Texture,\r\n"
        L"  Focus and Position actions. Save Scene and Load Scene use\r\n"
        L"  scene.trgscene in the current project folder.\r\n"
        L"  Material cards apply Smooth, Grid, Metal, Wood or Stone textures.\r\n\r\n"
        L"LIBRARY LIST\r\n"
        L"  add (files) (json) (database) (web) (collision) (physics) (3d)\r\n"
        L"  add (manual) (ui) (animation) (controls) (network) (ai) (math)\r\n"
        L"  add (binary) (regex) (compression) (powershell) (raspberry)\r\n"
        L"  add (binary) (regex) (compression) (powershell) (system) (raspberry)\r\n"
        L"  add (ads) (purchase) or add (monetization): Android ads and Google Play Billing\r\n"

        L"  add (accessibility) (time) (convert) (stats) (units) (all)\r\n"
        L"  Most library declarations apply to the whole file and belong at the top.\r\n\r\n"
        L"COMMAND INDEX\r\n"
        L"  choose otherwise switch case default enum\r\n"
        L"  num word code toggle color list default register registry dictionary\r\n"
        L"  if else loop while for each every wait break continue stop define call return\r\n"
        L"  say print show ask add run create set increase decrease move\r\n"
        L"  http_get http_post http_get_async http_post_async http_result http_forget\r\n"
        L"  ads purchase: provider, banner, interstitial, rewarded, privacy, buy and restore\r\n"
        L"  add subtract multiply divide random math stats units convert time\r\n"
        L"  upper lower trim ttrim length contains index_of find find_position\r\n"
        L"  replace replace_text count_text starts_with ends_with substring\r\n"
        L"  push insert get remove pop join split dict_set dict_get dict_has\r\n"
        L"  dict_remove dict_keys dict_count json database table record query sql\r\n"
        L"  read_file write_file append_file file_exists delete_file\r\n"
        L"  binary bit checksum regex compress http_get http_post run_wasm\r\n"
        L"  text button block sprite image ui animate group show hide scroll\r\n"
        L"  powershell version|date|uptime|os|computer|memory|drives|network|processes|services|process|service|exists|list; system os|info|cwd|home|temp|user|arch\r\n"
        L"  set_text set_color collides watch_collision physics particle\r\n"
        L"  3d play play_audio show_image play_video web_page web_heading web_text\r\n"
        L"  web_color web_button web_image web_show studio\r\n\r\n"
        L"COLORS accept #RRGGBB or 0xRRGGBB.";
    const wchar_t* className = L"TRGDictionaryWindow";
    WNDCLASSW wc = {};
    wc.lpfnWndProc = dictionaryWindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = className;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return;
    if (!dictionaryWindow) {
        dictionaryWindow = CreateWindowExW(WS_EX_TOOLWINDOW, className,
            L"TRG Command Dictionary", WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT, scaleForDpi(owner, 760), scaleForDpi(owner, 680),
            owner, nullptr, wc.hInstance, nullptr);
    }
    if (dictionaryWindow) {
        ShowWindow(dictionaryWindow, SW_SHOW);
        SetForegroundWindow(dictionaryWindow);
    }
}


void updateEditorWindowTitle() {
    if (!mainWindow) return;
    std::wstring title = L"TRG Editor - ";
    title += currentSourcePath.empty() ? L"Untitled.trg" : currentSourcePath.filename().wstring();
    if (editorDirty) title += L" *";
    SetWindowTextW(mainWindow, title.c_str());
}

bool confirmDiscardEditorChanges(HWND owner) {
    if (!editorDirty) return true;
    return MessageBoxW(owner, L"Discard unsaved changes to this TRG file?", L"Unsaved TRG code",
                       MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) == IDYES;
}

void appendOutput(const std::string& text) {
#ifdef TRG_TEST_CONSOLE
    std::cout << text;
#else
    const std::wstring addition = wideFromUtf8(text);
    outputBuffer += addition;
    bool trimmed = false;
    if (outputBuffer.size() > 30000) {
        const std::size_t cutoff = outputBuffer.find(L'\n', outputBuffer.size() - 22000);
        if (cutoff != std::wstring::npos) {
            outputBuffer.erase(0, cutoff + 1);
            trimmed = true;
        }
    }
    if (outputControl) {
        if (trimmed) {
            SetWindowTextW(outputControl, outputBuffer.c_str());
        } else {
            SendMessageW(outputControl, EM_SETSEL, static_cast<WPARAM>(-1), static_cast<LPARAM>(-1));
            SendMessageW(outputControl, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(addition.c_str()));
        }
        SendMessageW(outputControl, EM_SETSEL, static_cast<WPARAM>(-1), static_cast<LPARAM>(-1));
        SendMessageW(outputControl, EM_SCROLLCARET, 0, 0);
        SendMessageW(outputControl, WM_VSCROLL, SB_BOTTOM, 0);
    }
    if (mainWindow) InvalidateRect(mainWindow, nullptr, FALSE);
#endif
}
void clearDesktopOutput() {
    outputBuffer.clear();
    if (outputControl) SetWindowTextW(outputControl, L"");
}
#else
void appendOutput(const std::string& text) {
#ifdef __ANDROID__
    androidOutput += text;
#else
    std::cout << text;
#endif
}
#endif

#ifdef _WIN32
LRESULT CALLBACK outputWindowProc(HWND control, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_KEYDOWN && (GetKeyState(VK_CONTROL) & 0x8000)) {
        if (wParam == 'A') {
            SendMessageW(control, EM_SETSEL, 0, -1);
            return 0;
        }
        if (wParam == 'C') {
            SendMessageW(control, WM_COPY, 0, 0);
            return 0;
        }
    }
    if (message == WM_CONTEXTMENU) {
        POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        if (point.x == -1 && point.y == -1) GetCursorPos(&point);
        HMENU menu = CreatePopupMenu();
        if (menu) {
            AppendMenuW(menu, MF_STRING, 1, L"Copy");
            AppendMenuW(menu, MF_STRING, 2, L"Select all");
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(menu, MF_STRING, 3, L"Clear output");
            const UINT selected = TrackPopupMenu(menu,
                TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY,
                point.x, point.y, 0, GetParent(control), nullptr);
            DestroyMenu(menu);
            if (selected == 1) SendMessageW(control, WM_COPY, 0, 0);
            else if (selected == 2) SendMessageW(control, EM_SETSEL, 0, -1);
            else if (selected == 3) clearDesktopOutput();
        }
        return 0;
    }
    return previousOutputProc
        ? CallWindowProcW(previousOutputProc, control, message, wParam, lParam)
        : DefWindowProcW(control, message, wParam, lParam);
}
#endif


std::string trim(const std::string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

std::string htmlEscape(const std::string& value) {
    std::string result;
    for (char c : value) {
        if (c == '&') result += "&amp;";
        else if (c == '<') result += "&lt;";
        else if (c == '>') result += "&gt;";
        else if (c == '"') result += "&quot;";
        else if (c == '\'') result += "&#39;";
        else result += c;
    }
    return result;
}

std::string base64Encode(const std::string& input) {
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string output;
    unsigned value = 0;
    int bits = -6;
    for (unsigned char byte : input) {
        value = (value << 8) | byte;
        bits += 8;
        while (bits >= 0) {
            output.push_back(alphabet[(value >> bits) & 0x3f]);
            bits -= 6;
        }
    }
    if (bits > -6) output.push_back(alphabet[((value << 8) >> (bits + 8)) & 0x3f]);
    while (output.size() % 4) output.push_back('=');
    return output;
}

std::string base64Decode(const std::string& input, bool& valid) {
    static const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string output; unsigned value = 0; int bits = -8; bool padding = false; valid = true;
    for (unsigned char c : input) {
        if (std::isspace(c)) continue;
        if (c == '=') { padding = true; continue; }
        if (padding) { valid = false; return {}; }
        const std::size_t index = alphabet.find(static_cast<char>(c));
        if (index == std::string::npos) { valid = false; return {}; }
        value = (value << 6) | static_cast<unsigned>(index); bits += 6;
        if (bits >= 0) { output.push_back(static_cast<char>((value >> bits) & 0xff)); bits -= 8; }
    }
    if (bits >= 0) valid = false;
    return valid ? output : std::string();
}
std::string hexEncode(const std::string& input) {
    static const char digits[] = "0123456789ABCDEF"; std::string output; output.reserve(input.size()*2);
    for (unsigned char byte : input) { output.push_back(digits[byte >> 4]); output.push_back(digits[byte & 15]); }
    return output;
}
bool hexDecode(const std::string& input, std::string& output) {
    auto digit=[](char c)->int { if(c>='0'&&c<='9')return c-'0'; c=static_cast<char>(std::toupper(static_cast<unsigned char>(c))); return c>='A'&&c<='F'?c-'A'+10:-1; };
    std::string clean; for(unsigned char c:input)if(!std::isspace(c))clean.push_back(static_cast<char>(c));
    if(clean.size()%2)return false; output.clear();
    for(std::size_t i=0;i<clean.size();i+=2){int h=digit(clean[i]),l=digit(clean[i+1]);if(h<0||l<0)return false;output.push_back(static_cast<char>((h<<4)|l));}
    return true;
}
std::uint32_t trgCrc32(const std::string& input) {
    std::uint32_t crc=0xffffffffu; for(unsigned char byte:input){crc^=byte;for(int bit=0;bit<8;++bit)crc=(crc>>1)^(0xedb88320u&(0u-(crc&1u)));} return ~crc;
}
std::string rleEncode(const std::string& input) {
    std::string out; for(std::size_t i=0;i<input.size();){std::size_t n=1;while(i+n<input.size()&&input[i+n]==input[i]&&n<255)++n;if(!out.empty())out.push_back(';');out+=std::to_string(n)+":"+hexEncode(input.substr(i,1));i+=n;}return out;
}
bool rleDecode(const std::string& input,std::string& output) {
    output.clear();if(input.empty())return true;std::stringstream stream(input);std::string part;
    while(std::getline(stream,part,';')){auto colon=part.find(':');if(colon==std::string::npos)return false;unsigned n=0;
        try{auto countText=part.substr(0,colon);std::size_t used=0;n=static_cast<unsigned>(std::stoul(countText,&used));if(used!=countText.size()||n==0||n>255)return false;}catch(...){return false;}
        std::string byte;if(!hexDecode(part.substr(colon+1),byte)||byte.size()!=1||output.size()+n>16*1024*1024)return false;output.append(n,byte[0]);}
    return true;
}

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}


std::string stripComment(const std::string& line) {
    bool inQuotes = false;
    for (std::size_t i = 0; i + 1 < line.size(); ++i) {
        if (line[i] == '\\' && inQuotes) { ++i; continue; }
        if (line[i] == '"') inQuotes = !inQuotes;
        else if (!inQuotes && line[i] == '/' && line[i + 1] == '/') return line.substr(0, i);
    }
    return line;
}

bool validName(const std::string& name) {
    if (name.empty()) return false;
    if (!(std::isalpha(static_cast<unsigned char>(name[0])) || name[0] == '_')) return false;
    for (char c : name) {
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_')) return false;
    }
    return true;
}

bool validVariablePath(const std::string& name) {
    const std::size_t dot = name.find('.');
    return dot == std::string::npos ? validName(name) :
        name.find('.', dot + 1) == std::string::npos &&
        validName(name.substr(0, dot)) && validName(name.substr(dot + 1));
}

void reportError(std::size_t lineNumber, const std::string& reason, const std::string& part = "") {
    const std::size_t sourceLine = lineNumber +
        (trgCallStack.empty() ? 0 : trgCallStack.back().definitionLine);
    std::string msg = "line " + std::to_string(sourceLine) + ": " + reason;
    if (!part.empty()) msg += " \"" + part + "\"";
    for (auto frame = trgCallStack.rbegin(); frame != trgCallStack.rend(); ++frame) {
        msg += "\n  at " + frame->functionName + " (called from line " +
               std::to_string(frame->callLine) + ")";
    }
    ++errorCount;
    if (trgTryDepth > 0) throw TrgScriptException(msg);
    appendOutput("ERROR " + msg + "\r\n");
}

std::vector<std::string> tokenize(const std::string& text);

class ProgramBlockIndex {
public:
    struct Pair { std::size_t openLine=0, openColumn=0, closeLine=0; };
    ProgramBlockIndex() = default;
    explicit ProgramBlockIndex(const std::vector<std::string>& program) { build(program); }
    void build(const std::vector<std::string>& program) {
        pairs.clear();
        trimmedLines.clear();
        tokenizedLines.clear();
        trimmedLines.reserve(program.size());
        tokenizedLines.reserve(program.size());
        for (const std::string& sourceLine : program) {
            trimmedLines.push_back(trim(sourceLine));
            tokenizedLines.push_back(tokenize(trimmedLines.back()));
        }
        struct Opening { char closer; std::size_t line; std::size_t column; };
        std::vector<Opening> stack;
        for(std::size_t lineNumber=0;lineNumber<program.size();++lineNumber) {
            const std::string& line=program[lineNumber];
            char quote='\0';
            for(std::size_t column=0;column<line.size();++column) {
                const char ch=line[column];
                if(quote!='\0') {
                    if(ch=='\\' && column+1<line.size()) ++column;
                    else if(ch==quote) quote='\0';
                    continue;
                }
                if(ch=='"' || ch=='\'') { quote=ch; continue; }
                if(ch=='/' && column+1<line.size() && line[column+1]=='/') break;
                if(ch=='(' || ch=='{') stack.push_back({ch=='('?')':'}',lineNumber,column});
                else if((ch==')' || ch=='}') && !stack.empty() && ch==stack.back().closer) {
                    const Opening opening=stack.back();
                    stack.pop_back();
                    pairs.push_back({opening.line,opening.column,lineNumber});
                }
            }
        }
        std::sort(pairs.begin(),pairs.end(),[](const Pair& a,const Pair& b) {
            if(a.openLine!=b.openLine) return a.openLine<b.openLine;
            return a.openColumn<b.openColumn;
        });
    }
    bool find(const std::vector<std::string>& program,std::size_t start,std::size_t end,
              std::size_t& open,std::size_t& close) const {
        if(start>=program.size() || start>=end) return false;
        const std::string& line=program[start];
        std::size_t last=line.size();
        while(last>0 && std::isspace(static_cast<unsigned char>(line[last-1]))) --last;
        std::size_t queryLine=start,queryColumn=0;
        if(last>0 && (line[last-1]=='(' || line[last-1]=='{')) queryColumn=last-1;
        else {
            const std::string header=lower(trimmedLines[start]);
            const bool isHeader=
                header=="if" || header.rfind("if ",0)==0 ||
                header=="else" || header.rfind("else ",0)==0 ||
                header=="try" || header.rfind("try ",0)==0 ||
                header=="catch" || header.rfind("catch ",0)==0 ||
                   header.rfind("lambda ",0)==0 ||
                header.rfind("lambda ",0)==0 ||
                header=="loop" || header.rfind("loop ",0)==0 ||
                header=="while" || header.rfind("while ",0)==0 ||
                header=="every" || header.rfind("every ",0)==0 ||
                header=="group" || header.rfind("group ",0)==0 ||
                header=="record" || header.rfind("record ",0)==0 ||
                header.rfind("struct ",0)==0 || header.rfind("class ",0)==0 ||
                header=="define" || header.rfind("define ",0)==0 ||
                header=="add" || header.rfind("add ",0)==0;
            if(isHeader) ++queryLine;
        }
        const auto key=std::make_pair(queryLine,queryColumn);
        const auto found=std::lower_bound(pairs.begin(),pairs.end(),key,
            [](const Pair& candidate,const std::pair<std::size_t,std::size_t>& target) {
                if(candidate.openLine!=target.first) return candidate.openLine<target.first;
                return candidate.openColumn<target.second;
            });
        if(found==pairs.end() || found->closeLine>=end) return false;
        open=found->openLine; close=found->closeLine; return true;
    }
    const std::string& trimmedLine(std::size_t lineNumber) const noexcept {
        static const std::string empty;
        return lineNumber < trimmedLines.size() ? trimmedLines[lineNumber] : empty;
    }
    const std::vector<std::string>& tokens(std::size_t lineNumber) const noexcept {
        static const std::vector<std::string> empty;
        return lineNumber < tokenizedLines.size() ? tokenizedLines[lineNumber] : empty;
    }
private:
    std::vector<Pair> pairs;
    std::vector<std::string> trimmedLines;
    std::vector<std::vector<std::string>> tokenizedLines;
};

bool findBlock(const std::vector<std::string>& program,std::size_t start,
               std::size_t end,std::size_t& open,std::size_t& close,
               const ProgramBlockIndex* index=nullptr) {
    if(index && index->find(program,start,end,open,close)) return true;
    std::vector<char> expectedClosers;
    open=std::string::npos;
    bool opened=false;
    for(close=start;close<end;++close) {
        const std::string& line=program[close];
        std::size_t firstCharacter=0;
        if(close==start) {
            std::size_t lastCharacter=line.size();
            while(lastCharacter>0 && std::isspace(static_cast<unsigned char>(line[lastCharacter-1]))) --lastCharacter;
            if(lastCharacter>0 && (line[lastCharacter-1]=='(' || line[lastCharacter-1]=='{')) {
                const char opener=line[lastCharacter-1];
                open=close; expectedClosers.push_back(opener=='('?')':'}');
                opened=true; firstCharacter=lastCharacter;
            } else {
                const std::string header=lower(trim(line));
                if(header=="if" || header.rfind("if ",0)==0 ||
                   header=="else" || header.rfind("else ",0)==0 ||
                   header=="try" || header.rfind("try ",0)==0 ||
                   header=="catch" || header.rfind("catch ",0)==0 ||
                   header.rfind("lambda ",0)==0 ||
                   header=="loop" || header.rfind("loop ",0)==0 ||
                   header=="while" || header.rfind("while ",0)==0 ||
                   header=="every" || header.rfind("every ",0)==0 ||
                   header=="group" || header.rfind("group ",0)==0 ||
                   header=="record" || header.rfind("record ",0)==0 ||
                   header.rfind("struct ",0)==0 || header.rfind("class ",0)==0 ||
                   header=="define" || header.rfind("define ",0)==0 ||
                   header=="add" || header.rfind("add ",0)==0) firstCharacter=line.size();
            }
        }
        char quote='\0';
        for(std::size_t i=firstCharacter;i<line.size();++i) {
            const char ch=line[i];
            if(quote!='\0') {
                if(ch=='\\' && i+1<line.size()) ++i;
                else if(ch==quote) quote='\0';
                continue;
            }
            if(ch=='"' || ch=='\'') { quote=ch; continue; }
            if(ch=='/' && i+1<line.size() && line[i+1]=='/') break;
            if(ch=='(' || ch=='{') {
                if(!opened) { open=close; opened=true; }
                expectedClosers.push_back(ch=='('?')':'}');
            } else if((ch==')' || ch=='}') && opened && !expectedClosers.empty() && ch==expectedClosers.back()) {
                expectedClosers.pop_back();
                if(expectedClosers.empty()) return true;
            }
        }
    }
    return false;
}

Defaults standardDefaults() {
    return {{"num", "0"}, {"word", "none"}, {"color", "#FFFFFFFF"}, {"toggle", "false"}};
}

std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> result;
    result.reserve(text.size() / 2 + 1);
    std::string token;
    token.reserve(text.size());
    bool quoted = false;
    char quote = '\0';
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (quoted) {
            if (c == '\\' && i + 1 < text.size()) {
                token += text[++i];
            } else if (c == quote) {
                quoted = false;
            } else {
                token += c;
            }
        } else if (c == '"' || c == '\'') {
            quoted = true;
            quote = c;
        } else if (std::isspace(static_cast<unsigned char>(c)) || c == ',') {
            if (!token.empty()) {
                result.push_back(token);
                token.clear();
            }
        } else {
            token += c;
        }
    }
    if (!token.empty()) result.push_back(token);
    return result;
}

std::string interpolateTemplate(const std::string& source, const Vars& variables) {
    std::string result;
    result.reserve(source.size());
    for (std::size_t i = 0; i < source.size();) {
        if (source[i] == '$' && i + 1 < source.size() && source[i + 1] == '{') {
            const std::size_t close = source.find('}', i + 2);
            if (close != std::string::npos) {
                const std::string name = source.substr(i + 2, close - i - 2);
                const auto found = variables.find(name);
                if (found != variables.end()) result += static_cast<std::string>(found->second);
                else result.append(source, i, close - i + 1);
                i = close + 1;
                continue;
            }
        }
        result.push_back(source[i++]);
    }
    return result;
}

std::string valueFor(const std::string& word, const Vars& variables) {
    const auto it = variables.find(word);
    return it == variables.end() ? interpolateTemplate(word, variables) :
        static_cast<std::string>(it->second);
}

std::string runtimeTypeName(const VariableValue& value) {
    if (isNumericValue(value)) return "num";
    if (std::holds_alternative<bool>(value.value)) return "toggle";
    if (std::holds_alternative<std::vector<double>>(value.value)) return "num_array";
    if (std::holds_alternative<VariableList>(value.value) ||
        std::holds_alternative<std::vector<std::string>>(value.value)) return "list";
    if (std::holds_alternative<std::shared_ptr<DictionaryData>>(value.value)) return "dictionary";
    if (std::holds_alternative<std::shared_ptr<QueueData>>(value.value)) return "queue";
    return "word";
}




std::size_t positionAfterArgument(const std::string& line, const std::string& token) {
    const std::size_t commandEnd = line.find_first_of(" \t");
    if (commandEnd == std::string::npos) return std::string::npos;
    const std::size_t position = line.find(token, commandEnd + 1);
    return position == std::string::npos ? std::string::npos : position + token.size();
}

std::string unbraced(const std::string& value) {
    if (value.size() >= 2 && value.front() == '{' && value.back() == '}') {
        return value.substr(1, value.size() - 2);
    }
    return value;
}

bool parseNumber(const std::string& text, double& value) {
    std::istringstream input(text);
    input >> value;
    return input && (input >> std::ws).eof();
}

// UI measurements are stored as viewport percentages. px converts from
// physical pixels to the selected axis; s explicitly means screen-relative
// percentage (for example, 10s is one tenth of the relevant screen axis).
bool parseUiMeasurement(const std::string& source, int axis, double& value) {
    std::string raw = trim(source);
    if (raw.empty()) return false;
    const std::string suffix = lower(raw.substr(raw.size() > 2 ? raw.size() - 2 : 0));
    if (suffix == "vw" || suffix == "vh") {
        raw.resize(raw.size() - 2);
        double amount = 0;
        if (!parseNumber(raw, amount) || !std::isfinite(amount)) return false;
        const double width = static_cast<double>(std::max(1, trgScreenWidth));
        const double height = static_cast<double>(std::max(1, trgScreenHeight));
        if (suffix == "vw") value = axis == 1 ? amount * width / height : amount;
        else value = axis == 0 ? amount * height / width : amount;
        return std::isfinite(value);
    }
    if (suffix == "px") {
        raw.resize(raw.size() - 2);
        double pixels = 0;
        if (!parseNumber(raw, pixels)) return false;
        const double dimension = axis == 0 ? static_cast<double>(std::max(1, trgScreenWidth))
            : axis == 1 ? static_cast<double>(std::max(1, trgScreenHeight))
            : static_cast<double>(std::max(1, std::min(trgScreenWidth, trgScreenHeight)));
        value = pixels * 100.0 / dimension;
        return std::isfinite(value);
    }
    if (!raw.empty() && (raw.back() == 's' || raw.back() == 'S')) {
        raw.pop_back();
        if (!parseNumber(raw, value) || !std::isfinite(value)) return false;
        // Text uses the viewport's shorter axis for pixel sizing, but s is
        // explicitly a fraction of screen height (10s on a 10 cm-tall screen
        // therefore represents 1 cm).
        if (axis == 2) value *= static_cast<double>(std::max(1, trgScreenHeight)) /
            static_cast<double>(std::max(1, std::min(trgScreenWidth, trgScreenHeight)));
        return std::isfinite(value);
    }
    return parseNumber(raw, value) && std::isfinite(value);
}

bool parseDurationMilliseconds(const std::string& source, long long& milliseconds) {
    std::string value = lower(trim(source));
    bool useMilliseconds = false;
    if (value.size() >= 2 && value.substr(value.size() - 2) == "ms") {
        useMilliseconds = true;
        value.resize(value.size() - 2);
    } else if (!value.empty() && value.back() == 's') {
        value.pop_back();
    }
    double duration = 0;
    if (!parseNumber(value, duration) || duration < 0) return false;
    const double result = useMilliseconds ? duration : duration * 1000.0;
    if (result > static_cast<double>(std::numeric_limits<long long>::max())) return false;
    milliseconds = static_cast<long long>(result);
    return true;
}

std::filesystem::path projectFilePath(const std::string& name, bool& valid) {
    const std::filesystem::path root = std::filesystem::absolute(projectRoot).lexically_normal();
    const std::filesystem::path requested = std::filesystem::u8path(name);
    
    
    if (name.empty() || requested.is_absolute() || requested.has_root_name() || requested.has_root_directory()) {
        valid = false;
        return {};
    }
    const std::filesystem::path target = (root / requested).lexically_normal();
    const std::filesystem::path relative = target.lexically_relative(root);
    valid = !relative.empty() && relative != "." && *relative.begin() != "..";
    return target;
}

std::filesystem::path canonicalProjectPath(const std::filesystem::path& path) {
    std::error_code error;
    const std::filesystem::path canonical = std::filesystem::weakly_canonical(path, error);
    return error ? std::filesystem::absolute(path).lexically_normal() : canonical;
}



std::filesystem::path projectExistingFile(const std::string& name, bool& valid) {
    const std::filesystem::path path = projectFilePath(name, valid);
    if (!valid) return {};
    std::error_code error;
    const std::filesystem::path canonical = std::filesystem::weakly_canonical(path, error);
    if (error) { valid = false; return {}; }
    const std::filesystem::path root = std::filesystem::weakly_canonical(projectRoot, error);
    if (error) { valid = false; return {}; }
    const std::filesystem::path relative = canonical.lexically_relative(root);
    valid = !relative.empty() && relative != "." && *relative.begin() != "..";
    return canonical;
}

std::string numberString(double value) {
    std::ostringstream output;
    output << std::setprecision(15) << value;
    return output.str();
}

bool parseColor(const std::string& color, unsigned& red, unsigned& green, unsigned& blue) {
    std::string hex = color;
    const bool blueRedGreenFormat = hex.size() >= 2 && hex[0] == '#' && hex[1] == '#';
    if (blueRedGreenFormat) hex.erase(0, 2);
    else if (!hex.empty() && hex[0] == '#') {
        hex.erase(0, 1);
        // #RRGGBBAA is accepted; alpha is currently treated as fully opaque by
        // the RGB-only renderer, while the RGB channels remain R, G, and B.
        if (hex.size() == 8) hex.resize(6);
    }
    else if (hex.size() >= 8 && hex[0] == '0' && (hex[1] == 'x' || hex[1] == 'X')) {
        hex.erase(0, 2);
        if (hex.size() == 8) hex.erase(0, 2);
    }
    else return false;
    if (hex.size() != 6 || !std::all_of(hex.begin(), hex.end(), [](unsigned char c) { return std::isxdigit(c) != 0; })) return false;
    try {
        if (blueRedGreenFormat) {
            blue = static_cast<unsigned>(std::stoul(hex.substr(0, 2), nullptr, 16));
            red = static_cast<unsigned>(std::stoul(hex.substr(2, 2), nullptr, 16));
            green = static_cast<unsigned>(std::stoul(hex.substr(4, 2), nullptr, 16));
        } else {
            red = static_cast<unsigned>(std::stoul(hex.substr(0, 2), nullptr, 16));
            green = static_cast<unsigned>(std::stoul(hex.substr(2, 2), nullptr, 16));
            blue = static_cast<unsigned>(std::stoul(hex.substr(4, 2), nullptr, 16));
        }
        return true;
    } catch (const std::exception&) {
        return false;
    }
}




static const std::vector<std::string>& cachedExpressionTokens(const std::string& expression) {
    // Expressions inside loops are usually identical on every iteration.
    // Keep a small per-thread cache so repeated evaluations skip tokenization
    // without introducing locks or cross-runtime data races.
    thread_local std::unordered_map<std::string, std::vector<std::string>> cache;
    const auto found = cache.find(expression);
    if (found != cache.end()) return found->second;

    if (cache.size() >= 4096) cache.clear();
    const auto isOperator = [](char c) noexcept {
        switch (c) {
            case '(' : case ')' : case '+' : case '-' : case '*' :
            case '/' : case '%' : case '^' : case ',' : return true;
            default: return false;
        }
    };
    std::vector<std::string> tokens;
    tokens.reserve(expression.size() / 2 + 1);
    for (std::size_t i = 0; i < expression.size();) {
        if (std::isspace(static_cast<unsigned char>(expression[i]))) { ++i; continue; }
        if (isOperator(expression[i])) {
            tokens.emplace_back(1, expression[i++]);
            continue;
        }
        const std::size_t start = i;
        while (i < expression.size() &&
               !std::isspace(static_cast<unsigned char>(expression[i])) &&
               !isOperator(expression[i])) ++i;
        tokens.push_back(expression.substr(start, i - start));
    }
    return cache.emplace(expression, std::move(tokens)).first->second;
}

enum class TrgExpressionOp : std::uint8_t {
    PushNumber, LoadVariable, Add, Subtract, Multiply, Divide, Modulo,
    Power, Negate, SquareRoot, Precision, Round
};

struct TrgExpressionInstruction {
    TrgExpressionOp op = TrgExpressionOp::PushNumber;
    double number = 0.0;
    std::string variable;
};

// Fast fixed-point decimal used by the expression evaluator. Basic arithmetic
// stays in signed integer space; conversion to double happens only at the API
// boundary where the rest of the interpreter currently expects a double.
struct TrgDecimal {
    std::int64_t coefficient = 0;
    std::uint8_t scale = 0;
};

static std::int64_t trgPow10(unsigned scale) {
    static constexpr std::int64_t powers[] = {
        1LL, 10LL, 100LL, 1000LL, 10000LL, 100000LL,
        1000000LL, 10000000LL, 100000000LL, 1000000000LL,
        10000000000LL, 100000000000LL, 1000000000000LL,
        10000000000000LL, 100000000000000LL, 1000000000000000LL,
        10000000000000000LL, 100000000000000000LL, 1000000000000000000LL
    };
    return scale <= 18 ? powers[scale] : 0;
}

static bool trgCheckedMul(std::int64_t a, std::int64_t b, std::int64_t& out) {
    if (a == 0 || b == 0) { out = 0; return true; }
    if (a == -1 && b == std::numeric_limits<std::int64_t>::min()) return false;
    if (b == -1 && a == std::numeric_limits<std::int64_t>::min()) return false;
    if (a > 0) {
        if (b > 0 ? a > std::numeric_limits<std::int64_t>::max() / b
                  : b < std::numeric_limits<std::int64_t>::min() / a) return false;
    } else {
        if (b > 0 ? a < std::numeric_limits<std::int64_t>::min() / b
                  : a < std::numeric_limits<std::int64_t>::max() / b) return false;
    }
    out = a * b;
    return true;
}

static bool trgParseDecimal(const std::string& raw, TrgDecimal& out) {
    if (raw.empty()) return false;
    std::string mantissa = raw;
    int exponent = 0;
    const std::size_t exponentAt = mantissa.find_first_of("eE");
    if (exponentAt != std::string::npos) {
        try {
            std::size_t consumed = 0;
            exponent = std::stoi(mantissa.substr(exponentAt + 1), &consumed);
            if (consumed != mantissa.size() - exponentAt - 1 || exponent < -36 || exponent > 36) return false;
        } catch (const std::exception&) { return false; }
        mantissa.resize(exponentAt);
        if (mantissa.empty()) return false;
    }
    std::size_t i = 0;
    bool negative = false;
    if (mantissa[i] == '+' || mantissa[i] == '-') { negative = mantissa[i] == '-'; if (++i == mantissa.size()) return false; }
    std::uint64_t magnitude = 0;
    unsigned scale = 0;
    bool point = false, digit = false;
    for (; i < mantissa.size(); ++i) {
        const char c = mantissa[i];
        if (c == '.' && !point) { point = true; continue; }
        if (c < '0' || c > '9') return false;
        digit = true;
        if (point) {
            if (scale == 18) {
                // Ignore additional fractional zeroes without increasing scale.
                if (c != '0') return false;
                continue;
            }
            ++scale;
        }
        const std::uint64_t limit = negative
            ? static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1ULL
            : static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
        if (magnitude > (limit - static_cast<unsigned>(c - '0')) / 10ULL) return false;
        magnitude = magnitude * 10ULL + static_cast<unsigned>(c - '0');
    }
    if (!digit) return false;
    while (scale && magnitude % 10ULL == 0) { magnitude /= 10ULL; --scale; }
    if (exponent > 0) {
        if (static_cast<unsigned>(exponent) >= scale) {
            unsigned zeros = static_cast<unsigned>(exponent) - scale;
            scale = 0;
            while (zeros--) {
                const std::uint64_t limit = negative
                    ? static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1ULL
                    : static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
                if (magnitude > limit / 10ULL) return false;
                magnitude *= 10ULL;
            }
        } else scale -= static_cast<unsigned>(exponent);
    } else if (exponent < 0) {
        scale += static_cast<unsigned>(-exponent);
        while (scale > 18 && magnitude % 10ULL == 0) { magnitude /= 10ULL; --scale; }
        if (scale > 18) return false;
    }
    if (negative) {
        const std::uint64_t minMagnitude = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1ULL;
        out.coefficient = magnitude == minMagnitude ? std::numeric_limits<std::int64_t>::min()
                                                     : -static_cast<std::int64_t>(magnitude);
    } else out.coefficient = static_cast<std::int64_t>(magnitude);
    out.scale = static_cast<std::uint8_t>(scale);
    return true;
}

static bool trgAlignDecimals(TrgDecimal& a, TrgDecimal& b) {
    const unsigned scale = std::max<unsigned>(a.scale, b.scale);
    const std::int64_t am = trgPow10(scale - a.scale), bm = trgPow10(scale - b.scale);
    std::int64_t ac = 0, bc = 0;
    if (!trgCheckedMul(a.coefficient, am, ac) || !trgCheckedMul(b.coefficient, bm, bc)) return false;
    a.coefficient = ac; b.coefficient = bc;
    a.scale = b.scale = static_cast<std::uint8_t>(scale);
    return true;
}

static bool trgDecimalBinary(TrgExpressionOp op, TrgDecimal left, TrgDecimal right, TrgDecimal& out) {
    if (op == TrgExpressionOp::Add || op == TrgExpressionOp::Subtract ||
        op == TrgExpressionOp::Modulo) {
        if (!trgAlignDecimals(left, right)) return false;
        if (op == TrgExpressionOp::Add) {
            if ((right.coefficient > 0 && left.coefficient > std::numeric_limits<std::int64_t>::max() - right.coefficient) ||
                (right.coefficient < 0 && left.coefficient < std::numeric_limits<std::int64_t>::min() - right.coefficient)) return false;
            out.coefficient = left.coefficient + right.coefficient;
        } else if (op == TrgExpressionOp::Subtract) {
            if ((right.coefficient < 0 && left.coefficient > std::numeric_limits<std::int64_t>::max() + right.coefficient) ||
                (right.coefficient > 0 && left.coefficient < std::numeric_limits<std::int64_t>::min() + right.coefficient)) return false;
            out.coefficient = left.coefficient - right.coefficient;
        } else {
            if (right.coefficient == 0) return false;
            out.coefficient = left.coefficient % right.coefficient;
        }
        out.scale = left.scale;
        return true;
    }
    if (op == TrgExpressionOp::Multiply) {
        if (!trgCheckedMul(left.coefficient, right.coefficient, out.coefficient)) return false;
        unsigned scale = left.scale + right.scale;
        while (scale > 18 && out.coefficient % 10 == 0) { out.coefficient /= 10; --scale; }
        if (scale > 18) return false;
        out.scale = static_cast<std::uint8_t>(scale);
        return true;
    }
    if (op == TrgExpressionOp::Divide) {
        if (right.coefficient == 0) return false;
        std::int64_t numerator = left.coefficient;
        std::int64_t denominator = right.coefficient;
        // Avoid std::gcd's signed-minimum edge case.
        if (numerator != std::numeric_limits<std::int64_t>::min() &&
            denominator != std::numeric_limits<std::int64_t>::min()) {
            const std::int64_t divisor = std::gcd(numerator, denominator);
            if (divisor > 1 || divisor < -1) { numerator /= divisor; denominator /= divisor; }
        }
        if (denominator < 0) {
            if (numerator == std::numeric_limits<std::int64_t>::min() ||
                denominator == std::numeric_limits<std::int64_t>::min()) return false;
            numerator = -numerator;
            denominator = -denominator;
        }
        std::int64_t scaledDenominator = 0;
        if (!trgCheckedMul(denominator, trgPow10(left.scale), scaledDenominator) ||
            scaledDenominator == 0) return false;
        // (a / 10^as) / (b / 10^bs) = a * 10^bs / (b * 10^as).
        // Produce up to nine fractional digits, reducing precision only if
        // the scaled numerator would exceed the signed 64-bit range.
        for (int precision = 9; precision >= 0; --precision) {
            std::int64_t scaledNumerator = 0;
            const unsigned power = static_cast<unsigned>(right.scale) + static_cast<unsigned>(precision);
            if (power > 18 ||
                !trgCheckedMul(numerator, trgPow10(power), scaledNumerator)) continue;
            out.coefficient = scaledNumerator / scaledDenominator;
            out.scale = static_cast<std::uint8_t>(precision);
            while (out.scale && out.coefficient % 10 == 0) {
                out.coefficient /= 10;
                --out.scale;
            }
            return true;
        }
        return false;
    }
    return false;
}

static double trgDecimalToDouble(const TrgDecimal& value) {
    return static_cast<double>(value.coefficient) / static_cast<double>(trgPow10(value.scale));
}

struct TrgExpressionProgram {
    std::vector<TrgExpressionInstruction> code;
    bool valid = false;
};

class TrgExpressionCompiler {
    const std::vector<std::string>& tokens;
    std::size_t position = 0;
    std::vector<TrgExpressionInstruction> code;

    void emit(TrgExpressionOp op, double number = 0.0, std::string variable = {}) {
        code.push_back({op, number, std::move(variable)});
    }

    bool parsePrimary() {
        if (position >= tokens.size()) return false;
        const std::string& token = tokens[position++];
        if (token == "(") {
            if (!parseSum() || position >= tokens.size() || tokens[position++] != ")") return false;
            return true;
        }
        if (lower(token) == "sqrt") {
            const bool parenthesized = position < tokens.size() && tokens[position] == "(";
            if (parenthesized) {
                ++position;
                if (!parseSum() || position >= tokens.size() || tokens[position++] != ")") return false;
            } else if (!parseUnary()) return false;
            emit(TrgExpressionOp::SquareRoot);
            return true;
        }
        double literal = 0.0;
        if (parseNumber(token, literal)) emit(TrgExpressionOp::PushNumber, literal, token);
        else emit(TrgExpressionOp::LoadVariable, 0.0, token);
        return true;
    }

    bool parsePower() {
        if (!parsePrimary()) return false;
        if (position < tokens.size() && tokens[position] == "^") {
            ++position;
            if (!parseUnary()) return false;
            emit(TrgExpressionOp::Power);
        }
        return true;
    }

    bool parseUnary() {
        if (position < tokens.size() && (tokens[position] == "+" || tokens[position] == "-")) {
            const bool negative = tokens[position++] == "-";
            if (!parseUnary()) return false;
            if (negative) emit(TrgExpressionOp::Negate);
            return true;
        }
        return parsePower();
    }

    bool parseProduct() {
        if (!parseUnary()) return false;
        while (position < tokens.size() &&
               (tokens[position] == "*" || tokens[position] == "/" || tokens[position] == "%")) {
            const std::string op = tokens[position++];
            if (!parseUnary()) return false;
            emit(op == "*" ? TrgExpressionOp::Multiply :
                 op == "/" ? TrgExpressionOp::Divide : TrgExpressionOp::Modulo);
        }
        return true;
    }

    bool parseSum() {
        if (!parseProduct()) return false;
        while (position < tokens.size() && (tokens[position] == "+" || tokens[position] == "-")) {
            const bool addition = tokens[position++] == "+";
            if (!parseProduct()) return false;
            emit(addition ? TrgExpressionOp::Add : TrgExpressionOp::Subtract);
        }
        return true;
    }

public:
    explicit TrgExpressionCompiler(const std::vector<std::string>& input) : tokens(input) {}

    TrgExpressionProgram compile() {
        TrgExpressionProgram program;
        if (!tokens.empty() && parseSum()) {
            // p truncates to a decimal step; r rounds to the nearest step.
            if (position < tokens.size() && tokens[position].size() > 1 &&
                (tokens[position][0] == 'p' || tokens[position][0] == 'P' ||
                 tokens[position][0] == 'r' || tokens[position][0] == 'R')) {
                const char mode = static_cast<char>(std::tolower(static_cast<unsigned char>(tokens[position][0])));
                const std::string precision = tokens[position].substr(1);
                TrgDecimal step;
                if (!trgParseDecimal(precision, step) || step.coefficient <= 0) return program;
                emit(mode == 'p' ? TrgExpressionOp::Precision : TrgExpressionOp::Round, 0.0, precision);
                ++position;
            }
            if (position == tokens.size()) {
                program.code = std::move(code);
                program.valid = true;
            }
        }
        return program;
    }
};

static const TrgExpressionProgram& cachedExpressionProgram(const std::string& expression) {
    // Compile each distinct expression once per thread. Loops then execute a
    // compact stack program rather than tokenizing and reparsing source text.
    thread_local std::unordered_map<std::string, TrgExpressionProgram> cache;
    const auto found = cache.find(expression);
    if (found != cache.end()) return found->second;
    if (cache.size() >= 4096) cache.clear();
    const auto& tokens = cachedExpressionTokens(expression);
    TrgExpressionCompiler compiler(tokens);
    return cache.emplace(expression, compiler.compile()).first->second;
}

static bool executeExpressionProgram(const TrgExpressionProgram& program,
                                     const Vars& variables, double& result) {
    if (!program.valid) return false;
    thread_local std::vector<TrgDecimal> stack;
    stack.clear();
    if (stack.capacity() < program.code.size()) stack.reserve(program.code.size());
    const auto pop = [](TrgDecimal& value) {
        if (stack.empty()) return false;
        value = stack.back();
        stack.pop_back();
        return true;
    };
    for (const auto& instruction : program.code) {
        if (instruction.op == TrgExpressionOp::PushNumber) {
            TrgDecimal value;
            if (!trgParseDecimal(instruction.variable, value)) return false;
            stack.push_back(value);
            continue;
        }
        if (instruction.op == TrgExpressionOp::LoadVariable) {
            const auto variable = variables.find(instruction.variable);
            if (variable == variables.end()) return false;
            TrgDecimal value;
            if (!trgParseDecimal(static_cast<std::string>(variable->second), value)) return false;
            stack.push_back(value);
            continue;
        }
        if (instruction.op == TrgExpressionOp::Negate) {
            TrgDecimal value;
            if (!pop(value) || value.coefficient == std::numeric_limits<std::int64_t>::min()) return false;
            value.coefficient = -value.coefficient;
            stack.push_back(value);
            continue;
        }
        if (instruction.op == TrgExpressionOp::Precision) {
            TrgDecimal value, step;
            if (!pop(value) || !trgParseDecimal(instruction.variable, step) || step.coefficient <= 0 ||
                !trgAlignDecimals(value, step)) return false;
            std::int64_t quotient = value.coefficient / step.coefficient;
            const std::int64_t remainder = value.coefficient % step.coefficient;
            // Compare 2*abs(remainder) without overflowing.
            const std::uint64_t absRemainder = remainder < 0
                ? static_cast<std::uint64_t>(-(remainder + 1)) + 1ULL
                : static_cast<std::uint64_t>(remainder);
            const std::uint64_t absStep = static_cast<std::uint64_t>(step.coefficient);
            if (instruction.op == TrgExpressionOp::Round && absRemainder * 2ULL >= absStep) {
                if ((value.coefficient < 0 && quotient == std::numeric_limits<std::int64_t>::min()) ||
                    (value.coefficient >= 0 && quotient == std::numeric_limits<std::int64_t>::max())) return false;
                quotient += value.coefficient < 0 ? -1 : 1;
            }
            if (!trgCheckedMul(quotient, step.coefficient, value.coefficient)) return false;
            value.scale = step.scale;
            stack.push_back(value);
            continue;
        }
        if (instruction.op == TrgExpressionOp::SquareRoot) {
            TrgDecimal value;
            if (!pop(value) || value.coefficient < 0) return false;
            const double root = std::sqrt(trgDecimalToDouble(value));
            if (!std::isfinite(root) || !trgParseDecimal(numberString(root), value)) return false;
            stack.push_back(value);
            continue;
        }
        TrgDecimal right, left, calculated;
        if (!pop(right) || !pop(left)) return false;
        if (instruction.op == TrgExpressionOp::Power && right.scale == 0) {
            // Integer powers stay fixed-point too; exponentiation by squaring
            // keeps this fast even for moderately large exponents.
            if (right.coefficient == std::numeric_limits<std::int64_t>::min()) return false;
            const bool reciprocal = right.coefficient < 0;
            std::uint64_t remaining = static_cast<std::uint64_t>(
                reciprocal ? -right.coefficient : right.coefficient);
            TrgDecimal accumulator{1, 0};
            TrgDecimal factor = left;
            while (remaining) {
                if (remaining & 1ULL) {
                    if (!trgDecimalBinary(TrgExpressionOp::Multiply, accumulator, factor, accumulator)) return false;
                }
                remaining >>= 1;
                if (remaining &&
                    !trgDecimalBinary(TrgExpressionOp::Multiply, factor, factor, factor)) return false;
            }
            if (reciprocal) {
                const TrgDecimal one{1, 0};
                if (!trgDecimalBinary(TrgExpressionOp::Divide, one, accumulator, calculated)) return false;
            } else calculated = accumulator;
        } else if (instruction.op == TrgExpressionOp::Power) {
            const double powered = std::pow(trgDecimalToDouble(left), trgDecimalToDouble(right));
            if (!std::isfinite(powered) || !trgParseDecimal(numberString(powered), calculated)) return false;
        } else if (!trgDecimalBinary(instruction.op, left, right, calculated)) {
            return false;
        }
        stack.push_back(calculated);
    }
    if (stack.size() != 1) return false;
    result = trgDecimalToDouble(stack.back());
    return std::isfinite(result);
}

bool evaluateExpression(const std::string& expr, Vars& variables, double& result) {
    const std::string expression = trim(expr);
    if (expression.empty()) return false;
    return executeExpressionProgram(cachedExpressionProgram(expression), variables, result);
}

bool parsePixelBufferColor(const std::string& rawValue, Vars& variables, std::uint32_t& color) {
    std::string value = trim(rawValue);
    const auto variable = variables.find(value);
    if (variable != variables.end()) value = static_cast<std::string>(variable->second);
    if (value.empty()) return false;
    std::string hex;
    if (value.front() == '#') {
        hex = value.substr(1);
        if (hex.size() != 6 && hex.size() != 8) return false;
        if (!std::all_of(hex.begin(), hex.end(), [](unsigned char c) { return std::isxdigit(c) != 0; })) return false;
        try {
            const std::uint64_t parsed = std::stoull(hex, nullptr, 16);
            color = static_cast<std::uint32_t>(hex.size() == 6 ? (0xFF000000ull | parsed) : parsed);
            return true;
        } catch (const std::exception&) { return false; }
    }
    if (value.size() > 2 && value[0] == '0' && (value[1] == 'x' || value[1] == 'X')) {
        hex = value.substr(2);
        if (hex.empty() || hex.size() > 8 ||
            !std::all_of(hex.begin(), hex.end(), [](unsigned char c) { return std::isxdigit(c) != 0; })) return false;
        try {
            const std::uint64_t parsed = std::stoull(hex, nullptr, 16);
            if (parsed > 0xFFFFFFFFull) return false;
            color = static_cast<std::uint32_t>(parsed);
            return true;
        } catch (const std::exception&) { return false; }
    }
    double numeric = 0;
    if (!evaluateExpression(value, variables, numeric) || !std::isfinite(numeric) ||
        numeric < 0 || numeric > 4294967295.0 || std::floor(numeric) != numeric) return false;
    color = static_cast<std::uint32_t>(numeric);
    return true;
}

bool parsePixelBufferInteger(const std::string& expression, Vars& variables,
                             int minimum, int maximum, int& result) {
    double number = 0;
    if (!evaluateExpression(expression, variables, number) || !std::isfinite(number) ||
        number < minimum || number > maximum || std::floor(number) != number) return false;
    result = static_cast<int>(number);
    return true;
}



bool isConditionWordCharacter(unsigned char value) noexcept {
    return std::isalnum(value) != 0 || value == '_';
}

std::string stripOuterConditionParentheses(std::string expression) {
    expression = trim(expression);
    while (expression.size() >= 2 && expression.front() == '(' && expression.back() == ')') {
        int depth = 0;
        char quote = '\0';
        bool wrapsWholeExpression = true;
        for (std::size_t i = 0; i < expression.size(); ++i) {
            const char c = expression[i];
            if (quote != '\0') {
                if (c == '\\' && i + 1 < expression.size()) ++i;
                else if (c == quote) quote = '\0';
                continue;
            }
            if (c == '"' || c == '\'') {
                quote = c;
                continue;
            }
            if (c == '(') {
                ++depth;
            } else if (c == ')') {
                if (depth == 0) {
                    wrapsWholeExpression = false;
                    break;
                }
                --depth;
                if (depth == 0 && i + 1 != expression.size()) {
                    wrapsWholeExpression = false;
                    break;
                }
            }
        }
        if (!wrapsWholeExpression || depth != 0 || quote != '\0') break;
        expression = trim(expression.substr(1, expression.size() - 2));
    }
    return expression;
}

bool findTopLevelConditionOperator(const std::string& expression,
                                   const std::vector<std::string>& operators,
                                   bool searchFromRight,
                                   std::size_t& foundPosition,
                                   std::string& foundOperator) {
    int depth = 0;
    char quote = '\0';
    bool found = false;
    for (std::size_t i = 0; i < expression.size(); ++i) {
        const char c = expression[i];
        if (quote != '\0') {
            if (c == '\\' && i + 1 < expression.size()) {
                ++i;
            } else if (c == quote) {
                quote = '\0';
            }
            continue;
        }
        if (c == '"' || c == '\'') {
            quote = c;
            continue;
        }
        if (c == '(') {
            ++depth;
            continue;
        }
        if (c == ')') {
            if (depth > 0) --depth;
            continue;
        }
        if (depth != 0) continue;

        for (const std::string& candidate : operators) {
            if (candidate.empty() || i + candidate.size() > expression.size()) continue;
            if (lower(expression.substr(i, candidate.size())) != candidate) continue;

            const bool wordOperator = std::isalpha(static_cast<unsigned char>(candidate.front())) != 0;
            if (wordOperator) {
                if (i > 0 && isConditionWordCharacter(static_cast<unsigned char>(expression[i - 1]))) continue;
                const std::size_t after = i + candidate.size();
                if (after < expression.size() &&
                    isConditionWordCharacter(static_cast<unsigned char>(expression[after]))) continue;
            }

            foundPosition = i;
            foundOperator = candidate;
            found = true;
            if (!searchFromRight) return true;
            i += candidate.size() - 1;
            break;
        }
    }
    return found;
}

struct TrgConditionOperand {
    enum class Kind { RawText, SingleToken, QuotedLiteral };
    Kind kind = Kind::RawText;
    std::string text;
};

struct TrgConditionNode {
    enum class Kind { Value, Not, And, Or, Compare };
    Kind kind = Kind::Value;
    std::string value;
    std::string operation;
    std::string leftText;
    std::string rightText;
    TrgConditionOperand leftOperand;
    TrgConditionOperand rightOperand;
    std::shared_ptr<const TrgConditionNode> left;
    std::shared_ptr<const TrgConditionNode> right;
};

static TrgConditionOperand compileConditionOperand(const std::string& source) {
    TrgConditionOperand operand;
    const std::string raw = trim(source);
    const bool quoted = raw.size() >= 2 &&
        ((raw.front() == '"' && raw.back() == '"') ||
         (raw.front() == '\'' && raw.back() == '\''));
    const std::vector<std::string> parts = tokenize(raw);
    if (quoted) {
        operand.kind = TrgConditionOperand::Kind::QuotedLiteral;
        operand.text = parts.empty() ? std::string() : parts.front();
    } else if (parts.size() == 1) {
        operand.kind = TrgConditionOperand::Kind::SingleToken;
        operand.text = parts.front();
    } else {
        operand.kind = TrgConditionOperand::Kind::RawText;
        operand.text = raw;
    }
    return operand;
}

static std::shared_ptr<const TrgConditionNode> compileConditionNode(const std::string& source) {
    const std::string expression = stripOuterConditionParentheses(source);
    if (expression.empty()) {
        auto node = std::make_shared<TrgConditionNode>();
        node->kind = TrgConditionNode::Kind::Value;
        return node;
    }

    std::size_t operatorPosition = 0;
    std::string operation;
    if (findTopLevelConditionOperator(expression, {"||", "or"}, true,
                                      operatorPosition, operation)) {
        auto node = std::make_shared<TrgConditionNode>();
        node->kind = TrgConditionNode::Kind::Or;
        node->left = compileConditionNode(expression.substr(0, operatorPosition));
        node->right = compileConditionNode(expression.substr(operatorPosition + operation.size()));
        return node->left && node->right ? node : std::shared_ptr<const TrgConditionNode>{};
    }
    if (findTopLevelConditionOperator(expression, {"&&", "and"}, true,
                                      operatorPosition, operation)) {
        auto node = std::make_shared<TrgConditionNode>();
        node->kind = TrgConditionNode::Kind::And;
        node->left = compileConditionNode(expression.substr(0, operatorPosition));
        node->right = compileConditionNode(expression.substr(operatorPosition + operation.size()));
        return node->left && node->right ? node : std::shared_ptr<const TrgConditionNode>{};
    }

    const std::string lowered = lower(expression);
    if (lowered.size() > 4 && lowered.compare(0, 3, "not") == 0 &&
        !isConditionWordCharacter(static_cast<unsigned char>(expression[3]))) {
        auto node = std::make_shared<TrgConditionNode>();
        node->kind = TrgConditionNode::Kind::Not;
        node->left = compileConditionNode(expression.substr(4));
        return node->left ? node : std::shared_ptr<const TrgConditionNode>{};
    }
    if (expression.size() > 1 && expression.front() == '!' && expression[1] != '=') {
        auto node = std::make_shared<TrgConditionNode>();
        node->kind = TrgConditionNode::Kind::Not;
        node->left = compileConditionNode(expression.substr(1));
        return node->left ? node : std::shared_ptr<const TrgConditionNode>{};
    }

    if (findTopLevelConditionOperator(expression,
            {"==", "!=", ">=", "<=", "=", ">", "<"}, false,
            operatorPosition, operation)) {
        const std::string left = trim(expression.substr(0, operatorPosition));
        const std::string right = trim(expression.substr(operatorPosition + operation.size()));
        if (left.empty() || right.empty()) {
            auto invalid = std::make_shared<TrgConditionNode>();
            invalid->kind = TrgConditionNode::Kind::Value;
            return invalid;
        }
        auto node = std::make_shared<TrgConditionNode>();
        node->kind = TrgConditionNode::Kind::Compare;
        node->operation = operation;
        node->leftText = left;
        node->rightText = right;
        node->leftOperand = compileConditionOperand(left);
        node->rightOperand = compileConditionOperand(right);
        return node;
    }

    auto node = std::make_shared<TrgConditionNode>();
    node->kind = TrgConditionNode::Kind::Value;
    node->value = expression;
    return node;
}

static const std::shared_ptr<const TrgConditionNode>& cachedConditionProgram(const std::string& condition) {
    thread_local std::unordered_map<std::string, std::shared_ptr<const TrgConditionNode>> cache;
    const auto found = cache.find(condition);
    if (found != cache.end()) return found->second;
    if (cache.size() >= 4096) cache.clear();
    return cache.emplace(condition, compileConditionNode(condition)).first->second;
}

static std::string resolveConditionOperand(const TrgConditionOperand& operand, const Vars& variables) {
    if (operand.kind == TrgConditionOperand::Kind::QuotedLiteral) return operand.text;
    if (operand.kind == TrgConditionOperand::Kind::SingleToken) return valueFor(operand.text, variables);
    return operand.text;
}

static bool evaluateCodeVariableNumber(const std::string& expression, Vars& variables,
                                           const Types* types, double& result) {
    if (!types) return false;
    const std::string name = trim(expression);
    const auto type = types->find(name);
    const auto variable = variables.find(name);
    if (type == types->end() || type->second != "code" || variable == variables.end()) return false;
    std::istringstream input(static_cast<std::string>(variable->second));
    std::string line;
    bool foundSay = false;
    while (std::getline(input, line)) {
        line = trim(line);
        if (line.empty() || line == "(" || line == ")") continue;
        const std::size_t commandEnd = line.find_first_of(" \t");
        if (commandEnd == std::string::npos || lower(line.substr(0, commandEnd)) != "say" || foundSay) return false;
        const std::string valueExpression = trim(line.substr(commandEnd + 1));
        if (valueExpression.empty() || !evaluateExpression(valueExpression, variables, result)) return false;
        foundSay = true;
    }
    return foundSay;
}

static bool evaluateConditionNode(const std::shared_ptr<const TrgConditionNode>& node,
                                  Vars& variables, const Types* types = nullptr) {
    if (!node) return false;
    switch (node->kind) {
        case TrgConditionNode::Kind::And:
            return evaluateConditionNode(node->left, variables, types) &&
                   evaluateConditionNode(node->right, variables, types);
        case TrgConditionNode::Kind::Or:
            return evaluateConditionNode(node->left, variables, types) ||
                   evaluateConditionNode(node->right, variables, types);
        case TrgConditionNode::Kind::Not:
            return !evaluateConditionNode(node->left, variables, types);
        case TrgConditionNode::Kind::Compare: {
            double leftNumber = 0.0, rightNumber = 0.0;
            if ((evaluateCodeVariableNumber(node->leftText, variables, types, leftNumber) || evaluateExpression(node->leftText, variables, leftNumber)) &&
                (evaluateCodeVariableNumber(node->rightText, variables, types, rightNumber) || evaluateExpression(node->rightText, variables, rightNumber))) {
                if (node->operation == "==" || node->operation == "=") return leftNumber == rightNumber;
                if (node->operation == "!=") return leftNumber != rightNumber;
                if (node->operation == "<=") return leftNumber <= rightNumber;
                if (node->operation == ">=") return leftNumber >= rightNumber;
                if (node->operation == "<") return leftNumber < rightNumber;
                return leftNumber > rightNumber;
            }
            if (node->operation != "==" && node->operation != "=" && node->operation != "!=")
                return false;
            const std::string left = resolveConditionOperand(node->leftOperand, variables);
            const std::string right = resolveConditionOperand(node->rightOperand, variables);
            return node->operation == "!=" ? left != right : left == right;
        }
        case TrgConditionNode::Kind::Value: {
            std::string expression = node->value;
            const auto variable = variables.find(expression);
            if (variable != variables.end()) {
                if (const auto* flag = std::get_if<bool>(&variable->second.value)) return *flag;
                if (const auto* number = std::get_if<float>(&variable->second.value))
                    return std::isfinite(*number) && *number != 0.0;
                if (const auto* number = std::get_if<double>(&variable->second.value))
                    return std::isfinite(*number) && *number != 0.0;
                expression = static_cast<std::string>(variable->second);
            }
            const std::string value = lower(trim(expression));
            if (value == "true") return true;
            if (value == "false") return false;
            double numeric = 0.0;
            return parseNumber(expression, numeric) && std::isfinite(numeric) && numeric != 0.0;
        }
    }
    return false;
}

static void normalizeControllerStick(double x, double y, double deadzone, double& outX, double& outY, double& magnitude) {
    x = std::clamp(x, -1.0, 1.0); y = std::clamp(y, -1.0, 1.0);
    const double raw = std::min(1.0, std::hypot(x, y));
    if (raw <= deadzone || raw <= 0.0) { outX = outY = magnitude = 0.0; return; }
    const double scaled = (raw - deadzone) / (1.0 - deadzone);
    outX = std::clamp(x * scaled / raw, -1.0, 1.0);
    outY = std::clamp(y * scaled / raw, -1.0, 1.0);
    magnitude = scaled;
}

bool conditionIsTrue(const std::string& cond, Vars& variables, const Types* types = nullptr) {
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
    if (controlsEnabled) {
        for (const auto& control : keyboardControls)
            variables[control.first] = (GetAsyncKeyState(control.second) & 0x8000) ? "press" : "released";
        variables["mouse_left"] = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) ? "press" : "released";
        variables["mouse_right"] = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) ? "press" : "released";
        variables["mouse_middle"] = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) ? "press" : "released";
        struct ControllerState { unsigned long packetNumber; unsigned short buttons; unsigned char leftTrigger, rightTrigger; short thumbLX, thumbLY, thumbRX, thumbRY; };
        using GetControllerState = unsigned long (WINAPI*)(unsigned long, ControllerState*);
        static HMODULE module = nullptr; static GetControllerState getState = nullptr; static std::once_flag once;
        std::call_once(once, [&]() {
            const wchar_t* names[] = {L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll"};
            for (const wchar_t* name : names) {
                module = LoadLibraryW(name); if (!module) continue;
                FARPROC proc = GetProcAddress(module, "XInputGetState");
                static_assert(sizeof(proc) == sizeof(getState), "function pointer size mismatch");
                std::memcpy(&getState, &proc, sizeof(proc));
                if (getState) break; FreeLibrary(module); module = nullptr;
            }
        });
        ControllerState state{}; const bool connected = getState && getState(0, &state) == 0;
        variables["controller_connected"] = connected ? "press" : "released";
        for (const auto& control : controllerControls) {
            bool pressed = false;
            if (connected) pressed = control.second == 0x10000 ? state.leftTrigger >= 30 :
                control.second == 0x20000 ? state.rightTrigger >= 30 : (state.buttons & control.second) != 0;
            variables[control.first] = pressed ? "press" : "released";
        }
        double lx=0,ly=0,rx=0,ry=0,lm=0,rm=0;
        if (connected) {
            normalizeControllerStick(state.thumbLX/32768.0,state.thumbLY/32768.0,controlsDeadzone,lx,ly,lm);
            normalizeControllerStick(state.thumbRX/32768.0,state.thumbRY/32768.0,controlsDeadzone,rx,ry,rm);
        }
        variables["controller_left_stick_x"]=lx; variables["controller_left_stick_y"]=ly;
        variables["controller_right_stick_x"]=rx; variables["controller_right_stick_y"]=ry;
        variables["controller_left_stick_magnitude"]=lm; variables["controller_right_stick_magnitude"]=rm;
        variables["controller_left_trigger"]=connected ? state.leftTrigger/255.0 : 0.0;
        variables["controller_right_trigger"]=connected ? state.rightTrigger/255.0 : 0.0;
    }
#elif defined(__linux__) && !defined(__ANDROID__) && !defined(TRG_TEST_CONSOLE)
    if (controlsEnabled) {
        SDL_PumpEvents(); const Uint8* keyboard = SDL_GetKeyboardState(nullptr);
        auto scancode = [](const std::string& control) -> SDL_Scancode {
            const std::string key = control.substr(4);
            if (key.size()==1 && ((key[0]>='a'&&key[0]<='z')||(key[0]>='0'&&key[0]<='9'))) {
                const std::string name(1, static_cast<char>(std::toupper(static_cast<unsigned char>(key[0]))));
                return SDL_GetScancodeFromName(name.c_str());
            }
            if (key.size()>1 && key[0]=='f') {
                try { int n=std::stoi(key.substr(1)); if(n>=1&&n<=24) { auto name="F"+std::to_string(n); return SDL_GetScancodeFromName(name.c_str()); } } catch (...) {}
            }
            static const std::unordered_map<std::string,std::string> names = {
                {"space","Space"},{"enter","Return"},{"escape","Escape"},{"tab","Tab"},
                {"shift","Left Shift"},{"control","Left Ctrl"},{"alt","Left Alt"},
                {"left","Left"},{"right","Right"},{"up","Up"},{"down","Down"},
                {"backspace","Backspace"},{"delete","Delete"},{"insert","Insert"},
                {"home","Home"},{"end","End"},{"page_up","Page Up"},{"page_down","Page Down"},
                {"caps_lock","Caps Lock"},{"num_lock","Num Lock"},{"scroll_lock","Scroll Lock"},
                {"print_screen","Print Screen"},{"pause","Pause"},{"left_windows","Left GUI"},
                {"right_windows","Right GUI"},{"apps","Application"},{"numpad_add","Keypad +"},
                {"numpad_subtract","Keypad -"},{"numpad_multiply","Keypad *"},{"numpad_divide","Keypad /"},
                {"numpad_decimal","Keypad ."},{"semicolon",";"},{"equals","="},{"comma",","},
                {"minus","-"},{"period","."},{"slash","/"},{"backtick","`"},
                {"left_bracket","["},{"backslash","\\"},{"right_bracket","]"},{"apostrophe","'"}
            };
            auto it=names.find(key); if(it!=names.end()) return SDL_GetScancodeFromName(it->second.c_str());
            if(key.rfind("numpad",0)==0 && key.size()==7) { auto name="Keypad "+key.substr(6); return SDL_GetScancodeFromName(name.c_str()); }
            return SDL_SCANCODE_UNKNOWN;
        };
        for (const auto& control : keyboardControls) { auto code=scancode(control.first); variables[control.first]=(keyboard&&code!=SDL_SCANCODE_UNKNOWN&&keyboard[code])?"press":"released"; }
        const Uint32 mouseButtons = SDL_GetMouseState(nullptr, nullptr);
        variables["mouse_left"] = (mouseButtons & SDL_BUTTON(SDL_BUTTON_LEFT)) ? "press" : "released";
        variables["mouse_right"] = (mouseButtons & SDL_BUTTON(SDL_BUTTON_RIGHT)) ? "press" : "released";
        variables["mouse_middle"] = (mouseButtons & SDL_BUTTON(SDL_BUTTON_MIDDLE)) ? "press" : "released";
        variables["controller_connected"]="released";
        for(const auto& control:controllerControls) variables[control.first]="released";
        for(const char* axis:{"controller_left_stick_x","controller_left_stick_y","controller_right_stick_x","controller_right_stick_y","controller_left_stick_magnitude","controller_right_stick_magnitude","controller_left_trigger","controller_right_trigger"}) variables[axis]=0.0;
    }
#elif defined(__ANDROID__)
    if (controlsEnabled) {
        std::lock_guard<std::mutex> lock(androidInputMutex);
        for (const auto& control : androidMobileInputs) {
            if (control.first.find("_stick_")!=std::string::npos || control.first.find("_trigger")!=std::string::npos || control.first=="mobile_touch_count" || control.first=="pointer_x" || control.first=="pointer_y" || control.first=="pointer_delta_x" || control.first=="pointer_delta_y")
                variables[control.first]=std::strtod(control.second.c_str(),nullptr);
            else variables[control.first]=control.second;
        }
    }
#endif
    return evaluateConditionNode(cachedConditionProgram(trim(cond)), variables, types);
}
bool askForInput(const std::string& prompt, std::string& answer);

void initializeControls(Vars& variables, Types& types) {
    controlsEnabled = true;
    controlsDeadzone = 0.18;
    keyboardControls.clear();
    controllerControls.clear();
    const std::pair<const char*, int> keys[] = {
        {"key_a", 'A'}, {"key_b", 'B'}, {"key_c", 'C'}, {"key_d", 'D'},
        {"key_e", 'E'}, {"key_f", 'F'}, {"key_g", 'G'}, {"key_h", 'H'},
        {"key_i", 'I'}, {"key_j", 'J'}, {"key_k", 'K'}, {"key_l", 'L'},
        {"key_m", 'M'}, {"key_n", 'N'}, {"key_o", 'O'}, {"key_p", 'P'},
        {"key_q", 'Q'}, {"key_r", 'R'}, {"key_s", 'S'}, {"key_t", 'T'},
        {"key_u", 'U'}, {"key_v", 'V'}, {"key_w", 'W'}, {"key_x", 'X'},
        {"key_y", 'Y'}, {"key_z", 'Z'}, {"key_0", '0'}, {"key_1", '1'},
        {"key_2", '2'}, {"key_3", '3'}, {"key_4", '4'}, {"key_5", '5'},
        {"key_6", '6'}, {"key_7", '7'}, {"key_8", '8'}, {"key_9", '9'},
        {"key_space", VK_SPACE}, {"key_enter", VK_RETURN}, {"key_escape", VK_ESCAPE},
        {"key_tab", VK_TAB}, {"key_shift", VK_SHIFT}, {"key_control", VK_CONTROL},
        {"key_alt", VK_MENU}, {"key_left", VK_LEFT}, {"key_right", VK_RIGHT},
        {"key_up", VK_UP}, {"key_down", VK_DOWN}
    };
    for (const auto& key : keys) {
        keyboardControls[key.first] = key.second;
        variables[key.first] = "released";
        types[key.first] = "word";
    }
    const std::pair<const char*, unsigned> buttons[] = {
        {"controller_a", 0x1000}, {"controller_b", 0x2000},
        {"controller_x", 0x4000}, {"controller_y", 0x8000},
        {"controller_lb", 0x0100}, {"controller_rb", 0x0200},
        {"controller_lt", 0x10000}, {"controller_rt", 0x20000},
        {"controller_left_stick", 0x0040}, {"controller_right_stick", 0x0080},
        {"controller_start", 0x0010}, {"controller_back", 0x0020},
        {"controller_dpad_up", 0x0001}, {"controller_dpad_down", 0x0002},
        {"controller_dpad_left", 0x0004}, {"controller_dpad_right", 0x0008}
    };
    for (const auto& button : buttons) {
        controllerControls[button.first] = button.second;
        variables[button.first] = "released";
        types[button.first] = "word";
    }
    for (int functionKey = 1; functionKey <= 24; ++functionKey) {
        const std::string name = "key_f" + std::to_string(functionKey);
        keyboardControls[name] = VK_F1 + functionKey - 1;
        variables[name] = "released";
        types[name] = "word";
    }
    for (int digit = 0; digit <= 9; ++digit) {
        const std::string name = "key_numpad" + std::to_string(digit);
        keyboardControls[name] = VK_NUMPAD0 + digit;
        variables[name] = "released";
        types[name] = "word";
    }
    const std::pair<const char*, int> extraKeys[] = {
        {"key_backspace", VK_BACK}, {"key_delete", VK_DELETE}, {"key_insert", VK_INSERT},
        {"key_home", VK_HOME}, {"key_end", VK_END}, {"key_page_up", VK_PRIOR},
        {"key_page_down", VK_NEXT}, {"key_caps_lock", VK_CAPITAL},
        {"key_num_lock", VK_NUMLOCK}, {"key_scroll_lock", VK_SCROLL},
        {"key_print_screen", VK_SNAPSHOT}, {"key_pause", VK_PAUSE},
        {"key_left_windows", VK_LWIN}, {"key_right_windows", VK_RWIN},
        {"key_apps", VK_APPS}, {"key_numpad_add", VK_ADD},
        {"key_numpad_subtract", VK_SUBTRACT}, {"key_numpad_multiply", VK_MULTIPLY},
        {"key_numpad_divide", VK_DIVIDE}, {"key_numpad_decimal", VK_DECIMAL},
        {"key_semicolon", VK_OEM_1}, {"key_equals", VK_OEM_PLUS},
        {"key_comma", VK_OEM_COMMA}, {"key_minus", VK_OEM_MINUS},
        {"key_period", VK_OEM_PERIOD}, {"key_slash", VK_OEM_2},
        {"key_backtick", VK_OEM_3}, {"key_left_bracket", VK_OEM_4},
        {"key_backslash", VK_OEM_5}, {"key_right_bracket", VK_OEM_6},
        {"key_apostrophe", VK_OEM_7}
    };
    for (const auto& key : extraKeys) {
        keyboardControls[key.first] = key.second;
        variables[key.first] = "released";
        types[key.first] = "word";
    }
    variables["pointer_x"] = 0.0;
    variables["pointer_y"] = 0.0;
    variables["pointer_down"] = "released";
    variables["mouse_left"] = "released";
    variables["mouse_right"] = "released";
    variables["mouse_middle"] = "released";
    variables["pointer_delta_x"] = 0.0;
    variables["pointer_delta_y"] = 0.0;
    variables["pointer_moved"] = "released";
    types["pointer_x"] = "num";
    types["pointer_y"] = "num";
    types["pointer_down"] = "word";
    types["mouse_left"] = "word";
    types["mouse_right"] = "word";
    types["mouse_middle"] = "word";
    types["pointer_delta_x"] = "num";
    types["pointer_delta_y"] = "num";
    types["pointer_moved"] = "word";
    const char* mobileControls[] = {
        "mobile_tap", "mobile_hold", "mobile_swipe_left", "mobile_swipe_right",
        "mobile_swipe_up", "mobile_swipe_down", "mobile_button_1", "mobile_button_2",
        "mobile_button_3", "mobile_button_4", "mobile_button_5", "mobile_button_6",
        "mobile_button_7", "mobile_button_8"
    };
    for (const char* control : mobileControls) {
#ifdef __ANDROID__
        variables[control] = "released";
#else
        variables[control] = "unavailable";
#endif
        types[control] = "word";
    }
    variables["controller_connected"] = "released";
    types["controller_connected"] = "word";
    const char* controllerAxes[] = {
        "controller_left_stick_x", "controller_left_stick_y",
        "controller_right_stick_x", "controller_right_stick_y",
        "controller_left_stick_magnitude", "controller_right_stick_magnitude",
        "controller_left_trigger", "controller_right_trigger"
    };
    for (const char* axis : controllerAxes) { variables[axis] = 0.0; types[axis] = "num"; }
    variables["mobile_touch_count"] = 0.0; types["mobile_touch_count"] = "num";
#ifdef __ANDROID__
    {
        std::lock_guard<std::mutex> lock(androidInputMutex);
        androidMobileInputs.clear();
        for (const auto& key : keyboardControls) { variables[key.first]="released"; androidMobileInputs[key.first]="released"; }
        for (const auto& button : controllerControls) { variables[button.first]="released"; androidMobileInputs[button.first]="released"; }
        for (const char* control : mobileControls) androidMobileInputs[control]="released";
        androidMobileInputs["controller_connected"]="released";
        for (const char* axis : controllerAxes) androidMobileInputs[axis]="0";
        androidMobileInputs["mobile_touch_count"]="0";
        androidMobileInputs["pointer_x"]="0"; androidMobileInputs["pointer_y"]="0";
        androidMobileInputs["pointer_down"]="released";
        androidMobileInputs["mouse_left"]="released";
        androidMobileInputs["mouse_right"]="released";
        androidMobileInputs["mouse_middle"]="released";
        androidMobileInputs["pointer_delta_x"]="0";
        androidMobileInputs["pointer_delta_y"]="0";
        androidMobileInputs["pointer_moved"]="released";
    }
#endif
}




std::string jsonEscape(const std::string& text) {
    std::string out;
    out.reserve(text.size() + 8);
    for (unsigned char c : text) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\n"; break;
            case '\r': out += "\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buffer[8];
                    std::snprintf(buffer, sizeof(buffer), "\\u%04x", static_cast<unsigned>(c));
                    out += buffer;
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    return out;
}

struct JsonNode {
    enum Kind { Null, Number, Boolean, String, Array, Object } kind = Null;
    double number = 0;
    bool boolean = false;
    std::string text;
    std::vector<JsonNode> items;
    std::vector<std::pair<std::string, JsonNode>> members;
};

void appendUtf8(std::string& out, unsigned codePoint) {
    if (codePoint <= 0x7F) out += static_cast<char>(codePoint);
    else if (codePoint <= 0x7FF) {
        out += static_cast<char>(0xC0 | (codePoint >> 6));
        out += static_cast<char>(0x80 | (codePoint & 0x3F));
    } else if (codePoint <= 0xFFFF) {
        out += static_cast<char>(0xE0 | (codePoint >> 12));
        out += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (codePoint & 0x3F));
    } else {
        out += static_cast<char>(0xF0 | (codePoint >> 18));
        out += static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (codePoint & 0x3F));
    }
}

class JsonParser {
public:
    explicit JsonParser(const std::string& source) : source(source) {}
    bool parse(JsonNode& result) {
        skipSpace();
        if (!parseValue(result)) return false;
        skipSpace();
        return position == source.size();
    }
private:
    const std::string& source;
    std::size_t position = 0;

    void skipSpace() {
        while (position < source.size() && std::isspace(static_cast<unsigned char>(source[position]))) ++position;
    }
    bool parseValue(JsonNode& result) {
        skipSpace();
        if (position >= source.size()) return false;
        const char c = source[position];
        if (c == '{') return parseObject(result);
        if (c == '[') return parseArray(result);
        if (c == '"') {
            result.kind = JsonNode::String;
            return parseString(result.text);
        }
        if (source.compare(position, 4, "true") == 0) {
            position += 4; result.kind = JsonNode::Boolean; result.boolean = true; return true;
        }
        if (source.compare(position, 5, "false") == 0) {
            position += 5; result.kind = JsonNode::Boolean; result.boolean = false; return true;
        }
        if (source.compare(position, 4, "null") == 0) {
            position += 4; result.kind = JsonNode::Null; return true;
        }
        return parseNumber(result);
    }
    bool parseString(std::string& result) {
        if (position >= source.size() || source[position] != '"') return false;
        ++position;
        result.clear();
        while (position < source.size()) {
            const char c = source[position++];
            if (c == '"') return true;
            if (c != '\\') { result += c; continue; }
            if (position >= source.size()) return false;
            const char escape = source[position++];
            switch (escape) {
                case '"': result += '"'; break;
                case '\\': result += '\\'; break;
                case '/': result += '/'; break;
                case 'b': result += '\b'; break;
                case 'f': result += '\f'; break;
                case 'n': result += '\n'; break;
                case 'r': result += '\r'; break;
                case 't': result += '\t'; break;
                case 'u': {
                    if (position + 4 > source.size()) return false;
                    unsigned codePoint = 0;
                    for (int digit = 0; digit < 4; ++digit) {
                        const char hex = source[position++];
                        codePoint <<= 4;
                        if (hex >= '0' && hex <= '9') codePoint |= static_cast<unsigned>(hex - '0');
                        else if (hex >= 'a' && hex <= 'f') codePoint |= static_cast<unsigned>(hex - 'a' + 10);
                        else if (hex >= 'A' && hex <= 'F') codePoint |= static_cast<unsigned>(hex - 'A' + 10);
                        else return false;
                    }
                    appendUtf8(result, codePoint);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }
    bool parseNumber(JsonNode& result) {
        const std::size_t start = position;
        if (position < source.size() && source[position] == '-') ++position;
        while (position < source.size() && std::isdigit(static_cast<unsigned char>(source[position]))) ++position;
        if (position < source.size() && source[position] == '.') {
            ++position;
            while (position < source.size() && std::isdigit(static_cast<unsigned char>(source[position]))) ++position;
        }
        if (position < source.size() && (source[position] == 'e' || source[position] == 'E')) {
            ++position;
            if (position < source.size() && (source[position] == '+' || source[position] == '-')) ++position;
            while (position < source.size() && std::isdigit(static_cast<unsigned char>(source[position]))) ++position;
        }
        if (position == start) return false;
        const std::string number = source.substr(start, position - start);
        char* end = nullptr;
        const double value = std::strtod(number.c_str(), &end);
        if (!end || *end != '\0') return false;
        result.kind = JsonNode::Number;
        result.number = value;
        return true;
    }
    bool parseArray(JsonNode& result) {
        ++position;
        result.kind = JsonNode::Array;
        skipSpace();
        if (position < source.size() && source[position] == ']') { ++position; return true; }
        while (position < source.size()) {
            JsonNode item;
            if (!parseValue(item)) return false;
            result.items.push_back(std::move(item));
            skipSpace();
            if (position < source.size() && source[position] == ',') { ++position; continue; }
            if (position < source.size() && source[position] == ']') { ++position; return true; }
            return false;
        }
        return false;
    }
    bool parseObject(JsonNode& result) {
        ++position;
        result.kind = JsonNode::Object;
        skipSpace();
        if (position < source.size() && source[position] == '}') { ++position; return true; }
        while (position < source.size()) {
            skipSpace();
            std::string key;
            if (!parseString(key)) return false;
            skipSpace();
            if (position >= source.size() || source[position] != ':') return false;
            ++position;
            JsonNode value;
            if (!parseValue(value)) return false;
            result.members.emplace_back(std::move(key), std::move(value));
            skipSpace();
            if (position < source.size() && source[position] == ',') { ++position; continue; }
            if (position < source.size() && source[position] == '}') { ++position; return true; }
            return false;
        }
        return false;
    }
};

std::string jsonNodeCompact(const JsonNode& node) {
    switch (node.kind) {
        case JsonNode::Null: return "null";
        case JsonNode::Number: return numberString(node.number);
        case JsonNode::Boolean: return node.boolean ? "true" : "false";
        case JsonNode::String: return "\"" + jsonEscape(node.text) + "\"";
        case JsonNode::Array: {
            std::string out = "[";
            for (std::size_t i = 0; i < node.items.size(); ++i) {
                if (i) out += ',';
                out += jsonNodeCompact(node.items[i]);
            }
            out += ']';
            return out;
        }
        case JsonNode::Object: {
            std::string out = "{";
            for (std::size_t i = 0; i < node.members.size(); ++i) {
                if (i) out += ',';
                out += "\"" + jsonEscape(node.members[i].first) + "\":" + jsonNodeCompact(node.members[i].second);
            }
            out += '}';
            return out;
        }
    }
    return "null";
}

std::string jsonValueText(const VariableValue& value) {
    if (const auto* number = std::get_if<float>(&value.value)) return numberString(static_cast<double>(*number));
    if (const auto* number = std::get_if<double>(&value.value)) return numberString(*number);
    if (const auto* flag = std::get_if<bool>(&value.value)) return *flag ? "true" : "false";
    if (const auto* text = std::get_if<std::string>(&value.value)) return "\"" + jsonEscape(*text) + "\"";
    if (const auto* queue = std::get_if<std::shared_ptr<QueueData>>(&value.value)) { std::string result = "["; if (*queue) for (std::size_t index = (*queue)->head; index < (*queue)->items.size(); ++index) { if (index > (*queue)->head) result += ","; if ((*queue)->items[index]) result += jsonValueText(*(*queue)->items[index]); else result += "null"; } return result + "]"; }
    if (const auto* numbers = std::get_if<std::vector<double>>(&value.value)) { std::string result = "["; for (std::size_t index = 0; index < numbers->size(); ++index) { if (index) result += ","; result += numberString((*numbers)[index]); } return result + "]"; }
    const auto& items = std::get<std::vector<std::string>>(value.value);
    std::string out = "[";
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i) out += ',';
        out += "\"" + jsonEscape(items[i]) + "\"";
    }
    out += ']';
    return out;
}

std::string serializeJsonObject(const std::vector<std::pair<std::string, VariableValue>>& entries, bool clean) {
    std::vector<std::pair<std::string, VariableValue>> sorted = entries;
    
    std::sort(sorted.begin(), sorted.end(), [](const auto& left, const auto& right) {
        if (left.first.size() != right.first.size()) return left.first.size() > right.first.size();
        return left.first < right.first;
    });
    if (sorted.empty()) return "{}";
    std::string out;
    if (clean) {
        out = "{\n";
        for (std::size_t i = 0; i < sorted.size(); ++i) {
            out += "  \"" + jsonEscape(sorted[i].first) + "\": " + jsonValueText(sorted[i].second);
            if (i + 1 < sorted.size()) out += ',';
            out += '\n';
        }
        out += '}';
    } else {
        out = "{";
        for (std::size_t i = 0; i < sorted.size(); ++i) {
            if (i) out += ',';
            out += "\"" + jsonEscape(sorted[i].first) + "\":" + jsonValueText(sorted[i].second);
        }
        out += '}';
    }
    return out;
}

void flattenJson(const JsonNode& node, const std::string& name, Vars& variables, Types& types) {
    if (node.kind == JsonNode::Object) {
        for (const auto& member : node.members) {
            const std::string key = name.empty() ? member.first : name + "." + member.first;
            flattenJson(member.second, key, variables, types);
        }
        return;
    }
    if (name.empty()) return;
    switch (node.kind) {
        case JsonNode::Number:
            variables[name] = node.number;
            types[name] = "num";
            break;
        case JsonNode::Boolean:
            variables[name] = node.boolean;
            types[name] = "toggle";
            break;
        case JsonNode::Null:
            variables[name] = std::string();
            types[name] = "word";
            break;
        case JsonNode::String:
            variables[name] = node.text;
            types[name] = "word";
            break;
        case JsonNode::Array: {
            std::vector<std::string> items;
            for (const auto& item : node.items) {
                if (item.kind == JsonNode::String) items.push_back(item.text);
                else items.push_back(jsonNodeCompact(item));
            }
            variables[name] = std::move(items);
            types[name] = "list";
            break;
        }
        default:
            break;
    }
}

bool readJsonIntoVariables(const std::filesystem::path& path, Vars& variables, Types& types, std::string& error) {
    std::ifstream input(path, std::ios::binary);
    if (!input) { error = "could not read JSON file"; return false; }
    std::ostringstream content;
    content << input.rdbuf();
    std::string source = content.str();
    if (source.size() >= 3 && static_cast<unsigned char>(source[0]) == 0xEF &&
        static_cast<unsigned char>(source[1]) == 0xBB && static_cast<unsigned char>(source[2]) == 0xBF)
        source.erase(0, 3);
    JsonNode root;
    JsonParser parser(source);
    if (!parser.parse(root)) { error = "invalid JSON"; return false; }
    flattenJson(root, "", variables, types);
    return true;
}

// ---------------------------------------------------------
// HTTP / network implementation (add (network))
// ---------------------------------------------------------
#ifdef _WIN32
std::string httpGet(const std::string& url, std::string& error) {
    error.clear();
    std::string result;
    std::string scheme, host, path;
    std::size_t schemeEnd = url.find("://");
    if (schemeEnd != std::string::npos) {
        scheme = url.substr(0, schemeEnd);
        std::size_t pathStart = url.find('/', schemeEnd + 3);
        if (pathStart != std::string::npos) {
            host = url.substr(schemeEnd + 3, pathStart - schemeEnd - 3);
            path = url.substr(pathStart);
        } else {
            host = url.substr(schemeEnd + 3);
            path = "/";
        }
    } else {
        error = "invalid URL";
        return {};
    }

    HINTERNET session = WinHttpOpen(L"TRG/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                    WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) { error = "could not open WinHTTP session"; return {}; }
    WinHttpSetTimeouts(session, 5000, 5000, 10000, 10000);

    std::wstring whost = wideFromUtf8(host);
    std::wstring wpath = wideFromUtf8(path);
    INTERNET_PORT port = (lower(scheme) == "https") ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT;
    DWORD flag = (lower(scheme) == "https") ? WINHTTP_FLAG_SECURE : 0;

    HINTERNET connect = WinHttpConnect(session, whost.c_str(), port, 0);
    if (!connect) { WinHttpCloseHandle(session); error = "could not connect"; return {}; }

    HINTERNET request = WinHttpOpenRequest(connect, L"GET", wpath.c_str(),
                                           nullptr, WINHTTP_NO_REFERER,
                                           WINHTTP_DEFAULT_ACCEPT_TYPES, flag);
    if (!request) { WinHttpCloseHandle(connect); WinHttpCloseHandle(session); error = "could not open request"; return {}; }

    if (!WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
        DWORD err = GetLastError();
        WinHttpCloseHandle(request); WinHttpCloseHandle(connect); WinHttpCloseHandle(session);
        error = "send request failed: " + std::to_string(err);
        return {};
    }
    if (!WinHttpReceiveResponse(request, nullptr)) {
        DWORD err = GetLastError();
        WinHttpCloseHandle(request); WinHttpCloseHandle(connect); WinHttpCloseHandle(session);
        error = "receive response failed: " + std::to_string(err);
        return {};
    }

    DWORD size = 0;
    do {
        size = 0;
        if (!WinHttpQueryDataAvailable(request, &size)) break;
        if (size == 0) break;
        std::vector<char> buffer(size + 1);
        DWORD read = 0;
        if (!WinHttpReadData(request, buffer.data(), size, &read)) break;
        buffer[read] = '\0';
        result += buffer.data();
    } while (size > 0);

    WinHttpCloseHandle(request);
    WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
    return result;
}
#else
std::string httpGet(const std::string& url, std::string& error) { error = "network only on Windows"; return {}; }
#endif

#ifdef _WIN32
std::string httpPost(const std::string& url, const std::string& body, std::string& error) {
    error.clear();
    std::string result;
    std::string scheme, host, path;
    std::size_t schemeEnd = url.find("://");
    if (schemeEnd != std::string::npos) {
        scheme = url.substr(0, schemeEnd);
        std::size_t pathStart = url.find('/', schemeEnd + 3);
        if (pathStart != std::string::npos) {
            host = url.substr(schemeEnd + 3, pathStart - schemeEnd - 3);
            path = url.substr(pathStart);
        } else {
            host = url.substr(schemeEnd + 3);
            path = "/";
        }
    } else {
        error = "invalid URL";
        return {};
    }

    HINTERNET session = WinHttpOpen(L"TRG/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                    WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) { error = "could not open WinHTTP session"; return {}; }
    WinHttpSetTimeouts(session, 5000, 5000, 10000, 10000);

    std::wstring whost = wideFromUtf8(host);
    std::wstring wpath = wideFromUtf8(path);
    INTERNET_PORT port = (lower(scheme) == "https") ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT;
    DWORD flag = (lower(scheme) == "https") ? WINHTTP_FLAG_SECURE : 0;

    HINTERNET connect = WinHttpConnect(session, whost.c_str(), port, 0);
    if (!connect) { WinHttpCloseHandle(session); error = "could not connect"; return {}; }

    HINTERNET request = WinHttpOpenRequest(connect, L"POST", wpath.c_str(),
                                           nullptr, WINHTTP_NO_REFERER,
                                           WINHTTP_DEFAULT_ACCEPT_TYPES, flag);
    if (!request) { WinHttpCloseHandle(connect); WinHttpCloseHandle(session); error = "could not open request"; return {}; }

    std::string headers = "Content-Type: application/x-www-form-urlencoded\r\n";
    std::wstring wheaders = wideFromUtf8(headers);

    if (!WinHttpSendRequest(request, wheaders.c_str(), (DWORD)wheaders.size(),
                            (LPVOID)body.data(), (DWORD)body.size(), (DWORD)body.size(), 0)) {
        DWORD err = GetLastError();
        WinHttpCloseHandle(request); WinHttpCloseHandle(connect); WinHttpCloseHandle(session);
        error = "send request failed: " + std::to_string(err);
        return {};
    }
    if (!WinHttpReceiveResponse(request, nullptr)) {
        DWORD err = GetLastError();
        WinHttpCloseHandle(request); WinHttpCloseHandle(connect); WinHttpCloseHandle(session);
        error = "receive response failed: " + std::to_string(err);
        return {};
    }

    DWORD size = 0;
    do {
        size = 0;
        if (!WinHttpQueryDataAvailable(request, &size)) break;
        if (size == 0) break;
        std::vector<char> buffer(size + 1);
        DWORD read = 0;
        if (!WinHttpReadData(request, buffer.data(), size, &read)) break;
        buffer[read] = '\0';
        result += buffer.data();
    } while (size > 0);

    WinHttpCloseHandle(request);
    WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
    return result;
}

#else
std::string httpPost(const std::string&, const std::string&, std::string& error) {
    error = "network only on Windows";
    return {};
}
#endif

#ifdef _WIN32
// WinHTTP requests run on worker threads so slow DNS/network I/O cannot block
// the desktop interpreter's UI/physics update thread.
class HttpWorkerPool {
public:
    HttpWorkerPool() = default;
    HttpWorkerPool(const HttpWorkerPool&) = delete;
    HttpWorkerPool& operator=(const HttpWorkerPool&) = delete;
    ~HttpWorkerPool() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopping = true;
        }
        ready.notify_all();
        for (std::thread& worker : workers) if (worker.joinable()) worker.join();
    }
    void submit(std::function<void()> job) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (stopping) throw std::runtime_error("HTTP worker pool is stopping");
            if (workers.empty()) {
                workers.emplace_back([this]() { workerLoop(); });
                workers.emplace_back([this]() { workerLoop(); });
            }
            jobs.push_back(std::move(job));
        }
        ready.notify_one();
    }
private:
    void workerLoop() {
        while (true) {
            std::function<void()> job;
            {
                std::unique_lock<std::mutex> lock(mutex);
                ready.wait(lock, [this]() { return stopping || !jobs.empty(); });
                if (stopping && jobs.empty()) return;
                job = std::move(jobs.front());
                jobs.pop_front();
            }
            try { job(); } catch (...) { /* Keep the worker alive. */ }
        }
    }
    std::mutex mutex;
    std::condition_variable ready;
    std::deque<std::function<void()>> jobs;
    std::vector<std::thread> workers;
    bool stopping = false;
};

HttpWorkerPool& httpWorkerPool() {
    static HttpWorkerPool pool;
    return pool;
}
#endif

std::string queueAsyncHttpRequest(const std::string& method, const std::string& url,
                                  const std::string& body, std::string& error) {
    error.clear();
    const std::string requestId = "http_" +
        std::to_string(asyncHttpNextId.fetch_add(1, std::memory_order_relaxed));
    {
        std::lock_guard<std::mutex> lock(asyncHttpResultsMutex);
        if (asyncHttpResults.size() >= 512) {
            for (auto item = asyncHttpResults.begin();
                 item != asyncHttpResults.end() && asyncHttpResults.size() >= 512;) {
                if (item->second.complete) item = asyncHttpResults.erase(item);
                else ++item;
            }
        }
        if (asyncHttpResults.size() >= 512) {
            error = "too many outstanding HTTP requests; release completed requests with http_forget";
            return {};
        }
        asyncHttpResults.emplace(requestId, AsyncHttpResult{});
    }

#ifdef _WIN32
    try {
        httpWorkerPool().submit([requestId, method, url, body]() {
            std::string requestError;
            std::string response;
            try {
                response = method == "POST"
                    ? httpPost(url, body, requestError)
                    : httpGet(url, requestError);
            } catch (const std::exception& exception) {
                requestError = std::string("HTTP worker error: ") + exception.what();
            } catch (...) {
                requestError = "HTTP worker error";
            }
            std::lock_guard<std::mutex> lock(asyncHttpResultsMutex);
            const auto request = asyncHttpResults.find(requestId);
            if (request != asyncHttpResults.end()) {
                request->second.response = std::move(response);
                request->second.error = std::move(requestError);
                request->second.complete = true;
            }
        });
    } catch (const std::exception& exception) {
        std::lock_guard<std::mutex> lock(asyncHttpResultsMutex);
        asyncHttpResults.erase(requestId);
        error = std::string("could not queue HTTP request: ") + exception.what();
        return {};
    }
#else
    // The current non-Windows network backend is a fast "unavailable" stub.
    // Complete it inline rather than pulling unsupported worker threads into
    // the WebAssembly/mobile builds.
    std::string requestError;
    std::string response = method == "POST"
        ? httpPost(url, body, requestError)
        : httpGet(url, requestError);
    std::lock_guard<std::mutex> lock(asyncHttpResultsMutex);
    const auto request = asyncHttpResults.find(requestId);
    if (request != asyncHttpResults.end()) {
        request->second.response = std::move(response);
        request->second.error = std::move(requestError);
        request->second.complete = true;
    }
#endif
    return requestId;
}

bool readAsyncHttpResult(const std::string& requestId, AsyncHttpResult& result) {
    std::lock_guard<std::mutex> lock(asyncHttpResultsMutex);
    const auto request = asyncHttpResults.find(requestId);
    if (request == asyncHttpResults.end()) return false;
    result = request->second;
    return true;
}

void forgetAsyncHttpResult(const std::string& requestId) {
    std::lock_guard<std::mutex> lock(asyncHttpResultsMutex);
    asyncHttpResults.erase(requestId);
}

// ---------------------------------------------------------

// PowerShell library (add (powershell))
// ---------------------------------------------------------
// PowerShell commands are implemented as fixed, read-only host queries below.

struct LibraryState {
    bool files = false;
    bool json = false;
    bool database = false;
    bool crypto = false;
    bool logging = false;
    bool profiler = false;
    bool web = false;
    bool collision = false;
    bool manual = false;
    bool ui = false;
    bool standaloneUi = false;
    bool controls = false;
    bool network = false;
    bool ai = false;
    bool data = false;
    bool git = false;
    bool batch = false;
    bool math = false;
    bool binary = false;
    bool regex = false;
    bool compression = false;
    bool powershell = false;
    bool system = false;
    bool windows = false;
    bool linuxPlatform = false;
    bool raspberry = false;
    bool accessibility = false;
    bool time = false;
    bool convert = false;
    bool stats = false;
    bool units = false;
    bool style = false;
    bool art = false;
    bool physics = false;
    bool threeD = false;
    bool android = false;
    bool audio = false;
};

std::string parenContent(const std::string& line) {
    
    
    bool quoted = false;
    char quote = '\0';
    std::size_t open = std::string::npos;
    int depth = 0;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (quoted) {
            if (c == '\\' && i + 1 < line.size()) ++i;
            else if (c == quote) quoted = false;
            continue;
        }
        if (c == '"' || c == '\'') { quoted = true; quote = c; continue; }
        if (c == '(') {
            if (open == std::string::npos) { open = i; depth = 1; }
            else ++depth;
        } else if (c == ')' && open != std::string::npos) {
            if (--depth == 0) return trim(line.substr(open + 1, i - open - 1));
        }
    }
    return "";
}

bool addDirectiveKind(const std::vector<std::string>& tokens, std::string& kind) {
    if (tokens.empty()) return false;
    const std::string command = lower(tokens[0]);
    if (command == "global") { kind = "global"; return true; }
    if (command == "connect") { kind = "connect"; return true; }
    if (command != "add" || tokens.size() < 2) return false;
    const std::string second = lower(tokens[1]);
    if (second == "global" || second == "(global)") { kind = "global"; return true; }
    if (second == "connect" || second == "(connect)") { kind = "connect"; return true; }
    return false;
}



void stripProjectDirectives(const std::vector<std::string>& program,
                            std::vector<std::string>& kept,
                            std::vector<std::string>& globals,
                            std::vector<std::string>& connects,
                            bool report,
                            std::unordered_set<std::string>* seenGlobals = nullptr) {
    const ProgramBlockIndex blockIndex(program);
    for (std::size_t i = 0; i < program.size(); ++i) {
        const std::string line = trim(program[i]);
        const std::vector<std::string> tokens = tokenize(line);
        std::string kind;
        if (!addDirectiveKind(tokens, kind)) {
            kept.push_back(program[i]);
            continue;
        }
        if (kind == "global") {
            std::size_t open = 0, close = 0;
            if (findBlock(program, i, program.size(), open, close, &blockIndex)) {
                std::string signature;
                for (std::size_t row = open + 1; row < close; ++row) signature += program[row] + '\n';
                if (seenGlobals && !seenGlobals->insert(signature).second) {
                    i = close;
                    continue;
                }
                for (std::size_t row = open + 1; row < close; ++row) globals.push_back(program[row]);
                i = close;
            } else if (report) {
                reportError(i + 1, "add global needs a ( ... ) block");
            }
            continue;
        }
        // Keep connect in the program so the connected file executes exactly
        // where the directive appears, sharing the live variables and types.
        kept.push_back(program[i]);
    }
}

void scanLibraries(const std::vector<std::string>& program, LibraryState& libraries) {
    static const std::unordered_set<std::string> uiDisplayCommands = {
        "text", "button", "block", "rectangle", "circle", "image", "sprite", "gif",
        "art", "joystick", "animate", "scroll", "particle", "box", "sphere", "camera", "spawn",
        "plane", "3d", "set_text", "set_color", "pixel_buffer"
    };
    bool sawUiDisplayCommand = false;
    for (const auto& raw : program) {
        const std::vector<std::string> tokens = tokenize(trim(raw));
        if (tokens.empty()) continue;
        const std::string command = lower(tokens[0]);
        if (uiDisplayCommands.count(command)) sawUiDisplayCommand = true;
        if (tokens.size() < 2 || (command != "add" && command != "use")) continue;
        std::string second = lower(tokens[1]);
        if (command == "use" && (second.empty() || second.front() != '(' || second.back() != ')'))
            second = "(" + second + ")";
        if (second == "global" || second == "(global)" || second == "connect" || second == "(connect)") continue;
        if (second.size() < 3 || second.front() != '(' || second.back() != ')') continue;
        const std::string name = lower(second.substr(1, second.size() - 2));
        if (name == "all") {
            libraries.files = libraries.json = libraries.database = libraries.web = libraries.collision = true;
            libraries.crypto = libraries.logging = libraries.profiler = true;
            libraries.manual = libraries.ui = libraries.controls = libraries.network = libraries.ai = libraries.math = true;
            libraries.data = true;
            libraries.git = libraries.batch = true;
            libraries.binary = libraries.regex = libraries.compression = true;
            libraries.powershell = libraries.windows = libraries.raspberry = libraries.accessibility = true;
            libraries.system = true;
            libraries.linuxPlatform = true;
            libraries.stats = libraries.units = true;
            libraries.data = true;
            libraries.physics = true;
            libraries.style = true;
            libraries.art = true;
            libraries.threeD = true;
            libraries.android = true;
            libraries.audio = true;
        } else if (name == "files") libraries.files = true;
        else if (name == "json") libraries.json = true;
        else if (name == "database" || name == "db") libraries.database = true;
        else if (name == "crypto") libraries.crypto = true;
        else if (name == "logging" || name == "log") libraries.logging = true;
        else if (name == "profiler" || name == "profile") libraries.profiler = true;
        else if (name == "web") libraries.web = true;
        else if (name == "collision") libraries.collision = true;
        else if (name == "physics") libraries.physics = true;
        else if (name == "3d") libraries.threeD = true;
        else if (name == "manual") libraries.manual = true;
        else if (name == "ui" || name == "animation") {
            // Loading UI commands alone does not make a graphical app.
            // The final mode is selected only when an actual UI display command exists.
            libraries.ui = true;
        }
        else if (name == "controls") libraries.controls = true;
        else if (name == "network") libraries.network = true;
        else if (name == "ai") libraries.ai = true;
        else if (name == "audio") libraries.audio = true;
        else if (name == "data" || name == "datascience" || name == "data_science") libraries.data = true;
        else if (name == "git" || name == "github") libraries.git = true;
        else if (name == "batch" || name == "process" || name == "build") libraries.batch = true;
        else if (name == "math") libraries.math = true;
        else if (name == "binary") libraries.binary = true;
        else if (name == "regex") libraries.regex = true;
        else if (name == "compression") libraries.compression = true;
        else if (name == "powershell") libraries.powershell = true;
        else if (name == "system") libraries.system = true;
        else if (name == "windows") libraries.windows = true;
        else if (name == "linux") libraries.linuxPlatform = true;
        else if (name == "raspberry") libraries.raspberry = true;
        else if (name == "accessibility") libraries.accessibility = true;
        else if (name == "time") libraries.time = true;
        else if (name == "convert") libraries.convert = true;
        else if (name == "stats") libraries.stats = true;
        else if (name == "units") libraries.units = true;
        else if (name == "style") libraries.style = true;
        else if (name == "art") libraries.art = true;
        else if (name == "android") libraries.android = true;
    }
    if (libraries.ui && sawUiDisplayCommand) libraries.standaloneUi = true;
}

void collectTrgFiles(const std::filesystem::path& root, std::vector<std::filesystem::path>& files) {
    std::error_code error;
    const std::filesystem::path canonicalRoot = std::filesystem::weakly_canonical(root, error);
    std::filesystem::recursive_directory_iterator iterator(root,
        std::filesystem::directory_options::skip_permission_denied, error);
    const std::filesystem::recursive_directory_iterator end;
    static const std::unordered_set<std::string> ignoredDirectories = {
        ".git", ".svn", ".hg", ".idea", ".vs", ".gradle", ".cache",
        "node_modules", "vendor", "build", "dist", "target", "out",
        "bin", "obj", "debug", "release", ".venv", "venv", "__pycache__"
    };
    while (!error && iterator != end) {
        std::error_code entryError;
        if (iterator->is_directory(entryError) && !entryError) {
            const std::string directoryName = lower(iterator->path().filename().u8string());
            if ((!directoryName.empty() && directoryName.front() == '.') ||
                ignoredDirectories.count(directoryName)) iterator.disable_recursion_pending();
        } else if (iterator->is_regular_file(entryError) && !entryError &&
            lower(iterator->path().extension().u8string()) == ".trg") {
            
            std::error_code canonicalError;
            const std::filesystem::path canonical =
                std::filesystem::weakly_canonical(iterator->path(), canonicalError);
            bool inside = !canonicalError;
            if (inside) {
                const std::filesystem::path relative = canonical.lexically_relative(canonicalRoot);
                inside = !relative.empty() && relative != "." && *relative.begin() != "..";
            }
            if (inside) files.push_back(iterator->path());
        }
        iterator.increment(error);
    }
    std::sort(files.begin(), files.end());
}

// Quickly identify files that participate in project-wide merging. This scans
// lines only; full tokenization, block indexing, and source loading are reserved
// for files that actually contain add global.
bool fileContainsProjectDirectives(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return false;

    std::string rawLine;
    while (std::getline(input, rawLine)) {
        const std::string line = trim(stripComment(rawLine));
        if (line.empty()) continue;

        if (line.size() < 3 || lower(line.substr(0, 3)) != "add") continue;
        if (line.size() > 3 &&
            !std::isspace(static_cast<unsigned char>(line[3])) &&
            line[3] != '(') continue;

        const std::vector<std::string> tokens = tokenize(line);
        std::string kind;
        if (addDirectiveKind(tokens, kind) && kind == "global") return true;
    }
    return false;
}





std::vector<std::string> mergePrograms(const std::vector<std::string>& mainProgram,
                                       const std::filesystem::path& mainPath,
                                       bool includeProjectGlobals, bool report,
                                       const std::filesystem::path& excludePath = {}) {
    struct ProjectNode {
        std::filesystem::path path;
        std::vector<std::string> program;
        std::vector<std::string> connects;
    };

    std::vector<std::string> globals;
    std::vector<std::string> keptMain;
    std::vector<std::string> mainConnects;
    std::unordered_set<std::string> seenGlobals;
    stripProjectDirectives(mainProgram, keptMain, globals, mainConnects, report, &seenGlobals);

    const std::filesystem::path mainCanonical = mainPath.empty() ? std::filesystem::path() : canonicalProjectPath(mainPath);
    const std::string mainKey = mainCanonical.empty() ? "__main__" : lower(mainCanonical.u8string());

    std::unordered_map<std::string, ProjectNode> nodes;
    // Only project-wide globals require directory discovery. Explicitly connected
    // modules are loaded lazily below, so ordinary scripts avoid scanning folders.
    if (includeProjectGlobals) {
        std::vector<std::filesystem::path> files;
        collectTrgFiles(projectRoot, files);
        for (const auto& file : files) {
            const std::filesystem::path canonical = canonicalProjectPath(file);
            const std::string key = lower(canonical.u8string());
            if (key == mainKey) continue;

            // Most project files have no project directives. Avoid loading and
            // building a block index for those files just to discover that fact.
            if (!fileContainsProjectDirectives(file)) continue;

            std::ifstream input(file, std::ios::binary);
            if (!input) continue;
            std::vector<std::string> kept, localGlobals, connects;
            stripProjectDirectives(readProgram(input), kept, localGlobals, connects, false, &seenGlobals);
            globals.insert(globals.end(), localGlobals.begin(), localGlobals.end());
            nodes[key] = {canonical, std::move(kept), std::move(connects)};
        }
    }
    nodes[mainKey] = {mainCanonical, keptMain, mainConnects};

    std::unordered_map<std::string, std::vector<std::string>> adjacency;
    std::unordered_map<std::string, std::vector<std::string>> connectionErrors;
    std::unordered_set<std::string> processed;
    std::deque<std::string> pending;
    for (const auto& item : nodes) pending.push_back(item.first);

    auto loadConnectedNode = [&](const std::string& raw, const std::string& owner) -> std::string {
        bool valid = false;
        const std::filesystem::path path = projectExistingFile(raw, valid);
        if (!valid) {
            connectionErrors[owner].push_back("connect target must stay inside the TRG project folder: \"" + raw + "\"");
            return {};
        }
        const std::filesystem::path canonical = canonicalProjectPath(path);
        const std::string key = lower(canonical.u8string());
        if (nodes.count(key)) return key;
        std::ifstream input(canonical, std::ios::binary);
        if (!input) {
            connectionErrors[owner].push_back("could not open connected file: \"" + canonical.u8string() + "\"");
            return {};
        }
        std::vector<std::string> kept, localGlobals, connects;
        stripProjectDirectives(readProgram(input), kept, localGlobals, connects, false, &seenGlobals);
        if (includeProjectGlobals) globals.insert(globals.end(), localGlobals.begin(), localGlobals.end());
        nodes[key] = {canonical, std::move(kept), std::move(connects)};
        return key;
    };

    while (!pending.empty()) {
        const std::string key = pending.front();
        pending.pop_front();
        if (!processed.insert(key).second) continue;
        for (const auto& connect : nodes[key].connects) {
            const std::string target = loadConnectedNode(connect, key);
            if (target.empty() || target == key) continue;
            adjacency[key].push_back(target);
            adjacency[target].push_back(key);
            if (!processed.count(target)) pending.push_back(target);
        }
    }

    
    std::vector<std::string> order;
    std::unordered_set<std::string> visited;
    std::deque<std::string> queue;
    queue.push_back(mainKey);
    visited.insert(mainKey);
    while (!queue.empty()) {
        const std::string key = queue.front();
        queue.pop_front();
        order.push_back(key);
        const auto edges = adjacency.find(key);
        if (edges == adjacency.end()) continue;
        for (const auto& next : edges->second) {
            if (visited.insert(next).second) queue.push_back(next);
        }
    }

    if (report) {
        for (const auto& key : order) {
            const auto errors = connectionErrors.find(key);
            if (errors == connectionErrors.end()) continue;
            for (const auto& message : errors->second) {
                ++errorCount;
                appendOutput("ERROR " + message + "\r\n");
            }
        }
    }

    std::string excludeKey;
    if (!excludePath.empty()) excludeKey = lower(canonicalProjectPath(excludePath).u8string());

    std::vector<std::string> merged;
    merged.insert(merged.end(), globals.begin(), globals.end());
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        if (*it == mainKey || *it == excludeKey) continue;
        if (executedFileKeys.count(*it)) continue;
        const auto node = nodes.find(*it);
        if (node == nodes.end()) continue;
        merged.insert(merged.end(), node->second.program.begin(), node->second.program.end());
    }
    merged.insert(merged.end(), keptMain.begin(), keptMain.end());
    for (const auto& key : order) executedFileKeys.insert(key);
    return merged;
}




void registerFunctions(const std::vector<std::string>& program, bool clearFirst = true) {
    if (clearFirst) userFunctions.clear();
    const ProgramBlockIndex blockIndex(program);
    for (std::size_t i = 0; i < program.size(); ++i) {
        std::string line = trim(program[i]);
        if (lower(line).rfind("define ", 0) != 0) continue;

        std::istringstream in(line);
        std::string kw, name;
        in >> kw >> name;
        if (!validName(name)) continue;

        std::vector<std::string> params;
        std::string p;
        while (in >> p) {
            if (p == "(") break; 
            if (p != ",") params.push_back(p);
        }

        std::size_t open, close;
        if (findBlock(program, i, program.size(), open, close, &blockIndex)) {
            UserFunction function;
            function.name = name;
            function.params = params;
            function.body.assign(program.begin() + static_cast<std::ptrdiff_t>(open + 1),
                                 program.begin() + static_cast<std::ptrdiff_t>(close));
            function.sourceLine = i + 1;
            function.blockIndex = std::make_shared<ProgramBlockIndex>(function.body);
            for (std::size_t bodyLine = 0; bodyLine < function.body.size(); ++bodyLine) {
                const auto& declaration = function.blockIndex->tokens(bodyLine);
                if (declaration.size() >= 2 &&
                    (lower(declaration[0]) == "word" || lower(declaration[0]) == "num" ||
                     lower(declaration[0]) == "toggle" || lower(declaration[0]) == "color" ||
                     lower(declaration[0]) == "list" || lower(declaration[0]) == "dictionary")) {
                    function.declaredLocals.insert(declaration[1]);
                } else if (declaration.size() >= 5 && lower(declaration[0]) == "for" &&
                           lower(declaration[1]) == "each" && validName(declaration[2])) {
                    function.declaredLocals.insert(declaration[2]);
                }
            }
            for (const std::string& parameter : function.params)
                function.declaredLocals.insert(parameter);
            userFunctions[lower(name)] = std::move(function);
        }
    }
}


std::string databaseEncode(const std::string& value) { return value.empty() ? "-" : hexEncode(value); }
bool databaseDecode(const std::string& encoded, std::string& value) {
    if (encoded == "-") { value.clear(); return true; }
    return hexDecode(encoded, value);
}
std::size_t databaseColumnIndex(const TrgDatabaseTable& table, const std::string& name) {
    const auto found = std::find(table.columns.begin(), table.columns.end(), name);
    return found == table.columns.end() ? table.columns.size() : static_cast<std::size_t>(found - table.columns.begin());
}
bool databaseValueMatchesType(const std::string& type, const std::string& value) {
    if (type == "num") { double number = 0; return parseNumber(value, number); }
    if (type == "toggle") { const std::string v = lower(value); return v == "true" || v == "false" || v == "1" || v == "0"; }
    return type == "word" || type == "color";
}
bool saveTrgDatabase(std::string& error) {
    error.clear();
    if (trgDatabaseTransactionActive) return true;
    if (trgDatabasePath.empty()) { error = "open a database first"; return false; }
    std::ofstream out(trgDatabasePath, std::ios::binary | std::ios::trunc);
    if (!out) { error = "could not write database file"; return false; }
    out << "TRGDB2\n";
    std::vector<std::string> names;
    for (const auto& item : trgDatabaseTables) names.push_back(item.first);
    std::sort(names.begin(), names.end());
    for (const auto& name : names) {
        const auto& table = trgDatabaseTables.at(name);
        out << "T\t" << databaseEncode(name) << "\t" << table.columns.size() << "\t" << table.rows.size() << "\n";
        for (std::size_t c = 0; c < table.columns.size(); ++c) {
            out << "C\t" << databaseEncode(table.columns[c]) << "\n";
            const std::string type = c < table.columnTypes.size() ? table.columnTypes[c] : "word";
            out << "Y\t" << databaseEncode(type) << "\n";
        }
        for (const auto& row : table.rows) {
            out << "R";
            for (const auto& cell : row) out << "\t" << databaseEncode(cell);
            out << "\n";
        }
    }
    if (!out) { error = "database write failed"; return false; }
    return true;
}
bool loadTrgDatabase(const std::filesystem::path& path, std::string& error) {
    error.clear();
    std::ifstream in(path, std::ios::binary);
    if (!in) { error = "could not read database file"; return false; }
    std::string line;
    if (!std::getline(in, line) || (line != "TRGDB1" && line != "TRGDB2")) { error = "not a supported TRG database file"; return false; }
    const bool typedFormat = line == "TRGDB2";
    std::unordered_map<std::string, TrgDatabaseTable> loaded;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::vector<std::string> parts;
        std::istringstream stream(line);
        std::string part;
        while (std::getline(stream, part, '\t')) parts.push_back(part);
        if (parts.size() != 4 || parts[0] != "T") { error = "corrupt database table header"; return false; }
        std::string name;
        if (!databaseDecode(parts[1], name) || name.empty()) { error = "corrupt database table name"; return false; }
        std::size_t columns = 0, rows = 0;
        try { columns = static_cast<std::size_t>(std::stoull(parts[2])); rows = static_cast<std::size_t>(std::stoull(parts[3])); }
        catch (...) { error = "corrupt database dimensions"; return false; }
        if (columns > 1024 || rows > 1000000) { error = "database dimensions exceed safety limits"; return false; }
        TrgDatabaseTable table;
        for (std::size_t c = 0; c < columns; ++c) {
            if (!std::getline(in, line) || line.rfind("C\t", 0) != 0) { error = "corrupt database column"; return false; }
            std::string value;
            if (!databaseDecode(line.substr(2), value) || value.empty() ||
                std::find(table.columns.begin(), table.columns.end(), value) != table.columns.end()) { error = "invalid or duplicate database column"; return false; }
            table.columns.push_back(std::move(value));
            std::string type = "word";
            if (typedFormat) {
                if (!std::getline(in, line) || line.rfind("Y\t", 0) != 0 ||
                    !databaseDecode(line.substr(2), type) ||
                    (type != "word" && type != "num" && type != "toggle" && type != "color")) {
                    error = "corrupt database column type"; return false;
                }
            }
            table.columnTypes.push_back(std::move(type));
        }
        for (std::size_t r = 0; r < rows; ++r) {
            if (!std::getline(in, line)) { error = "incomplete database records"; return false; }
            std::istringstream cellsStream(line);
            std::string cell;
            if (!std::getline(cellsStream, cell, '\t') || cell != "R") { error = "corrupt database record"; return false; }
            std::vector<std::string> values;
            while (std::getline(cellsStream, cell, '\t')) {
                std::string value;
                if (!databaseDecode(cell, value)) { error = "corrupt database value"; return false; }
                values.push_back(std::move(value));
            }
            if (values.size() != columns) { error = "database record has the wrong number of fields"; return false; }
            table.rows.push_back(std::move(values));
        }
        if (!loaded.emplace(name, std::move(table)).second) { error = "duplicate database table"; return false; }
    }
    trgDatabaseTables = std::move(loaded);
    trgDatabasePath = path;
    return true;
}

std::string trgSha256(const std::string& input) {
    static const std::uint32_t k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    };
    auto rotr=[](std::uint32_t x,unsigned n){return (x>>n)|(x<<(32-n));};
    std::vector<std::uint8_t> data(input.begin(),input.end());
    const std::uint64_t bitLength=static_cast<std::uint64_t>(data.size())*8u;
    data.push_back(0x80);
    while(data.size()%64!=56)data.push_back(0);
    for(int shift=56;shift>=0;shift-=8)data.push_back(static_cast<std::uint8_t>((bitLength>>shift)&0xffu));
    std::uint32_t h[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    for(std::size_t offset=0;offset<data.size();offset+=64){
        std::uint32_t w[64]{};
        for(unsigned n=0;n<16;++n){const std::size_t p=offset+n*4;w[n]=(static_cast<std::uint32_t>(data[p])<<24)|(static_cast<std::uint32_t>(data[p+1])<<16)|(static_cast<std::uint32_t>(data[p+2])<<8)|data[p+3];}
        for(unsigned n=16;n<64;++n){const std::uint32_t s0=rotr(w[n-15],7)^rotr(w[n-15],18)^(w[n-15]>>3);const std::uint32_t s1=rotr(w[n-2],17)^rotr(w[n-2],19)^(w[n-2]>>10);w[n]=w[n-16]+s0+w[n-7]+s1;}
        std::uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
        for(unsigned n=0;n<64;++n){const std::uint32_t s1=rotr(e,6)^rotr(e,11)^rotr(e,25);const std::uint32_t ch=(e&f)^((~e)&g);const std::uint32_t t1=hh+s1+ch+k[n]+w[n];const std::uint32_t s0=rotr(a,2)^rotr(a,13)^rotr(a,22);const std::uint32_t maj=(a&b)^(a&c)^(b&c);const std::uint32_t t2=s0+maj;hh=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    std::ostringstream out;out<<std::hex<<std::setfill('0');for(std::uint32_t value:h)out<<std::setw(8)<<value;return out.str();
}

std::string trgHmacSha256(const std::string& key, const std::string& message) {
    std::array<std::uint8_t, 64> keyBlock{};
    auto hexValue = [](char c) -> std::uint8_t {
        if (c >= '0' && c <= '9') return static_cast<std::uint8_t>(c - '0');
        if (c >= 'a' && c <= 'f') return static_cast<std::uint8_t>(c - 'a' + 10);
        if (c >= 'A' && c <= 'F') return static_cast<std::uint8_t>(c - 'A' + 10);
        return 0;
    };
    if (key.size() > keyBlock.size()) {
        const std::string hashed = trgSha256(key);
        for (std::size_t n = 0; n < 32; ++n)
            keyBlock[n] = static_cast<std::uint8_t>((hexValue(hashed[n * 2]) << 4) | hexValue(hashed[n * 2 + 1]));
    } else {
        std::copy(key.begin(), key.end(), keyBlock.begin());
    }
    std::string inner(64, '\0');
    std::string outer(64, '\0');
    for (std::size_t n = 0; n < 64; ++n) {
        inner[n] = static_cast<char>(keyBlock[n] ^ 0x36u);
        outer[n] = static_cast<char>(keyBlock[n] ^ 0x5cu);
    }
    inner += message;
    const std::string innerHash = trgSha256(inner);
    for (std::size_t n = 0; n < 32; ++n)
        outer.push_back(static_cast<char>((hexValue(innerHash[n * 2]) << 4) | hexValue(innerHash[n * 2 + 1])));
    return trgSha256(outer);
}

struct TrgProcessResult { int exitCode=-1; std::string output; std::string error; };
#ifdef _WIN32
std::wstring trgWide(const std::string& value) {
    if(value.empty())return {};
    int n=MultiByteToWideChar(CP_UTF8,0,value.data(),static_cast<int>(value.size()),nullptr,0);
    if(n<=0)return std::wstring(value.begin(),value.end());
    std::wstring out(static_cast<std::size_t>(n),L'\0');
    MultiByteToWideChar(CP_UTF8,0,value.data(),static_cast<int>(value.size()),out.data(),n);return out;
}
std::wstring trgQuoteWindowsArgument(const std::wstring& value) {
    std::wstring out=L"\"";unsigned slashes=0;
    for(wchar_t ch:value){if(ch==L'\\'){++slashes;continue;}if(ch==L'"'){out.append(slashes*2+1,L'\\');out+=L'"';}else{out.append(slashes,L'\\');out+=ch;}slashes=0;}
    out.append(slashes*2,L'\\');out+=L'"';return out;
}
#endif
TrgProcessResult runTrgProcess(const std::vector<std::string>& args,const std::filesystem::path& cwd){
    TrgProcessResult r;if(args.empty()||args.front().empty()){r.error="no executable was supplied";return r;}
#ifdef _WIN32
    SECURITY_ATTRIBUTES sa{};sa.nLength=sizeof(sa);sa.bInheritHandle=TRUE;HANDLE rd=nullptr,wr=nullptr;
    if(!CreatePipe(&rd,&wr,&sa,0)){r.error="could not create process output pipe";return r;}SetHandleInformation(rd,HANDLE_FLAG_INHERIT,0);
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES;si.hStdOutput=wr;si.hStdError=wr;si.hStdInput=GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION pi{};std::string ext=lower(std::filesystem::u8path(args[0]).extension().u8string());bool bat=ext==".bat"||ext==".cmd";std::wstring cmd;
    if(bat){std::wstring inner;for(auto&a:args){if(!inner.empty())inner+=L" ";inner+=trgQuoteWindowsArgument(trgWide(a));}cmd=L"cmd.exe /d /s /c \""+inner+L"\"";}
    else for(auto&a:args){if(!cmd.empty())cmd+=L" ";cmd+=trgQuoteWindowsArgument(trgWide(a));}
    std::vector<wchar_t> mutableCmd(cmd.begin(),cmd.end());mutableCmd.push_back(L'\0');std::wstring exe=trgWide(args[0]),dir=cwd.empty()?L"":cwd.wstring();
    BOOL ok=CreateProcessW(bat?nullptr:exe.c_str(),mutableCmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,dir.empty()?nullptr:dir.c_str(),&si,&pi);CloseHandle(wr);
    if(!ok){DWORD e=GetLastError();CloseHandle(rd);r.error="could not start "+args[0]+" (Windows error "+std::to_string(e)+")";return r;}
    char buf[4096];DWORD n=0;while(ReadFile(rd,buf,sizeof(buf),&n,nullptr)&&n)r.output.append(buf,buf+n);CloseHandle(rd);WaitForSingleObject(pi.hProcess,INFINITE);DWORD code=1;GetExitCodeProcess(pi.hProcess,&code);r.exitCode=static_cast<int>(code);CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
#else
    int fds[2];if(pipe(fds)!=0){r.error="could not create process output pipe";return r;}pid_t pid=fork();
    if(pid<0){close(fds[0]);close(fds[1]);r.error="could not create child process";return r;}
    if(pid==0){close(fds[0]);dup2(fds[1],STDOUT_FILENO);dup2(fds[1],STDERR_FILENO);close(fds[1]);if(!cwd.empty()&&chdir(cwd.c_str())!=0)_exit(126);std::vector<char*> av;for(const auto&a:args)av.push_back(const_cast<char*>(a.c_str()));av.push_back(nullptr);execvp(av[0],av.data());_exit(127);}
    close(fds[1]);char buf[4096];ssize_t n=0;while((n=read(fds[0],buf,sizeof(buf)))>0)r.output.append(buf,static_cast<std::size_t>(n));close(fds[0]);int status=0;pid_t waited=0;do{waited=waitpid(pid,&status,0);}while(waited<0&&errno==EINTR);if(waited<0){r.error="could not collect child process status";return r;}r.exitCode=WIFEXITED(status)?WEXITSTATUS(status):(WIFSIGNALED(status)?128+WTERMSIG(status):1);
#endif
    return r;
}

#ifdef _WIN32
std::string psBase64Encode(const std::string& input) {
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string output;
    output.reserve(((input.size() + 2) / 3) * 4);
    for (std::size_t i = 0; i < input.size(); i += 3) {
        const unsigned a = static_cast<unsigned char>(input[i]);
        const unsigned b = i + 1 < input.size() ? static_cast<unsigned char>(input[i + 1]) : 0;
        const unsigned c = i + 2 < input.size() ? static_cast<unsigned char>(input[i + 2]) : 0;
        const unsigned value = (a << 16) | (b << 8) | c;
        output.push_back(alphabet[(value >> 18) & 63]);
        output.push_back(alphabet[(value >> 12) & 63]);
        output.push_back(i + 1 < input.size() ? alphabet[(value >> 6) & 63] : '=');
        output.push_back(i + 2 < input.size() ? alphabet[value & 63] : '=');
    }
    return output;
}
bool psResolveProjectPath(const std::string& raw, std::filesystem::path& resolved, std::string& error) {
    error.clear();
    if (raw.empty()) { error = "PowerShell path cannot be empty"; return false; }
    const auto supplied = std::filesystem::u8path(raw);
    if (supplied.is_absolute() || supplied.has_root_name() || supplied.has_root_directory()) {
        error = "PowerShell paths must be relative to the TRG project folder";
        return false;
    }
    std::error_code ec;
    const auto root = std::filesystem::weakly_canonical(projectRoot.empty() ? std::filesystem::current_path() : projectRoot, ec);
    if (ec) { error = "could not resolve the TRG project folder: " + ec.message(); return false; }
    resolved = std::filesystem::weakly_canonical(root / supplied, ec);
    if (ec) { error = "could not resolve the requested project path: " + ec.message(); return false; }
    const auto relative = resolved.lexically_relative(root);
    if (relative.empty() || (relative != "." && *relative.begin() == "..")) {
        error = "PowerShell path must stay inside the TRG project folder";
        return false;
    }
    if (!std::filesystem::exists(resolved, ec) || ec) {
        error = ec ? "could not inspect the requested path: " + ec.message() : "the requested project path does not exist";
        return false;
    }
    return true;
}
TrgProcessResult runPowerShellReadOnly(const std::string& action, const std::string& argument) {
    TrgProcessResult failure;
    if (argument.size() > 4096) { failure.error = "PowerShell query argument exceeds the 4096-byte limit"; return failure; }
    const std::string argument64 = psBase64Encode(argument);
    const std::string script =
        "$ErrorActionPreference='Stop';[Console]::OutputEncoding=[System.Text.UTF8Encoding]::new($false);$OutputEncoding=[Console]::OutputEncoding;"
        "$arg=[Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('" + argument64 + "'));"
        "switch ('" + action + "') {"
        "'version' { $PSVersionTable.PSVersion.ToString() }"
        "'date' { (Get-Date).ToString('o') }"
        "'uptime' { $os=Get-CimInstance -ClassName Win32_OperatingSystem; (New-TimeSpan -Start $os.LastBootUpTime -End (Get-Date)).ToString() }"
        "'os' { Get-CimInstance -ClassName Win32_OperatingSystem | Select-Object Caption,Version,BuildNumber,OSArchitecture | Format-List | Out-String }"
        "'computer' { Get-CimInstance -ClassName Win32_ComputerSystem | Select-Object Name,Manufacturer,Model,SystemType,NumberOfLogicalProcessors,@{Name='MemoryGB';Expression={[math]::Round($_.TotalPhysicalMemory/1GB,2)}} | Format-List | Out-String }"
        "'memory' { Get-CimInstance -ClassName Win32_OperatingSystem | Select-Object @{Name='TotalGB';Expression={[math]::Round($_.TotalVisibleMemorySize/1MB,2)}},@{Name='FreeGB';Expression={[math]::Round($_.FreePhysicalMemory/1MB,2)}},@{Name='UsedPercent';Expression={[math]::Round(100*(1-($_.FreePhysicalMemory/[math]::Max($_.TotalVisibleMemorySize,1))),1)}} | Format-List | Out-String }"
        "'drives' { Get-CimInstance -ClassName Win32_LogicalDisk -Filter 'DriveType=3' | Select-Object -First 32 DeviceID,VolumeName,@{Name='SizeGB';Expression={[math]::Round($_.Size/1GB,2)}},@{Name='FreeGB';Expression={[math]::Round($_.FreeSpace/1GB,2)}} | Format-Table -AutoSize | Out-String -Width 180 }"
        "'network' { Get-NetIPConfiguration | Select-Object -First 32 InterfaceAlias,IPv4Address,IPv4DefaultGateway | Format-List | Out-String -Width 180 }"
        "'processes' { Get-Process | Sort-Object ProcessName | Select-Object -First 100 ProcessName,Id,CPU,WorkingSet64 | Format-Table -AutoSize | Out-String -Width 220 }"
        "'process' { Get-Process -Name $arg -ErrorAction SilentlyContinue | Select-Object -First 20 ProcessName,Id,CPU,WorkingSet64 | Format-Table -AutoSize | Out-String -Width 220 }"
        "'services' { Get-Service | Sort-Object DisplayName | Select-Object -First 100 Status,Name,DisplayName | Format-Table -AutoSize | Out-String -Width 220 }"
        "'service' { Get-Service -Name $arg -ErrorAction SilentlyContinue | Select-Object -First 20 Status,Name,DisplayName,ServiceType | Format-List | Out-String -Width 180 }"
        "'exists' { [string](Test-Path -LiteralPath $arg) }"
        "'list' { Get-ChildItem -LiteralPath $arg -Force | Select-Object -First 200 Mode,Length,LastWriteTime,Name | Format-Table -AutoSize | Out-String -Width 220 }"
        "default { throw 'unsupported PowerShell query' }}";
    const std::wstring wide = wideFromUtf8(script);
    std::string utf16le;
    utf16le.reserve(wide.size() * 2);
    for (wchar_t ch : wide) {
        utf16le.push_back(static_cast<char>(ch & 0xff));
        utf16le.push_back(static_cast<char>((static_cast<unsigned>(ch) >> 8) & 0xff));
    }
    return runTrgProcess({"powershell.exe", "-NoLogo", "-NoProfile", "-NonInteractive",
        "-ExecutionPolicy", "Restricted", "-EncodedCommand", psBase64Encode(utf16le)}, projectRoot);
}
#endif

thread_local std::size_t trgExecutionBlockDepth = 0;
constexpr std::size_t MaximumExecutionBlockDepth = 64;
struct TrgExecutionBlockGuard {
    bool entered = false;
    TrgExecutionBlockGuard() {
        if (trgExecutionBlockDepth < MaximumExecutionBlockDepth) {
            ++trgExecutionBlockDepth;
            entered = true;
        }
    }
    ~TrgExecutionBlockGuard() {
        if (entered && trgExecutionBlockDepth) --trgExecutionBlockDepth;
    }
    TrgExecutionBlockGuard(const TrgExecutionBlockGuard&) = delete;
    TrgExecutionBlockGuard& operator=(const TrgExecutionBlockGuard&) = delete;
};

void executeBlock(const std::vector<std::string>& program, std::size_t begin, std::size_t end,
                  Vars& variables, Types& types, Defaults& defaults, Flow& flow,
                  bool manualMode = false, bool uiMode = false,
                  const ProgramBlockIndex* blockIndex = nullptr) {
    TrgExecutionBlockGuard executionGuard;
    if (!executionGuard.entered) {
        reportError(begin + 1, "maximum nested execution depth exceeded (limit 256)");
        flow.stopped = true;
        return;
    }
    ProgramBlockIndex localBlockIndex;
    if (!blockIndex) {
        localBlockIndex.build(program);
        blockIndex = &localBlockIndex;
    }
    for (std::size_t i = begin; i < end; ++i) {
#ifdef __ANDROID__
        if (androidStopRequested.load()) {
            flow.stopped = true;
            return;
        }
#endif
        if (flow.stopped || flow.broke || flow.continued || flow.returned) return;
        if (trgStudioLineHook) trgStudioLineHook(i + 1, variables);
#ifdef __ANDROID__
        if (controlsEnabled) {
            std::lock_guard<std::mutex> inputLock(androidInputMutex);
            for (const auto& input : androidMobileInputs) {
                const std::string& inputName = input.first;
                const bool numericAxis = inputName == "pointer_x" || inputName == "pointer_y" ||
                    (inputName.size() > 2 && inputName.compare(inputName.size() - 2, 2, "_x") == 0) ||
                    (inputName.size() > 2 && inputName.compare(inputName.size() - 2, 2, "_y") == 0);
                if (numericAxis) {
                    double number = 0;
                    if (parseNumber(input.second, number)) {
                        variables[inputName] = number;
                        types[inputName] = "num";
                    }
                } else if (inputName.size() > 7 &&
                    inputName.compare(inputName.size() - 7, 7, "_active") == 0) {
                    variables[inputName] = input.second == "press";
                    types[inputName] = "toggle";
                } else {
                    variables[inputName] = input.second;
                    types[inputName] = "word";
                }
            }
        }
#endif

        // Expose the interpreter's cumulative diagnostics count to TRG code.
        variables["error_count"] = static_cast<double>(errorCount);
        types["error_count"] = "num";
        const std::string& sourceLine = blockIndex->trimmedLine(i);
        if (sourceLine.empty() || sourceLine == "(" || sourceLine == ")") continue;
        if (sourceLine == "{" || sourceLine == "}") {
            reportError(i + 1, "TRG blocks use ( and ); braces are not supported");
            continue;
        }

        const std::vector<std::string>& cachedTokens = blockIndex->tokens(i);
        if (cachedTokens.empty()) continue;

        // Ordinary source lines reuse their pre-tokenized instruction. Only a
        // dynamic code variable needs a fresh line and token vector.
        std::string expandedLine;
        const std::string* lineSource = &sourceLine;
        std::vector<std::string> expandedTokens;
        const std::vector<std::string>* tokenSource = &cachedTokens;

        // A code variable stores a TRG command. Calling it expands that command
        // and appends any arguments supplied after the variable name.
        const auto codeVariable = variables.find(cachedTokens[0]);
        if (codeVariable != variables.end() && types.count(cachedTokens[0]) && types[cachedTokens[0]] == "code") {
            const std::string codeSource = static_cast<std::string>(codeVariable->second);
            const std::size_t argumentStart = positionAfterArgument(sourceLine, cachedTokens[0]);
            const std::string arguments = argumentStart == std::string::npos ? "" : trim(sourceLine.substr(argumentStart));

            // Parenthesized code variables are executable blocks, not single
            // command substitutions. Run their stored lines through the same
            // interpreter with the caller's variables, types and flow state.
            if (codeSource.find_first_of("\r\n") != std::string::npos) {
                std::vector<std::string> codeProgram;
                std::istringstream codeInput(codeSource);
                std::string codeLine;
                while (std::getline(codeInput, codeLine)) codeProgram.push_back(codeLine);
                if (!arguments.empty() && !codeProgram.empty()) {
                    if (!codeProgram.back().empty()) codeProgram.back() += ' ';
                    codeProgram.back() += arguments;
                }
                executeBlock(codeProgram, 0, codeProgram.size(), variables, types,
                             defaults, flow, manualMode, uiMode);
                continue;
            }

            expandedLine = codeSource;
            if (!arguments.empty()) {
                if (!expandedLine.empty() && expandedLine.back() != '\n' && expandedLine.back() != '\r') expandedLine += ' ';
                expandedLine += arguments;
            }
            expandedTokens = tokenize(expandedLine);
            lineSource = &expandedLine;
            tokenSource = &expandedTokens;
        }

        const std::string& line = *lineSource;
        if (tokenSource->empty()) continue;

        // Preserve cached tokens for ordinary lines. Only rewrite the small
        // number of compatibility aliases that need an inserted command token.
        std::vector<std::string> rewrittenTokens;
        const std::vector<std::string>* activeTokenSource = tokenSource;
        std::string cmd = lower(activeTokenSource->front());
        if (cmd == "end" || cmd == "endif" || cmd == "endloop" || cmd == "endwhile") {
            reportError(i + 1, "TRG blocks close with ) on its own line; end commands are not used");
            continue;
        }
        if (cmd == "show" && webEnabled && !webPageHtml.empty()) cmd = "web_show";
        else if (cmd == "print" || cmd == "show") cmd = "say";
        if (cmd == "ttrim") cmd = "trim";
        if (cmd == "use") {
            if (activeTokenSource->size() != 2) {
                reportError(i + 1, "use one library name, for example: use math");
                continue;
            }
            std::string library = lower((*activeTokenSource)[1]);
            if (library.size() < 3 || library.front() != '(' || library.back() != ')')
                library = "(" + library + ")";
            rewrittenTokens = {"add", library};
            activeTokenSource = &rewrittenTokens;
            cmd = "add";
        } else if (cmd == "global" || cmd == "connect") {
            rewrittenTokens = *activeTokenSource;
            rewrittenTokens.insert(rewrittenTokens.begin(), "add");
            activeTokenSource = &rewrittenTokens;
            cmd = "add";
        }
        if (cmd == "page" && webEnabled) {
            rewrittenTokens = *activeTokenSource; rewrittenTokens[0] = "web_page";
            activeTokenSource = &rewrittenTokens; cmd = "web_page";
        } else if (webEnabled && !webPageHtml.empty()) {
            static const std::unordered_map<std::string, std::string> webAliases = {
                {"title","web_heading"},{"heading","web_heading"},{"text","web_text"},{"paragraph","web_text"},
                {"theme","web_theme"},{"row","web_grid"},{"columns","web_grid"},{"endrow","web_grid_end"},
                {"card","web_card"},{"badge","web_badge"},{"link","web_link"},{"input","web_input"},
                {"button","web_button"},{"image","web_image"},{"divider","web_divider"},{"spacer","web_spacer"},
                {"style","web_style"},{"background","web_color"},{"hero","web_hero"},{"section","web_section"},
                {"footer","web_footer"},{"note","web_note"},{"quote","web_quote"},{"bullet","web_bullet"},
                {"progress","web_progress"},{"description","web_description"},{"accent","web_accent"},{"video","web_video"},
                {"navbar","web_navbar"}
            };
            const auto alias = webAliases.find(cmd);
            if (alias != webAliases.end()) {
                rewrittenTokens = *activeTokenSource; rewrittenTokens[0] = alias->second;
                if (cmd == "row" && rewrittenTokens.size() == 1) rewrittenTokens.push_back("2");
                activeTokenSource = &rewrittenTokens; cmd = alias->second;
            }
        }
        const std::vector<std::string>& tokens = *activeTokenSource;
        if (webRowOpen && cmd != "web_card" && cmd != "web_grid" && cmd != "web_grid_end" && cmd != "web_show") {
            webPageHtml += "</div>";
            webRowOpen = false;
        }

        // Numeric shorthand: NAME += EXPRESSION and NAME++.
        // Keep this ahead of command dispatch so these forms are not treated
        // as unknown command names.
        {
            const std::string compactLine = trim(line);
            if (compactLine.size() > 2 && compactLine.compare(compactLine.size() - 2, 2, "++") == 0) {
                const std::string variableName = trim(compactLine.substr(0, compactLine.size() - 2));
                if (validVariablePath(variableName) && variables.count(variableName) &&
                    types.count(variableName) && types[variableName] == "num") {
                    double current = 0;
                    if (!parseNumber(static_cast<std::string>(variables[variableName]), current)) {
                        reportError(i + 1, "increment needs a numeric variable", variableName);
                    } else {
                        variables[variableName] = current + 1.0;
                    }
                    continue;
                }
            }
            const std::size_t addAssign = compactLine.find("+=");
            if (addAssign != std::string::npos) {
                const std::string variableName = trim(compactLine.substr(0, addAssign));
                const std::string amountExpression = trim(compactLine.substr(addAssign + 2));
                if (validVariablePath(variableName) && variables.count(variableName) &&
                    types.count(variableName) && types[variableName] == "num") {
                    double current = 0, amount = 0;
                    if (amountExpression.empty() ||
                        !parseNumber(static_cast<std::string>(variables[variableName]), current) ||
                        !evaluateExpression(amountExpression, variables, amount)) {
                        reportError(i + 1, "addition assignment needs a numeric variable and expression", variableName);
                    } else {
                        variables[variableName] = current + amount;
                    }
                    continue;
                }
            }
        }

        if (cmd == "set") {
            // Indexed list replacement is constant-time and preserves the
            // existing boxed value allocation whenever the slot is populated.
            if (tokens.size() == 4 && validVariablePath(tokens[1]) &&
                variables.count(tokens[1]) && types.count(tokens[1]) &&
                types[tokens[1]] == "list") {
                auto* items = std::get_if<VariableList>(&variables[tokens[1]].value);
                double parsedIndex = 0;
                if (!items ||
                    !parseNumber(valueFor(tokens[2], variables), parsedIndex) ||
                    parsedIndex < 0 || std::floor(parsedIndex) != parsedIndex ||
                    parsedIndex >= static_cast<double>(items->size())) {
                    reportError(i + 1, "set LIST INDEX VALUE needs a valid in-range whole-number index", tokens[2]);
                    continue;
                }

                VariableValue replacement;
                const auto existingValue = variables.find(tokens[3]);
                if (existingValue != variables.end()) {
                    replacement = existingValue->second;
                } else if (lower(tokens[3]) == "true" || lower(tokens[3]) == "false") {
                    replacement = lower(tokens[3]) == "true";
                } else {
                    const std::string rawValue = valueFor(tokens[3], variables);
                    double numericValue = 0;
                    if (parseNumber(rawValue, numericValue)) replacement = numericValue;
                    else replacement = rawValue;
                }

                const std::size_t index = static_cast<std::size_t>(parsedIndex);
                if ((*items)[index]) *(*items)[index] = std::move(replacement);
                else (*items)[index] = std::make_shared<VariableValue>(std::move(replacement));
                continue;
            }

            if (tokens.size() < 3 || !validVariablePath(tokens[1])) {
                reportError(i + 1, "use set VARIABLE VALUE", "set");
                continue;
            }
            if (!variables.count(tokens[1])) {
                const char* compatibilitySetting = std::getenv("TRG_ALLOW_IMPLICIT_SET");
                const std::string compatibility = compatibilitySetting ? lower(trim(compatibilitySetting)) : "";
                if (compatibility != "1" && compatibility != "true" && compatibility != "yes") {
                    reportError(i + 1, "set target is not declared; declare it first, or set TRG_ALLOW_IMPLICIT_SET=1 for legacy behavior", tokens[1]);
                    continue;
                }
            }
            const std::size_t namePosition = positionAfterArgument(line, tokens[1]);
            if (namePosition == std::string::npos) { reportError(i + 1, "set needs a valid variable", tokens[1]); continue; }
            std::string raw = trim(line.substr(namePosition));
            if (!raw.empty() && raw.front() == '=') raw = trim(raw.substr(1));
            const std::string type = types.count(tokens[1]) ? types[tokens[1]] : "word";
            if (type == "num") {
                double number = 0;
                if (!evaluateExpression(raw, variables, number)) { reportError(i + 1, "set needs a valid number", raw); continue; }
                variables[tokens[1]] = number;
            } else {
                const auto parts = tokenize(raw);
                std::string value;
                for (std::size_t part = 0; part < parts.size(); ++part) {
                    if (part) value += ' ';
                    value += valueFor(parts[part], variables);
                }
                if (type == "toggle") {
                    const std::string flag = lower(value);
                    if (flag != "true" && flag != "false" && flag != "yes" && flag != "no" && value != "1" && value != "0") {
                        reportError(i + 1, "set toggle needs true or false", value); continue;
                    }
                    variables[tokens[1]] = flag == "true" || flag == "yes" || value == "1";
                } else if (type == "color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "set color needs a valid color", value); continue; }
                    variables[tokens[1]] = value;
                } else if (type == "list" || type == "num_array" || type == "stack" ||
                           type == "queue" || type == "dictionary" || type == "set") {
                    reportError(i + 1, "use the collection-specific commands to change this value", tokens[1]);
                    continue;
                } else variables[tokens[1]] = value;
            }
            if (!types.count(tokens[1])) types[tokens[1]] = type;
            continue;
        }
        if (cmd == "increase" || cmd == "decrease") {
            if ((tokens.size() != 2 && tokens.size() != 3) || !validVariablePath(tokens[1]) ||
                !variables.count(tokens[1]) || !types.count(tokens[1]) || types[tokens[1]] != "num") {
                reportError(i + 1, "use increase/decrease NUMBER_VARIABLE [AMOUNT]");
                continue;
            }
            const std::string amountText = tokens.size() == 3 ? tokens[2] : "1";
            double amount = 0, current = 0;
            if (!evaluateExpression(amountText, variables, amount) || !parseNumber(static_cast<std::string>(variables[tokens[1]]), current)) {
                reportError(i + 1, "increase/decrease needs numeric values", tokens[1]);
                continue;
            }
            variables[tokens[1]] = current + (cmd == "increase" ? amount : -amount);
            continue;
        }

        
        
        if (cmd == "enum") {
            const bool headerShape = tokens.size() == 2 || (tokens.size() == 3 && tokens[2] == "(");
            std::size_t open = 0, close = 0;
            if (!headerShape || !validName(tokens[1]) ||
                !findBlock(program, i, end, open, close, blockIndex)) {
                reportError(i + 1, "use enum NAME ( with one member name per line");
                continue;
            }

            std::vector<std::string> members;
            std::unordered_set<std::string> seenMembers;
            bool validEnum = true;
            for (std::size_t row = open + 1; row < close; ++row) {
                std::string memberLine = trim(program[row]);
                if (memberLine.empty()) continue;
                const std::size_t comment = memberLine.find("//");
                if (comment != std::string::npos) memberLine = trim(memberLine.substr(0, comment));
                if (memberLine.empty()) continue;
                if (!memberLine.empty() && memberLine.back() == ',')
                    memberLine = trim(memberLine.substr(0, memberLine.size() - 1));
                const auto memberTokens = tokenize(memberLine);
                if (memberTokens.size() != 1 || !validName(memberTokens[0])) {
                    reportError(row + 1, "enum members must be one valid name per line");
                    validEnum = false;
                    continue;
                }
                const std::string qualifiedName = tokens[1] + "." + memberTokens[0];
                if (!seenMembers.insert(memberTokens[0]).second || variables.count(qualifiedName)) {
                    reportError(row + 1, "duplicate enum member", qualifiedName);
                    validEnum = false;
                    continue;
                }
                members.push_back(memberTokens[0]);
            }

            if (validEnum && !members.empty()) {
                for (const std::string& member : members) {
                    const std::string qualifiedName = tokens[1] + "." + member;
                    variables[qualifiedName] = member;
                    types[qualifiedName] = "word";
                }
            } else if (members.empty() && validEnum) {
                reportError(i + 1, "enum must contain at least one member", tokens[1]);
            }
            i = close;
            continue;
        }

        const bool recordDefinition = cmd == "struct" || cmd == "class" ||
            (cmd == "record" && (tokens.size() == 2 || (tokens.size() == 3 && tokens[2] == "(")));
        if (recordDefinition) {
            std::size_t open = 0, close = 0;
            const bool headerShape = tokens.size() == 2 || (tokens.size() == 3 && tokens[2] == "(");
            if (!headerShape || !validName(tokens[1]) || !findBlock(program, i, end, open, close, blockIndex)) {
                reportError(i + 1, "use record NAME ( word field; num count = 0 )", tokens.size() > 1 ? tokens[1] : "");
                continue;
            }
            StructDefinition definition;
            for (std::size_t row = open + 1; row < close; ++row) {
                const auto field = tokenize(trim(program[row]));
                if (field.empty()) continue;
                const std::string fieldType = lower(field[0]);
                if (field.size() < 2 || !validName(field[1]) ||
                    (fieldType != "word" && fieldType != "num" && fieldType != "toggle" && fieldType != "color")) {
                    reportError(row + 1, "record fields use word, num, toggle, or color", field[0]);
                    continue;
                }
                std::string initial;
                const std::size_t equals = trim(program[row]).find('=');
                if (equals != std::string::npos) {
                    const auto initialTokens = tokenize(trim(program[row]).substr(equals + 1));
                    for (std::size_t part = 0; part < initialTokens.size(); ++part) {
                        if (part) initial += ' ';
                        initial += initialTokens[part];
                    }
                }
                definition[field[1]] = {fieldType, initial};
            }
            userStructs[tokens[1]] = std::move(definition);
            i = close;
            continue;
        }
        if (cmd == "new") {
            if (tokens.size() != 3 || !validName(tokens[2]) || !userStructs.count(tokens[1])) {
                reportError(i + 1, "use new TYPE instanceName (define TYPE with record first)");
                continue;
            }
            for (const auto& field : userStructs[tokens[1]]) {
                const std::string key = tokens[2] + "." + field.first;
                const std::string raw = field.second.initial;
                const std::string initial = raw.empty() ? defaults[field.second.type] : valueFor(raw, variables);
                if (field.second.type == "num") {
                    double number = 0;
                    if (!evaluateExpression(raw.empty() ? initial : raw, variables, number)) number = 0;
                    variables[key] = number;
                } else if (field.second.type == "toggle") variables[key] = lower(initial) == "true";
                else variables[key] = initial;
                types[key] = field.second.type;
            }
            continue;
        }

        
        if (tokens.size() == 3 && validName(tokens[0]) &&
            (std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& block) { return block.name == tokens[0]; }) ||
             std::any_of(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& sprite) { return sprite.name == tokens[0]; }) ||
             std::any_of(uiButtons.begin(), uiButtons.end(), [&](const UiButton& button) { return button.name == tokens[0]; }) ||
             std::any_of(uiTexts.begin(), uiTexts.end(), [&](const UiText& text) { return text.name == tokens[0]; }))) {
            auto block = std::find_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == tokens[0]; });
            auto sprite = std::find_if(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == tokens[0]; });
            auto button = std::find_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == tokens[0]; });
            auto text = std::find_if(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == tokens[0]; });
            std::string property = lower(tokens[1]);
            if (property == "background") property = "color";
            if (property == "font_color") property = button != uiButtons.end() ? "text_color" : "color";
            if (property == "font_size") property = button != uiButtons.end() ? "text_size" : "size";
            if (property == "text_align") property = "align";
            if (property == "rounding") property = "edges";
            if (property == "text_bold") property = "bold";
            const std::string raw = valueFor(tokens[2], variables);
            if (text != uiTexts.end() && (property == "text" || property == "value")) { text->value = raw; continue; }
            if (block != uiBlocks.end() && property == "label") { block->label = raw; continue; }
            if (property == "noclip" || property == "no_clip") {
                const std::string flag = lower(raw);
                if (flag != "true" && flag != "false" && flag != "1" && flag != "0") {
                    reportError(i + 1, "noclip must be true or false", raw); continue;
                }
                const bool enabled = flag == "true" || flag == "1";
                if (block != uiBlocks.end()) block->noClip = enabled;
                else if (button != uiButtons.end()) button->noClip = enabled;
                else if (sprite != uiSprites.end()) sprite->noClip = enabled;
                else if (text != uiTexts.end()) text->noClip = enabled;
                else { reportError(i + 1, "noclip is not supported on this UI object", tokens[0]); continue; }
                continue;
            }
            if (button != uiButtons.end() && (property == "label" || property == "text")) { button->label = raw; continue; }
            if (property == "visible" || property == "show") {
                const bool visible = lower(raw) == "true" || lower(raw) == "yes" || raw == "1";
                if (block != uiBlocks.end()) block->visible = visible;
                else if (sprite != uiSprites.end()) sprite->visible = visible;
                else if (button != uiButtons.end()) button->visible = visible;
                else text->visible = visible;
                continue;
            }
            if (text != uiTexts.end() && property == "color") {
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(raw, red, green, blue)) reportError(i + 1, "invalid text color", raw);
                else text->color = raw;
                continue;
            }
            if (text != uiTexts.end() && (property == "font" || property == "align")) {
                const std::string value = lower(raw);
                if (property == "font" && value != "sans" && value != "serif" && value != "mono" && value != "monospace")
                    reportError(i + 1, "font must be sans, serif, or mono", raw);
                else if (property == "align" && value != "left" && value != "center" && value != "right")
                    reportError(i + 1, "text alignment must be left, center, or right", raw);
                else if (property == "font") text->font = value == "monospace" ? "mono" : value;
                else text->align = value;
                continue;
            }
            if (property == "edges" || property == "shape") {
                if (lower(raw) != "square" && lower(raw) != "round" && lower(raw) != "rounded") {
                    reportError(i + 1, "UI edges must be round or square", raw); continue;
                }
                if (block != uiBlocks.end()) block->cornerRadius = lower(raw) == "square" ? 0 : 10;
                else if (button != uiButtons.end()) button->cornerRadius = lower(raw) == "square" ? 0 : 7;
                continue;
            }
            if (property == "color" && (block != uiBlocks.end() || button != uiButtons.end())) {
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(raw, red, green, blue)) reportError(i + 1, "invalid UI color", raw);
                else if (block != uiBlocks.end()) block->color = raw;
                else button->color = raw;
                continue;
            }
            if (property == "opacity") {
                double number = 0;
                if (!parseNumber(raw, number) || number < 0 || number > 1) {
                    reportError(i + 1, "opacity must be between 0 and 1", raw); continue;
                }
                if (block != uiBlocks.end()) block->opacity = number;
                else if (sprite != uiSprites.end()) sprite->opacity = number;
                else if (button != uiButtons.end()) button->opacity = number;
                else if (text != uiTexts.end()) text->opacity = number;
                continue;
            }
            if (property == "size" && text != uiTexts.end()) {
                double number = 0;
                if (!parseUiMeasurement(raw, 2, number) || number <= 0) {
                    reportError(i + 1, "text size must be positive and may use px or s", raw); continue;
                }
                text->size = number;
                continue;
            }
            if (text != uiTexts.end() && property == "bold") { text->bold = lower(raw) == "true" || raw == "1"; continue; }
            if (button != uiButtons.end() && property == "font") {
                const std::string value = lower(raw);
                if (value == "sans" || value == "serif" || value == "mono" || value == "monospace") button->font = value == "monospace" ? "mono" : value;
                else reportError(i + 1, "button font must be sans, serif, or mono", raw);
                continue;
            }
            if (button != uiButtons.end() && property == "text_color") {
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(raw, red, green, blue)) reportError(i + 1, "invalid button text color", raw);
                else button->textColor = raw;
                continue;
            }
            if (button != uiButtons.end() && property == "text_size") {
                double number = 0;
                const bool screenUnit = raw.size() > 1 &&
                    (lower(raw.substr(raw.size() - 2)) == "px" ||
                     lower(raw.substr(raw.size() - 1)) == "s");
                if (screenUnit && parseUiMeasurement(raw, 2, number) && number > 0) {
                    const double targetPixels = number * std::min(trgScreenWidth, trgScreenHeight) / 100.0;
                    const double buttonPixels = std::max(1.0, std::min(
                        button->width * trgScreenWidth / 100.0,
                        button->height * trgScreenHeight / 100.0));
                    button->textSize = targetPixels / buttonPixels;
                } else if (!screenUnit && parseNumber(raw, number) && number > 0 && number <= 1) {
                    button->textSize = number;
                } else reportError(i + 1, "button text_size needs a 0..1 scale, px, or s measurement", raw);
                continue;
            }
            if (button != uiButtons.end() && property == "bold") { button->textBold = lower(raw) == "true" || raw == "1"; continue; }
            if (property == "x" || property == "y" || property == "w" || property == "h" || property == "radius") {
                double number = 0;
                const bool relative = raw.size() > 1 && (raw[0] == '+' || raw[0] == '-');
                if (!(property == "x" ? parseUiMeasurement(raw, 0, number) :
                      property == "y" ? parseUiMeasurement(raw, 1, number) :
                      parseUiMeasurement(raw, property == "w" ? 0 : 1, number))) {
                    reportError(i + 1, "UI position and size need a number, px, or s measurement", raw); continue;
                }
                if (block != uiBlocks.end()) {
                    if (property == "x") block->x = relative ? block->x + number : number;
                    else if (property == "y") block->y = relative ? block->y + number : number;
                    else if (property == "w") block->width = number;
                    else if (property == "h") block->height = number;
                    else block->cornerRadius = std::max(0.0, number);
                } else if (sprite != uiSprites.end()) {
                    if (property == "x") sprite->x = relative ? sprite->x + number : number;
                    else if (property == "y") sprite->y = relative ? sprite->y + number : number;
                    else if (property == "w") sprite->width = number;
                    else if (property == "h") sprite->height = number;
                } else if (button != uiButtons.end()) {
                    if (property == "x") button->x = relative ? button->x + number : number;
                    else if (property == "y") button->y = relative ? button->y + number : number;
                    else if (property == "w") button->width = number;
                    else if (property == "h") button->height = number;
                    else button->cornerRadius = std::max(0.0, number);
                } else if (text != uiTexts.end()) {
                    if (property == "x") text->x = relative ? text->x + number : number;
                    else if (property == "y") text->y = relative ? text->y + number : number;
                    else { reportError(i + 1, "text only supports x, y, size, and opacity", property); continue; }
                }
                refreshCollisionWatches(variables, types);
                continue;
            }
        }
        if (tokens.size() == 3 && std::any_of(uiButtons.begin(), uiButtons.end(),
                [&](const UiButton& button) { return button.name == tokens[0]; })) {
            auto button = std::find_if(uiButtons.begin(), uiButtons.end(),
                [&](const UiButton& item) { return item.name == tokens[0]; });
            std::string property = lower(tokens[1]);
            if (property == "background") property = "color";
            if (property == "font_color") property = "text_color";
            if (property == "font_size") property = "text_size";
            if (property == "rounding") property = "edges";
            if (property == "text_bold") property = "bold";
            const std::string raw = valueFor(tokens[2], variables);
            if (property == "color") {
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(raw, red, green, blue)) reportError(i + 1, "invalid UI button color", raw);
                else button->color = raw;
            }
            else if (property == "edges" || property == "shape") {
                if (lower(raw) != "square" && lower(raw) != "round" && lower(raw) != "rounded") {
                    reportError(i + 1, "UI edges must be round or square", raw); continue;
                }
                button->cornerRadius = lower(raw) == "square" ? 0 : 7;
            }
            else {
                double number = 0;
                const bool relative = raw.size() > 1 && (raw[0] == '+' || raw[0] == '-');
                if (!parseNumber(raw, number)) { reportError(i + 1, "UI button property needs a number or color", raw); continue; }
                if (property == "x") button->x = relative ? button->x + number : number;
                else if (property == "y") button->y = relative ? button->y + number : number;
                else if (property == "w") button->width = number;
                else if (property == "h") button->height = number;
                else if (property == "text_size" && number > 0 && number <= 1) button->textSize = number;
                else if (property == "radius") button->cornerRadius = std::max(0.0, number);
                else if (property == "opacity" && number >= 0 && number <= 1) button->opacity = number;
                else { reportError(i + 1, "unknown UI button property", property); continue; }
            }
            refreshCollisionWatches(variables, types);
            continue;
        }

        if ((cmd == "show" || cmd == "hide") && tokens.size() == 2) {
            const bool visible = cmd == "show";
            auto group = std::find_if(uiGroups.begin(), uiGroups.end(), [&](const UiGroup& item) { return item.name == tokens[1]; });
            if (group != uiGroups.end()) { group->visible = visible; continue; }
            bool found = false;
            for (UiBlock& item : uiBlocks) if (item.name == tokens[1]) { item.visible = visible; found = true; }
            for (UiSprite& item : uiSprites) if (item.name == tokens[1]) { item.visible = visible; found = true; }
            for (UiPixelBuffer& item : uiPixelBuffers) if (item.name == tokens[1]) { item.visible = visible; found = true; }
            for (UiButton& item : uiButtons) if (item.name == tokens[1]) { item.visible = visible; found = true; }
            for (UiText& item : uiTexts) if (item.name == tokens[1]) { item.visible = visible; found = true; }
            for (Ui3DObject& item : ui3DObjects) if (item.name == tokens[1]) { item.visible = visible; found = true; }
            if (!found) reportError(i + 1, "unknown UI group or object", tokens[1]);
            continue;
        }

        
        auto ufIt = userFunctions.find(cmd);
        if (ufIt == userFunctions.end() && !trgCallStack.empty()) {
            const std::string& callingFunction = trgCallStack.back().functionName;
            const std::size_t namespaceSeparator = callingFunction.find('.');
            if (namespaceSeparator != std::string::npos) {
                const std::string namespaceName = callingFunction.substr(0, namespaceSeparator);
                ufIt = userFunctions.find(namespaceName + "." + cmd);
            }
        }
        if (ufIt != userFunctions.end()) {
            const UserFunction uf = ufIt->second;
            if (!uf.modulePrefix.empty() && cmd.find('.') != std::string::npos) {
                const std::string callerNamespace = trgCallStack.empty()
                    ? std::string()
                    : trgCallStack.back().functionName.substr(0, trgCallStack.back().functionName.find('.'));
                const auto exports = trgModuleFunctionExports.find(uf.modulePrefix);
                const std::string memberName = cmd.substr(cmd.find('.') + 1);
                const bool isExported = exports != trgModuleFunctionExports.end() &&
                    exports->second.count(memberName) != 0;
                if (!isExported && callerNamespace != uf.modulePrefix) {
                    reportError(i + 1, "module member is private", cmd);
                    continue;
                }
            }
            if (trgCallStack.size() >= MaximumFunctionCallDepth) {
                reportError(i + 1, "maximum function call depth exceeded (limit 128)", uf.name);
                continue;
            }
            std::size_t resultArrow = tokens.size();
            for (std::size_t tokenIndex = 1; tokenIndex < tokens.size(); ++tokenIndex) {
                if (tokens[tokenIndex] == "->") { resultArrow = tokenIndex; break; }
            }
            const std::string resultName = resultArrow + 1 < tokens.size() ? tokens[resultArrow + 1] : "";
            if (resultArrow < tokens.size() &&
                (resultArrow + 2 != tokens.size() || !validName(resultName))) {
                reportError(i + 1, "function result syntax is FUNCTION ARGUMENTS -> RESULT_VARIABLE");
                continue;
            }

            // Functions see program-level values and explicit arguments. Locals
            // from a caller are hidden, while shadowed program-level values can
            // still be reached by globally-defined functions.
            Vars callerVariables = variables;
            Types callerTypes = types;
            Defaults localDefaults = defaults;
            const std::unordered_set<std::string>& declaredLocals = uf.declaredLocals;

            Vars lexicalVariables = callerVariables;
            Types lexicalTypes = callerTypes;
            for (auto scope = trgFunctionScopes.rbegin(); scope != trgFunctionScopes.rend(); ++scope) {
                for (const std::string& localName : scope->localNames) {
                    const auto outerValue = scope->outerValues.find(localName);
                    if (outerValue != scope->outerValues.end()) lexicalVariables[localName] = outerValue->second;
                    else lexicalVariables.erase(localName);
                    const auto outerType = scope->outerTypes.find(localName);
                    if (outerType != scope->outerTypes.end()) lexicalTypes[localName] = outerType->second;
                    else lexicalTypes.erase(localName);
                }
            }
            if (uf.closure) {
                for (const auto& item : uf.closure->values) lexicalVariables[item.first] = item.second;
                for (const auto& item : uf.closure->types) lexicalTypes[item.first] = item.second;
            }

            TrgFunctionScopeFrame functionScope;
            functionScope.localNames = declaredLocals;
            for (const std::string& localName : declaredLocals) {
                const auto outerValue = lexicalVariables.find(localName);
                if (outerValue != lexicalVariables.end()) functionScope.outerValues[localName] = outerValue->second;
                const auto outerType = lexicalTypes.find(localName);
                if (outerType != lexicalTypes.end()) functionScope.outerTypes[localName] = outerType->second;
                lexicalVariables.erase(localName);
                lexicalTypes.erase(localName);
            }

            Vars localVariables = std::move(lexicalVariables);
            Types localTypes = std::move(lexicalTypes);
            for (std::size_t p = 0; p < uf.params.size() && p + 1 < resultArrow; ++p) {
                const std::string& argument = tokens[p + 1];
                const std::string& parameter = uf.params[p];
                if (callerVariables.count(argument)) {
                    localVariables[parameter] = callerVariables.at(argument);
                    const auto argumentType = callerTypes.find(argument);
                    if (argumentType != callerTypes.end()) localTypes[parameter] = argumentType->second;
                    else if (isNumericValue(localVariables[parameter])) localTypes[parameter] = "num";
                    else if (std::holds_alternative<bool>(localVariables[parameter].value)) localTypes[parameter] = "toggle";
                    else if (std::holds_alternative<std::vector<double>>(localVariables[parameter].value)) localTypes[parameter] = "num_array";
                    else if (std::holds_alternative<VariableList>(localVariables[parameter].value)) localTypes[parameter] = "list";
                    else if (std::holds_alternative<std::shared_ptr<DictionaryData>>(localVariables[parameter].value)) localTypes[parameter] = "dictionary";
                    else if (std::holds_alternative<std::shared_ptr<QueueData>>(localVariables[parameter].value)) localTypes[parameter] = "queue";
                    else localTypes[parameter] = "word";
                } else {
                    const std::string raw = valueFor(argument, callerVariables);
                    double numeric = 0;
                    if (lower(raw) == "true" || lower(raw) == "false") {
                        localVariables[parameter] = lower(raw) == "true";
                        localTypes[parameter] = "toggle";
                    } else if (parseNumber(raw, numeric)) {
                        localVariables[parameter] = numeric;
                        localTypes[parameter] = "num";
                    } else {
                        localVariables[parameter] = raw;
                        localTypes[parameter] = "word";
                    }
                }
            }

            Flow inner;
            const std::size_t callSiteLine = i + 1 +
                (trgCallStack.empty() ? 0 : trgCallStack.back().definitionLine);
            {
                TrgFunctionScopeGuard scopeGuard(std::move(functionScope));
                TrgCallStackGuard callFrame({uf.name, callSiteLine, uf.sourceLine});
                executeBlock(uf.body, 0, uf.body.size(), localVariables, localTypes, localDefaults,
                             inner, manualMode, uiMode, uf.blockIndex.get());

                auto propagateOuterValue = [&](const std::string& name,
                                               const VariableValue& value,
                                               const std::string* valueType) {
                    if (uf.closure && uf.closure->values.count(name)) {
                        uf.closure->values[name] = value;
                        if (valueType) uf.closure->types[name] = *valueType;
                        else uf.closure->types.erase(name);
                        return;
                    }
                    for (std::size_t scopeIndex = trgFunctionScopes.size(); scopeIndex > 1; --scopeIndex) {
                        TrgFunctionScopeFrame& parentScope = trgFunctionScopes[scopeIndex - 2];
                        if (!parentScope.localNames.count(name)) continue;
                        const auto hiddenValue = parentScope.outerValues.find(name);
                        if (hiddenValue != parentScope.outerValues.end()) {
                            hiddenValue->second = value;
                            if (valueType) parentScope.outerTypes[name] = *valueType;
                            else parentScope.outerTypes.erase(name);
                        }
                        return;
                    }
                    variables[name] = value;
                    if (valueType) types[name] = *valueType;
                    else types.erase(name);
                };

                const TrgFunctionScopeFrame& activeScope = trgFunctionScopes.back();
                for (const auto& item : localVariables) {
                    if (activeScope.localNames.count(item.first)) continue;
                    const auto valueType = localTypes.find(item.first);
                    propagateOuterValue(item.first, item.second,
                        valueType == localTypes.end() ? nullptr : &valueType->second);
                }
                for (const auto& item : activeScope.outerValues) {
                    const auto valueType = activeScope.outerTypes.find(item.first);
                    propagateOuterValue(item.first, item.second,
                        valueType == activeScope.outerTypes.end() ? nullptr : &valueType->second);
                }
            }

            if (inner.stopped) { flow.stopped = true; return; }
            if (inner.returned && !resultName.empty()) {
                if (!variables.count(resultName) && !trgFunctionScopes.empty() &&
                    !trgFunctionScopes.back().outerValues.count(resultName)) {
                    trgFunctionScopes.back().localNames.insert(resultName);
                }
                variables[resultName] = inner.returnValue;
                if (isNumericValue(inner.returnValue)) types[resultName] = "num";
                else if (std::holds_alternative<bool>(inner.returnValue.value)) types[resultName] = "toggle";
                else if (std::holds_alternative<std::vector<double>>(inner.returnValue.value)) types[resultName] = "num_array";
                else if (std::holds_alternative<std::vector<std::string>>(inner.returnValue.value) ||
                         std::holds_alternative<VariableList>(inner.returnValue.value)) types[resultName] = "list";
                else if (std::holds_alternative<std::shared_ptr<DictionaryData>>(inner.returnValue.value)) types[resultName] = "dictionary";
                else if (std::holds_alternative<std::shared_ptr<QueueData>>(inner.returnValue.value)) types[resultName] = "queue";
                else types[resultName] = "word";
            }
            continue;
        }
        if (cmd == "function") {
            if (tokens.size() != 4 || !validName(tokens[1]) || tokens[2] != "=") {
                reportError(i + 1, "use function ALIAS = FUNCTION_NAME");
                continue;
            }
            const std::string originalName = lower(valueFor(tokens[3], variables));
            const auto original = userFunctions.find(originalName);
            if (original == userFunctions.end()) {
                reportError(i + 1, "function source was not found", originalName);
                continue;
            }
            UserFunction alias = original->second;
            alias.name = tokens[1];
            if (!alias.closure) {
                alias.closure = std::make_shared<TrgFunctionClosure>();
                alias.closure->values = variables;
                alias.closure->types = types;
            }
            const std::string aliasName = lower(tokens[1]);
            userFunctions[aliasName] = std::move(alias);
            variables[tokens[1]] = aliasName;
            types[tokens[1]] = "function";
            continue;
        }

        if (cmd == "lambda") {
            if (tokens.size() < 3 || !validName(tokens[1])) {
                reportError(i + 1, "use lambda NAME PARAMETER... (");
                continue;
            }
            const std::string functionName = lower(tokens[1]);
            if (userFunctions.count(functionName)) {
                reportError(i + 1, "function name already exists", tokens[1]);
                continue;
            }
            std::size_t open = 0, close = 0;
            if (!findBlock(program, i, end, open, close, blockIndex)) {
                reportError(i + 1, "lambda needs a code block");
                continue;
            }
            const std::size_t headerSpace = line.find_first_of(" \t");
            if (headerSpace == std::string::npos) {
                reportError(i + 1, "lambda needs a name and parameter list");
                i = close;
                continue;
            }
            std::vector<std::string> lambdaProgram;
            lambdaProgram.reserve(close - open + 1);
            lambdaProgram.push_back("define" + line.substr(headerSpace));
            for (std::size_t bodyLine = open + 1; bodyLine < close; ++bodyLine)
                lambdaProgram.push_back(program[bodyLine]);
            lambdaProgram.push_back(")");
            registerFunctions(lambdaProgram, false);
            const auto created = userFunctions.find(functionName);
            if (created == userFunctions.end()) {
                reportError(i + 1, "could not register lambda", tokens[1]);
                i = close;
                continue;
            }
            UserFunction callable = created->second;
            callable.name = tokens[1];
            callable.closure = std::make_shared<TrgFunctionClosure>();
            callable.closure->values = variables;
            callable.closure->types = types;
            userFunctions[functionName] = std::move(callable);
            variables[tokens[1]] = functionName;
            types[tokens[1]] = "function";
            i = close;
            continue;
        }

        if (cmd == "define") {
            std::size_t open = 0, close = 0;
            if (!findBlock(program, i, end, open, close, blockIndex)) {
                reportError(i + 1, "function definition needs a code block");
                continue;
            }
            i = close;
            continue;
        }

        
        if (cmd == "format") {
            if (tokens.size() != 3 || !validName(tokens[2])) {
                reportError(i + 1, "use format TEMPLATE RESULT");
                continue;
            }
            variables[tokens[2]] = valueFor(tokens[1], variables);
            types[tokens[2]] = "word";
            continue;
        }
        if (cmd == "format_number") {
            if ((tokens.size() != 4 && tokens.size() != 5) || !validName(tokens[3])) {
                reportError(i + 1, "use format_number VALUE DECIMAL_PLACES RESULT [LOCALE]");
                continue;
            }
            double number = 0, places = 0;
            if (!parseNumber(valueFor(tokens[1], variables), number) ||
                !parseNumber(valueFor(tokens[2], variables), places) ||
                places < 0 || places > 12 || std::floor(places) != places) {
                reportError(i + 1, "format_number needs a number and 0-12 decimal places");
                continue;
            }
            const std::string locale = tokens.size() == 5 ? lower(valueFor(tokens[4], variables)) : "en-us";
            char decimalSeparator = '.';
            std::string groupingSeparator = ",";
            std::size_t groupingSize = 3;
            if (locale == "de" || locale == "de-de" || locale == "es" || locale == "es-es" ||
                locale == "it-it" || locale == "pt-br") {
                decimalSeparator = ',';
                groupingSeparator = ".";
            } else if (locale == "fr" || locale == "fr-fr") {
                decimalSeparator = ',';
                groupingSeparator = " ";
            } else if (locale == "en-in") {
                groupingSize = 2;
            } else if (locale != "en" && locale != "en-us" && locale != "en-gb") {
                reportError(i + 1, "unsupported locale; use en-US, en-GB, en-IN, de-DE, fr-FR, es-ES, it-IT, or pt-BR");
                continue;
            }
            std::ostringstream formatted;
            formatted << std::fixed << std::setprecision(static_cast<int>(places)) << std::fabs(number);
            std::string rendered = formatted.str();
            const std::size_t point = rendered.find('.');
            std::string integerPart = rendered.substr(0, point);
            std::string decimalPart = point == std::string::npos ? "" : rendered.substr(point + 1);
            if (locale == "en-in" && integerPart.size() > 3) {
                std::vector<std::string> groups;
                std::size_t end = integerPart.size();
                std::size_t groupSize = 3;
                while (end > groupSize) {
                    groups.push_back(integerPart.substr(end - groupSize, groupSize));
                    end -= groupSize;
                    groupSize = 2;
                }
                groups.push_back(integerPart.substr(0, end));
                std::reverse(groups.begin(), groups.end());
                integerPart.clear();
                for (std::size_t group = 0; group < groups.size(); ++group) {
                    if (group) integerPart += groupingSeparator;
                    integerPart += groups[group];
                }
            } else {
                for (std::size_t position = integerPart.size(); position > groupingSize; position -= groupingSize)
                    integerPart.insert(position - groupingSize, groupingSeparator);
            }
            if (number < 0) integerPart.insert(integerPart.begin(), '-');
            if (!decimalPart.empty()) rendered = integerPart + decimalSeparator + decimalPart;
            else rendered = integerPart;
            variables[tokens[3]] = std::move(rendered);
            types[tokens[3]] = "word";
            continue;
        }

        if (cmd == "say") {
            std::string message;
            std::string item;
            bool quoted = false;
            char quote = '\0';
            bool escaped = false;

            auto flushSayItem = [&]() {
                if (!item.empty()) {
                    message += valueFor(item, variables);
                    item.clear();
                }
            };

            // A standalone arithmetic expression after say is evaluated first,
            // so '/' is division rather than a text separator.
            std::size_t argumentStart = 0;
            while (argumentStart < line.size() &&
                   !std::isspace(static_cast<unsigned char>(line[argumentStart]))) ++argumentStart;
            while (argumentStart < line.size() &&
                   std::isspace(static_cast<unsigned char>(line[argumentStart]))) ++argumentStart;
            const std::string sayArguments = trim(line.substr(argumentStart));
            if (sayArguments.find(',') == std::string::npos &&
                sayArguments.find('"') == std::string::npos &&
                sayArguments.find('\'') == std::string::npos) {
                double result = 0;
                if (evaluateExpression(sayArguments, variables, result)) {
                    appendOutput(numberString(result) + "\r\n");
                    continue;
                }
            }

            // Commas insert spaces, periods insert line breaks, and adjacent
            // values concatenate. Punctuation inside quotes stays literal.
            std::size_t position = argumentStart;
            for (; position < line.size(); ++position) {
                const char ch = line[position];
                if (quoted) {
                    if (escaped) {
                        item += ch;
                        escaped = false;
                    } else if (ch == '\\') {
                        escaped = true;
                    } else if (ch == quote) {
                        quoted = false;
                    } else {
                        item += ch;
                    }
                    continue;
                }

                if (ch == '"' || ch == '\'') {
                    quoted = true;
                    quote = ch;
                } else if (ch == ',') {
                    flushSayItem();
                    message += ' ';
                } else if (ch == '.') {
                    flushSayItem();
                    message += "\r\n";
                } else if (std::isspace(static_cast<unsigned char>(ch))) {
                    flushSayItem();
                } else {
                    item += ch;
                }
            }
            if (escaped) item += '\\';
            flushSayItem();
            appendOutput(message + "\r\n");
            continue;
        }
        if (cmd == "wait") {
            if (tokens.size() != 2) { reportError(i + 1, "use wait 10s or wait 100ms"); continue; }
            std::string duration = lower(valueFor(tokens[1], variables));
            std::chrono::milliseconds delay(0);
            try {
                if (duration.size() > 2 && duration.substr(duration.size() - 2) == "ms") {
                    double value = 0;
                    if (!parseNumber(duration.substr(0, duration.size() - 2), value) || value < 0) throw std::invalid_argument("duration");
                    delay = std::chrono::milliseconds(static_cast<long long>(value));
                } else {
                    if (!duration.empty() && duration.back() == 's') duration.pop_back();
                    double value = 0;
                    if (!parseNumber(duration, value) || value < 0) throw std::invalid_argument("duration");
                    delay = std::chrono::milliseconds(static_cast<long long>(value * 1000));
                }
            } catch (...) { reportError(i + 1, "wait duration must look like 100ms or 10s", tokens[1]); continue; }
#ifdef __ANDROID__
            const auto until = std::chrono::steady_clock::now() + delay;
            while (!androidStopRequested.load() && std::chrono::steady_clock::now() < until)
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
#else
            std::this_thread::sleep_for(delay);
#endif
            continue;
        }
        if (cmd == "play") {
            if (tokens.size() < 2) { reportError(i + 1, "use play FILE"); continue; }
            std::string fileName = valueFor(tokens[1], variables);
            bool pathValid = false;
            const std::filesystem::path mediaPath = projectFilePath(fileName, pathValid);
            if (!pathValid || !std::filesystem::is_regular_file(mediaPath)) {
                reportError(i + 1, "media file not found inside project folder", fileName); continue;
            }
            std::string ext = lower(mediaPath.extension().u8string());
            if (ext == ".m4a" || ext == ".mp3" || ext == ".wav" || ext == ".ogg" || ext == ".aac") {
#ifdef _WIN32
                std::wstring wpath = mediaPath.wstring();
                if (!PlaySoundW(wpath.c_str(), nullptr, SND_FILENAME | SND_ASYNC)) {
                    reportError(i + 1, "could not play sound", fileName);
                }
#else
                reportError(i + 1, "play sound is Windows-only", fileName);
#endif
            } else if (ext == ".mp4" || ext == ".webm" || ext == ".avi" || ext == ".mov") {
#ifdef _WIN32
                ShellExecuteW(mainWindow, L"open", mediaPath.wstring().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
                reportError(i + 1, "play video is Windows-only", fileName);
#endif
            } else {
                reportError(i + 1, "unknown media type", ext);
            }
            continue;
        }
        if (cmd == "scroll") {
            if (tokens.size() != 3) { reportError(i + 1, "use scroll X Y"); continue; }
            double vx = 0, vy = 0;
            if (!evaluateExpression(valueFor(tokens[1], variables), variables, vx) ||
                !evaluateExpression(valueFor(tokens[2], variables), variables, vy)) {
                reportError(i + 1, "scroll needs numeric X Y"); continue;
            }
            viewportX = vx;
            viewportY = vy;
            continue;
        }
        if (cmd == "powershell") {
            if (!powershellEnabled) { reportError(i + 1, "PowerShell commands need add (powershell)"); continue; }
#ifdef _WIN32
            if (tokens.size() < 3) { reportError(i + 1, "use powershell version|date|uptime|os|computer|memory|drives|network|processes|services RESULT, powershell process|service NAME RESULT, or powershell exists|list PATH RESULT"); continue; }
            const std::string action = lower(tokens[1]);
            const bool pathAction = action == "exists" || action == "list";
            const bool namedAction = action == "process" || action == "service";
            const std::size_t resultIndex = (pathAction || namedAction) ? 3 : 2;
            if (((pathAction || namedAction) && tokens.size() != 4) || (!(pathAction || namedAction) && tokens.size() != 3) || !validName(tokens[resultIndex])) {
                reportError(i + 1, pathAction ? "use powershell exists|list PROJECT_RELATIVE_PATH RESULT" :
                    (namedAction ? "use powershell process|service NAME RESULT" :
                    "use powershell version|date|uptime|os|computer|memory|drives|network|processes|services RESULT"));
                continue;
            }
            if (action != "version" && action != "date" && action != "uptime" && action != "os" &&
                action != "computer" && action != "memory" && action != "drives" && action != "network" &&
                action != "processes" && action != "process" && action != "services" && action != "service" &&
                action != "exists" && action != "list") {
                reportError(i + 1, "unsupported PowerShell operation; only bounded read-only system queries are available", action);
                continue;
            }
            std::string argument;
            if (pathAction) {
                std::filesystem::path safePath;
                std::string pathError;
                if (!psResolveProjectPath(valueFor(tokens[2], variables), safePath, pathError)) { reportError(i + 1, pathError); continue; }
                argument = safePath.u8string();
            } else if (namedAction) {
                argument = valueFor(tokens[2], variables);
                if (argument.empty() || argument.size() > 128 ||
                    !std::all_of(argument.begin(), argument.end(), [](unsigned char ch) {
                        return std::isalnum(ch) || ch == '_' || ch == '-' || ch == '.';
                    })) {
                    reportError(i + 1, "PowerShell process/service names may contain only letters, numbers, dot, underscore and hyphen (1-128 characters)");
                    continue;
                }
            }
            TrgProcessResult result = runPowerShellReadOnly(action, argument);
            if (!result.error.empty()) { reportError(i + 1, "PowerShell could not run: " + result.error); continue; }
            if (result.exitCode != 0) {
                const std::string detail = trim(result.output);
                reportError(i + 1, "PowerShell query failed (exit code " + std::to_string(result.exitCode) + ")" + (detail.empty() ? std::string() : ": " + detail));
                continue;
            }
            if (action == "exists") {
                const std::string answer = lower(trim(result.output));
                if (answer != "true" && answer != "false") { reportError(i + 1, "PowerShell returned an invalid path-exists result"); continue; }
                variables[tokens[resultIndex]] = answer == "true";
                types[tokens[resultIndex]] = "toggle";
            } else {
                variables[tokens[resultIndex]] = trim(result.output);
                types[tokens[resultIndex]] = "word";
            }
#else
            reportError(i + 1, "the PowerShell library is available only in the Windows runtime");
#endif
            continue;
        }

        if (cmd == "system") {
            if (!systemEnabled) { reportError(i + 1, "system commands need add (system)"); continue; }
            if (tokens.size() != 3 || !validName(tokens[2])) { reportError(i + 1, "use system os|info|cwd|home|temp|user|arch RESULT"); continue; }
            const std::string action = lower(tokens[1]);
            std::string value;
            if (action == "os" || action == "info") {
#if defined(_WIN32)
                value = "Windows";
#elif defined(__ANDROID__)
                value = "Android";
#elif defined(__linux__)
                value = "Linux";
#elif defined(__APPLE__)
                value = "macOS";
#else
                value = "Unknown";
#endif
                if (action == "info") {
#if defined(_WIN32)
                    value += " desktop";
#elif defined(__ANDROID__)
                    value += " mobile";
#elif defined(__linux__)
                    value += " desktop";
#endif
                }
            } else if (action == "cwd") {
                std::error_code ec;
                const auto path = std::filesystem::current_path(ec);
                if (ec) { reportError(i + 1, "could not read current directory: " + ec.message()); continue; }
                value = path.u8string();
            } else if (action == "home" || action == "user") {
#ifdef _WIN32
                const char* envName = action == "home" ? "USERPROFILE" : "USERNAME";
#else
                const char* envName = action == "home" ? "HOME" : "USER";
#endif
                const char* envValue = std::getenv(envName);
                value = envValue ? envValue : "";
                if (value.empty()) { reportError(i + 1, "the requested system value is unavailable"); continue; }
            } else if (action == "temp") {
                std::error_code ec;
                const auto path = std::filesystem::temp_directory_path(ec);
                if (ec) { reportError(i + 1, "could not read temporary directory: " + ec.message()); continue; }
                value = path.u8string();
            } else if (action == "arch") {
#if defined(_M_X64) || defined(__x86_64__)
                value = "x86_64";
#elif defined(_M_IX86) || defined(__i386__)
                value = "x86";
#elif defined(_M_ARM64) || defined(__aarch64__)
                value = "arm64";
#elif defined(_M_ARM) || defined(__arm__)
                value = "arm";
#else
                value = "unknown";
#endif
            } else { reportError(i + 1, "unknown system operation", action); continue; }
            variables[tokens[2]] = value;
            types[tokens[2]] = "word";
            continue;
        }

        if (cmd == "http_get") {
            if (!networkEnabled) { reportError(i + 1, "http_get needs add (network)"); continue; }
            if (tokens.size() != 3 || !validName(tokens[2])) { reportError(i + 1, "use http_get URL RESULT"); continue; }
            std::string url = valueFor(tokens[1], variables);
            std::string error;
            std::string response = httpGet(url, error);
            if (!error.empty()) { reportError(i + 1, error, url); continue; }
            variables[tokens[2]] = response;
            types[tokens[2]] = "word";
            continue;
        }
        if (cmd == "http_post") {
            if (!networkEnabled) { reportError(i + 1, "http_post needs add (network)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[3])) { reportError(i + 1, "use http_post URL BODY RESULT"); continue; }
            std::string url = valueFor(tokens[1], variables);
            std::string body = valueFor(tokens[2], variables);
            std::string error;
            std::string response = httpPost(url, body, error);
            if (!error.empty()) { reportError(i + 1, error, url); continue; }
            variables[tokens[3]] = response;
            types[tokens[3]] = "word";
            continue;
        }

        if (cmd == "http_get_async" || cmd == "http_post_async") {
            if (!networkEnabled) { reportError(i + 1, "asynchronous HTTP needs add (network)"); continue; }
            const bool isPost = cmd == "http_post_async";
            const std::size_t expectedTokens = isPost ? 4 : 3;
            const std::size_t resultIndex = isPost ? 3 : 2;
            if (tokens.size() != expectedTokens || !validName(tokens[resultIndex])) {
                reportError(i + 1, isPost
                    ? "use http_post_async URL BODY REQUEST_ID"
                    : "use http_get_async URL REQUEST_ID");
                continue;
            }
            const std::string url = valueFor(tokens[1], variables);
            const std::string body = isPost ? valueFor(tokens[2], variables) : std::string();
            std::string error;
            const std::string requestId = queueAsyncHttpRequest(isPost ? "POST" : "GET", url, body, error);
            if (!error.empty()) { reportError(i + 1, error, url); continue; }
            variables[tokens[resultIndex]] = requestId;
            types[tokens[resultIndex]] = "word";
            continue;
        }

        if (cmd == "http_result") {
            if (!networkEnabled) { reportError(i + 1, "http_result needs add (network)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[2]) || !validName(tokens[3])) {
                reportError(i + 1, "use http_result REQUEST_ID RESPONSE STATUS");
                continue;
            }
            AsyncHttpResult request;
            const std::string requestId = valueFor(tokens[1], variables);
            if (!readAsyncHttpResult(requestId, request)) {
                variables[tokens[2]] = "unknown HTTP request";
                variables[tokens[3]] = "unknown";
            } else if (!request.complete) {
                variables[tokens[3]] = "pending";
            } else if (!request.error.empty()) {
                variables[tokens[2]] = request.error;
                variables[tokens[3]] = "error";
            } else {
                variables[tokens[2]] = request.response;
                variables[tokens[3]] = "complete";
            }
            types[tokens[2]] = "word";
            types[tokens[3]] = "word";
            continue;
        }

        if (cmd == "http_forget") {
            if (!networkEnabled) { reportError(i + 1, "http_forget needs add (network)"); continue; }
            if (tokens.size() != 2) { reportError(i + 1, "use http_forget REQUEST_ID"); continue; }
            forgetAsyncHttpResult(valueFor(tokens[1], variables));
            continue;
        }
        if (cmd == "particle") {
            // particle NAME X Y COLOR SPEED LIFE SIZE
            if (tokens.size() < 7) { reportError(i + 1, "use particle NAME X Y COLOR SPEED LIFE SIZE"); continue; }
            Particle p;
            p.name = tokens[1];
            if (!evaluateExpression(valueFor(tokens[2], variables), variables, p.x)) p.x = 0;
            if (!evaluateExpression(valueFor(tokens[3], variables), variables, p.y)) p.y = 0;
            p.color = valueFor(tokens[4], variables);
            if (!evaluateExpression(valueFor(tokens[5], variables), variables, p.vx)) p.vx = 0;
            p.vy = p.vx;
            if (!evaluateExpression(valueFor(tokens[6], variables), variables, p.maxLife)) p.maxLife = 1;
            p.life = p.maxLife;
            p.startTime = std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count();
            p.size = 4;
            if (tokens.size() >= 8) {
                if (!evaluateExpression(valueFor(tokens[7], variables), variables, p.size)) p.size = 4;
            }
            particles.push_back(p);
            continue;
        }
        if (cmd == "ads" || cmd == "purchase") {
#ifndef __ANDROID__
            reportError(i + 1, "ads and in-app purchases require the Android runtime");
#else
            const bool adsCommand = cmd == "ads";
            if ((adsCommand && !adsEnabled) || (!adsCommand && !purchasesEnabled)) {
                reportError(i + 1, adsCommand ? "enable ads with add (ads)" : "enable purchases with add (purchase)");
                continue;
            }
            if (tokens.size() < 2) {
                reportError(i + 1, adsCommand
                    ? "use ads initialize|provider|banner|hide|interstitial|rewarded"
                    : "use purchase initialize|details|buy|restore|token|state|acknowledge|consume");
                continue;
            }
            auto encodeMonetization = [](const std::string& value) {
                static const char hex[] = "0123456789ABCDEF";
                std::string encoded;
                for (unsigned char ch : value) {
                    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                        (ch >= '0' && ch <= '9') || ch == '-' || ch == '_' || ch == '.' || ch == '~')
                        encoded.push_back(static_cast<char>(ch));
                    else { encoded.push_back('%'); encoded.push_back(hex[ch >> 4]); encoded.push_back(hex[ch & 15]); }
                }
                return encoded;
            };
            const std::string action = lower(tokens[1]);
            std::string nativeAction, first, second, resultVariable;
            bool returnsVariable = false;
            if (adsCommand) {
                if (action == "initialize" && tokens.size() == 2) nativeAction = "ads_init";
                else if (action == "provider" && tokens.size() == 3) { nativeAction = "ads_provider"; first = valueFor(tokens[2], variables); }
                else if (action == "banner" && tokens.size() == 3) { nativeAction = "ads_banner"; first = valueFor(tokens[2], variables); }
                else if (action == "hide" && tokens.size() == 2) nativeAction = "ads_hide";
                else if (action == "privacy" && tokens.size() == 2) nativeAction = "ads_privacy";
                else if ((action == "interstitial" || action == "rewarded") && tokens.size() == 4 && validName(tokens[3])) {
                    nativeAction = action == "interstitial" ? "ads_interstitial" : "ads_rewarded";
                    first = valueFor(tokens[2], variables);
                    resultVariable = tokens[3];
                    returnsVariable = true;
                } else {
                    reportError(i + 1, "ads syntax: ads initialize | ads provider NAME | ads banner UNIT_ID | ads hide | ads privacy | ads interstitial UNIT_ID RESULT | ads rewarded UNIT_ID RESULT");
                    continue;
                }
            } else {
                if (action == "initialize" && tokens.size() == 2) nativeAction = "purchase_init";
                else if ((action == "details" || action == "buy") && tokens.size() == 5 && validName(tokens[4])) {
                    nativeAction = action == "details" ? "purchase_details" : "purchase_buy";
                    first = valueFor(tokens[2], variables);
                    second = lower(valueFor(tokens[3], variables));
                    resultVariable = tokens[4];
                    returnsVariable = true;
                } else if (action == "restore" && tokens.size() == 3 && validName(tokens[2])) {
                    nativeAction = "purchase_restore";
                    resultVariable = tokens[2];
                    returnsVariable = true;
                } else if ((action == "token" || action == "state" || action == "acknowledge" || action == "ack" ||
                            action == "consume") && tokens.size() == 4 && validName(tokens[3])) {
                    nativeAction = action == "token" ? "purchase_token" :
                        action == "state" ? "purchase_state" :
                        (action == "acknowledge" || action == "ack") ? "purchase_ack" : "purchase_consume";
                    first = valueFor(tokens[2], variables);
                    resultVariable = tokens[3];
                    returnsVariable = true;
                } else {
                    reportError(i + 1, "purchase syntax: purchase initialize | purchase details|buy PRODUCT_ID inapp|subs RESULT | purchase restore RESULT | purchase token|state|acknowledge|consume PRODUCT_ID RESULT");
                    continue;
                }
            }
            const std::string query = "monetize|" + encodeMonetization(nativeAction) + "|" +
                encodeMonetization(first) + "|" + encodeMonetization(second);
            const std::string result = trgAndroidQuery(query);
            if (returnsVariable) {
                variables[resultVariable] = result;
                types[resultVariable] = "word";
            }
            if (nativeAction != "purchase_token") appendOutput(result + "\r\n");
#endif
            continue;
        }
        if (cmd.rfind("android_", 0) == 0) {
#ifndef __ANDROID__
            reportError(i + 1, "Android commands require the Android runtime");
#else
            if (!androidEnabled) { reportError(i + 1, "enable Android commands with add (android)"); continue; }
            auto encodeAndroid = [](const std::string& value) {
                static const char hex[] = "0123456789ABCDEF";
                std::string encoded;
                for (unsigned char ch : value) {
                    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                        (ch >= '0' && ch <= '9') || ch == '-' || ch == '_' || ch == '.' || ch == '~')
                        encoded.push_back(static_cast<char>(ch));
                    else { encoded.push_back('%'); encoded.push_back(hex[ch >> 4]); encoded.push_back(hex[ch & 15]); }
                }
                return encoded;
            };
            auto androidAction = [&](const std::string& operation, const std::string& first = std::string(),
                                     const std::string& secondArg = std::string()) {
                trgStudioActionAndroid("android:" + operation + "|" + encodeAndroid(first) + "|" + encodeAndroid(secondArg));
            };
            auto androidQuery = [&](const std::string& query) { return trgAndroidQuery(query); };
            if (cmd == "android_open") {
                if (tokens.size() != 2) reportError(i + 1, "use android_open PACKAGE_NAME");
                else androidAction("open", valueFor(tokens[1], variables));
            } else if (cmd == "android_apps") {
                if (tokens.size() != 1) reportError(i + 1, "use android_apps");
                else { const std::string result = androidQuery("apps"); appendOutput(result.empty() ? "No launchable apps were returned.\r\n" : result + "\r\n"); }
            } else if (cmd == "android_installed") {
                if (tokens.size() != 3 || !validName(tokens[2])) reportError(i + 1, "use android_installed PACKAGE RESULT");
                else { const bool installed = androidQuery("installed|" + encodeAndroid(valueFor(tokens[1], variables))) == "true"; variables[tokens[2]] = installed; types[tokens[2]] = "toggle"; }
            } else if (cmd == "android_notification" || cmd == "android_popup") {
                if (tokens.size() != 3) reportError(i + 1, "use android_notification TITLE MESSAGE (or android_popup TITLE MESSAGE)");
                else androidAction(cmd == "android_notification" ? "notification" : "popup", valueFor(tokens[1], variables), valueFor(tokens[2], variables));
            } else if (cmd == "android_text") {
                if (tokens.size() != 2) reportError(i + 1, "use android_text MESSAGE");
                else androidAction("text", valueFor(tokens[1], variables));
            } else if (cmd == "android_install") {
                if (tokens.size() != 1) reportError(i + 1, "use android_install");
                else androidAction("install");
            } else if (cmd == "android_uninstall" || cmd == "android_settings" || cmd == "android_manage" || cmd == "android_terminate") {
                if (tokens.size() != 2) reportError(i + 1, "use " + cmd + " PACKAGE_NAME");
                else androidAction(cmd == "android_uninstall" ? "uninstall" : cmd == "android_terminate" ? "terminate" : cmd == "android_settings" ? "settings" : "manage", valueFor(tokens[1], variables));
            } else if (cmd == "android_monitor") {
                if (tokens.size() != 1) reportError(i + 1, "use android_monitor");
                else androidAction("usage_access");
            } else if (cmd == "android_foreground" || cmd == "android_events" || cmd == "android_device" || cmd == "android_battery" || cmd == "android_accessibility_status") {
                if (tokens.size() != 2 || !validName(tokens[1])) reportError(i + 1, cmd + " RESULT_VARIABLE");
                else {
                    const std::string query = cmd == "android_foreground" ? "foreground" :
                        cmd == "android_events" ? "events" : cmd == "android_device" ? "device" :
                        cmd == "android_battery" ? "battery" : "accessibility_status";
                    const std::string result = androidQuery(query);
                    if (cmd == "android_battery") { double battery = 0; variables[tokens[1]] = parseNumber(result, battery) ? battery : -1.0; types[tokens[1]] = "num"; }
                    else { variables[tokens[1]] = result; types[tokens[1]] = "word"; }
                    if (cmd == "android_events") appendOutput(result + "\r\n");
                }
            } else if (cmd == "android_tap") {
                if (tokens.size() != 3) reportError(i + 1, "use android_tap X Y (requires the user-enabled TRG Accessibility Service)");
                else androidAction("tap", valueFor(tokens[1], variables) + "," + valueFor(tokens[2], variables));
            } else if (cmd == "android_swipe") {
                if (tokens.size() != 6) reportError(i + 1, "use android_swipe X1 Y1 X2 Y2 DURATION_MS");
                else androidAction("swipe", valueFor(tokens[1], variables) + "," + valueFor(tokens[2], variables) + "," + valueFor(tokens[3], variables) + "," + valueFor(tokens[4], variables), valueFor(tokens[5], variables));
            } else if (cmd == "android_accessibility") {
                if (tokens.size() < 2) reportError(i + 1, "use android_accessibility settings|back|home|notifications|quick_settings|click TEXT|set_text TEXT");
                else {
                    const std::string operation = lower(tokens[1]);
                    if (operation == "settings") androidAction("accessibility_settings");
                    else if (operation == "back" || operation == "home" || operation == "notifications" || operation == "quick_settings") androidAction("global_action", operation);
                    else if ((operation == "click" || operation == "set_text") && tokens.size() == 3) androidAction("accessibility_" + operation, valueFor(tokens[2], variables));
                    else reportError(i + 1, "invalid android_accessibility operation or arguments");
                }
            } else if (cmd == "android_close") {
                if (tokens.size() != 1) reportError(i + 1, "use android_close");
                else androidAction("close");
            } else reportError(i + 1, "unknown Android command", cmd);
#endif
            continue;
        }
        if (cmd == "studio") {
#ifdef __ANDROID__
            if (tokens.size() != 2) {
                reportError(i + 1, "use studio ACTION");
            } else {
                trgStudioActionAndroid(tokens[1]);
            }
#else
#ifdef _WIN32
            if (tokens.size() == 2 && lower(tokens[1]) == "code" && desktopVisualEditorActive) {
                returnFromDesktopVisualEditor();
            } else {
                reportError(i + 1, "desktop studio supports studio code while a built-in visual editor is open");
            }
#else
            reportError(i + 1, "studio actions are only available in TRG Studio");
#endif
#endif
            continue;
        }
        if (cmd == "ask") {
            // The final token is always the destination variable. Every token
            // between "ask" and that final token belongs to the prompt, including
            // punctuation such as "/" (for example: ask variable / variable1 test).
            if (tokens.size() < 3 || !validName(tokens.back())) {
                reportError(i + 1, "use ask PROMPT_WORDS... DESTINATION_VARIABLE");
                continue;
            }
            const std::size_t targetIndex = tokens.size() - 1;
            std::string prompt;
            for (std::size_t a = 1; a < targetIndex; ++a) {
                if (a > 1) prompt += ' ';
                prompt += valueFor(tokens[a], variables);
            }
            std::string answer;
            if (!askForInput(prompt, answer)) {
                reportError(i + 1, "input was cancelled");
                // Do not retry failed input inside a loop: that can spin forever
                // when the standalone terminal has no active input control.
                flow.stopped = true;
                return;
            }
            const std::string target = tokens[targetIndex];
            if (!types.count(target)) types[target] = "word";
            if (types[target] == "num") {
                double numeric = 0;
                if (!parseNumber(answer, numeric)) { reportError(i + 1, "input must be a number", answer); continue; }
                variables[target] = numeric;
            } else if (types[target] == "toggle") {
                const std::string toggleValue = lower(answer);
                if (toggleValue != "true" && toggleValue != "false") { reportError(i + 1, "input must be true or false", answer); continue; }
                variables[target] = toggleValue == "true";
            } else variables[target] = answer;
            continue;
        }

        
        
        
        if (cmd == "add" && tokens.size() >= 2) {
            const std::string second = lower(tokens[1]);

            
            if (second == "global" || second == "(global)") {
                std::size_t open = 0, close = 0;
                if (!findBlock(program, i, end, open, close, blockIndex)) {
                    reportError(i + 1, "add global needs a ( ... ) block");
                    continue;
                }
                Flow inner;
                executeBlock(program, open + 1, close, variables, types, defaults, inner, manualMode, uiMode, blockIndex);
                if (inner.stopped) { flow.stopped = true; return; }
                if (inner.returned) { flow.returned = true; flow.returnValue = inner.returnValue; return; }
                i = close;
                continue;
            }

            
            if (second == "connect" || second == "(connect)") {
                std::string target;
                if (second == "(connect)") {
                    if (tokens.size() >= 3) target = tokens[2];
                } else {
                    target = parenContent(line);
                }
                if (target.empty() && tokens.size() >= 3) target = tokens[2];
                if (target.size() >= 2 && target.front() == '(' && target.back() == ')')
                    target = target.substr(1, target.size() - 2);
                if (target.empty()) { reportError(i + 1, "use connect (file.trg)"); continue; }
                bool pathValid = false;
                const std::filesystem::path connectedPath = projectExistingFile(target, pathValid);
                if (!pathValid) { reportError(i + 1, "connected file must stay inside the TRG project folder", target); continue; }
                if (executedFileKeys.count(lower(canonicalProjectPath(connectedPath).u8string()))) continue;
                static thread_local unsigned connectDepth = 0;
                if (connectDepth >= 16) { reportError(i + 1, "connect depth exceeded", target); continue; }
                std::ifstream connectedFile(connectedPath, std::ios::binary);
                if (!connectedFile) { reportError(i + 1, "could not open connected file", target); continue; }
                const std::vector<std::string> connectedProgram = readProgram(connectedFile);
                executedFileKeys.insert(lower(canonicalProjectPath(connectedPath).u8string()));
                LibraryState connectedLibraries;
                scanLibraries(connectedProgram, connectedLibraries);
                filesEnabled = filesEnabled || connectedLibraries.files;
                jsonEnabled = jsonEnabled || connectedLibraries.json;
                databaseEnabled = databaseEnabled || connectedLibraries.database;
                webEnabled = webEnabled || connectedLibraries.web;
                collisionEnabled = collisionEnabled || connectedLibraries.collision;
                physicsEnabled = physicsEnabled || connectedLibraries.physics;
                aiEnabled = aiEnabled || connectedLibraries.ai;
                audioEnabled = audioEnabled || connectedLibraries.audio;
                dataEnabled = dataEnabled || connectedLibraries.data;
                gitEnabled = gitEnabled || connectedLibraries.git;
                batchEnabled = batchEnabled || connectedLibraries.batch;
                mathEnabled = mathEnabled || connectedLibraries.math;
            binaryEnabled = binaryEnabled || connectedLibraries.binary;
            regexEnabled = regexEnabled || connectedLibraries.regex;
            compressionEnabled = compressionEnabled || connectedLibraries.compression;
                powershellEnabled = powershellEnabled || connectedLibraries.powershell;
                systemEnabled = systemEnabled || connectedLibraries.system;
                linuxEnabled = linuxEnabled || connectedLibraries.linuxPlatform;
                raspberryEnabled = raspberryEnabled || connectedLibraries.raspberry;
                accessibilityEnabled = accessibilityEnabled || connectedLibraries.accessibility;
                timeEnabled = timeEnabled || connectedLibraries.time;
                convertEnabled = convertEnabled || connectedLibraries.convert;
                statsEnabled = statsEnabled || connectedLibraries.stats;
                unitsEnabled = unitsEnabled || connectedLibraries.units;
                if (connectedLibraries.controls) initializeControls(variables, types);
                registerFunctions(connectedProgram, false);
                ++connectDepth;
                Flow inner;
                executeBlock(connectedProgram, 0, connectedProgram.size(), variables, types, defaults, inner,
                             manualMode || connectedLibraries.manual, uiMode || connectedLibraries.ui);
                --connectDepth;
                if (inner.stopped) { flow.stopped = true; return; }
                if (inner.returned) { flow.returned = true; flow.returnValue = inner.returnValue; return; }
                continue;
            }

            
            if (tokens.size() == 2 && tokens[1].size() >= 6 &&
                tokens[1].front() == '(' && tokens[1].back() == ')') {
                const std::string moduleName = tokens[1].substr(1, tokens[1].size() - 2);
                const std::string moduleLower = lower(moduleName);
                if (moduleLower.size() >= 4 && moduleLower.compare(moduleLower.size() - 4, 4, ".trg") == 0) {
                    static thread_local unsigned includeDepth = 0;
                    if (includeDepth >= 16) { reportError(i + 1, "module include depth exceeded", tokens[1]); continue; }
                    bool pathValid = false;
                    const std::filesystem::path modulePath = projectExistingFile(moduleName, pathValid);
                    if (!pathValid) { reportError(i + 1, "module must be inside the TRG project folder", moduleName); continue; }
                    std::ifstream module(modulePath, std::ios::binary);
                    if (!module) { reportError(i + 1, "could not open TRG module", moduleName); continue; }
                    const std::vector<std::string> moduleProgram = readProgram(module);
                    LibraryState moduleLibraries;
                    scanLibraries(moduleProgram, moduleLibraries);
                    filesEnabled = filesEnabled || moduleLibraries.files;
                    jsonEnabled = jsonEnabled || moduleLibraries.json;
                    databaseEnabled = databaseEnabled || moduleLibraries.database;
                    webEnabled = webEnabled || moduleLibraries.web;
                    collisionEnabled = collisionEnabled || moduleLibraries.collision;
                    physicsEnabled = physicsEnabled || moduleLibraries.physics;
                    aiEnabled = aiEnabled || moduleLibraries.ai;
                    dataEnabled = dataEnabled || moduleLibraries.data;
                    gitEnabled = gitEnabled || moduleLibraries.git;
                    batchEnabled = batchEnabled || moduleLibraries.batch;
                    mathEnabled = mathEnabled || moduleLibraries.math;
                    binaryEnabled = binaryEnabled || moduleLibraries.binary;
                    regexEnabled = regexEnabled || moduleLibraries.regex;
                    compressionEnabled = compressionEnabled || moduleLibraries.compression;
                    powershellEnabled = powershellEnabled || moduleLibraries.powershell;
                    systemEnabled = systemEnabled || moduleLibraries.system;
                    linuxEnabled = linuxEnabled || moduleLibraries.linuxPlatform;
                    raspberryEnabled = raspberryEnabled || moduleLibraries.raspberry;
                    accessibilityEnabled = accessibilityEnabled || moduleLibraries.accessibility;
                    timeEnabled = timeEnabled || moduleLibraries.time;
                    convertEnabled = convertEnabled || moduleLibraries.convert;
                    statsEnabled = statsEnabled || moduleLibraries.stats;
                    unitsEnabled = unitsEnabled || moduleLibraries.units;
                    if (moduleLibraries.controls) initializeControls(variables, types);
                    registerFunctions(moduleProgram, false);
                    ++includeDepth;
                    Flow moduleFlow;
                    executeBlock(moduleProgram, 0, moduleProgram.size(), variables, types, defaults, moduleFlow,
                                 manualMode || moduleLibraries.manual, uiMode || moduleLibraries.ui);
                    --includeDepth;
                    if (moduleFlow.stopped) { flow.stopped = true; return; }
                if (moduleFlow.returned) { flow.returned = true; flow.returnValue = moduleFlow.returnValue; return; }
                    continue;
                }
            }

            
            if (tokens.size() == 2 && tokens[1].size() >= 3 &&
                tokens[1].front() == '(' && tokens[1].back() == ')') {
                const std::string library = lower(tokens[1]);
                if (library == "(files)") { filesEnabled = true; appendOutput("TRG files library enabled.\r\n"); continue; }
                if (library == "(json)") { jsonEnabled = true; appendOutput("TRG JSON library enabled.\r\n"); continue; }
                if (library == "(database)" || library == "(db)") { databaseEnabled = true; appendOutput("TRG Database library enabled.\r\n"); continue; }
                if (library == "(crypto)") { cryptoEnabled = true; appendOutput("TRG Crypto library enabled.\r\n"); continue; }
                if (library == "(logging)" || library == "(log)") { loggingEnabled = true; appendOutput("TRG Logging library enabled.\r\n"); continue; }
                if (library == "(profiler)" || library == "(profile)") { profilerEnabled = true; appendOutput("TRG Profiler library enabled.\r\n"); continue; }
                if (library == "(web)") { webEnabled = true; appendOutput("TRG WebAssembly commands enabled.\r\n"); continue; }
                if (library == "(collision)") { collisionEnabled = true; appendOutput("TRG collision helpers enabled.\r\n"); continue; }
                if (library == "(physics)") { physicsEnabled = true; appendOutput("TRG physics library enabled.\r\n"); continue; }
                if (library == "(3d)") { threeDEnabled = true; appendOutput("TRG 3D library enabled.\r\n"); continue; }
                if (library == "(manual)") { manualMode = true; continue; }
                if (library == "(ui)" || library == "(animation)") { uiMode = true; continue; }
                if (library == "(controls)") { initializeControls(variables, types); continue; }
                if (library == "(network)") { networkEnabled = true; appendOutput("TRG network library enabled.\r\n"); continue; }
                if (library == "(ai)") { aiEnabled = true; appendOutput("TRG AI library enabled.\r\n"); continue; }
                if (library == "(data)" || library == "(datascience)" || library == "(data_science)") { dataEnabled = true; appendOutput("TRG Data Science library enabled.\r\n"); continue; }
                if (library == "(git)" || library == "(github)") { gitEnabled = true; appendOutput("TRG Git and GitHub library enabled.\r\n"); continue; }
                if (library == "(batch)" || library == "(process)" || library == "(build)") { batchEnabled = true; appendOutput("TRG Batch and process library enabled.\r\n"); continue; }
                if (library == "(math)") { mathEnabled = true; appendOutput("TRG math library enabled.\r\n"); continue; }
                if (library == "(binary)") { binaryEnabled = true; appendOutput("TRG binary library enabled.\r\n"); continue; }
                if (library == "(regex)") { regexEnabled = true; appendOutput("TRG regex library enabled.\r\n"); continue; }
                if (library == "(compression)") { compressionEnabled = true; appendOutput("TRG compression library enabled.\r\n"); continue; }
                if (library == "(powershell)") { powershellEnabled = true; appendOutput("TRG PowerShell library enabled.\r\n"); continue; }
                if (library == "(system)") { systemEnabled = true; appendOutput("TRG system library enabled.\r\n"); continue; }
                if (library == "(linux)") { linuxEnabled = true; appendOutput("TRG Linux library enabled.\r\n"); continue; }
                if (library == "(raspberry)") { raspberryEnabled = true; appendOutput("TRG Raspberry library enabled.\r\n"); continue; }
                if (library == "(accessibility)") { accessibilityEnabled = true; appendOutput("TRG accessibility library enabled.\r\n"); continue; }
                if (library == "(time)") { timeEnabled = true; appendOutput("TRG time library enabled.\r\n"); continue; }
                if (library == "(convert)") { convertEnabled = true; appendOutput("TRG convert library enabled.\r\n"); continue; }
                if (library == "(stats)") { statsEnabled = true; appendOutput("TRG stats library enabled.\r\n"); continue; }
                if (library == "(units)") { unitsEnabled = true; appendOutput("TRG units library enabled.\r\n"); continue; }
                if (library == "(style)") { styleEnabled = true; appendOutput("TRG style library enabled.\r\n"); continue; }
                if (library == "(art)") { artEnabled = true; appendOutput("TRG art library enabled.\r\n"); continue; }
#ifdef __ANDROID__
                if (library == "(ads)") { androidEnabled = adsEnabled = true; appendOutput("TRG ads library enabled.\r\n"); continue; }
                if (library == "(purchase)") { androidEnabled = purchasesEnabled = true; appendOutput("TRG Play Billing library enabled.\r\n"); continue; }
                if (library == "(monetization)") { androidEnabled = adsEnabled = purchasesEnabled = true; appendOutput("TRG monetization libraries enabled.\r\n"); continue; }
                if (library == "(android)") { androidEnabled = true; appendOutput("TRG Android library enabled.\r\n"); continue; }
#else
                if (library == "(ads)" || library == "(purchase)" || library == "(monetization)") { reportError(i + 1, "ads and in-app purchases are only available in the Android runtime"); continue; }
                if (library == "(android)") { reportError(i + 1, "the Android library is only available in the Android runtime"); continue; }
#endif
                if (library == "(all)") {
                    filesEnabled = jsonEnabled = databaseEnabled = webEnabled = collisionEnabled = physicsEnabled = networkEnabled = aiEnabled = dataEnabled = mathEnabled = true;
                    cryptoEnabled = loggingEnabled = profilerEnabled = true;
                    binaryEnabled = regexEnabled = compressionEnabled = true;
                    powershellEnabled = raspberryEnabled = accessibilityEnabled = true;
                    systemEnabled = true;
                    linuxEnabled = true;
                    statsEnabled = unitsEnabled = true;
                    dataEnabled = true;
                    gitEnabled = batchEnabled = true;
                    styleEnabled = true;
                    artEnabled = true;
#ifdef __ANDROID__
                    androidEnabled = adsEnabled = purchasesEnabled = true;
#endif
                    initializeControls(variables, types);
                    manualMode = true;
                    uiMode = true;
                    appendOutput("All built-in TRG libraries enabled.\r\n");
                    continue;
                }
                reportError(i + 1, "unknown library", tokens[1]);
                continue;
            }

            
            if (!line.empty() && (line.back() == '(' || line.back() == '{')) {
                if (line.back() == '(') {
                    std::size_t open = 0, close = 0;
                    if (findBlock(program, i, end, open, close, blockIndex)) i = close;
                }
                reportError(i + 1, "libraries apply to the whole file; use add (json) without a block");
                continue;
            }
        }

        
        if (cmd == "import") {
            if (tokens.size() != 4 || lower(tokens[2]) != "as" || !validName(tokens[3])) {
                reportError(i + 1, "use import \"file.trg\" as MODULE_ALIAS");
                continue;
            }
            const std::string alias = lower(tokens[3]);
            if (variables.count(tokens[3]) || trgModuleFunctionExports.count(alias)) {
                reportError(i + 1, "module alias is already in use", alias);
                continue;
            }
            bool pathValid = false;
            const std::filesystem::path modulePath = projectExistingFile(valueFor(tokens[1], variables), pathValid);
            if (!pathValid) {
                reportError(i + 1, "module path must exist inside the TRG project folder", tokens[1]);
                continue;
            }
            const std::string moduleKey = lower(canonicalProjectPath(modulePath).u8string());
            if (activeModulePaths.count(moduleKey)) {
                reportError(i + 1, "cyclic module import detected", modulePath.u8string());
                continue;
            }
            std::ifstream moduleFile(modulePath, std::ios::binary);
            if (!moduleFile) {
                reportError(i + 1, "could not open module", modulePath.u8string());
                continue;
            }
            const std::vector<std::string> rawModuleProgram = readProgram(moduleFile);
            std::vector<std::string> moduleProgram, ignoredGlobals, ignoredConnects;
            stripProjectDirectives(rawModuleProgram, moduleProgram, ignoredGlobals, ignoredConnects, false);

            auto savedFunctions = std::move(userFunctions);
            userFunctions.clear();
            TrgModuleExportState moduleExports;
            TrgModuleExportState* previousExportState = activeModuleExportState;
            activeModuleExportState = &moduleExports;
            activeModulePaths.insert(moduleKey);
            Vars moduleVariables;
            Types moduleTypes;
            Defaults moduleDefaults;
            Flow moduleFlow;
            const std::size_t errorsBeforeModule = errorCount;
            LibraryState moduleLibraries;
            scanLibraries(moduleProgram, moduleLibraries);

            filesEnabled = filesEnabled || moduleLibraries.files;
            jsonEnabled = jsonEnabled || moduleLibraries.json;
            databaseEnabled = databaseEnabled || moduleLibraries.database;
            webEnabled = webEnabled || moduleLibraries.web;
            collisionEnabled = collisionEnabled || moduleLibraries.collision;
            networkEnabled = networkEnabled || moduleLibraries.network;
            aiEnabled = aiEnabled || moduleLibraries.ai;
            dataEnabled = dataEnabled || moduleLibraries.data;
            mathEnabled = mathEnabled || moduleLibraries.math;
            binaryEnabled = binaryEnabled || moduleLibraries.binary;
            regexEnabled = regexEnabled || moduleLibraries.regex;
            compressionEnabled = compressionEnabled || moduleLibraries.compression;
            powershellEnabled = powershellEnabled || moduleLibraries.powershell;
            raspberryEnabled = raspberryEnabled || moduleLibraries.raspberry;
            accessibilityEnabled = accessibilityEnabled || moduleLibraries.accessibility;
            timeEnabled = timeEnabled || moduleLibraries.time;
            convertEnabled = convertEnabled || moduleLibraries.convert;
            statsEnabled = statsEnabled || moduleLibraries.stats;
            unitsEnabled = unitsEnabled || moduleLibraries.units;
            styleEnabled = styleEnabled || moduleLibraries.style;
            artEnabled = artEnabled || moduleLibraries.art;
            physicsEnabled = physicsEnabled || moduleLibraries.physics;
            threeDEnabled = threeDEnabled || moduleLibraries.threeD;

            bool moduleThrew = false;
            std::string moduleException;
            try {
                registerFunctions(moduleProgram, false);
                executeBlock(moduleProgram, 0, moduleProgram.size(), moduleVariables, moduleTypes,
                             moduleDefaults, moduleFlow, moduleLibraries.manual, moduleLibraries.ui);
            } catch (const std::exception& error) {
                moduleThrew = true;
                moduleException = error.what();
            }

            auto moduleFunctions = std::move(userFunctions);
            userFunctions = std::move(savedFunctions);
            activeModuleExportState = previousExportState;
            activeModulePaths.erase(moduleKey);

            if (moduleThrew) {
                reportError(i + 1, "module initialization failed: " + moduleException, alias);
                continue;
            }
            if (errorCount != errorsBeforeModule) {
                reportError(i + 1, "module initialization reported errors", alias);
                continue;
            }

            auto moduleClosure = std::make_shared<TrgFunctionClosure>();
            moduleClosure->values = moduleVariables;
            moduleClosure->types = moduleTypes;
            auto exportedDictionary = std::make_shared<DictionaryData>();
            for (const std::string& valueName : moduleExports.values) {
                const auto value = moduleVariables.find(valueName);
                if (value == moduleVariables.end()) {
                    reportError(i + 1, "exported module variable was not defined", valueName);
                    continue;
                }
                exportedDictionary->values[valueName] = value->second;
            }

            std::unordered_set<std::string> exportedFunctions;
            for (const std::string& functionName : moduleExports.functions) {
                const auto found = moduleFunctions.find(functionName);
                if (found == moduleFunctions.end()) {
                    reportError(i + 1, "exported module function was not defined", functionName);
                    continue;
                }
                exportedFunctions.insert(functionName);
            }

            for (auto& entry : moduleFunctions) {
                if (entry.first.find('.') != std::string::npos) continue;
                UserFunction function = entry.second;
                function.modulePrefix = alias;
                function.name = alias + "." + entry.first;
                if (!function.closure) function.closure = moduleClosure;
                else {
                    for (const auto& value : moduleVariables) function.closure->values[value.first] = value.second;
                    for (const auto& type : moduleTypes) function.closure->types[type.first] = type.second;
                }
                userFunctions[alias + "." + entry.first] = std::move(function);
            }

            trgModuleFunctionExports[alias] = std::move(exportedFunctions);
            variables[tokens[3]] = exportedDictionary;
            types[tokens[3]] = "dictionary";
            appendOutput("Imported module " + alias + " from " + modulePath.filename().u8string() +
                         " with " + std::to_string(moduleExports.values.size() +
                         moduleExports.functions.size()) + " exported member(s).\r\n");
            continue;
        }

        if (cmd == "run") {
            std::string target = parenContent(line);
            if (target.empty() && tokens.size() >= 2) {
                target = tokens[1];
                if (target.size() >= 2 && target.front() == '(' && target.back() == ')')
                    target = target.substr(1, target.size() - 2);
            }
            if (target.empty()) { reportError(i + 1, "use run (file.trg)"); continue; }
            bool pathValid = false;
            const std::filesystem::path runPath = projectExistingFile(target, pathValid);
            if (!pathValid) { reportError(i + 1, "run target must stay inside the TRG project folder", target); continue; }
            const std::string runKey = lower(canonicalProjectPath(runPath).u8string());
            
            
            
            if (activeRunFiles.count(runKey)) continue;
            static thread_local unsigned runDepth = 0;
            if (runDepth >= 16) { reportError(i + 1, "run depth exceeded", target); continue; }
            std::ifstream runFile(runPath, std::ios::binary);
            if (!runFile) { reportError(i + 1, "could not open file to run", target); continue; }
            const std::vector<std::string> source = readProgram(runFile);
            std::vector<std::string> runProgram;
            if (executedFileKeys.count(runKey)) {
                
                
                std::vector<std::string> kept, globals, connects;
                std::unordered_set<std::string> seen;
                stripProjectDirectives(source, kept, globals, connects, true, &seen);
                runProgram = std::move(kept);
            } else {
                runProgram = mergePrograms(source, runPath, false, true, currentSourcePath);
            }
            LibraryState runLibraries;
            scanLibraries(runProgram, runLibraries);
            filesEnabled = filesEnabled || runLibraries.files;
            jsonEnabled = jsonEnabled || runLibraries.json;
            databaseEnabled = databaseEnabled || runLibraries.database;
            webEnabled = webEnabled || runLibraries.web;
            collisionEnabled = collisionEnabled || runLibraries.collision;
            if (runLibraries.controls) initializeControls(variables, types);
            registerFunctions(runProgram, false);
            ++runDepth;
            activeRunFiles.insert(runKey);
            Flow inner;
            executeBlock(runProgram, 0, runProgram.size(), variables, types, defaults, inner,
                         manualMode || runLibraries.manual, uiMode || runLibraries.ui);
            activeRunFiles.erase(runKey);
            --runDepth;
            if (inner.stopped) { flow.stopped = true; return; }
                if (inner.returned) { flow.returned = true; flow.returnValue = inner.returnValue; return; }
            continue;
        }

        
        if (cmd == "database" || cmd == "db" || cmd == "table" || cmd == "record" ||
            cmd == "row" || cmd == "query" || cmd == "sql" || cmd == "store" || cmd == "change" || cmd == "index" ||
            (cmd == "find" && tokens.size() >= 3 && lower(tokens[2]) == "where" &&
             trgDatabaseTables.find(valueFor(tokens[1], variables)) != trgDatabaseTables.end()) ||
            (cmd == "remove" && tokens.size() >= 3 && lower(tokens[2]) == "where" &&
             trgDatabaseTables.find(valueFor(tokens[1], variables)) != trgDatabaseTables.end()) ||
            (cmd == "sort" && tokens.size() >= 4 && lower(tokens[2]) == "by" &&
             trgDatabaseTables.find(valueFor(tokens[1], variables)) != trgDatabaseTables.end()) ||
            (cmd == "count" && tokens.size() == 4 && lower(tokens[2]) == "into" &&
             trgDatabaseTables.find(valueFor(tokens[1], variables)) != trgDatabaseTables.end())) {
            if (!databaseEnabled) { reportError(i + 1, "database commands need add (database)"); continue; }
            const std::string action = tokens.size() > 1 ? lower(tokens[1]) : "";
            std::string dbError;
            if (cmd == "database" || cmd == "db") {
                if (action == "begin" && tokens.size() == 2) {
                    if (trgDatabasePath.empty()) { reportError(i + 1, "open a database before starting a transaction"); continue; }
                    if (trgDatabaseTransactionActive) { reportError(i + 1, "a database transaction is already active"); continue; }
                    trgDatabaseTransactionSnapshot = trgDatabaseTables;
                    trgDatabaseTransactionPathSnapshot = trgDatabasePath;
                    trgDatabaseTransactionActive = true;
                    appendOutput("Database transaction started.\r\n");
                } else if (action == "commit" && tokens.size() == 2) {
                    if (!trgDatabaseTransactionActive) { reportError(i + 1, "there is no active database transaction"); continue; }
                    trgDatabaseTransactionActive = false;
                    if (!saveTrgDatabase(dbError)) {
                        trgDatabaseTransactionActive = true;
                        reportError(i + 1, dbError);
                        continue;
                    }
                    trgDatabaseTransactionSnapshot.clear();
                    trgDatabaseTransactionPathSnapshot.clear();
                    appendOutput("Database transaction committed.\r\n");
                } else if (action == "rollback" && tokens.size() == 2) {
                    if (!trgDatabaseTransactionActive) { reportError(i + 1, "there is no active database transaction"); continue; }
                    trgDatabaseTables = std::move(trgDatabaseTransactionSnapshot);
                    trgDatabasePath = trgDatabaseTransactionPathSnapshot;
                    trgDatabaseTransactionSnapshot.clear();
                    trgDatabaseTransactionPathSnapshot.clear();
                    trgDatabaseTransactionActive = false;
                    appendOutput("Database transaction rolled back.\r\n");
                } else if (action == "open" && tokens.size() == 3) {
                    if (trgDatabaseTransactionActive) { reportError(i + 1, "commit or roll back before opening another database"); continue; }
                    bool validPath = false;
                    const auto path = projectFilePath(valueFor(tokens[2], variables), validPath);
                    if (!validPath) { reportError(i + 1, "database path must stay inside the TRG project folder", tokens[2]); continue; }
                    if (std::filesystem::exists(path)) {
                        if (!loadTrgDatabase(path, dbError)) { reportError(i + 1, dbError, tokens[2]); continue; }
                    } else {
                        trgDatabaseTables.clear(); trgDatabasePath = path;
                        if (!saveTrgDatabase(dbError)) { reportError(i + 1, dbError, tokens[2]); continue; }
                    }
                    appendOutput("Database opened: " + path.filename().u8string() + "\r\n");
                } else if (action != "open" && action != "save" && action != "close" && action != "tables" && action != "begin" && action != "commit" && action != "rollback" && tokens.size() == 2) {
                    if (trgDatabaseTransactionActive) { reportError(i + 1, "commit or roll back before opening another database"); continue; }
                    bool validPath = false;
                    const auto path = projectFilePath(valueFor(tokens[1], variables), validPath);
                    if (!validPath) { reportError(i + 1, "database path must stay inside the TRG project folder", tokens[1]); continue; }
                    if (std::filesystem::exists(path)) {
                        if (!loadTrgDatabase(path, dbError)) { reportError(i + 1, dbError, tokens[1]); continue; }
                    } else {
                        trgDatabaseTables.clear(); trgDatabasePath = path;
                        if (!saveTrgDatabase(dbError)) { reportError(i + 1, dbError, tokens[1]); continue; }
                    }
                    appendOutput("Database opened: " + path.filename().u8string() + "\r\n");
                } else if (action == "save" && tokens.size() == 2) {
                    if (trgDatabaseTransactionActive) appendOutput("Transaction active; changes will be saved on commit.\r\n");
                    else if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                    else appendOutput("Database saved.\r\n");
                } else if (action == "close" && tokens.size() == 2) {
                    if (trgDatabaseTransactionActive) { reportError(i + 1, "commit or roll back before closing the database"); continue; }
                    trgDatabaseTables.clear(); trgDatabasePath.clear(); appendOutput("Database closed.\r\n");
                } else if (action == "tables" && tokens.size() == 2) {
                    std::vector<std::string> names;
                    for (const auto& item : trgDatabaseTables) names.push_back(item.first);
                    std::sort(names.begin(), names.end());
                    for (const auto& name : names) appendOutput(name + "\r\n");
                    variables["database_table_count"] = static_cast<double>(names.size()); types["database_table_count"] = "num";
                } else reportError(i + 1, "use database open FILE, database save, database close, database tables, database begin, database commit, or database rollback");
                continue;
            }
            if (trgDatabasePath.empty()) { reportError(i + 1, "open a database first with database FILE"); continue; }
            if (cmd == "store" || cmd == "row" || cmd == "record" || cmd == "change" || cmd == "remove" || cmd == "sort" ||
                (cmd == "table" && (action == "create" || action == "delete"))) {
                trgDatabaseIndexes.clear();
            }
            if (cmd == "index") {
                if (tokens.size() != 4 || (action != "create" && action != "drop")) {
                    reportError(i + 1, "use index create TABLE FIELD or index drop TABLE FIELD"); continue;
                }
                const std::string tableName = valueFor(tokens[2], variables);
                const std::string fieldName = valueFor(tokens[3], variables);
                const auto table = trgDatabaseTables.find(tableName);
                if (table == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tableName); continue; }
                const std::size_t column = databaseColumnIndex(table->second, fieldName);
                if (column >= table->second.columns.size()) { reportError(i + 1, "unknown field", fieldName); continue; }
                const std::string key = tableName + "\x1f" + fieldName;
                if (action == "drop") {
                    if (!trgDatabaseIndexes.erase(key)) appendOutput("Index did not exist.\r\n");
                    else appendOutput("Index dropped.\r\n");
                } else {
                    auto& index = trgDatabaseIndexes[key];
                    index.clear();
                    for (std::size_t row = 0; row < table->second.rows.size(); ++row) {
                        if (column < table->second.rows[row].size())
                            index[table->second.rows[row][column]].push_back(row);
                    }
                    appendOutput("Index created for " + tableName + "." + fieldName + ".\r\n");
                }
                continue;
            }
            auto databaseMatches = [&](const TrgDatabaseTable& table, std::size_t rowIndex,
                                       const std::string& field, const std::string& op,
                                       const std::string& wanted) {
                const std::size_t col = databaseColumnIndex(table, field);
                if (col >= table.columns.size() || rowIndex >= table.rows.size() ||
                    (op != "=" && op != "!=" && op != ">" && op != "<" && op != ">=" && op != "<=")) return false;
                const std::string actual = table.rows[rowIndex][col]; double a = 0, b = 0;
                const bool numeric = parseNumber(actual, a) && parseNumber(wanted, b);
                return op == "=" ? actual == wanted : op == "!=" ? actual != wanted :
                    op == ">" ? (numeric ? a > b : actual > wanted) : op == "<" ? (numeric ? a < b : actual < wanted) :
                    op == ">=" ? (numeric ? a >= b : actual >= wanted) : (numeric ? a <= b : actual <= wanted);
            };
            if (cmd == "table") {
                if (action == "create" && tokens.size() >= 4) {
                    const std::string name = valueFor(tokens[2], variables);
                    if (!validName(name) || trgDatabaseTables.count(name)) { reportError(i + 1, "table name is invalid or already exists", name); continue; }
                    TrgDatabaseTable table; bool valid = true;
                    for (std::size_t n = 3; n < tokens.size(); ++n) {
                        const std::string column = valueFor(tokens[n], variables);
                        if (!validName(column) || std::find(table.columns.begin(), table.columns.end(), column) != table.columns.end()) { valid = false; break; }
                        table.columns.push_back(column);
                        table.columnTypes.push_back("word");
                    }
                    if (!valid) { reportError(i + 1, "table columns must be unique valid names"); continue; }
                    trgDatabaseTables.emplace(name, std::move(table));
                    if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                    else appendOutput("Created table " + name + ".\r\n");
                } else if (tokens.size() >= 3 && validName(valueFor(tokens[1], variables))) {
                    const std::string name = valueFor(tokens[1], variables);
                    if (trgDatabaseTables.count(name)) { reportError(i + 1, "table already exists", name); continue; }
                    TrgDatabaseTable table; bool valid = true;
                    for (std::size_t n = 2; n < tokens.size(); ++n) {
                        const std::string spec = valueFor(tokens[n], variables);
                        const std::size_t colon = spec.find(':');
                        const std::string column = colon == std::string::npos ? spec : spec.substr(0, colon);
                        const std::string type = colon == std::string::npos ? "word" : lower(spec.substr(colon + 1));
                        if (!validName(column) ||
                            (type != "word" && type != "num" && type != "toggle" && type != "color") ||
                            std::find(table.columns.begin(), table.columns.end(), column) != table.columns.end()) {
                            valid = false; break;
                        }
                        table.columns.push_back(column);
                        table.columnTypes.push_back(type);
                    }
                    if (!valid || table.columns.empty()) {
                        reportError(i + 1, "use table NAME field:word field:num field:toggle field:color"); continue;
                    }
                    trgDatabaseTables.emplace(name, std::move(table));
                    if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                    else appendOutput("Created table " + name + ".\r\n");
                } else if (action == "delete" && tokens.size() == 3) {
                    if (!trgDatabaseTables.erase(valueFor(tokens[2], variables))) reportError(i + 1, "unknown table", tokens[2]);
                    else if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                } else if (action == "count" && tokens.size() == 4 && validName(tokens[3])) {
                    const auto found = trgDatabaseTables.find(valueFor(tokens[2], variables));
                    if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[2]); continue; }
                    variables[tokens[3]] = static_cast<double>(found->second.rows.size()); types[tokens[3]] = "num";
                } else reportError(i + 1, "use table create NAME COLUMN... | table delete NAME | table count NAME RESULT");
                continue;
            }
            if (cmd == "store") {
                if (tokens.size() < 4 || (tokens.size() - 2) % 2 != 0) {
                    reportError(i + 1, "use store TABLE field value [field value ...]"); continue;
                }
                const auto found = trgDatabaseTables.find(valueFor(tokens[1], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[1]); continue; }
                std::vector<std::string> row(found->second.columns.size());
                bool valid = true;
                for (std::size_t n = 2; n + 1 < tokens.size(); n += 2) {
                    const std::size_t col = databaseColumnIndex(found->second, valueFor(tokens[n], variables));
                    if (col >= found->second.columns.size()) { reportError(i + 1, "unknown field", tokens[n]); valid = false; break; }
                    const std::string value = valueFor(tokens[n + 1], variables);
                    const std::string type = col < found->second.columnTypes.size() ? found->second.columnTypes[col] : "word";
                    if (!databaseValueMatchesType(type, value)) {
                        reportError(i + 1, "value does not match field type " + type, tokens[n]); valid = false; break;
                    }
                    row[col] = value;
                }
                if (!valid) continue;
                found->second.rows.push_back(std::move(row));
                if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                else { variables["last_record"] = static_cast<double>(found->second.rows.size() - 1); types["last_record"] = "num"; }
                continue;
            }
            if (cmd == "find") {
                if (tokens.size() != 8 || lower(tokens[2]) != "where" || lower(tokens[6]) != "into" || !validName(tokens[7])) {
                    reportError(i + 1, "use find TABLE where FIELD OP VALUE into RESULT"); continue;
                }
                const auto found = trgDatabaseTables.find(valueFor(tokens[1], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[1]); continue; }
                const std::string field = valueFor(tokens[3], variables);
                if (databaseColumnIndex(found->second, field) >= found->second.columns.size()) { reportError(i + 1, "unknown field", tokens[3]); continue; }
                std::vector<std::string> matches;
                const std::string wanted = valueFor(tokens[5], variables);
                const std::string indexKey = valueFor(tokens[1], variables) + "\x1f" + field;
                const auto indexed = tokens[4] == "=" ? trgDatabaseIndexes.find(indexKey) : trgDatabaseIndexes.end();
                if (indexed != trgDatabaseIndexes.end()) {
                    const auto bucket = indexed->second.find(wanted);
                    if (bucket != indexed->second.end())
                        for (const std::size_t row : bucket->second) matches.push_back(std::to_string(row));
                } else {
                    for (std::size_t n = 0; n < found->second.rows.size(); ++n)
                        if (databaseMatches(found->second, n, field, tokens[4], wanted)) matches.push_back(std::to_string(n));
                }
                const std::size_t count = matches.size();
                variables[tokens[7]] = std::move(matches); types[tokens[7]] = "list";
                variables["query_count"] = static_cast<double>(count); types["query_count"] = "num";
                continue;
            }
            if (cmd == "change") {
                if (tokens.size() != 9 || lower(tokens[2]) != "where" || lower(tokens[6]) != "set") {
                    reportError(i + 1, "use change TABLE where FIELD OP VALUE set FIELD VALUE"); continue;
                }
                const auto found = trgDatabaseTables.find(valueFor(tokens[1], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[1]); continue; }
                const std::string filterField = valueFor(tokens[3], variables);
                const std::size_t targetCol = databaseColumnIndex(found->second, valueFor(tokens[7], variables));
                if (targetCol >= found->second.columns.size() || databaseColumnIndex(found->second, filterField) >= found->second.columns.size()) {
                    reportError(i + 1, "unknown field in change", tokens[7]); continue;
                }
                const std::string replacement = valueFor(tokens[8], variables);
                const std::string targetType = targetCol < found->second.columnTypes.size() ? found->second.columnTypes[targetCol] : "word";
                if (!databaseValueMatchesType(targetType, replacement)) {
                    reportError(i + 1, "value does not match field type " + targetType, tokens[7]); continue;
                }
                std::size_t changed = 0;
                for (std::size_t n = 0; n < found->second.rows.size(); ++n) {
                    if (databaseMatches(found->second, n, filterField, tokens[4], valueFor(tokens[5], variables))) {
                        found->second.rows[n][targetCol] = replacement; ++changed;
                    }
                }
                if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                variables["changed_count"] = static_cast<double>(changed); types["changed_count"] = "num";
                continue;
            }
            if (cmd == "remove" && tokens.size() == 6 && lower(tokens[2]) == "where") {
                const auto found = trgDatabaseTables.find(valueFor(tokens[1], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[1]); continue; }
                const std::string field = valueFor(tokens[3], variables);
                if (databaseColumnIndex(found->second, field) >= found->second.columns.size()) { reportError(i + 1, "unknown field", tokens[3]); continue; }
                const std::size_t before = found->second.rows.size();
                std::vector<std::vector<std::string>> kept; kept.reserve(before);
                for (std::size_t n = 0; n < before; ++n) {
                    if (!databaseMatches(found->second, n, field, tokens[4], valueFor(tokens[5], variables)))
                        kept.push_back(std::move(found->second.rows[n]));
                }
                found->second.rows = std::move(kept);
                if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                variables["removed_count"] = static_cast<double>(before - found->second.rows.size()); types["removed_count"] = "num";
                continue;
            }
            if (cmd == "count" && tokens.size() == 4 && lower(tokens[2]) == "into" && validName(tokens[3])) {
                const auto found = trgDatabaseTables.find(valueFor(tokens[1], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[1]); continue; }
                variables[tokens[3]] = static_cast<double>(found->second.rows.size()); types[tokens[3]] = "num";
                continue;
            }
            if (cmd == "sort" && tokens.size() == 5 && lower(tokens[2]) == "by") {
                const auto found = trgDatabaseTables.find(valueFor(tokens[1], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[1]); continue; }
                const std::size_t col = databaseColumnIndex(found->second, valueFor(tokens[3], variables));
                if (col >= found->second.columns.size()) { reportError(i + 1, "unknown sort field", tokens[3]); continue; }
                const bool descending = lower(tokens[4]) == "descending" || lower(tokens[4]) == "desc";
                std::stable_sort(found->second.rows.begin(), found->second.rows.end(), [&](const auto& left, const auto& right) {
                    double a = 0, b = 0; const bool numeric = parseNumber(left[col], a) && parseNumber(right[col], b);
                    return descending ? (numeric ? a > b : left[col] > right[col]) : (numeric ? a < b : left[col] < right[col]);
                });
                if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                continue;
            }
            if (cmd == "record" || cmd == "row") {
                if (action == "add" && tokens.size() >= 5 && (tokens.size() - 3) % 2 == 0) {
                    const auto found = trgDatabaseTables.find(valueFor(tokens[2], variables));
                    if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[2]); continue; }
                    std::vector<std::string> row(found->second.columns.size()); bool valid = true;
                    for (std::size_t n = 3; n + 1 < tokens.size(); n += 2) {
                        const auto col = databaseColumnIndex(found->second, valueFor(tokens[n], variables));
                        if (col == found->second.columns.size()) { valid = false; break; }
                        row[col] = valueFor(tokens[n + 1], variables);
                    }
                    if (!valid) { reportError(i + 1, "record contains an unknown field", tokens[2]); continue; }
                    found->second.rows.push_back(std::move(row));
                    if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                    else { variables["last_record"] = static_cast<double>(found->second.rows.size() - 1); types["last_record"] = "num"; }
                } else if (action == "get" && tokens.size() == 6 && validName(tokens[5])) {
                    const auto found = trgDatabaseTables.find(valueFor(tokens[2], variables)); double index = 0;
                    if (found == trgDatabaseTables.end() || !parseNumber(valueFor(tokens[3], variables), index) || index < 0 ||
                        index >= (found == trgDatabaseTables.end() ? 0.0 : static_cast<double>(found->second.rows.size())) || std::floor(index) != index) {
                        reportError(i + 1, "record get needs a valid table and row index"); continue;
                    }
                    const auto col = databaseColumnIndex(found->second, valueFor(tokens[4], variables));
                    if (col == found->second.columns.size()) { reportError(i + 1, "unknown record field", tokens[4]); continue; }
                    variables[tokens[5]] = found->second.rows[static_cast<std::size_t>(index)][col]; types[tokens[5]] = "word";
                } else if (action == "update" && tokens.size() == 6) {
                    const auto found = trgDatabaseTables.find(valueFor(tokens[2], variables)); double index = 0;
                    if (found == trgDatabaseTables.end() || !parseNumber(valueFor(tokens[3], variables), index) || index < 0 ||
                        index >= (found == trgDatabaseTables.end() ? 0.0 : static_cast<double>(found->second.rows.size())) || std::floor(index) != index) {
                        reportError(i + 1, "record update needs a valid table and row index"); continue;
                    }
                    const auto col = databaseColumnIndex(found->second, valueFor(tokens[4], variables));
                    if (col == found->second.columns.size()) { reportError(i + 1, "unknown record field", tokens[4]); continue; }
                    found->second.rows[static_cast<std::size_t>(index)][col] = valueFor(tokens[5], variables);
                    if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                } else if (action == "delete" && tokens.size() == 4) {
                    const auto found = trgDatabaseTables.find(valueFor(tokens[2], variables)); double index = 0;
                    if (found == trgDatabaseTables.end() || !parseNumber(valueFor(tokens[3], variables), index) || index < 0 ||
                        index >= (found == trgDatabaseTables.end() ? 0.0 : static_cast<double>(found->second.rows.size())) || std::floor(index) != index) {
                        reportError(i + 1, "record delete needs a valid table and row index"); continue;
                    }
                    found->second.rows.erase(found->second.rows.begin() + static_cast<std::ptrdiff_t>(index));
                    if (!saveTrgDatabase(dbError)) reportError(i + 1, dbError);
                } else reportError(i + 1, "use record add TABLE FIELD VALUE... | record get TABLE INDEX FIELD RESULT | record update TABLE INDEX FIELD VALUE | record delete TABLE INDEX");
                continue;
            }
            if (cmd == "query" || cmd == "sql") {
                const bool sqlMode = cmd == "sql";
                const std::size_t tableAt = sqlMode ? 3 : 1;
                const std::size_t fieldAt = sqlMode ? 5 : 2;
                const std::size_t opAt = fieldAt + 1, valueAt = fieldAt + 2, resultAt = sqlMode ? 9 : 5;
                if ((sqlMode && (tokens.size() != 10 || action != "select" || lower(tokens[2]) != "from" ||
                                 lower(tokens[4]) != "where" || lower(tokens[8]) != "into")) ||
                    (!sqlMode && tokens.size() != 6) || resultAt >= tokens.size() || !validName(tokens[resultAt])) {
                    reportError(i + 1, sqlMode ? "use sql select from TABLE where FIELD OP VALUE into RESULT" : "use query TABLE FIELD OP VALUE RESULT"); continue;
                }
                const auto found = trgDatabaseTables.find(valueFor(tokens[tableAt], variables));
                if (found == trgDatabaseTables.end()) { reportError(i + 1, "unknown table", tokens[tableAt]); continue; }
                const auto col = databaseColumnIndex(found->second, valueFor(tokens[fieldAt], variables));
                if (col == found->second.columns.size()) { reportError(i + 1, "unknown query field", tokens[fieldAt]); continue; }
                const std::string op = tokens[opAt], wanted = valueFor(tokens[valueAt], variables);
                if (op != "=" && op != "!=" && op != ">" && op != "<" && op != ">=" && op != "<=") {
                    reportError(i + 1, "unsupported query operator", op); continue;
                }
                std::vector<std::string> matches;
                for (std::size_t n = 0; n < found->second.rows.size(); ++n) {
                    const std::string actual = found->second.rows[n][col]; double a = 0, b = 0;
                    const bool numeric = parseNumber(actual, a) && parseNumber(wanted, b);
                    const bool match = op == "=" ? actual == wanted : op == "!=" ? actual != wanted :
                        op == ">" ? (numeric ? a > b : actual > wanted) : op == "<" ? (numeric ? a < b : actual < wanted) :
                        op == ">=" ? (numeric ? a >= b : actual >= wanted) : (numeric ? a <= b : actual <= wanted);
                    if (match) matches.push_back(std::to_string(n));
                }
                const std::size_t count = matches.size();
                variables[tokens[resultAt]] = std::move(matches); types[tokens[resultAt]] = "list";
                variables["query_count"] = static_cast<double>(count); types["query_count"] = "num";
                continue;
            }
        }

        if (cmd == "crypto") {
            if (!cryptoEnabled) { reportError(i + 1, "crypto commands need add (crypto)"); continue; }
            if (tokens.size() == 4 && lower(tokens[1]) == "sha256" && validName(tokens[3])) {
                variables[tokens[3]] = trgSha256(valueFor(tokens[2], variables));
                types[tokens[3]] = "word";
                continue;
            }
            if (tokens.size() == 5 && lower(tokens[1]) == "hmac_sha256" && validName(tokens[4])) {
                variables[tokens[4]] = trgHmacSha256(valueFor(tokens[2], variables), valueFor(tokens[3], variables));
                types[tokens[4]] = "word";
                continue;
            }
            reportError(i + 1, "use crypto sha256 TEXT RESULT or crypto hmac_sha256 KEY TEXT RESULT");
            continue;
        }
        if (cmd == "log") {
            if (!loggingEnabled) { reportError(i + 1, "log commands need add (logging)"); continue; }
            if (tokens.size() < 3) { reportError(i + 1, "use log info|warn|error MESSAGE"); continue; }
            const std::string level = lower(tokens[1]);
            if (level != "info" && level != "warn" && level != "error" && level != "debug") {
                reportError(i + 1, "log level must be info, warn, error, or debug", tokens[1]); continue;
            }
            std::string message;
            for (std::size_t n = 2; n < tokens.size(); ++n) {
                if (!message.empty()) message += " ";
                message += valueFor(tokens[n], variables);
            }
            bool validPath = false;
            const auto path = projectFilePath("trg.log", validPath);
            if (!validPath) { reportError(i + 1, "log path must stay inside the project folder"); continue; }
            std::ofstream output(path, std::ios::binary | std::ios::app);
            if (!output) { reportError(i + 1, "could not open trg.log for writing"); continue; }
            output << "[" << level << "] " << message << "\n";
            if (!output) reportError(i + 1, "could not write trg.log");
            continue;
        }
        if (cmd == "profile") {
            if (!profilerEnabled) { reportError(i + 1, "profile commands need add (profiler)"); continue; }
            if (tokens.size() == 3 && lower(tokens[1]) == "start" && validName(tokens[2])) {
                trgProfileStarts[valueFor(tokens[2], variables)] = std::chrono::steady_clock::now();
                continue;
            }
            if (tokens.size() == 4 && lower(tokens[1]) == "stop" && validName(tokens[2]) && validName(tokens[3])) {
                const std::string name = valueFor(tokens[2], variables);
                const auto started = trgProfileStarts.find(name);
                if (started == trgProfileStarts.end()) { reportError(i + 1, "profile timer was not started", name); continue; }
                const double elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - started->second).count();
                trgProfileStarts.erase(started);
                variables[tokens[3]] = elapsed; types[tokens[3]] = "num";
                continue;
            }
            reportError(i + 1, "use profile start NAME or profile stop NAME RESULT");
            continue;
        }

        if (cmd == "json") {
            if (!jsonEnabled) { reportError(i + 1, "JSON commands need add (json)"); continue; }
            if (tokens.size() >= 2 && lower(tokens[1]) == "read") {
                std::string target = parenContent(line);
                if (target.empty() && tokens.size() >= 3) {
                    target = tokens[2];
                    if (target.size() >= 2 && target.front() == '(' && target.back() == ')')
                        target = target.substr(1, target.size() - 2);
                }
                if (target.empty()) { reportError(i + 1, "use json read (file.json)"); continue; }
                bool pathValid = false;
                const std::filesystem::path jsonPath = projectExistingFile(target, pathValid);
                if (!pathValid) { reportError(i + 1, "JSON file must stay inside the TRG project folder", target); continue; }
                std::string jsonError;
                if (!readJsonIntoVariables(jsonPath, variables, types, jsonError)) {
                    reportError(i + 1, jsonError, target);
                    continue;
                }
                continue;
            }
            if (tokens.size() < 4) { reportError(i + 1, "use json GROUP clean|compressed RESULT"); continue; }
            const std::string groupName = tokens[1];
            const std::string format = lower(tokens[2]);
            const std::string resultName = tokens.back();
            if (format != "clean" && format != "compressed") {
                reportError(i + 1, "json format must be clean or compressed", tokens[2]);
                continue;
            }
            if (!validName(resultName)) {
                reportError(i + 1, "json needs a valid result variable", resultName);
                continue;
            }
            std::vector<std::pair<std::string, VariableValue>> entries;
            std::unordered_set<std::string> included;
            auto include = [&](const std::string& name) {
                if (!included.insert(name).second) return;
                const auto it = variables.find(name);
                if (it != variables.end()) entries.push_back({it->first, it->second});
            };
            for (const auto& item : variables) {
                const auto membership = variableGroups.find(item.first);
                if (membership == variableGroups.end()) continue;
                if (std::find(membership->second.begin(), membership->second.end(), groupName) == membership->second.end()) continue;
                include(item.first);
            }
            
            
            for (std::size_t level = 0; level < groupStack.size() && level < groupSnapshots.size(); ++level) {
                if (groupStack[level] != groupName) continue;
                for (const auto& item : variables)
                    if (!groupSnapshots[level].count(item.first)) include(item.first);
            }
            variables[resultName] = serializeJsonObject(entries, format == "clean");
            types[resultName] = "word";
            continue;
        }

        
        if (cmd == "create") {
            if (!filesEnabled && !jsonEnabled) { reportError(i + 1, "create needs add (files) or add (json)"); continue; }
            if (tokens.size() < 3) { reportError(i + 1, "use create FILE (LOCATION) RESULT"); continue; }
            const std::string fileName = tokens[1];
            const std::string location = parenContent(line);
            const std::string resultName = tokens.back();
            if (!validName(resultName)) { reportError(i + 1, "create needs a valid result variable", resultName); continue; }
            const auto result = variables.find(resultName);
            if (result == variables.end()) { reportError(i + 1, "create needs an existing variable holding JSON", resultName); continue; }
            const std::string content = static_cast<std::string>(result->second);
            const std::string relative = location.empty() ? fileName : location + "/" + fileName;
            bool pathValid = false;
            const std::filesystem::path outputPath = projectFilePath(relative, pathValid);
            if (!pathValid) { reportError(i + 1, "file must stay inside the TRG project folder", relative); continue; }
            std::error_code directoryError;
            if (!outputPath.parent_path().empty())
                std::filesystem::create_directories(outputPath.parent_path(), directoryError);
            std::ofstream output(outputPath, std::ios::binary | std::ios::trunc);
            if (!output) { reportError(i + 1, "could not write JSON file", relative); continue; }
            output << content;
            continue;
        }

        if(cmd=="batch"){
            if(!batchEnabled){reportError(i+1,"batch commands need use batch");continue;}
            if(tokens.size()<2){reportError(i+1,"use batch run PROGRAM [ARGUMENTS...] | cwd PATH | reset | env NAME RESULT");continue;}
            std::string action=lower(tokens[1]);
            if(action=="cwd"){if(tokens.size()!=3){reportError(i+1,"use batch cwd PATH");continue;}std::error_code ec;auto requested=std::filesystem::u8path(valueFor(tokens[2],variables));if(requested.is_relative())requested=projectRoot/requested;auto p=std::filesystem::absolute(requested,ec).lexically_normal();if(ec||!std::filesystem::is_directory(p)){reportError(i+1,"batch working directory does not exist",tokens[2]);continue;}batchWorkingDirectory=p;variables["batch_directory"]=p.u8string();types["batch_directory"]="word";continue;}
            if(action=="reset"){batchWorkingDirectory=projectRoot;variables["batch_directory"]=batchWorkingDirectory.u8string();types["batch_directory"]="word";continue;}
            if(action=="env"){if(tokens.size()!=4||!validName(tokens[3])){reportError(i+1,"use batch env NAME RESULT");continue;}std::string key=valueFor(tokens[2],variables);const char*v=std::getenv(key.c_str());variables[tokens[3]]=v?v:"";types[tokens[3]]="word";continue;}
            if(action=="run"){if(tokens.size()<3){reportError(i+1,"use batch run PROGRAM [ARGUMENTS...]");continue;}std::vector<std::string>a;for(std::size_t p=2;p<tokens.size();++p)a.push_back(valueFor(tokens[p],variables));auto r=runTrgProcess(a,batchWorkingDirectory.empty()?projectRoot:batchWorkingDirectory);variables["batch_output"]=r.output;types["batch_output"]="word";variables["batch_exit_code"]=static_cast<double>(r.exitCode);types["batch_exit_code"]="num";if(!r.output.empty())appendOutput(r.output);if(!r.error.empty())appendOutput("ERROR "+r.error+"\r\n");if(r.exitCode!=0)appendOutput("Process exited with code "+std::to_string(r.exitCode)+".\r\n");continue;}
            reportError(i+1,"unknown batch action",action);continue;
        }
        if(cmd=="git"){
            if(!gitEnabled){reportError(i+1,"Git commands need use git");continue;}if(tokens.size()<2){reportError(i+1,"use git init|clone|status|add|commit|push|pull|fetch|branch|log|diff|remote|identity|auth|pr");continue;}
            std::string action=lower(tokens[1]);std::vector<std::string>a;bool valid=true;auto v=[&](std::size_t p){return valueFor(tokens[p],variables);};
            if(action=="init")a={"git","init"};
            else if(action=="clone"){if(tokens.size()<3||tokens.size()>4)valid=false;else{a={"git","clone",v(2)};if(tokens.size()==4)a.push_back(v(3));}}
            else if(action=="status")a={"git","status","--short","--branch"};
            else if(action=="add"){if(tokens.size()!=3)valid=false;else a={"git","add",v(2)=="all"?"-A":v(2)};}
            else if(action=="commit"){if(tokens.size()<3)valid=false;else{std::string msg;for(std::size_t p=2;p<tokens.size();++p){if(!msg.empty())msg+=' ';msg+=v(p);}a={"git","commit","-m",msg};}}
            else if(action=="push"||action=="pull"){a={"git",action};if(tokens.size()>4)valid=false;else{if(tokens.size()>2)a.push_back(v(2));if(tokens.size()>3)a.push_back(v(3));}}
            else if(action=="fetch"){if(tokens.size()>3)valid=false;a={"git","fetch"};if(tokens.size()==3)a.push_back(v(2));}
            else if(action=="branch"){if(tokens.size()==2||(tokens.size()==3&&lower(tokens[2])=="list"))a={"git","branch","--list"};else if(tokens.size()==4&&lower(tokens[2])=="create")a={"git","branch",v(3)};else if(tokens.size()==4&&lower(tokens[2])=="switch")a={"git","switch",v(3)};else if(tokens.size()==4&&lower(tokens[2])=="delete")a={"git","branch","-d",v(3)};else valid=false;}
            else if(action=="log"){if(tokens.size()>3)valid=false;a={"git","--no-pager","log","--oneline","--decorate"};if(tokens.size()==3)a.push_back("-"+v(2));}
            else if(action=="diff"){if(tokens.size()>3)valid=false;a={"git","--no-pager","diff"};if(tokens.size()==3)a.push_back(v(2));}
            else if(action=="remote"){if(tokens.size()==3&&lower(tokens[2])=="list")a={"git","remote","-v"};else if(tokens.size()==5&&lower(tokens[2])=="add")a={"git","remote","add",v(3),v(4)};else if(tokens.size()==4&&lower(tokens[2])=="remove")a={"git","remote","remove",v(3)};else valid=false;}
            else if(action=="identity"){if(tokens.size()!=4)valid=false;else{auto first=runTrgProcess({"git","config","--local","user.name",v(2)},projectRoot);if(first.exitCode!=0){appendOutput(first.output);variables["git_exit_code"]=static_cast<double>(first.exitCode);types["git_exit_code"]="num";continue;}a={"git","config","--local","user.email",v(3)};}}
            else if(action=="auth")a={"gh","auth","status"};
            else if(action=="pr"){if(tokens.size()<3)valid=false;else{std::string sub=lower(tokens[2]);if(sub=="create"&&tokens.size()>=5&&tokens.size()<=6){a={"gh","pr","create","--title",v(3),"--body",v(4)};if(tokens.size()==6){a.push_back("--base");a.push_back(v(5));}}else if(sub=="list"&&tokens.size()==3)a={"gh","pr","list"};else if(sub=="view"&&tokens.size()==4)a={"gh","pr","view",v(3)};else if(sub=="merge"&&tokens.size()==4)a={"gh","pr","merge",v(3)};else valid=false;}}
            else valid=false;
            if(!valid){reportError(i+1,"invalid Git command arguments",action);continue;}auto r=runTrgProcess(a,projectRoot);variables["git_output"]=r.output;types["git_output"]="word";variables["git_exit_code"]=static_cast<double>(r.exitCode);types["git_exit_code"]="num";if(!r.output.empty())appendOutput(r.output);if(!r.error.empty())appendOutput("ERROR "+r.error+"\r\n");if(r.exitCode!=0)appendOutput("Git command exited with code "+std::to_string(r.exitCode)+".\r\n");continue;
        }

        if (cmd == "data") {
            if (!dataEnabled) { reportError(i + 1, "data commands need add (data)"); continue; }
            if (tokens.size() < 2) {
                reportError(i + 1, "use data load, save, show, rows, columns, sum, mean, median, std, min, max, sort, filter, unique, group, join, or head");
                continue;
            }
            const std::string action = lower(tokens[1]);
            auto csvReadRecord = [](std::istream& input, std::vector<std::string>& fields) {
                fields.clear();
                std::string field;
                bool inQuotes = false, afterQuote = false, atFieldStart = true, any = false;
                for (;;) {
                    const int next = input.get();
                    if (next == EOF) {
                        if (input.bad()) throw std::runtime_error("failed reading CSV input");
                        if (inQuotes) throw std::runtime_error("unterminated quoted CSV field");
                        if (!any && fields.empty() && field.empty()) return false;
                        fields.push_back(std::move(field));
                        return true;
                    }
                    any = true;
                    const char ch = static_cast<char>(next);
                    if (inQuotes) {
                        if (ch == '"') {
                            if (input.peek() == '"') { input.get(); field += '"'; }
                            else { inQuotes = false; afterQuote = true; }
                        } else field += ch;
                    } else if (afterQuote) {
                        if (ch == ',') { fields.push_back(std::move(field)); field.clear(); afterQuote = false; atFieldStart = true; }
                        else if (ch == '\n' || ch == '\r') { if (ch == '\r' && input.peek() == '\n') input.get(); fields.push_back(std::move(field)); return true; }
                        else throw std::runtime_error("unexpected character after closing CSV quote");
                    } else if (ch == ',') { fields.push_back(std::move(field)); field.clear(); atFieldStart = true; }
                    else if (ch == '\n' || ch == '\r') { if (ch == '\r' && input.peek() == '\n') input.get(); fields.push_back(std::move(field)); return true; }
                    else if (ch == '"' && atFieldStart) { inQuotes = true; atFieldStart = false; }
                    else if (ch == '"') throw std::runtime_error("quote inside unquoted CSV field");
                    else { field += ch; atFieldStart = false; }
                    if (field.size() > 16 * 1024 * 1024) throw std::runtime_error("CSV field exceeds 16 MiB limit");
                }
            };
            auto csvWrite = [](std::ostream& output, const std::vector<std::string>& row) {
                for (std::size_t c = 0; c < row.size(); ++c) {
                    if (c) output << ',';
                    const std::string& value = row[c];
                    const bool quote = value.find_first_of(",\"\r\n") != std::string::npos;
                    if (quote) output << '"';
                    for (char ch : value) { if (ch == '"') output << '"'; output << ch; }
                    if (quote) output << '"';
                }
                output << '\n';
            };
            if (action == "load") {
                if (tokens.size() != 4 || !validName(tokens[3])) {
                    reportError(i + 1, "use data load FILE DATASET");
                    continue;
                }
                bool pathValid = false;
                const auto path = projectExistingFile(valueFor(tokens[2], variables), pathValid);
                if (!pathValid || !std::filesystem::is_regular_file(path)) {
                    reportError(i + 1, "data load needs an existing CSV inside the project folder", tokens[2]);
                    continue;
                }
                std::ifstream input(path, std::ios::binary);
                if (!input) { reportError(i + 1, "could not open CSV file", tokens[2]); continue; }
                TrgDataFrame frame;
                if (!csvReadRecord(input, frame.columns)) { reportError(i + 1, "CSV file is empty", tokens[2]); continue; }
                if (!frame.columns.empty() && frame.columns[0].size() >= 3 &&
                    static_cast<unsigned char>(frame.columns[0][0]) == 0xEF &&
                    static_cast<unsigned char>(frame.columns[0][1]) == 0xBB &&
                    static_cast<unsigned char>(frame.columns[0][2]) == 0xBF) frame.columns[0].erase(0, 3);
                bool validHeader = !frame.columns.empty() && frame.columns.size() <= 10000;
                std::unordered_set<std::string> seenColumns;
                for (std::string& column : frame.columns) {
                    column = trim(column);
                    if (column.empty() || !validName(column) || !seenColumns.insert(column).second) validHeader = false;
                }
                if (!validHeader) { reportError(i + 1, "CSV headers must be non-empty, valid, unique TRG names (maximum 10000 columns)"); continue; }
                bool validRows = true;
                std::vector<std::string> row;
                try {
                    while (csvReadRecord(input, row)) {
                        if (row.size() > frame.columns.size()) { validRows = false; break; }
                        row.resize(frame.columns.size());
                        frame.rows.push_back(std::move(row));
                        if (frame.rows.size() > 1000000) { validRows = false; break; }
                    }
                } catch (const std::exception&) { validRows = false; }
                if (!validRows || input.bad()) { reportError(i + 1, "CSV contains malformed data, too many fields, exceeds the row limit, or could not be read", tokens[2]); continue; }
                trgDataFrames[tokens[3]] = std::move(frame);
                variables["last_dataset"] = tokens[3]; types["last_dataset"] = "word";
                appendOutput("Loaded dataset " + tokens[3] + " (" +
                    std::to_string(trgDataFrames[tokens[3]].rows.size()) + " rows, " +
                    std::to_string(trgDataFrames[tokens[3]].columns.size()) + " columns).\r\n");
                continue;
            }
            if (action == "save") {
                if (tokens.size() != 4 || !trgDataFrames.count(valueFor(tokens[2], variables))) {
                    reportError(i + 1, "use data save DATASET FILE");
                    continue;
                }
                bool pathValid = false;
                const auto path = projectFilePath(valueFor(tokens[3], variables), pathValid);
                if (!pathValid) { reportError(i + 1, "CSV output must stay inside the project folder", tokens[3]); continue; }
                std::error_code directoryError;
                if (!path.parent_path().empty()) std::filesystem::create_directories(path.parent_path(), directoryError);
                std::ofstream output(path, std::ios::binary | std::ios::trunc);
                if (!output) { reportError(i + 1, "could not create CSV output", tokens[3]); continue; }
                const auto& frame = trgDataFrames.at(valueFor(tokens[2], variables));
                csvWrite(output, frame.columns);
                for (const auto& row : frame.rows) csvWrite(output, row);
                if (!output) reportError(i + 1, "CSV write failed", tokens[3]);
                else appendOutput("Saved dataset to " + path.filename().u8string() + ".\r\n");
                continue;
            }
            if (action == "join") {
                if (tokens.size() != 7 || !validName(tokens[6])) {
                    reportError(i + 1, "use data join LEFT RIGHT LEFT_KEY RIGHT_KEY RESULT");
                    continue;
                }
                const std::string leftName = valueFor(tokens[2], variables);
                const std::string rightName = valueFor(tokens[3], variables);
                const auto leftIt = trgDataFrames.find(leftName);
                const auto rightIt = trgDataFrames.find(rightName);
                if (leftIt == trgDataFrames.end() || rightIt == trgDataFrames.end()) {
                    reportError(i + 1, "join needs two existing datasets");
                    continue;
                }
                const auto& left = leftIt->second;
                const auto& right = rightIt->second;
                const std::string leftKey = valueFor(tokens[4], variables);
                const std::string rightKey = valueFor(tokens[5], variables);
                const auto leftColumn = std::find(left.columns.begin(), left.columns.end(), leftKey);
                const auto rightColumn = std::find(right.columns.begin(), right.columns.end(), rightKey);
                if (leftColumn == left.columns.end() || rightColumn == right.columns.end()) {
                    reportError(i + 1, "join key column does not exist");
                    continue;
                }
                const std::size_t leftIndex = static_cast<std::size_t>(leftColumn - left.columns.begin());
                const std::size_t rightIndex = static_cast<std::size_t>(rightColumn - right.columns.begin());
                TrgDataFrame joined;
                joined.columns = left.columns;
                for (std::size_t c = 0; c < right.columns.size(); ++c) {
                    if (c == rightIndex) continue;
                    std::string name = right.columns[c];
                    if (std::find(joined.columns.begin(), joined.columns.end(), name) != joined.columns.end())
                        name += "_right";
                    while (std::find(joined.columns.begin(), joined.columns.end(), name) != joined.columns.end())
                        name += "_2";
                    joined.columns.push_back(name);
                }
                std::unordered_multimap<std::string, const std::vector<std::string>*> rightRows;
                for (const auto& row : right.rows)
                    if (rightIndex < row.size()) rightRows.emplace(row[rightIndex], &row);
                for (const auto& leftRow : left.rows) {
                    if (leftIndex >= leftRow.size()) continue;
                    const auto range = rightRows.equal_range(leftRow[leftIndex]);
                    for (auto match = range.first; match != range.second; ++match) {
                        std::vector<std::string> outputRow = leftRow;
                        const auto& rightRow = *match->second;
                        for (std::size_t c = 0; c < rightRow.size(); ++c)
                            if (c != rightIndex) outputRow.push_back(rightRow[c]);
                        outputRow.resize(joined.columns.size());
                        joined.rows.push_back(std::move(outputRow));
                    }
                }
                trgDataFrames[tokens[6]] = std::move(joined);
                variables["last_dataset"] = tokens[6]; types["last_dataset"] = "word";
                appendOutput("Joined datasets into " + tokens[6] + " (" +
                    std::to_string(trgDataFrames[tokens[6]].rows.size()) + " matching rows).\r\n");
                continue;
            }
            if (tokens.size() < 3) { reportError(i + 1, "data command needs a dataset name"); continue; }
            const std::string datasetName = valueFor(tokens[2], variables);
            auto found = trgDataFrames.find(datasetName);
            if (found == trgDataFrames.end()) { reportError(i + 1, "unknown dataset", datasetName); continue; }
            TrgDataFrame& frame = found->second;
            if (action == "rows" || action == "count") {
                if (tokens.size() != 4 || !validName(tokens[3])) { reportError(i + 1, "use data rows DATASET RESULT"); continue; }
                variables[tokens[3]] = static_cast<double>(frame.rows.size()); types[tokens[3]] = "num";
                continue;
            }
            if (action == "columns") {
                if (tokens.size() != 4 || !validName(tokens[3])) { reportError(i + 1, "use data columns DATASET RESULT"); continue; }
                variables[tokens[3]] = static_cast<double>(frame.columns.size()); types[tokens[3]] = "num";
                continue;
            }
            if (action == "show" || action == "head") {
                std::size_t limit = 20;
                if (action == "head") {
                    double requested = 0;
                    if (tokens.size() != 4 || !parseNumber(valueFor(tokens[3], variables), requested) ||
                        requested < 0 || requested > 500 || std::floor(requested) != requested) {
                        reportError(i + 1, "use data head DATASET ROW_COUNT (0-500)"); continue;
                    }
                    limit = static_cast<std::size_t>(requested);
                } else if (tokens.size() != 3) { reportError(i + 1, "use data show DATASET"); continue; }
                std::ostringstream display;
                for (std::size_t c = 0; c < frame.columns.size(); ++c) {
                    if (c) display << " | ";
                    display << frame.columns[c];
                }
                display << "\r\n";
                for (std::size_t r = 0; r < std::min(limit, frame.rows.size()); ++r) {
                    for (std::size_t c = 0; c < frame.rows[r].size(); ++c) {
                        if (c) display << " | ";
                        display << frame.rows[r][c];
                    }
                    display << "\r\n";
                }
                if (frame.rows.size() > limit) display << "... " << (frame.rows.size() - limit) << " more rows\r\n";
                appendOutput(display.str());
                continue;
            }
            if (action == "group") {
                if (tokens.size() != 5 || !validName(tokens[4])) {
                    reportError(i + 1, "use data group DATASET COLUMN RESULT");
                    continue;
                }
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), valueFor(tokens[3], variables));
                if (column == frame.columns.end()) { reportError(i + 1, "unknown dataset column", tokens[3]); continue; }
                const std::size_t index = static_cast<std::size_t>(column - frame.columns.begin());
                std::map<std::string, std::size_t> counts;
                for (const auto& row : frame.rows)
                    if (index < row.size()) ++counts[row[index]];
                TrgDataFrame grouped;
                grouped.columns = {frame.columns[index], "count"};
                for (const auto& item : counts)
                    grouped.rows.push_back({item.first, std::to_string(item.second)});
                trgDataFrames[tokens[4]] = std::move(grouped);
                variables["last_dataset"] = tokens[4]; types["last_dataset"] = "word";
                continue;
            }
            if (action == "unique") {
                if (tokens.size() != 5 || !validName(tokens[4])) { reportError(i + 1, "use data unique DATASET COLUMN RESULT"); continue; }
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), valueFor(tokens[3], variables));
                if (column == frame.columns.end()) { reportError(i + 1, "unknown dataset column", tokens[3]); continue; }
                const std::size_t index = static_cast<std::size_t>(column - frame.columns.begin());
                std::unordered_set<std::string> uniqueSet;
                for (const auto& row : frame.rows) if (index < row.size()) uniqueSet.insert(row[index]);
                std::vector<std::string> uniqueValues(uniqueSet.begin(), uniqueSet.end());
                std::sort(uniqueValues.begin(), uniqueValues.end());
                std::string joined;
                for (const auto& value : uniqueValues) { if (!joined.empty()) joined += ";"; joined += value; }
                variables[tokens[4]] = joined; types[tokens[4]] = "word";
                continue;
            }
            if (action == "drop") {
                if (tokens.size() != 4) { reportError(i + 1, "use data drop DATASET COLUMN"); continue; }
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), valueFor(tokens[3], variables));
                if (column == frame.columns.end()) { reportError(i + 1, "unknown dataset column", tokens[3]); continue; }
                const std::size_t index = static_cast<std::size_t>(column - frame.columns.begin());
                frame.columns.erase(column);
                for (auto& row : frame.rows) if (index < row.size()) row.erase(row.begin() + static_cast<std::ptrdiff_t>(index));
                continue;
            }
            if (action == "rename") {
                if (tokens.size() != 5 || !validName(valueFor(tokens[4], variables))) { reportError(i + 1, "use data rename DATASET OLD_COLUMN NEW_COLUMN"); continue; }
                const std::string oldName = valueFor(tokens[3], variables), newName = valueFor(tokens[4], variables);
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), oldName);
                if (column == frame.columns.end() || std::find(frame.columns.begin(), frame.columns.end(), newName) != frame.columns.end()) {
                    reportError(i + 1, "column must exist and new name must be unique", oldName); continue;
                }
                *column = newName;
                continue;
            }
            if (action == "sort") {
                if (tokens.size() != 5) { reportError(i + 1, "use data sort DATASET COLUMN ascending|descending"); continue; }
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), valueFor(tokens[3], variables));
                const std::string order = lower(valueFor(tokens[4], variables));
                if (column == frame.columns.end() || (order != "ascending" && order != "descending")) {
                    reportError(i + 1, "sort needs an existing column and ascending or descending order"); continue;
                }
                const std::size_t index = static_cast<std::size_t>(column - frame.columns.begin());
                bool numericColumn = true;
                for (const auto& row : frame.rows) {
                    double parsed = 0;
                    if (index >= row.size() || trim(row[index]).empty() || !parseNumber(row[index], parsed)) {
                        numericColumn = false;
                        break;
                    }
                }
                auto less = [&](const auto& a, const auto& b) {
                    if (index >= a.size() || index >= b.size()) return a.size() < b.size();
                    if (numericColumn) {
                        double av = 0, bv = 0;
                        if (parseNumber(a[index], av) && parseNumber(b[index], bv)) return av < bv;
                    }
                    return a[index] < b[index];
                };
                std::stable_sort(frame.rows.begin(), frame.rows.end(), [&](const auto& a, const auto& b) {
                    return order == "ascending" ? less(a, b) : less(b, a);
                });
                continue;
            }
            if (action == "filter") {
                if (tokens.size() != 7 || !validName(tokens[6])) {
                    reportError(i + 1, "use data filter DATASET COLUMN OP VALUE RESULT (== != > >= < <= contains)"); continue;
                }
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), valueFor(tokens[3], variables));
                const std::string op = valueFor(tokens[4], variables);
                const std::string expectedText = valueFor(tokens[5], variables);
                if (column == frame.columns.end()) { reportError(i + 1, "unknown dataset column", tokens[3]); continue; }
                const bool validOperator = op == "==" || op == "!=" || op == ">" ||
                    op == ">=" || op == "<" || op == "<=" || op == "contains";
                if (!validOperator) { reportError(i + 1, "filter operator must be ==, !=, >, >=, <, <=, or contains", op); continue; }
                const std::size_t index = static_cast<std::size_t>(column - frame.columns.begin());
                TrgDataFrame filtered; filtered.columns = frame.columns;
                double expectedNumber = 0; const bool expectedNumeric = parseNumber(expectedText, expectedNumber);
                const bool numericComparison = op == ">" || op == ">=" || op == "<" || op == "<=";
                if (numericComparison && !expectedNumeric) {
                    reportError(i + 1, "numeric filter comparison needs a numeric value", expectedText);
                    continue;
                }
                bool validNumericColumn = true;
                if (numericComparison) {
                    for (const auto& row : frame.rows) {
                        double parsed = 0;
                        if (index >= row.size() || trim(row[index]).empty() || !parseNumber(row[index], parsed)) {
                            validNumericColumn = false;
                            break;
                        }
                    }
                    if (!validNumericColumn) {
                        reportError(i + 1, "numeric filter comparison needs a numeric column without empty cells", tokens[3]);
                        continue;
                    }
                }
                for (const auto& row : frame.rows) {
                    if (index >= row.size()) continue;
                    const std::string& actual = row[index];
                    double actualNumber = 0; const bool actualNumeric = parseNumber(actual, actualNumber);
                    bool match = false;
                    if (op == "contains") match = actual.find(expectedText) != std::string::npos;
                    else if (op == "==" || op == "!=") match = (actual == expectedText) == (op == "==");
                    else if ((op == ">" || op == ">=" || op == "<" || op == "<=") && actualNumeric && expectedNumeric) {
                        if (op == ">") match = actualNumber > expectedNumber;
                        else if (op == ">=") match = actualNumber >= expectedNumber;
                        else if (op == "<") match = actualNumber < expectedNumber;
                        else match = actualNumber <= expectedNumber;
                    }
                    if (match) filtered.rows.push_back(row);
                }
                trgDataFrames[tokens[6]] = std::move(filtered);
                variables["last_dataset"] = tokens[6]; types["last_dataset"] = "word";
                continue;
            }
            if (action == "sum" || action == "mean" || action == "average" || action == "median" ||
                action == "std" || action == "min" || action == "max") {
                if (tokens.size() != 5 || !validName(tokens[4])) { reportError(i + 1, "use data mean DATASET COLUMN RESULT"); continue; }
                const auto column = std::find(frame.columns.begin(), frame.columns.end(), valueFor(tokens[3], variables));
                if (column == frame.columns.end()) { reportError(i + 1, "unknown dataset column", tokens[3]); continue; }
                const std::size_t index = static_cast<std::size_t>(column - frame.columns.begin());
                std::vector<double> values;
                bool numeric = true;
                for (const auto& row : frame.rows) {
                    if (index >= row.size() || trim(row[index]).empty()) continue;
                    double value = 0;
                    if (!parseNumber(trim(row[index]), value) || !std::isfinite(value)) { numeric = false; break; }
                    values.push_back(value);
                }
                if (!numeric || values.empty()) { reportError(i + 1, "statistic needs at least one valid numeric value in the selected column", tokens[3]); continue; }
                double result = 0;
                if (action == "sum") result = std::accumulate(values.begin(), values.end(), 0.0);
                else if (action == "mean" || action == "average") result = std::accumulate(values.begin(), values.end(), 0.0) / values.size();
                else if (action == "min") result = *std::min_element(values.begin(), values.end());
                else if (action == "max") result = *std::max_element(values.begin(), values.end());
                else if (action == "median") {
                    std::sort(values.begin(), values.end());
                    const std::size_t middle = values.size() / 2;
                    result = values.size() % 2 ? values[middle] : (values[middle - 1] + values[middle]) / 2.0;
                } else {
                    const double mean = std::accumulate(values.begin(), values.end(), 0.0) / values.size();
                    double squared = 0;
                    for (double value : values) squared += (value - mean) * (value - mean);
                    result = std::sqrt(squared / values.size());
                }
                variables[tokens[4]] = result; types[tokens[4]] = "num";
                continue;
            }
            reportError(i + 1, "unknown data action", action);
            continue;
        }

        if (cmd == "ai") {
            if (!aiEnabled) { reportError(i + 1, "AI commands need add (ai)"); continue; }
            if (tokens.size() < 2) { reportError(i + 1, "use ai create, network, teach, train, predict, classify, evaluate, save, or load"); continue; }
            const std::string action = lower(tokens[1]);
            if (action == "tensor") {
                if (tokens.size() < 3) {
                    reportError(i + 1, "use ai tensor create|add|sub|mul|div|matmul|relu|sigmoid|tanh|sum|mean|backward|grad|zero_grad|transpose MODEL ...");
                    continue;
                }
                const std::string op = lower(tokens[2]);
                auto parseList = [&](const std::string& raw, std::vector<double>& values) {
                    std::stringstream stream(raw); std::string part;
                    while (std::getline(stream, part, ';')) {
                        double value = 0;
                        if (!parseNumber(trim(part), value) || !std::isfinite(value)) return false;
                        values.push_back(value);
                    }
                    return !values.empty();
                };
                auto parseShape = [&](const std::string& raw, std::vector<std::size_t>& shape) {
                    std::stringstream stream(raw); std::string part;
                    while (std::getline(stream, part, ';')) {
                        double value = 0;
                        if (!parseNumber(trim(part), value) || value < 1 || value > 1000000 || std::floor(value) != value) return false;
                        shape.push_back(static_cast<std::size_t>(value));
                    }
                    return !shape.empty();
                };
                if (op == "create") {
                    if ((tokens.size()!=6 && tokens.size()!=7) || !validName(tokens[3])) {
                        reportError(i + 1, "use ai tensor create NAME SHAPE VALUES [grad]");
                        continue;
                    }
                    std::vector<std::size_t> shape; std::vector<double> values;
                    if (!parseShape(tokens[4],shape) || !parseList(tokens[5],values)) {
                        reportError(i + 1, "tensor shape and values must be semicolon-separated numbers");
                        continue;
                    }
                    bool grad = tokens.size()==7 && lower(tokens[6])=="grad";
                    try { aiTensors[tokens[3]]=trg::ai::Tensor(shape,values,grad); }
                    catch (const std::exception& e) { reportError(i+1,e.what()); continue; }
                    appendOutput("Created tensor "+tokens[3]+".\r\n"); continue;
                }
                if (op=="add"||op=="sub"||op=="mul"||op=="div"||op=="matmul") {
                    if(tokens.size()!=6||!validName(tokens[5])||!aiTensors.count(tokens[3])||!aiTensors.count(tokens[4])) {
                        reportError(i+1,"use ai tensor add|sub|mul|div|matmul LEFT RIGHT RESULT"); continue;
                    }
                    try {
                        const auto&a=aiTensors.at(tokens[3]);const auto&b=aiTensors.at(tokens[4]);
                        if(op=="add")aiTensors[tokens[5]]=trg::ai::Tensor::add(a,b);
                        else if(op=="sub")aiTensors[tokens[5]]=trg::ai::Tensor::sub(a,b);
                        else if(op=="mul")aiTensors[tokens[5]]=trg::ai::Tensor::mul(a,b);
                        else if(op=="div")aiTensors[tokens[5]]=trg::ai::Tensor::div(a,b);
                        else aiTensors[tokens[5]]=trg::ai::Tensor::matmul(a,b);
                    } catch(const std::exception&e){reportError(i+1,e.what());continue;}
                    continue;
                }
                if(op=="relu"||op=="sigmoid"||op=="tanh"||op=="sum"||op=="mean"||op=="transpose") {
                    if(tokens.size()!=5||!validName(tokens[4])||!aiTensors.count(tokens[3])){reportError(i+1,"use ai tensor OP INPUT RESULT");continue;}
                    try {
                        const auto&x=aiTensors.at(tokens[3]);
                        if(op=="relu")aiTensors[tokens[4]]=trg::ai::Tensor::relu(x);
                        else if(op=="sigmoid")aiTensors[tokens[4]]=trg::ai::Tensor::sigmoid(x);
                        else if(op=="tanh")aiTensors[tokens[4]]=trg::ai::Tensor::tanh(x);
                        else if(op=="sum")aiTensors[tokens[4]]=trg::ai::Tensor::sum(x);
                        else if(op=="mean")aiTensors[tokens[4]]=trg::ai::Tensor::mean(x);
                        else aiTensors[tokens[4]]=trg::ai::Tensor::transpose(x);
                    }catch(const std::exception&e){reportError(i+1,e.what());continue;}
                    continue;
                }
                if(op=="backward"||op=="zero_grad"||op=="grad"||op=="show") {
                    if(tokens.size()!=(op=="grad"?5:4)||!aiTensors.count(tokens[3])){reportError(i+1,"use ai tensor backward|zero_grad|show TENSOR or ai tensor grad TENSOR RESULT");continue;}
                    auto&x=aiTensors.at(tokens[3]);
                    if(op=="backward"){try{x.backward();}catch(const std::exception&e){reportError(i+1,e.what());}}
                    else if(op=="zero_grad")x.zeroGrad();
                    else {
                        const auto&v=op=="grad"?x.gradient():x.values();
                        std::string result;for(double n:v){if(!result.empty())result+=";";result+=std::to_string(n);}
                        if(op=="grad"){variables[tokens[4]]=result;types[tokens[4]]="word";}
                        else {appendOutput("Tensor "+tokens[3]+" shape ");for(auto d:x.shape())appendOutput(std::to_string(d)+";");appendOutput(" values "+result+"\r\n");}
                    }
                    continue;
                }
                reportError(i+1,"unknown tensor operation",op); continue;
            }
            if (action == "hbl") {
                if (tokens.size() < 4) {
                    reportError(i + 1, "use ai hbl create|neuron|connect|disconnect|remove|set|bias|threshold|stimulate|step|decay|learn|sleep|evaluate|activate|state|stats|reset ...");
                    continue;
                }
                const std::string operation = lower(tokens[2]);
                if (operation == "create") {
                    if (tokens.size() != 4 || !validName(tokens[3])) {
                        reportError(i + 1, "use ai hbl create MODEL");
                        continue;
                    }
                    aiHblModels[tokens[3]] = HblModel{};
                    appendOutput("Created HBL network " + tokens[3] + ".\r\n");
                    continue;
                }
                if (!aiHblModels.count(tokens[3])) {
                    reportError(i + 1, "HBL model does not exist; create it first", tokens[3]);
                    continue;
                }
                HblModel& hbl = aiHblModels[tokens[3]];
                if (operation == "neuron") {
                    if ((tokens.size() != 5 && tokens.size() != 6) || !validName(tokens[4]) ||
                        hbl.neurons.size() >= 10000 || hbl.neurons.count(tokens[4])) {
                        reportError(i + 1, "use ai hbl neuron MODEL NEURON_ID [THRESHOLD]; IDs must be unique and models are limited to 10000 neurons");
                        continue;
                    }
                    double threshold = 0.5;
                    if (tokens.size() == 6 && (!parseNumber(tokens[5], threshold) || !std::isfinite(threshold) || threshold < 0 || threshold > 1)) {
                        reportError(i + 1, "neuron threshold must be between 0 and 1");
                        continue;
                    }
                    hbl.neurons[tokens[4]] = HblNeuron{0.0, threshold};
                    continue;
                }
                if (operation == "connect") {
                    if (tokens.size() != 7 || !hbl.neurons.count(tokens[4]) || !hbl.neurons.count(tokens[5])) {
                        reportError(i + 1, "use ai hbl connect MODEL FROM_NEURON TO_NEURON WEIGHT");
                        continue;
                    }
                    double weight = 0;
                    if (!parseNumber(tokens[6], weight) || !std::isfinite(weight) || weight < -1 || weight > 1) {
                        reportError(i + 1, "connection weight must be between -1 and 1");
                        continue;
                    }
                    auto existing = std::find_if(hbl.connections.begin(), hbl.connections.end(),
                        [&](const HblConnection& edge) { return edge.from == tokens[4] && edge.to == tokens[5]; });
                    if (existing != hbl.connections.end()) existing->weight = weight;
                    else if (hbl.connections.size() < 100000) hbl.connections.push_back({tokens[4], tokens[5], weight});
                    else { reportError(i + 1, "models are limited to 100000 connections"); continue; }
                    continue;
                }
                if (operation == "disconnect") {
                    if (tokens.size() != 6) { reportError(i + 1, "use ai hbl disconnect MODEL FROM_NEURON TO_NEURON"); continue; }
                    const auto oldSize = hbl.connections.size();
                    hbl.connections.erase(std::remove_if(hbl.connections.begin(), hbl.connections.end(),
                        [&](const HblConnection& edge) { return edge.from == tokens[4] && edge.to == tokens[5]; }),
                        hbl.connections.end());
                    if (oldSize == hbl.connections.size()) reportError(i + 1, "HBL connection does not exist");
                    continue;
                }
                if (operation == "remove") {
                    if (tokens.size() != 5 || !hbl.neurons.count(tokens[4])) {
                        reportError(i + 1, "use ai hbl remove MODEL NEURON_ID");
                        continue;
                    }
                    hbl.neurons.erase(tokens[4]);
                    hbl.connections.erase(std::remove_if(hbl.connections.begin(), hbl.connections.end(),
                        [&](const HblConnection& edge) { return edge.from == tokens[4] || edge.to == tokens[4]; }),
                        hbl.connections.end());
                    continue;
                }
                if (operation == "set" || operation == "threshold" || operation == "bias") {
                    if (tokens.size() != 6 || !hbl.neurons.count(tokens[4])) {
                        reportError(i + 1, "use ai hbl set|threshold|bias MODEL NEURON VALUE");
                        continue;
                    }
                    double value = 0;
                    if (!parseNumber(tokens[5], value) || !std::isfinite(value)) {
                        reportError(i + 1, "neuron value must be finite");
                        continue;
                    }
                    HblNeuron& neuron = hbl.neurons[tokens[4]];
                    if (operation == "set") {
                        if (value < 0 || value > 1) { reportError(i + 1, "activation must be between 0 and 1"); continue; }
                        neuron.activation = value;
                        neuron.potential = std::clamp(value, -30.0, 30.0);
                    } else if (operation == "threshold") {
                        if (value < 0 || value > 1) { reportError(i + 1, "threshold must be between 0 and 1"); continue; }
                        neuron.threshold = value;
                    } else {
                        if (value < -10 || value > 10) { reportError(i + 1, "neuron bias must be between -10 and 10"); continue; }
                        neuron.bias = value;
                    }
                    continue;
                }
                if (operation == "decay") {
                    if (tokens.size() != 5) { reportError(i + 1, "use ai hbl decay MODEL VALUE"); continue; }
                    double value = 0;
                    if (!parseNumber(tokens[4], value) || !std::isfinite(value) || value < 0 || value > 1) {
                        reportError(i + 1, "HBL decay must be between 0 and 1");
                        continue;
                    }
                    hbl.decay = value;
                    continue;
                }
                if (operation == "stimulate") {
                    if (tokens.size() != 6 || !hbl.neurons.count(tokens[4])) {
                        reportError(i + 1, "use ai hbl stimulate MODEL NEURON_ID STRENGTH");
                        continue;
                    }
                    double strength = 0;
                    if (!parseNumber(tokens[5], strength) || !std::isfinite(strength)) {
                        reportError(i + 1, "stimulation strength must be a finite number");
                        continue;
                    }
                    HblNeuron& source = hbl.neurons[tokens[4]];
                    source.activation = std::clamp(strength, 0.0, 1.0);
                    source.potential = std::clamp(strength, -30.0, 30.0);
                    const double sourceActivation = source.activation;
                    for (const HblConnection& edge : hbl.connections) {
                        if (edge.from == tokens[4]) {
                            HblNeuron& target = hbl.neurons[edge.to];
                            target.activation = std::clamp(target.activation + sourceActivation * edge.weight, 0.0, 1.0);
                            target.potential = std::clamp(target.potential + sourceActivation * edge.weight, -30.0, 30.0);
                        }
                    }
                    continue;
                }
                if (operation == "step" || operation == "propagate") {
                    if (tokens.size() != 4 && tokens.size() != 5) {
                        reportError(i + 1, "use ai hbl step MODEL [STEP_COUNT]");
                        continue;
                    }
                    double countValue = 1;
                    if (tokens.size() == 5 && (!parseNumber(tokens[4], countValue) || countValue < 1 ||
                        countValue > 1000 || std::floor(countValue) != countValue)) {
                        reportError(i + 1, "HBL step count must be a whole number from 1 to 1000");
                        continue;
                    }
                    for (int step = 0; step < static_cast<int>(countValue); ++step) {
                        std::unordered_map<std::string, double> nextPotential;
                        std::unordered_map<std::string, double> nextActivation;
                        for (const auto& entry : hbl.neurons) {
                            double input = entry.second.bias;
                            for (const HblConnection& edge : hbl.connections) {
                                if (edge.to == entry.first)
                                    input += hbl.neurons.at(edge.from).activation * edge.weight;
                            }
                            const double potential = std::clamp(
                                entry.second.potential * (1.0 - hbl.decay) + input, -30.0, 30.0);
                            nextPotential[entry.first] = potential;
                            nextActivation[entry.first] = std::tanh(std::max(0.0, potential));
                        }
                        for (auto& entry : hbl.neurons) {
                            entry.second.potential = nextPotential[entry.first];
                            entry.second.activation = nextActivation[entry.first];
                        }
                        ++hbl.steps;
                    }
                    continue;
                }
                if (operation == "learn") {
                    if (tokens.size() != 5) {
                        reportError(i + 1, "use ai hbl learn MODEL LEARNING_RATE");
                        continue;
                    }
                    double rate = 0;
                    if (!parseNumber(tokens[4], rate) || !std::isfinite(rate) || rate <= 0 || rate > 1) {
                        reportError(i + 1, "HBL learning rate must be greater than 0 and at most 1");
                        continue;
                    }
                    double chemistryFactor = 1.0;
                    if (!hbl.neuroProfile.empty() && aiNeuroProfiles.count(hbl.neuroProfile)) {
                        const auto& chemicals = aiNeuroProfiles[hbl.neuroProfile].values;
                        const double dopamine = chemicals.at("dopamine");
                        const double acetylcholine = chemicals.at("acetylcholine");
                        const double glutamate = chemicals.at("glutamate");
                        chemistryFactor = std::clamp(0.5 + dopamine * 0.35 + acetylcholine * 0.35 + glutamate * 0.3, 0.25, 1.5);
                    }
                    const double effectiveRate = rate * chemistryFactor;
                    for (HblConnection& edge : hbl.connections) {
                        const double pre = hbl.neurons[edge.from].activation;
                        const double post = hbl.neurons[edge.to].activation;
                        edge.weight = std::clamp(edge.weight + effectiveRate * pre * post, -1.0, 1.0);
                    }
                    appendOutput("Applied Hebbian learning to " + std::to_string(hbl.connections.size()) + " HBL connections.\r\n");
                    continue;
                }
                if (operation == "activate" || operation == "state") {
                    if (tokens.size() != 6 || !hbl.neurons.count(tokens[4]) || !validName(tokens[5])) {
                        reportError(i + 1, "use ai hbl activate|state MODEL NEURON_ID RESULT");
                        continue;
                    }
                    const HblNeuron& neuron = hbl.neurons[tokens[4]];
                    if (operation == "activate") {
                        variables[tokens[5]] = neuron.activation >= neuron.threshold;
                        types[tokens[5]] = "toggle";
                    } else {
                        variables[tokens[5]] = neuron.activation;
                        types[tokens[5]] = "num";
                    }
                    continue;
                }
                if (operation == "stats") {
                    if (tokens.size() != 5 || !validName(tokens[4])) {
                        reportError(i + 1, "use ai hbl stats MODEL RESULT");
                        continue;
                    }
                    variables[tokens[4]] = "neurons=" + std::to_string(hbl.neurons.size()) +
                        ";connections=" + std::to_string(hbl.connections.size()) +
                        ";steps=" + std::to_string(hbl.steps) + ";sleep_cycles=" + std::to_string(hbl.sleepCycles) +
                        ";evaluations=" + std::to_string(hbl.evaluations) + ";decay=" + std::to_string(hbl.decay);
                    types[tokens[4]] = "word";
                    continue;
                }
                if (operation == "sleep") {
                    if (tokens.size() != 4 && tokens.size() != 5) {
                        reportError(i + 1, "use ai hbl sleep MODEL [CYCLES]");
                        continue;
                    }
                    double cyclesValue = 1;
                    if (tokens.size() == 5 && (!parseNumber(tokens[4], cyclesValue) ||
                        !std::isfinite(cyclesValue) || cyclesValue < 1 || cyclesValue > 1000 ||
                        std::floor(cyclesValue) != cyclesValue)) {
                        reportError(i + 1, "HBL sleep cycles must be a whole number from 1 to 1000");
                        continue;
                    }
                    double chemistryFactor = 1.0;
                    if (!hbl.neuroProfile.empty() && aiNeuroProfiles.count(hbl.neuroProfile)) {
                        const auto& chemicals = aiNeuroProfiles[hbl.neuroProfile].values;
                        const double dopamine = chemicals.at("dopamine");
                        const double acetylcholine = chemicals.at("acetylcholine");
                        const double glutamate = chemicals.at("glutamate");
                        chemistryFactor = std::clamp(0.5 + dopamine * 0.35 +
                            acetylcholine * 0.35 + glutamate * 0.3, 0.25, 1.5);
                    }
                    for (int cycle = 0; cycle < static_cast<int>(cyclesValue); ++cycle) {
                        // Offline consolidation: correlated activity strengthens
                        // existing synapses gently, then residual activity decays.
                        for (HblConnection& edge : hbl.connections) {
                            const double pre = hbl.neurons[edge.from].activation;
                            const double post = hbl.neurons[edge.to].activation;
                            edge.weight = std::clamp(edge.weight +
                                0.0025 * chemistryFactor * pre * post, -1.0, 1.0);
                        }
                        for (auto& entry : hbl.neurons) {
                            HblNeuron& neuron = entry.second;
                            neuron.potential *= 0.25;
                            neuron.activation = std::tanh(std::max(0.0, neuron.potential));
                        }
                        ++hbl.sleepCycles;
                    }
                    appendOutput("HBL sleep consolidation completed: " +
                        std::to_string(static_cast<int>(cyclesValue)) + " cycle(s).\\r\\n");
                    continue;
                }
                if (operation == "evaluate") {
                    if (tokens.size() != 5 || !validName(tokens[4])) {
                        reportError(i + 1, "use ai hbl evaluate MODEL RESULT");
                        continue;
                    }
                    std::size_t active = 0, saturated = 0;
                    double activationSum = 0.0;
                    for (const auto& entry : hbl.neurons) {
                        const HblNeuron& neuron = entry.second;
                        activationSum += neuron.activation;
                        if (neuron.activation >= neuron.threshold) ++active;
                        if (neuron.activation >= 0.99) ++saturated;
                    }
                    const double count = static_cast<double>(hbl.neurons.size());
                    const double activeRatio = count > 0 ? active / count : 0.0;
                    const double saturatedRatio = count > 0 ? saturated / count : 0.0;
                    const double averageActivation = count > 0 ? activationSum / count : 0.0;
                    const double connectivity = count > 1
                        ? std::min(1.0, static_cast<double>(hbl.connections.size()) / (count * 2.0))
                        : 0.0;
                    const double balance = 1.0 - std::abs(activeRatio - 0.5) * 2.0;
                    const double stability = 1.0 - saturatedRatio;
                    hbl.lastEvaluation = std::clamp(balance * 0.45 +
                        stability * 0.35 + connectivity * 0.20, 0.0, 1.0);
                    ++hbl.evaluations;
                    std::ostringstream evaluation;
                    evaluation << "health=" << std::fixed << std::setprecision(3) << hbl.lastEvaluation
                        << ";active=" << active << ";neurons=" << hbl.neurons.size()
                        << ";average_activation=" << averageActivation
                        << ";saturated=" << saturated << ";connections=" << hbl.connections.size()
                        << ";sleep_cycles=" << hbl.sleepCycles << ";steps=" << hbl.steps;
                    variables[tokens[4]] = evaluation.str();
                    types[tokens[4]] = "word";
                    continue;
                }
                if (operation == "reset") {
                    if (tokens.size() != 4) { reportError(i + 1, "use ai hbl reset MODEL"); continue; }
                    for (auto& entry : hbl.neurons) {
                        entry.second.activation = 0.0;
                        entry.second.potential = 0.0;
                    }
                    continue;
                }
                reportError(i + 1, "unknown HBL operation; use create, neuron, connect, disconnect, remove, set, bias, threshold, stimulate, step, decay, learn, sleep, evaluate, activate, state, stats, or reset", operation);
                continue;
            }
            if (action == "neuro") {
                if (tokens.size() < 4) {
                    reportError(i + 1, "use ai neuro create|preset|set|get|bind ...");
                    continue;
                }
                const std::string operation = lower(tokens[2]);
                if (operation == "create") {
                    if (tokens.size() != 4 || !validName(tokens[3])) {
                        reportError(i + 1, "use ai neuro create PROFILE");
                        continue;
                    }
                    NeuroProfile profile;
                    profile.values = {{"dopamine",0.5},{"serotonin",0.5},{"norepinephrine",0.5},
                        {"acetylcholine",0.5},{"gaba",0.5},{"glutamate",0.5},{"oxytocin",0.5}};
                    aiNeuroProfiles[tokens[3]] = std::move(profile);
                    continue;
                }
                if (operation == "preset") {
                    if (tokens.size() != 5 || !validName(tokens[3])) {
                        reportError(i + 1, "use ai neuro preset PROFILE balanced|focus|calm|learning|alert");
                        continue;
                    }
                    NeuroProfile profile;
                    profile.values = {{"dopamine",0.5},{"serotonin",0.5},{"norepinephrine",0.5},
                        {"acetylcholine",0.5},{"gaba",0.5},{"glutamate",0.5},{"oxytocin",0.5}};
                    const std::string preset = lower(tokens[4]);
                    if (preset == "balanced") profile.values = {{"dopamine",0.5},{"serotonin",0.5},{"norepinephrine",0.5},{"acetylcholine",0.5},{"gaba",0.5},{"glutamate",0.5},{"oxytocin",0.5}};
                    else if (preset == "focus") profile.values = {{"dopamine",0.65},{"serotonin",0.55},{"norepinephrine",0.8},{"acetylcholine",0.85},{"gaba",0.45},{"glutamate",0.65},{"oxytocin",0.45}};
                    else if (preset == "calm") profile.values = {{"dopamine",0.4},{"serotonin",0.75},{"norepinephrine",0.25},{"acetylcholine",0.4},{"gaba",0.8},{"glutamate",0.35},{"oxytocin",0.7}};
                    else if (preset == "learning") profile.values = {{"dopamine",0.75},{"serotonin",0.55},{"norepinephrine",0.6},{"acetylcholine",0.9},{"gaba",0.4},{"glutamate",0.8},{"oxytocin",0.5}};
                    else if (preset == "alert") profile.values = {{"dopamine",0.6},{"serotonin",0.4},{"norepinephrine",0.9},{"acetylcholine",0.7},{"gaba",0.25},{"glutamate",0.7},{"oxytocin",0.35}};
                    else { reportError(i + 1, "unknown neuroscience preset; use balanced, focus, calm, learning, or alert", preset); continue; }
                    aiNeuroProfiles[tokens[3]] = std::move(profile);
                    continue;
                }
                if (operation == "set" || operation == "get") {
                    const std::size_t expected = operation == "set" ? 6u : 6u;
                    if (tokens.size() != expected || !aiNeuroProfiles.count(tokens[3])) {
                        reportError(i + 1, operation == "set" ? "use ai neuro set PROFILE CHEMICAL VALUE" : "use ai neuro get PROFILE CHEMICAL RESULT");
                        continue;
                    }
                    const std::string chemical = lower(tokens[4]);
                    auto found = aiNeuroProfiles[tokens[3]].values.find(chemical);
                    if (found == aiNeuroProfiles[tokens[3]].values.end()) {
                        reportError(i + 1, "unknown neuroscience variable; use dopamine, serotonin, norepinephrine, acetylcholine, gaba, glutamate, or oxytocin", chemical);
                        continue;
                    }
                    if (operation == "set") {
                        double value = 0;
                        if (!parseNumber(tokens[5], value) || !std::isfinite(value) || value < 0 || value > 1) {
                            reportError(i + 1, "neuroscience simulation values must be between 0 and 1");
                            continue;
                        }
                        found->second = value;
                    } else {
                        if (!validName(tokens[5])) { reportError(i + 1, "get needs a result variable name"); continue; }
                        variables[tokens[5]] = found->second;
                        types[tokens[5]] = "num";
                    }
                    continue;
                }
                if (operation == "bind") {
                    if (tokens.size() != 5 || !aiNeuroProfiles.count(tokens[3]) || !aiHblModels.count(tokens[4])) {
                        reportError(i + 1, "use ai neuro bind PROFILE HBL_MODEL");
                        continue;
                    }
                    aiHblModels[tokens[4]].neuroProfile = tokens[3];
                    continue;
                }
                reportError(i + 1, "unknown neuroscience operation; use create, preset, set, get, or bind", operation);
                continue;
            }
            if (action == "llm") {
                if (tokens.size() < 3) {
                    reportError(i + 1, "use ai llm create|teach|train|configure|predict|generate|tokenize|vocab|stats|clear ...");
                    continue;
                }
                const std::string operation = lower(tokens[2]);
                if (operation == "create") {
                    if ((tokens.size() != 4 && tokens.size() != 5) || !validName(tokens[3])) {
                        reportError(i + 1, "use ai llm create MODEL [ORDER_1_TO_5]");
                        continue;
                    }
                    AiTextModel model;
                    if (tokens.size() == 5) {
                        double order = 0;
                        if (!parseNumber(tokens[4], order) || order < 1 || order > 5 || std::floor(order) != order) {
                            reportError(i + 1, "LLM context order must be a whole number from 1 to 5");
                            continue;
                        }
                        model.order = static_cast<std::size_t>(order);
                    }
                    aiTextModels[tokens[3]] = std::move(model);
                    appendOutput("Created configurable local language model " + tokens[3] +
                        " (context order " + std::to_string(aiTextModels[tokens[3]].order) + ").\r\n");
                    continue;
                }
                if (tokens.size() < 4 || !aiTextModels.count(tokens[3])) {
                    reportError(i + 1, "text model does not exist; use ai llm create MODEL first");
                    continue;
                }
                AiTextModel& textModel = aiTextModels[tokens[3]];
                if (operation == "configure") {
                    if (tokens.size() != 6) {
                        reportError(i + 1, "use ai llm configure MODEL order|temperature|top_k VALUE");
                        continue;
                    }
                    const std::string setting = lower(tokens[4]);
                    double value = 0;
                    if (!parseNumber(tokens[5], value) || !std::isfinite(value)) {
                        reportError(i + 1, "LLM setting must be a finite number");
                        continue;
                    }
                    if (setting == "order") {
                        if (value < 1 || value > 5 || std::floor(value) != value) {
                            reportError(i + 1, "LLM context order must be a whole number from 1 to 5");
                            continue;
                        }
                        textModel.order = static_cast<std::size_t>(value);
                        textModel.trained = false;
                    } else if (setting == "temperature") {
                        if (value < 0.1 || value > 5.0) {
                            reportError(i + 1, "LLM temperature must be between 0.1 and 5");
                            continue;
                        }
                        textModel.temperature = value;
                    } else if (setting == "top_k") {
                        if (value < 0 || value > 128 || std::floor(value) != value) {
                            reportError(i + 1, "LLM top_k must be a whole number from 0 to 128; 0 means no limit");
                            continue;
                        }
                        textModel.topK = static_cast<std::size_t>(value);
                    } else {
                        reportError(i + 1, "unknown LLM setting; use order, temperature, or top_k", setting);
                        continue;
                    }
                    continue;
                }
                if (operation == "teach") {
                    if (tokens.size() != 5 || tokens[4].empty() || tokens[4].size() > 65536) {
                        reportError(i + 1, "use ai llm teach MODEL \"TEXT\"; each text sample is limited to 64 KiB");
                        continue;
                    }
                    const std::vector<std::string> sample = aiTextTokenize(tokens[4]);
                    if (sample.empty() || textModel.corpusTokens.size() + sample.size() > 100000) {
                        reportError(i + 1, "LLM training data must contain tokens and stay within the 100000-token model limit");
                        continue;
                    }
                    textModel.corpusTokens.insert(textModel.corpusTokens.end(), sample.begin(), sample.end());
                    textModel.trained = false;
                    continue;
                }
                if (operation == "train") {
                    if (tokens.size() != 4 || textModel.corpusTokens.size() < 2) {
                        reportError(i + 1, "use ai llm train MODEL after adding at least two training tokens");
                        continue;
                    }
                    textModel.transitions.clear();
                    std::unordered_set<std::string> vocabulary;
                    for (std::size_t index = 0; index < textModel.corpusTokens.size(); ++index) {
                        const std::string& next = textModel.corpusTokens[index];
                        vocabulary.insert(next);
                        ++textModel.transitions[""][next];
                        const std::size_t contextLimit = std::min(textModel.order, index);
                        for (std::size_t context = 1; context <= contextLimit; ++context)
                            ++textModel.transitions[aiTextContextKey(textModel.corpusTokens, index, context)][next];
                    }
                    textModel.vocabularySize = vocabulary.size();
                    textModel.trained = true;
                    appendOutput("Trained order-" + std::to_string(textModel.order) + " local next-token model " +
                        tokens[3] + " from " + std::to_string(textModel.corpusTokens.size()) +
                        " tokens and " + std::to_string(textModel.vocabularySize) +
                        " vocabulary entries. This remains an n-gram baseline, not a transformer LLM.\r\n");
                    continue;
                }
                if (operation == "tokenize") {
                    if (tokens.size() != 6 || !validName(tokens[5])) {
                        reportError(i + 1, "use ai llm tokenize MODEL \"TEXT\" RESULT");
                        continue;
                    }
                    const auto tokenized = aiTextTokenize(tokens[4]);
                    std::string result;
                    for (const std::string& token : tokenized) {
                        if (!result.empty()) result += ";";
                        result += token;
                    }
                    variables[tokens[5]] = result;
                    types[tokens[5]] = "word";
                    continue;
                }
                if (operation == "predict" || operation == "generate") {
                    if (!textModel.trained) {
                        reportError(i + 1, "train the LLM model before prediction or generation");
                        continue;
                    }
                    const bool generate = operation == "generate";
                    if ((generate && tokens.size() != 7) || (!generate && tokens.size() != 6) ||
                        !validName(tokens[generate ? 6 : 5])) {
                        reportError(i + 1, generate
                            ? "use ai llm generate MODEL \"PROMPT\" TOKEN_COUNT RESULT"
                            : "use ai llm predict MODEL \"PROMPT\" RESULT");
                        continue;
                    }
                    std::vector<std::string> history = aiTextTokenize(tokens[4]);
                    if (history.empty()) {
                        reportError(i + 1, "LLM prompt must contain at least one token");
                        continue;
                    }
                    std::size_t count = 1;
                    if (generate) {
                        double countValue = 0;
                        if (!parseNumber(tokens[5], countValue) || countValue < 1 || countValue > 128 ||
                            std::floor(countValue) != countValue) {
                            reportError(i + 1, "generated token count must be a whole number from 1 to 128");
                            continue;
                        }
                        count = static_cast<std::size_t>(countValue);
                    }
                    std::string generated = generate ? tokens[4] : std::string();
                    for (std::size_t step = 0; step < count; ++step) {
                        std::string next;
                        if (!aiTextSampleNext(textModel, history, trgRandomEngine, next)) break;
                        history.push_back(next);
                        if (generate) generated += " " + next;
                        else { generated = next; break; }
                        if (generated.size() > 65536) break;
                    }
                    if (!generate && generated.empty()) {
                        reportError(i + 1, "no learned next token is available for this prompt");
                        continue;
                    }
                    variables[tokens[generate ? 6 : 5]] = generated;
                    types[tokens[generate ? 6 : 5]] = "word";
                    continue;
                }
                if (operation == "vocab") {
                    if (tokens.size() != 5 || !validName(tokens[4])) {
                        reportError(i + 1, "use ai llm vocab MODEL RESULT");
                        continue;
                    }
                    std::unordered_set<std::string> unique(textModel.corpusTokens.begin(), textModel.corpusTokens.end());
                    std::vector<std::string> words(unique.begin(), unique.end());
                    std::sort(words.begin(), words.end());
                    std::string result;
                    for (const std::string& word : words) {
                        if (!result.empty()) result += ";";
                        result += word;
                    }
                    variables[tokens[4]] = result;
                    types[tokens[4]] = "word";
                    continue;
                }
                if (operation == "stats") {
                    if (tokens.size() != 5 || !validName(tokens[4])) {
                        reportError(i + 1, "use ai llm stats MODEL RESULT");
                        continue;
                    }
                    variables[tokens[4]] = "tokens=" + std::to_string(textModel.corpusTokens.size()) +
                        ";vocabulary=" + std::to_string(textModel.vocabularySize) +
                        ";order=" + std::to_string(textModel.order) +
                        ";temperature=" + std::to_string(textModel.temperature) +
                        ";top_k=" + std::to_string(textModel.topK) +
                        ";contexts=" + std::to_string(textModel.transitions.size()) +
                        ";trained=" + std::string(textModel.trained ? "true" : "false");
                    types[tokens[4]] = "word";
                    continue;
                }
                if (operation == "clear") {
                    if (tokens.size() != 4) { reportError(i + 1, "use ai llm clear MODEL"); continue; }
                    textModel.corpusTokens.clear();
                    textModel.transitions.clear();
                    textModel.vocabularySize = 0;
                    textModel.trained = false;
                    continue;
                }
                reportError(i + 1, "unknown LLM operation; use create, teach, train, configure, predict, generate, tokenize, vocab, stats, or clear", operation);
                continue;
            }
            if (action == "create") {
                if (tokens.size() != 4 || !validName(tokens[2])) {
                    reportError(i + 1, "use ai create MODEL INPUT_COUNT");
                    continue;
                }
                double inputCount = 0;
                if (!parseNumber(tokens[3], inputCount) || inputCount < 1 || inputCount > 64 ||
                    std::floor(inputCount) != inputCount) {
                    reportError(i + 1, "AI input count must be a whole number from 1 to 64", tokens[3]);
                    continue;
                }
                AiModel model;
                model.weights.resize(static_cast<std::size_t>(inputCount), 0.0);
                std::uniform_real_distribution<double> initialWeight(-0.05, 0.05);
                for (double& weight : model.weights) weight = initialWeight(trgRandomEngine);
                aiModels[tokens[2]] = std::move(model);
                appendOutput("Created AI perceptron " + tokens[2] + " with " + tokens[3] + " inputs.\r\n");
                continue;
            }
            if (action == "network") {
                if (tokens.size() != 4 || !validName(tokens[2])) {
                    reportError(i + 1, "use ai network MODEL INPUTS;HIDDEN...;1");
                    continue;
                }
                std::vector<std::size_t> topology;
                std::stringstream topologyStream(tokens[3]);
                std::string sizePart;
                bool validTopology = true;
                std::size_t totalWeights = 0;
                while (std::getline(topologyStream, sizePart, ';')) {
                    double value = 0;
                    if (!parseNumber(trim(sizePart), value) || value < 1 || value > 64 ||
                        std::floor(value) != value) {
                        validTopology = false;
                        break;
                    }
                    topology.push_back(static_cast<std::size_t>(value));
                    if (topology.size() > 6) { validTopology = false; break; }
                }
                if (!validTopology || topology.size() < 2 || topology.back() != 1) {
                    reportError(i + 1, "network topology needs 2-6 layer sizes, each 1-64, and exactly one output");
                    continue;
                }
                for (std::size_t layer = 1; layer < topology.size(); ++layer) {
                    const std::size_t connections = topology[layer - 1] * topology[layer];
                    if (connections > 100000 - std::min<std::size_t>(totalWeights, 100000)) {
                        validTopology = false;
                        break;
                    }
                    totalWeights += connections;
                }
                if (!validTopology) {
                    reportError(i + 1, "network topology exceeds the 100000-weight safety limit");
                    continue;
                }
                AiModel model;
                for (std::size_t layerIndex = 1; layerIndex < topology.size(); ++layerIndex) {
                    AiDenseLayer layer;
                    layer.inputCount = topology[layerIndex - 1];
                    layer.outputCount = topology[layerIndex];
                    layer.weights.resize(layer.inputCount * layer.outputCount);
                    layer.biases.assign(layer.outputCount, 0.0);
                    const double limit = std::sqrt(6.0 / static_cast<double>(layer.inputCount + layer.outputCount));
                    std::uniform_real_distribution<double> initialWeight(-limit, limit);
                    for (double& weight : layer.weights) weight = initialWeight(trgRandomEngine);
                    model.layers.push_back(std::move(layer));
                }
                aiModels[tokens[2]] = std::move(model);
                appendOutput("Created neural network " + tokens[2] + " with topology " + tokens[3] + ".\r\n");
                continue;
            }
            if (action == "teach") {
                if (tokens.size() != 5 || !aiModels.count(tokens[2])) {
                    reportError(i + 1, "use ai teach MODEL INPUTS EXPECTED (create the model first)");
                    continue;
                }
                std::vector<double> inputValues;
                std::stringstream inputStream(tokens[3]);
                std::string inputPart;
                bool validInputs = true;
                while (std::getline(inputStream, inputPart, ';')) {
                    double value = 0;
                    if (!parseNumber(trim(inputPart), value) || !std::isfinite(value)) { validInputs = false; break; }
                    inputValues.push_back(value);
                }
                double expected = 0;
                AiModel& model = aiModels[tokens[2]];
                const std::size_t requiredInputs = model.layers.empty()
                    ? model.weights.size() : model.layers.front().inputCount;
                if (!validInputs || inputValues.size() != requiredInputs ||
                    !parseNumber(tokens[4], expected) || (expected != 0.0 && expected != 1.0)) {
                    reportError(i + 1, "AI examples need the correct number of semicolon-separated inputs and an output of 0 or 1");
                    continue;
                }
                model.samples.push_back({std::move(inputValues), expected});
                appendOutput("Added training example to " + tokens[2] + ".\r\n");
                continue;
            }
            if (action == "train") {
                if ((tokens.size() != 4 && tokens.size() != 5) || !aiModels.count(tokens[2])) {
                    reportError(i + 1, "use ai train MODEL EPOCHS [LEARNING_RATE]");
                    continue;
                }
                AiModel& model = aiModels[tokens[2]];
                double epochsValue = 0, learningRate = 0.1;
                if (model.samples.empty() || !parseNumber(tokens[3], epochsValue) ||
                    epochsValue < 1 || epochsValue > 100000 || std::floor(epochsValue) != epochsValue ||
                    (tokens.size() == 5 && !parseNumber(tokens[4], learningRate)) ||
                    learningRate <= 0 || learningRate > 1) {
                    reportError(i + 1, "training needs examples, 1-100000 epochs, and a learning rate above 0 and at most 1");
                    continue;
                }
                if (!model.layers.empty()) {
                    aiTrainNetwork(model, static_cast<int>(epochsValue), learningRate);
                } else {
                    for (int epoch = 0; epoch < static_cast<int>(epochsValue); ++epoch) {
                        for (const AiSample& sample : model.samples) {
                            double total = model.bias;
                            for (std::size_t index = 0; index < model.weights.size(); ++index)
                                total += model.weights[index] * sample.inputs[index];
                            total = std::clamp(total, -30.0, 30.0);
                            const double prediction = 1.0 / (1.0 + std::exp(-total));
                            const double error = prediction - sample.expected;
                            for (std::size_t index = 0; index < model.weights.size(); ++index)
                                model.weights[index] -= learningRate * error * sample.inputs[index];
                            model.bias -= learningRate * error;
                        }
                    }
                }
                appendOutput("Trained " + tokens[2] + " using " + std::to_string(model.samples.size()) +
                    " examples for " + tokens[3] + " epochs.\r\n");
                continue;
            }
            if (action == "save") {
                if (tokens.size() != 4 || !aiModels.count(tokens[2])) {
                    reportError(i + 1, "use ai save MODEL FILE");
                    continue;
                }
                bool pathValid = false;
                const auto path = projectFilePath(valueFor(tokens[3], variables), pathValid);
                if (!pathValid) { reportError(i + 1, "AI model file must stay inside the project folder", tokens[3]); continue; }
                std::error_code directoryError;
                if (!path.parent_path().empty()) std::filesystem::create_directories(path.parent_path(), directoryError);
                std::ofstream output(path, std::ios::binary | std::ios::trunc);
                if (!output) { reportError(i + 1, "could not create AI model file", tokens[3]); continue; }
                const AiModel& model = aiModels.at(tokens[2]);
                output << "TRGAI2\n" << std::setprecision(17);
                if (model.layers.empty()) {
                    output << "linear\n" << model.weights.size() << ' ' << model.bias << '\n';
                    for (double weight : model.weights) output << weight << ' ';
                    output << '\n';
                } else {
                    output << "network\n" << model.layers.size() << '\n';
                    for (const AiDenseLayer& layer : model.layers) {
                        output << layer.inputCount << ' ' << layer.outputCount << '\n';
                        for (double weight : layer.weights) output << weight << ' ';
                        output << '\n';
                        for (double bias : layer.biases) output << bias << ' ';
                        output << '\n';
                    }
                }
                output << model.samples.size() << '\n';
                for (const AiSample& sample : model.samples) {
                    output << sample.inputs.size() << ' ' << sample.expected << '\n';
                    for (double value : sample.inputs) output << value << ' ';
                    output << '\n';
                }
                if (!output) reportError(i + 1, "AI model file write failed", tokens[3]);
                else appendOutput("Saved AI model " + tokens[2] + ".\r\n");
                continue;
            }
            if (action == "load") {
                if (tokens.size() != 4 || !validName(tokens[3])) {
                    reportError(i + 1, "use ai load FILE MODEL");
                    continue;
                }
                bool pathValid = false;
                const auto path = projectExistingFile(valueFor(tokens[2], variables), pathValid);
                if (!pathValid || !std::filesystem::is_regular_file(path)) {
                    reportError(i + 1, "AI model file must exist inside the project folder", tokens[2]);
                    continue;
                }
                std::ifstream input(path, std::ios::binary);
                std::string magic, kind;
                if (!(input >> magic >> kind) || magic != "TRGAI2") {
                    reportError(i + 1, "invalid or unsupported AI model file", tokens[2]);
                    continue;
                }
                AiModel loaded;
                bool validModel = true;
                if (kind == "linear") {
                    std::size_t count = 0;
                    if (!(input >> count >> loaded.bias) || count < 1 || count > 64 || !std::isfinite(loaded.bias)) validModel = false;
                    if (validModel) {
                        loaded.weights.resize(count);
                        for (double& weight : loaded.weights)
                            if (!(input >> weight) || !std::isfinite(weight)) { validModel = false; break; }
                    }
                } else if (kind == "network") {
                    std::size_t layerCount = 0, totalWeights = 0;
                    if (!(input >> layerCount) || layerCount < 1 || layerCount > 5) validModel = false;
                    std::size_t expectedInputCount = 0;
                    for (std::size_t layerIndex = 0; validModel && layerIndex < layerCount; ++layerIndex) {
                        AiDenseLayer layer;
                        if (!(input >> layer.inputCount >> layer.outputCount) ||
                            layer.inputCount < 1 || layer.inputCount > 64 ||
                            layer.outputCount < 1 || layer.outputCount > 64 ||
                            (layerIndex > 0 && layer.inputCount != expectedInputCount)) {
                            validModel = false;
                            break;
                        }
                        const std::size_t layerWeights = layer.inputCount * layer.outputCount;
                        if (layerWeights > 100000 - std::min<std::size_t>(totalWeights, 100000)) {
                            validModel = false;
                            break;
                        }
                        totalWeights += layerWeights;
                        layer.weights.resize(layerWeights);
                        layer.biases.resize(layer.outputCount);
                        for (double& weight : layer.weights)
                            if (!(input >> weight) || !std::isfinite(weight)) { validModel = false; break; }
                        for (double& bias : layer.biases)
                            if (!(input >> bias) || !std::isfinite(bias)) { validModel = false; break; }
                        if (!validModel) break;
                        expectedInputCount = layer.outputCount;
                        loaded.layers.push_back(std::move(layer));
                    }
                } else {
                    validModel = false;
                }
                std::size_t sampleCount = 0;
                if (validModel && (!(input >> sampleCount) || sampleCount > 100000)) validModel = false;
                const std::size_t requiredInputs = loaded.layers.empty()
                    ? loaded.weights.size() : loaded.layers.front().inputCount;
                for (std::size_t sampleIndex = 0; validModel && sampleIndex < sampleCount; ++sampleIndex) {
                    std::size_t inputCount = 0;
                    double expected = 0;
                    if (!(input >> inputCount >> expected) || inputCount != requiredInputs ||
                        (expected != 0.0 && expected != 1.0)) {
                        validModel = false;
                        break;
                    }
                    AiSample sample;
                    sample.inputs.resize(inputCount);
                    for (double& value : sample.inputs)
                        if (!(input >> value) || !std::isfinite(value)) { validModel = false; break; }
                    if (!validModel) break;
                    sample.expected = expected;
                    loaded.samples.push_back(std::move(sample));
                }
                input >> std::ws;
                if (!input.eof()) validModel = false;
                if (!validModel || (loaded.weights.empty() && loaded.layers.empty()) ||
                    (!loaded.layers.empty() && loaded.layers.back().outputCount != 1)) {
                    reportError(i + 1, "AI model file contains invalid dimensions, values, or trailing data", tokens[2]);
                    continue;
                }
                aiModels[tokens[3]] = std::move(loaded);
                appendOutput("Loaded AI model " + tokens[3] + ".\r\n");
                continue;
            }
            if (action == "evaluate") {
                if (tokens.size() != 5 || !validName(tokens[3]) || !validName(tokens[4]) ||
                    !aiModels.count(tokens[2])) {
                    reportError(i + 1, "use ai evaluate MODEL ACCURACY_RESULT MSE_RESULT");
                    continue;
                }
                const AiModel& model = aiModels.at(tokens[2]);
                if (model.samples.empty()) {
                    reportError(i + 1, "AI evaluation needs at least one teaching example", tokens[2]);
                    continue;
                }
                const std::size_t requiredInputs = model.layers.empty()
                    ? model.weights.size() : model.layers.front().inputCount;
                double correct = 0.0;
                double squaredError = 0.0;
                bool validEvaluation = true;
                for (const AiSample& sample : model.samples) {
                    if (sample.inputs.size() != requiredInputs) { validEvaluation = false; break; }
                    double prediction = 0.0;
                    if (!model.layers.empty()) {
                        prediction = aiNetworkPrediction(model, sample.inputs);
                    } else {
                        double total = model.bias;
                        for (std::size_t index = 0; index < model.weights.size(); ++index)
                            total += model.weights[index] * sample.inputs[index];
                        total = std::clamp(total, -30.0, 30.0);
                        prediction = 1.0 / (1.0 + std::exp(-total));
                    }
                    if (!std::isfinite(prediction)) { validEvaluation = false; break; }
                    if ((prediction >= 0.5) == (sample.expected >= 0.5)) correct += 1.0;
                    const double error = prediction - sample.expected;
                    squaredError += error * error;
                }
                if (!validEvaluation) {
                    reportError(i + 1, "AI model produced an invalid evaluation result", tokens[2]);
                    continue;
                }
                variables[tokens[3]] = correct / static_cast<double>(model.samples.size());
                types[tokens[3]] = "num";
                variables[tokens[4]] = squaredError / static_cast<double>(model.samples.size());
                types[tokens[4]] = "num";
                continue;
            }
            if (action == "predict" || action == "classify") {
                if (tokens.size() != 5 || !validName(tokens[4]) || !aiModels.count(tokens[2])) {
                    reportError(i + 1, "use ai predict MODEL INPUTS RESULT or ai classify MODEL INPUTS RESULT");
                    continue;
                }
                AiModel& model = aiModels[tokens[2]];
                std::vector<double> inputValues;
                std::stringstream inputStream(tokens[3]);
                std::string inputPart;
                bool validInputs = true;
                while (std::getline(inputStream, inputPart, ';')) {
                    double value = 0;
                    if (!parseNumber(trim(inputPart), value) || !std::isfinite(value)) { validInputs = false; break; }
                    inputValues.push_back(value);
                }
                const std::size_t requiredInputs = model.layers.empty()
                    ? model.weights.size() : model.layers.front().inputCount;
                if (!validInputs || inputValues.size() != requiredInputs) {
                    reportError(i + 1, "AI input count does not match the model");
                    continue;
                }
                double prediction = 0.0;
                if (!model.layers.empty()) {
                    prediction = aiNetworkPrediction(model, inputValues);
                } else {
                    double total = model.bias;
                    for (std::size_t index = 0; index < model.weights.size(); ++index)
                        total += model.weights[index] * inputValues[index];
                    total = std::clamp(total, -30.0, 30.0);
                    prediction = 1.0 / (1.0 + std::exp(-total));
                }
                if (action == "predict") {
                    variables[tokens[4]] = prediction;
                    types[tokens[4]] = "num";
                } else {
                    variables[tokens[4]] = prediction >= 0.5;
                    types[tokens[4]] = "toggle";
                }
                continue;
            }
            reportError(i + 1, "unknown AI action; use create, network, teach, train, predict, classify, evaluate, save, or load", action);
            continue;
        }

        if (cmd == "find" || cmd == "find_position" || cmd == "replace_text" ||
            cmd == "count_text" || cmd == "starts_with" || cmd == "ends_with") {
            const std::string source = tokens.size() > 1 ? valueFor(tokens[1], variables) : std::string();
            const std::string search = tokens.size() > 2 ? valueFor(tokens[2], variables) : std::string();
            if (cmd == "replace_text") {
                if (tokens.size() != 5 || !validName(tokens[4])) { reportError(i + 1, "use replace_text TEXT OLD_TEXT NEW_TEXT RESULT"); continue; }
                std::string result = source;
                if (!search.empty()) {
                    const std::string replacement = valueFor(tokens[3], variables);
                    std::size_t position = 0;
                    while ((position = result.find(search, position)) != std::string::npos) {
                        result.replace(position, search.size(), replacement);
                        position += replacement.size();
                    }
                }
                variables[tokens[4]] = result; types[tokens[4]] = "word";
            } else {
                if (tokens.size() != 4 || !validName(tokens[3])) {
                    reportError(i + 1, "use find TEXT SEARCH RESULT, find_position TEXT SEARCH RESULT, count_text TEXT SEARCH RESULT, starts_with TEXT PREFIX RESULT, or ends_with TEXT SUFFIX RESULT");
                    continue;
                }
                if (cmd == "find") { variables[tokens[3]] = source.find(search) != std::string::npos; types[tokens[3]] = "toggle"; }
                else if (cmd == "find_position") { const auto p = source.find(search); variables[tokens[3]] = p == std::string::npos ? -1.0 : static_cast<double>(p); types[tokens[3]] = "num"; }
                else if (cmd == "count_text") {
                    std::size_t count = 0, position = 0;
                    if (!search.empty()) while ((position = source.find(search, position)) != std::string::npos) { ++count; position += search.size(); }
                    variables[tokens[3]] = static_cast<double>(count); types[tokens[3]] = "num";
                } else if (cmd == "starts_with") { variables[tokens[3]] = source.rfind(search, 0) == 0; types[tokens[3]] = "toggle"; }
                else { variables[tokens[3]] = source.size() >= search.size() && source.compare(source.size() - search.size(), search.size(), search) == 0; types[tokens[3]] = "toggle"; }
            }
            continue;
        }

        if (cmd == "add_numbers" || cmd == "subtract_numbers" || cmd == "multiply_numbers" ||
            cmd == "divide_numbers" || cmd == "square_root" || cmd == "round_number" ||
            cmd == "absolute_number" || cmd == "minimum" || cmd == "maximum" ||
            cmd == "distance_between") {
            const bool two = cmd == "add_numbers" || cmd == "subtract_numbers" ||
                cmd == "multiply_numbers" || cmd == "divide_numbers" || cmd == "minimum" || cmd == "maximum";
            const bool distance = cmd == "distance_between";
            const std::size_t expected = distance ? 6u : (two ? 4u : 3u);
            if (tokens.size() != expected || !validName(tokens.back())) {
                reportError(i + 1, "check the numbers and result name in this command");
                continue;
            }
            std::vector<double> values;
            bool valid = true;
            for (std::size_t index = 1; index + 1 < tokens.size(); ++index) {
                double value = 0;
                if (!evaluateExpression(valueFor(tokens[index], variables), variables, value)) { valid = false; break; }
                values.push_back(value);
            }
            if (!valid) { reportError(i + 1, "this command needs valid numbers"); continue; }
            double result = 0;
            if (cmd == "add_numbers") result = values[0] + values[1];
            else if (cmd == "subtract_numbers") result = values[0] - values[1];
            else if (cmd == "multiply_numbers") result = values[0] * values[1];
            else if (cmd == "divide_numbers") {
                if (values[1] == 0) { reportError(i + 1, "cannot divide by zero"); continue; }
                result = values[0] / values[1];
            } else if (cmd == "square_root") {
                if (values[0] < 0) { reportError(i + 1, "square_root needs a number of zero or greater"); continue; }
                result = std::sqrt(values[0]);
            } else if (cmd == "round_number") result = std::round(values[0]);
            else if (cmd == "absolute_number") result = std::abs(values[0]);
            else if (cmd == "minimum") result = (std::min)(values[0], values[1]);
            else if (cmd == "maximum") result = (std::max)(values[0], values[1]);
            else result = std::hypot(values[2] - values[0], values[3] - values[1]);
            if (!std::isfinite(result)) { reportError(i + 1, "the answer is outside the supported number range"); continue; }
            variables[tokens.back()] = result; types[tokens.back()] = "num";
            continue;
        }

        if (cmd == "binary") {
            if (!binaryEnabled) { reportError(i + 1, "binary commands need add (binary)"); continue; }
            if (tokens.size()!=4) { reportError(i+1,"use binary to_bin|from_bin|to_hex|from_hex|base64_encode|base64_decode VALUE RESULT"); continue; }
            const std::string action=lower(tokens[1]), source=valueFor(tokens[2],variables);
            if(!validName(tokens[3])){reportError(i+1,"binary needs a valid result variable");continue;}
            if(action=="to_bin"){double n=0;if(!parseNumber(source,n)||n<0||n>9007199254740991.0||std::floor(n)!=n){reportError(i+1,"to_bin needs a whole number from 0 to 9007199254740991");continue;}std::uint64_t v=static_cast<std::uint64_t>(n);std::string out;do{out.insert(out.begin(),(v&1u)?'1':'0');v>>=1;}while(v);variables[tokens[3]]=out;types[tokens[3]]="word";}
            else if(action=="from_bin"){if(source.empty()||source.size()>53||source.find_first_not_of("01")!=std::string::npos){reportError(i+1,"from_bin needs 1 to 53 binary digits");continue;}std::uint64_t v=0;for(char b:source)v=(v<<1)|static_cast<unsigned>(b-'0');variables[tokens[3]]=static_cast<double>(v);types[tokens[3]]="num";}
            else if(action=="to_hex"){variables[tokens[3]]=hexEncode(source);types[tokens[3]]="word";}
            else if(action=="from_hex"){std::string out;if(!hexDecode(source,out)){reportError(i+1,"from_hex needs pairs of hexadecimal digits");continue;}variables[tokens[3]]=out;types[tokens[3]]="word";}
            else if(action=="base64_encode"){variables[tokens[3]]=base64Encode(source);types[tokens[3]]="word";}
            else if(action=="base64_decode"){bool ok=false;std::string out=base64Decode(source,ok);if(!ok){reportError(i+1,"invalid Base64 input");continue;}variables[tokens[3]]=out;types[tokens[3]]="word";}
            else reportError(i+1,"unknown binary action",action);
            continue;
        }
        if (cmd == "bit") {
            if(!binaryEnabled){reportError(i+1,"bit commands need add (binary)");continue;}
            if(tokens.size()<4||tokens.size()>5){reportError(i+1,"use bit and|or|xor|not|shift_left|shift_right A [B] RESULT");continue;}
            const std::string action=lower(tokens[1]);const bool unary=action=="not";
            if(tokens.size()!=(unary?4u:5u)||!validName(tokens.back())){reportError(i+1,"invalid bit operation arguments");continue;}
            auto read=[&](const std::string& t,std::uint32_t& v){double n=0;if(!parseNumber(valueFor(t,variables),n)||n<0||n>4294967295.0||std::floor(n)!=n)return false;v=static_cast<std::uint32_t>(n);return true;};
            std::uint32_t a=0,b=0;if(!read(tokens[2],a)||(!unary&&!read(tokens[3],b))){reportError(i+1,"bit operations need unsigned 32-bit whole numbers");continue;}
            std::uint32_t out=0;if(action=="and")out=a&b;else if(action=="or")out=a|b;else if(action=="xor")out=a^b;else if(action=="not")out=~a;
            else if(action=="shift_left"||action=="shift_right"){if(b>31){reportError(i+1,"shift amount must be 0 to 31");continue;}out=action=="shift_left"?static_cast<std::uint32_t>(a<<b):static_cast<std::uint32_t>(a>>b);}
            else{reportError(i+1,"unknown bit operation",action);continue;}variables[tokens.back()]=static_cast<double>(out);types[tokens.back()]="num";continue;
        }
        if (cmd == "checksum") {
            if(!binaryEnabled){reportError(i+1,"checksum needs add (binary)");continue;}
            if(tokens.size()!=4||!validName(tokens[3])){reportError(i+1,"use checksum crc32|fnv1a TEXT RESULT");continue;}
            const std::string action=lower(tokens[1]),source=valueFor(tokens[2],variables);std::uint32_t h=0;
            if(action=="crc32")h=trgCrc32(source);else if(action=="fnv1a"){h=2166136261u;for(unsigned char c:source){h^=c;h*=16777619u;}}else{reportError(i+1,"use crc32 or fnv1a",action);continue;}
            variables[tokens[3]]=static_cast<double>(h);types[tokens[3]]="num";continue;
        }
        if (cmd == "regex") {
            if(!regexEnabled){reportError(i+1,"regex commands need add (regex)");continue;}
            if(tokens.size()<5||tokens.size()>6||!validName(tokens.back())){reportError(i+1,"use regex match|search TEXT PATTERN RESULT or regex replace TEXT PATTERN REPLACEMENT RESULT");continue;}
            const std::string action=lower(tokens[1]),source=valueFor(tokens[2],variables),pattern=valueFor(tokens[3],variables);
            try{const std::regex re(pattern);
                if(action=="match"&&tokens.size()==5){variables[tokens[4]]=std::regex_search(source,re);types[tokens[4]]="toggle";}
                else if(action=="search"&&tokens.size()==5){std::smatch m;variables[tokens[4]]=std::regex_search(source,m,re)?static_cast<double>(m.position()):-1.0;types[tokens[4]]="num";}
                else if(action=="replace"&&tokens.size()==6){variables[tokens[5]]=std::regex_replace(source,re,valueFor(tokens[4],variables));types[tokens[5]]="word";}
                else reportError(i+1,"invalid regex action or arguments");
            }catch(const std::regex_error&){reportError(i+1,"invalid regular expression",pattern);}continue;
        }
        if (cmd == "compress") {
            if(!compressionEnabled){reportError(i+1,"compression commands need add (compression)");continue;}
            if(tokens.size()!=4||!validName(tokens[3])){reportError(i+1,"use compress encode|decode TEXT RESULT");continue;}
            const std::string action=lower(tokens[1]),source=valueFor(tokens[2],variables);
            if(action=="encode"){variables[tokens[3]]=rleEncode(source);types[tokens[3]]="word";}
            else if(action=="decode"){std::string out;if(!rleDecode(source,out)){reportError(i+1,"invalid or oversized RLE data");continue;}variables[tokens[3]]=out;types[tokens[3]]="word";}
            else reportError(i+1,"unknown compression action",action);continue;
        }

        if (cmd == "math") {
            if (!mathEnabled) { reportError(i + 1, "math commands need add (math)"); continue; }
            if (tokens.size() < 4) {
                reportError(i + 1, "use math sin/cos/tan/abs/floor/ceil/round/sqrt VALUE RESULT, min/max A B RESULT, clamp VALUE MIN MAX RESULT, or distance X1 Y1 X2 Y2 RESULT");
                continue;
            }
            const std::string operation = lower(tokens[1]);
            const std::size_t expected = operation == "min" || operation == "max" ? 5 :
                (operation == "distance" ? 7 : (operation == "clamp" ? 6 : 4));
            if (tokens.size() != expected || !validName(tokens.back())) {
                reportError(i + 1, "invalid arguments for math " + operation);
                continue;
            }
            std::vector<double> values;
            bool validValues = true;
            for (std::size_t index = 2; index + 1 < tokens.size(); ++index) {
                double value = 0;
                if (!evaluateExpression(valueFor(tokens[index], variables), variables, value)) {
                    validValues = false;
                    break;
                }
                values.push_back(value);
            }
            if (!validValues) { reportError(i + 1, "math needs valid numeric inputs"); continue; }
            double result = 0;
            if (operation == "sin") result = std::sin(values[0]);
            else if (operation == "cos") result = std::cos(values[0]);
            else if (operation == "tan") result = std::tan(values[0]);
            else if (operation == "abs") result = std::abs(values[0]);
            else if (operation == "floor") result = std::floor(values[0]);
            else if (operation == "ceil") result = std::ceil(values[0]);
            else if (operation == "round") result = std::round(values[0]);
            else if (operation == "sqrt") {
                if (values[0] < 0) { reportError(i + 1, "sqrt needs a value of zero or greater"); continue; }
                result = std::sqrt(values[0]);
            } else if (operation == "min") result = (std::min)(values[0], values[1]);
            else if (operation == "max") result = (std::max)(values[0], values[1]);
            else if (operation == "clamp") {
                if (values[1] > values[2]) { reportError(i + 1, "clamp minimum must not exceed maximum"); continue; }
                result = std::clamp(values[0], values[1], values[2]);
            } else if (operation == "distance") {
                result = std::hypot(values[2] - values[0], values[3] - values[1]);
            } else {
                reportError(i + 1, "unknown math operation", operation);
                continue;
            }
            if (!std::isfinite(result)) { reportError(i + 1, "math result is outside the supported numeric range"); continue; }
            variables[tokens.back()] = result;
            types[tokens.back()] = "num";
            continue;
        }

        if (cmd == "time") {
            if (!timeEnabled) { reportError(i + 1, "time commands need add (time)"); continue; }
            if (tokens.size() != 3 || !validName(tokens[2])) { reportError(i + 1, "use time unix|milliseconds|year|month|day|hour|minute|second RESULT"); continue; }
            const auto now = std::chrono::system_clock::now();
            const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
            const std::time_t rawTime = std::chrono::system_clock::to_time_t(now); std::tm parts{};
            #ifdef _WIN32
            localtime_s(&parts, &rawTime);
            #else
            localtime_r(&rawTime, &parts);
            #endif
            const std::string action = lower(tokens[1]);
            if (action == "unix") variables[tokens[2]] = static_cast<double>(milliseconds / 1000);
            else if (action == "milliseconds") variables[tokens[2]] = static_cast<double>(milliseconds);
            else if (action == "year") variables[tokens[2]] = static_cast<double>(parts.tm_year + 1900);
            else if (action == "month") variables[tokens[2]] = static_cast<double>(parts.tm_mon + 1);
            else if (action == "day") variables[tokens[2]] = static_cast<double>(parts.tm_mday);
            else if (action == "hour") variables[tokens[2]] = static_cast<double>(parts.tm_hour);
            else if (action == "minute") variables[tokens[2]] = static_cast<double>(parts.tm_min);
            else if (action == "second") variables[tokens[2]] = static_cast<double>(parts.tm_sec);
            else { reportError(i + 1, "unknown time action", action); continue; }
            types[tokens[2]] = "num"; continue;
        }

        if (cmd == "convert") {
            if (!convertEnabled) { reportError(i + 1, "convert commands need add (convert)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[3])) { reportError(i + 1, "use convert number|text|bool VALUE RESULT"); continue; }
            const std::string action = lower(tokens[1]), source = valueFor(tokens[2], variables);
            if (action == "number") { double number = 0; if (!parseNumber(source, number)) { reportError(i + 1, "value cannot be converted to a number", source); continue; } variables[tokens[3]] = number; types[tokens[3]] = "num"; }
            else if (action == "text") { variables[tokens[3]] = source; types[tokens[3]] = "word"; }
            else if (action == "bool") { const std::string value = lower(trim(source)); if (value == "true" || value == "1" || value == "yes" || value == "on") variables[tokens[3]] = true; else if (value == "false" || value == "0" || value == "no" || value == "off") variables[tokens[3]] = false; else { reportError(i + 1, "value cannot be converted to bool", source); continue; } types[tokens[3]] = "toggle"; }
            else { reportError(i + 1, "unknown conversion", action); }
            continue;
        }
        if (cmd == "stats") {
            if (!statsEnabled) { reportError(i + 1, "stats commands need add (stats)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[3]) || !variables.count(tokens[2]) ||
                (types[tokens[2]] != "list" && types[tokens[2]] != "num_array")) { reportError(i + 1, "use stats sum|average|min|max|median|range LIST RESULT"); continue; }
            std::vector<double> values;
            if (const auto* numericArray = std::get_if<std::vector<double>>(&variables[tokens[2]].value)) {
                values = *numericArray;
            } else if (const auto* items = std::get_if<std::vector<std::string>>(&variables[tokens[2]].value)) {
                values.reserve(items->size());
                for (const auto& item : *items) { double number = 0; if (!parseNumber(valueFor(item, variables), number) || !std::isfinite(number)) { reportError(i + 1, "stats list must contain only finite numbers", item); values.clear(); break; } values.push_back(number); }
            }
            if (values.empty()) { reportError(i + 1, "stats needs a non-empty numeric collection"); continue; }
            const std::string action = lower(tokens[1]); double result = 0;
            if (action == "sum") result = std::accumulate(values.begin(), values.end(), 0.0);
            else if (action == "average") result = std::accumulate(values.begin(), values.end(), 0.0) / static_cast<double>(values.size());
            else if (action == "min") result = *std::min_element(values.begin(), values.end());
            else if (action == "max") result = *std::max_element(values.begin(), values.end());
            else if (action == "range") result = *std::max_element(values.begin(), values.end()) - *std::min_element(values.begin(), values.end());
            else if (action == "median") { std::sort(values.begin(), values.end()); const std::size_t middle = values.size() / 2; result = values.size() % 2 ? values[middle] : (values[middle - 1] + values[middle]) / 2.0; }
            else { reportError(i + 1, "unknown stats operation", action); continue; }
            if (!std::isfinite(result)) { reportError(i + 1, "statistics result is outside the finite numeric range"); continue; }
            variables[tokens[3]] = result; types[tokens[3]] = "num"; continue;
        }

        if (cmd == "units") {
            if (!unitsEnabled) { reportError(i + 1, "units commands need add (units)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[3])) { reportError(i + 1, "use units c_to_f|f_to_c|km_to_mi|mi_to_km|m_to_ft|ft_to_m|kg_to_lb|lb_to_kg VALUE RESULT"); continue; }
            double value = 0; if (!evaluateExpression(tokens[2], variables, value)) { reportError(i + 1, "units needs a numeric value", tokens[2]); continue; }
            const std::string action = lower(tokens[1]); double result = 0;
            if (action == "c_to_f") result = value * 9.0 / 5.0 + 32.0;
            else if (action == "f_to_c") result = (value - 32.0) * 5.0 / 9.0;
            else if (action == "km_to_mi") result = value * 0.621371192237334;
            else if (action == "mi_to_km") result = value / 0.621371192237334;
            else if (action == "m_to_ft") result = value * 3.28083989501312;
            else if (action == "ft_to_m") result = value / 3.28083989501312;
            else if (action == "kg_to_lb") result = value * 2.20462262184878;
            else if (action == "lb_to_kg") result = value / 2.20462262184878;
            else { reportError(i + 1, "unknown unit conversion", action); continue; }
            variables[tokens[3]] = result; types[tokens[3]] = "num"; continue;
        }
        if (cmd == "random") {
            if (tokens.size() != 4 || !validName(tokens[3])) {
                reportError(i + 1, "use random MIN MAX RESULT");
                continue;
            }
            double minimum = 0, maximum = 0;
            if (!evaluateExpression(tokens[1], variables, minimum) ||
                !evaluateExpression(tokens[2], variables, maximum) || minimum > maximum) {
                reportError(i + 1, "random needs numeric bounds with MIN no greater than MAX");
                continue;
            }
            if (std::floor(minimum) == minimum && std::floor(maximum) == maximum &&
                minimum >= static_cast<double>(std::numeric_limits<int>::min()) &&
                maximum <= static_cast<double>(std::numeric_limits<int>::max())) {
                std::uniform_int_distribution<int> distribution(static_cast<int>(minimum), static_cast<int>(maximum));
                variables[tokens[3]] = static_cast<double>(distribution(trgRandomEngine));
            } else {
                std::uniform_real_distribution<double> distribution(minimum, maximum);
                variables[tokens[3]] = distribution(trgRandomEngine);
            }
            types[tokens[3]] = "num";
            continue;
        }

        if (cmd == "collides" || cmd == "touching") {
            if (!collisionEnabled) { reportError(i + 1, "collision helpers need add (collision)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[3])) {
                reportError(i + 1, "use collides OBJECT_A OBJECT_B RESULT");
                continue;
            }
            double ax = 0, ay = 0, aw = 0, ah = 0, bx = 0, by = 0, bw = 0, bh = 0;
            if (!uiEntityBounds(tokens[1], ax, ay, aw, ah) || !uiEntityBounds(tokens[2], bx, by, bw, bh)) {
                reportError(i + 1, "collision checks need two named UI blocks, buttons, or sprites");
                continue;
            }
            const bool overlap = ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
            variables[tokens[3]] = overlap;
            types[tokens[3]] = "toggle";
            continue;
        }
        if (cmd == "watch_collision") {
            if (!collisionEnabled) { reportError(i + 1, "collision helpers need add (collision)"); continue; }
            if (tokens.size() != 4 || !validName(tokens[3])) {
                reportError(i + 1, "use watch_collision OBJECT_A OBJECT_B RESULT");
                continue;
            }
            double x = 0, y = 0, w = 0, h = 0;
            if (!uiEntityBounds(tokens[1], x, y, w, h) || !uiEntityBounds(tokens[2], x, y, w, h)) {
                reportError(i + 1, "watch_collision needs two named UI blocks, buttons, or sprites");
                continue;
            }
            collisionWatches.push_back({tokens[1], tokens[2], tokens[3]});
            types[tokens[3]] = "toggle";
            refreshCollisionWatches(variables, types);
            continue;
        }
        if (cmd == "move_ui") {
            if (!collisionEnabled) { reportError(i + 1, "game movement helpers need add (collision)"); continue; }
            if (tokens.size() != 6 || lower(tokens[2]) != "x" || lower(tokens[4]) != "y") {
                reportError(i + 1, "use move_ui OBJECT x DX y DY");
                continue;
            }
            double dx = 0, dy = 0;
            if (!parseNumber(valueFor(tokens[3], variables), dx) || !parseNumber(valueFor(tokens[5], variables), dy)) {
                reportError(i + 1, "move_ui needs numeric x and y amounts");
                continue;
            }
            auto block = std::find_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == tokens[1]; });
            auto sprite = std::find_if(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == tokens[1]; });
            auto button = std::find_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == tokens[1]; });
            if (block != uiBlocks.end()) { block->x += dx; block->y += dy; }
            else if (sprite != uiSprites.end()) { sprite->x += dx; sprite->y += dy; }
            else if (button != uiButtons.end()) { button->x += dx; button->y += dy; }
            else { reportError(i + 1, "unknown game object", tokens[1]); continue; }
            refreshCollisionWatches(variables, types);
            continue;
        }

        if (cmd == "set_text" || cmd == "set_color") {
            if (!uiMode || tokens.size() != 3) { reportError(i + 1, "use set_text NAME VALUE or set_color NAME #RRGGBB"); continue; }
            const std::string value = valueFor(tokens[2], variables);
            bool changed = false;
            if (cmd == "set_text") {
                for (UiText& item : uiTexts) if (item.name == tokens[1]) { item.value = value; changed = true; }
                for (UiButton& item : uiButtons) if (item.name == tokens[1]) { item.label = value; changed = true; }
            } else {
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(value, red, green, blue)) { reportError(i + 1, "set_color needs a valid color", value); continue; }
                for (UiBlock& item : uiBlocks) if (item.name == tokens[1]) { item.color = value; changed = true; }
                for (UiButton& item : uiButtons) if (item.name == tokens[1]) { item.color = value; changed = true; }
            }
            if (!changed) reportError(i + 1, "unknown UI element", tokens[1]);
            continue;
        }


        if (cmd == "controls") {
            if (!controlsEnabled) { reportError(i + 1, "use add (controls) before controls settings"); continue; }
            double deadzone = 0;
            if (tokens.size()!=3 || lower(tokens[1])!="deadzone" ||
                !evaluateExpression(tokens[2], variables, deadzone) || !std::isfinite(deadzone) ||
                deadzone<0 || deadzone>0.8) {
                reportError(i + 1, "use controls deadzone VALUE (0..0.8)");
                continue;
            }
            controlsDeadzone=deadzone;
            continue;
        }

        if (cmd == "squishy" || cmd == "squish" || cmd == "squish-speed" || cmd == "squish-bounce") {
            if (!physicsEnabled) { reportError(i + 1, "squishy physics needs add (physics)"); continue; }
            if (tokens.size() != 3 || !physicsBodies.count(tokens[1])) {
                reportError(i + 1, "use squishy NAME true|false, squish NAME 0..1, squish-speed NAME VALUE, or squish-bounce NAME 0..1");
                continue;
            }
            PhysicsBody& body = physicsBodies[tokens[1]];
            const std::string value = lower(valueFor(tokens[2], variables));
            if (cmd == "squishy") {
                if (value != "true" && value != "false") { reportError(i + 1, "squishy expects true or false"); continue; }
                body.squishy = value == "true";
                if (!body.squishy) {
                    body.squishScaleX = body.squishScaleY = 1.0;
                    body.squishVelocityX = body.squishVelocityY = 0.0;
                    for (UiBlock& block : uiBlocks) if (block.name == body.name)
                        block.visualScaleX = block.visualScaleY = 1.0;
                }
            } else {
                double number = 0;
                if (!evaluateExpression(tokens[2], variables, number) || !std::isfinite(number)) {
                    reportError(i + 1, "squishy physics setting must be a finite number"); continue;
                }
                if (cmd == "squish" && number >= 0 && number <= 1) body.squishStrength = number;
                else if (cmd == "squish-speed" && number > 0 && number <= 40) body.squishSpeed = number;
                else if (cmd == "squish-bounce" && number >= 0 && number <= 1) body.squishBounce = number;
                else { reportError(i + 1, "squish strength/bounce must be 0..1 and squish-speed must be greater than 0 and at most 40"); continue; }
            }
            continue;
        }

        if (cmd == "physics") {
            if (!physicsEnabled) { reportError(i + 1, "physics commands need add (physics)"); continue; }
            if (tokens.size() < 2) { reportError(i + 1, "use physics body|solid|trigger|velocity|gravity|drag|bounce|position|drag_launch|joint|rope|spring|constraint_remove|reset|freeze|unfreeze|remove|step"); continue; }
            const std::string action = lower(tokens[1]);
            if (action == "body" || action == "solid" || action == "trigger") {
                if (tokens.size() != 3 || !validName(tokens[2])) {
                    reportError(i + 1, "use physics body|solid|trigger OBJECT");
                    continue;
                }
                double x = 0, y = 0, w = 0, h = 0;
                if (!uiEntityBounds(tokens[2], x, y, w, h)) {
                    reportError(i + 1, "physics needs an existing named UI block, button, or sprite", tokens[2]);
                    continue;
                }
                PhysicsBody body;
                body.name = tokens[2];
                body.dynamic = action == "body";
                body.solid = action == "solid" || action == "body";
                body.trigger = action == "trigger";
                physicsBodies[body.name] = body;
                continue;
            }

            if (action == "joint" || action == "rope" || action == "spring") {
                const bool spring = action == "spring";
                if ((!spring && tokens.size() != 5 && tokens.size() != 6) ||
                    (spring && tokens.size() != 8) ||
                    !validName(tokens[2]) || tokens[3] == tokens[4] ||
                    !physicsBodies.count(tokens[3]) || !physicsBodies.count(tokens[4])) {
                    reportError(i + 1, spring
                        ? "use physics spring NAME BODY_A BODY_B LENGTH STIFFNESS DAMPING"
                        : "use physics joint|rope NAME BODY_A BODY_B [LENGTH]");
                    continue;
                }
                double ax=0, ay=0, aw=0, ah=0, bx=0, by=0, bw=0, bh=0;
                if (!uiEntityBounds(tokens[3], ax, ay, aw, ah) ||
                    !uiEntityBounds(tokens[4], bx, by, bw, bh)) {
                    reportError(i + 1, "physics constraints need two existing UI bodies");
                    continue;
                }
                const double currentLength = std::hypot((bx+bw*0.5)-(ax+aw*0.5),
                                                         (by+bh*0.5)-(ay+ah*0.5));
                PhysicsConstraint constraint;
                constraint.name = tokens[2];
                constraint.first = tokens[3];
                constraint.second = tokens[4];
                constraint.kind = spring ? PhysicsConstraintKind::Spring :
                    (action == "rope" ? PhysicsConstraintKind::Rope : PhysicsConstraintKind::Distance);
                constraint.restLength = currentLength;
                if (tokens.size() == 6 && !spring) {
                    if (!evaluateExpression(tokens[5], variables, constraint.restLength) ||
                        !std::isfinite(constraint.restLength) || constraint.restLength < 0) {
                        reportError(i + 1, "constraint length must be a finite non-negative number");
                        continue;
                    }
                }
                if (spring) {
                    if (!evaluateExpression(tokens[5], variables, constraint.restLength) ||
                        !evaluateExpression(tokens[6], variables, constraint.stiffness) ||
                        !evaluateExpression(tokens[7], variables, constraint.damping) ||
                        !std::isfinite(constraint.restLength) || constraint.restLength < 0 ||
                        !std::isfinite(constraint.stiffness) || constraint.stiffness < 0 || constraint.stiffness > 5000 ||
                        !std::isfinite(constraint.damping) || constraint.damping < 0 || constraint.damping > 100) {
                        reportError(i + 1, "spring needs LENGTH >= 0, STIFFNESS 0..5000 and DAMPING 0..100");
                        continue;
                    }
                }
                physicsConstraints[constraint.name] = std::move(constraint);
                continue;
            }
            if (action == "constraint_remove") {
                if (tokens.size() != 3 || !physicsConstraints.erase(tokens[2])) {
                    reportError(i + 1, "use physics constraint_remove CONSTRAINT_NAME");
                }
                continue;
            }
            if (action == "reset") {
                if (tokens.size() != 3 || !physicsBodies.count(tokens[2])) {
                    reportError(i + 1, "use physics reset BODY");
                    continue;
                }
                PhysicsBody& body = physicsBodies[tokens[2]];
                body.vx = body.vy = 0;
                body.frozen = false;
                body.dragLaunching = false;
                body.launched = false;
                continue;
            }
            if (action == "drag_launch") {
                if (tokens.size() != 4 || !physicsBodies.count(tokens[2]) || !physicsBodies[tokens[2]].dynamic) {
                    reportError(i + 1, "use physics drag_launch BODY MAX_SPEED");
                    continue;
                }
                double limit = 0;
                if (!evaluateExpression(tokens[3], variables, limit) || !std::isfinite(limit) || limit <= 0) {
                    reportError(i + 1, "drag launch speed limit must be greater than zero");
                    continue;
                }
                PhysicsBody& body = physicsBodies[tokens[2]];
                body.dragLaunch = true;
                body.launchSpeedLimit = limit;
                body.launched = false;
                body.dragLaunching = false;
                body.vx = body.vy = 0;
                continue;
            }
            if (action == "freeze" || action == "unfreeze") {
                if (tokens.size() != 3 || !physicsBodies.count(tokens[2])) {
                    reportError(i + 1, "use physics freeze|unfreeze BODY");
                    continue;
                }
                PhysicsBody& body = physicsBodies[tokens[2]];
                body.frozen = action == "freeze";
                if (body.frozen) body.vx = body.vy = 0;
                continue;
            }
            if (action == "remove") {
                if (tokens.size() != 3) { reportError(i + 1, "use physics remove OBJECT"); continue; }
                physicsBodies.erase(tokens[2]);
                for (auto it = physicsConstraints.begin(); it != physicsConstraints.end();) {
                    if (it->second.first == tokens[2] || it->second.second == tokens[2]) it = physicsConstraints.erase(it);
                    else ++it;
                }
                continue;
            }
            if (action == "position") {
                if (tokens.size() != 5 || !physicsBodies.count(tokens[2])) {
                    reportError(i + 1, "use physics position BODY X Y");
                    continue;
                }
                double x = 0, y = 0;
                if (!evaluateExpression(tokens[3], variables, x) || !evaluateExpression(tokens[4], variables, y) ||
                    !setUiEntityPosition(tokens[2], x, y)) {
                    reportError(i + 1, "physics position needs a registered UI body and numeric coordinates");
                    continue;
                }
                refreshCollisionWatches(variables, types);
                continue;
            }
            if (action == "step" || action == "update") {
                if (tokens.size() != 3) { reportError(i + 1, "use physics step SECONDS"); continue; }
                double seconds = 0;
                if (!evaluateExpression(tokens[2], variables, seconds) || !std::isfinite(seconds) || seconds <= 0 || seconds > 0.1) {
                    reportError(i + 1, "physics step needs a time greater than 0 and no more than 0.1 seconds");
                    continue;
                }
                physicsStep(seconds, variables, types);
                continue;
            }
            if (tokens.size() < 4 || !physicsBodies.count(tokens[2])) {
                reportError(i + 1, "physics setting needs a registered body; use physics body or physics solid first", tokens.size() > 2 ? tokens[2] : "");
                continue;
            }
            PhysicsBody& body = physicsBodies[tokens[2]];
            if (action == "velocity") {
                if (tokens.size() != 5 || !body.dynamic) { reportError(i + 1, "use physics velocity BODY VX VY on a dynamic body"); continue; }
                if (!evaluateExpression(tokens[3], variables, body.vx) || !evaluateExpression(tokens[4], variables, body.vy)) {
                    reportError(i + 1, "physics velocity needs numeric VX and VY"); continue;
                }
            } else if (action == "gravity" || action == "drag" || action == "bounce") {
                if (tokens.size() != 4) { reportError(i + 1, "use physics gravity|drag|bounce BODY VALUE"); continue; }
                double value = 0;
                if (!evaluateExpression(tokens[3], variables, value) || !std::isfinite(value)) {
                    reportError(i + 1, "physics setting needs a finite number"); continue;
                }
                if (action == "gravity") body.gravity = value;
                else if (action == "drag" && value >= 0) body.drag = value;
                else if (action == "bounce" && value >= 0) body.restitution = value;
                else { reportError(i + 1, "physics drag and bounce must be zero or greater"); continue; }
            } else {
                reportError(i + 1, "unknown physics operation", action);
            }
            continue;
        }

        if (cmd == "dictionary") {
            if (tokens.size() != 2 || !validName(tokens[1])) {
                reportError(i + 1, "use dictionary NAME");
                continue;
            }
            variables[tokens[1]] = std::make_shared<DictionaryData>();
            types[tokens[1]] = "dictionary";
            continue;
        }
        if (cmd == "dict_set" || cmd == "dict_get" || cmd == "dict_has" ||
            cmd == "dict_remove" || cmd == "dict_keys" || cmd == "dict_count") {
            const std::size_t expected = cmd == "dict_set" || cmd == "dict_get" || cmd == "dict_has" ? 4 : 3;
            if (tokens.size() != expected || !variables.count(tokens[1]) ||
                !types.count(tokens[1]) || types[tokens[1]] != "dictionary") {
                reportError(i + 1, "use dictionary NAME, then dict_set/get/has/remove/keys/count");
                continue;
            }
            auto* pointer = std::get_if<std::shared_ptr<DictionaryData>>(&variables[tokens[1]].value);
            if (!pointer || !*pointer) { reportError(i + 1, "dictionary value is invalid", tokens[1]); continue; }
            auto& entries = (*pointer)->values;
            if (cmd == "dict_set") {
                const std::string key = valueFor(tokens[2], variables);
                const std::string raw = valueFor(tokens[3], variables);
                VariableValue assigned;
                if (variables.count(tokens[3])) assigned = variables[tokens[3]];
                else if (lower(raw) == "true" || lower(raw) == "false") assigned = (lower(raw) == "true");
                else {
                    double numeric = 0;
                    if (parseNumber(raw, numeric)) assigned = numeric;
                    else assigned = raw;
                }
                if (!dictionarySetPath(*pointer, key, assigned)) {
                    reportError(i + 1, "nested dictionary path crosses a non-dictionary value", key);
                    continue;
                }
            } else if (cmd == "dict_get") {
                const std::string key = valueFor(tokens[2], variables);
                VariableValue retrieved;
                if (!dictionaryGetPath(*pointer, key, retrieved)) {
                    reportError(i + 1, "dictionary key or nested path was not found", key);
                    continue;
                }
                if (!validName(tokens[3])) { reportError(i + 1, "dict_get needs a destination variable", tokens[3]); continue; }
                variables[tokens[3]] = retrieved;
                types[tokens[3]] = runtimeTypeName(retrieved);
            } else if (cmd == "dict_has") {
                if (!validName(tokens[3])) { reportError(i + 1, "dict_has needs a result variable", tokens[3]); continue; }
                VariableValue ignored;
                variables[tokens[3]] = dictionaryGetPath(*pointer, valueFor(tokens[2], variables), ignored);
                types[tokens[3]] = "toggle";
            } else if (cmd == "dict_remove") {
                dictionaryRemovePath(*pointer, valueFor(tokens[2], variables));
            } else if (cmd == "dict_count") {
                if (!validName(tokens[2])) { reportError(i + 1, "dict_count needs a result variable", tokens[2]); continue; }
                variables[tokens[2]] = static_cast<double>(entries.size());
                types[tokens[2]] = "num";
            } else {
                if (!validName(tokens[2])) { reportError(i + 1, "dict_keys needs a destination list", tokens[2]); continue; }
                VariableList keys;
                keys.reserve(entries.size());
                std::vector<std::string> sortedKeys;
                for (const auto& entry : entries) sortedKeys.push_back(entry.first);
                std::sort(sortedKeys.begin(), sortedKeys.end());
                for (const auto& key : sortedKeys) keys.push_back(std::make_shared<VariableValue>(key));
                variables[tokens[2]] = std::move(keys);
                types[tokens[2]] = "list";
            }
            continue;
        }

        if (cmd == "stack" || cmd == "queue") {
            if (tokens.size() != 2 || !validName(tokens[1])) {
                reportError(i + 1, "use stack NAME or queue NAME");
                continue;
            }
            if (cmd == "queue") variables[tokens[1]].value = std::make_shared<QueueData>();
            else variables[tokens[1]].value = VariableList{};
            types[tokens[1]] = cmd;
            continue;
        }
        if (cmd == "set_create") {
            if (tokens.size() != 2 || !validName(tokens[1])) {
                reportError(i + 1, "use set_create NAME");
                continue;
            }
            variables[tokens[1]] = std::make_shared<DictionaryData>();
            types[tokens[1]] = "set";
            continue;
        }
        if (cmd == "set_add" || cmd == "set_has" || cmd == "set_remove" || cmd == "set_count") {
            const std::size_t expected = cmd == "set_has" ? 4 : 3;
            if (tokens.size() != expected || !variables.count(tokens[1]) ||
                !types.count(tokens[1]) || types[tokens[1]] != "set") {
                reportError(i + 1, "use set_create NAME, then set_add/set_has/set_remove/set_count");
                continue;
            }
            auto* pointer = std::get_if<std::shared_ptr<DictionaryData>>(&variables[tokens[1]].value);
            if (!pointer || !*pointer) { reportError(i + 1, "set storage is invalid", tokens[1]); continue; }
            VariableValue item;
            const auto existing = variables.find(tokens[2]);
            if (existing != variables.end()) item = existing->second;
            else {
                const std::string raw = valueFor(tokens[2], variables);
                double number = 0;
                if (lower(raw) == "true" || lower(raw) == "false") item = lower(raw) == "true";
                else if (parseNumber(raw, number)) item = number;
                else item = raw;
            }
            const std::string key = runtimeTypeName(item) + "\x1f" + static_cast<std::string>(item);
            if (cmd == "set_add") (*pointer)->values[key] = item;
            else if (cmd == "set_remove") (*pointer)->values.erase(key);
            else if (cmd == "set_has") {
                if (!validName(tokens[3])) { reportError(i + 1, "set_has needs a result variable"); continue; }
                variables[tokens[3]] = (*pointer)->values.count(key) != 0;
                types[tokens[3]] = "toggle";
            } else {
                if (!validName(tokens[2])) { reportError(i + 1, "set_count needs a result variable"); continue; }
                variables[tokens[2]] = static_cast<double>((*pointer)->values.size());
                types[tokens[2]] = "num";
            }
            continue;
        }
        if (cmd == "stack_push" || cmd == "stack_pop" || cmd == "stack_peek" ||
            cmd == "queue_enqueue" || cmd == "queue_dequeue" || cmd == "queue_peek") {
            const bool adding = cmd == "stack_push" || cmd == "queue_enqueue";
            const std::string requiredType = cmd.rfind("stack_", 0) == 0 ? "stack" : "queue";
            if (tokens.size() != 3 || !variables.count(tokens[1]) ||
                !types.count(tokens[1]) || types[tokens[1]] != requiredType) {
                reportError(i + 1, "collection operation needs a matching stack or queue");
                continue;
            }
            VariableList* items = std::get_if<VariableList>(&variables[tokens[1]].value);
            std::shared_ptr<QueueData>* queueStorage = nullptr;
            if (requiredType == "queue") {
                queueStorage = std::get_if<std::shared_ptr<QueueData>>(&variables[tokens[1]].value);
                if (queueStorage && *queueStorage) items = &(*queueStorage)->items;
            }
            if (!items || (requiredType == "queue" && (!queueStorage || !*queueStorage))) {
                reportError(i + 1, "collection storage is invalid", tokens[1]);
                continue;
            }
            if (adding) {
                VariableValue added;
                const auto existing = variables.find(tokens[2]);
                if (existing != variables.end()) added = existing->second;
                else {
                    const std::string raw = valueFor(tokens[2], variables);
                    double numeric = 0;
                    if (lower(raw) == "true" || lower(raw) == "false") added = lower(raw) == "true";
                    else if (parseNumber(raw, numeric)) added = numeric;
                    else added = raw;
                }
                items->push_back(std::make_shared<VariableValue>(std::move(added)));
            } else {
                std::size_t queueHead = 0;
                if (queueStorage) {
                    auto& storedHead = (*queueStorage)->head;
                    // Reclaim consumed storage only occasionally. This keeps
                    // each dequeue O(1) on average without sacrificing locality.
                    if (storedHead >= 64 && storedHead * 2 >= items->size()) {
                        items->erase(items->begin(), items->begin() + static_cast<std::ptrdiff_t>(storedHead));
                        storedHead = 0;
                    }
                    queueHead = storedHead;
                }
                if (queueHead >= items->size()) {
                    if (queueStorage) (*queueStorage)->head = 0;
                    reportError(i + 1, "cannot read an empty collection", tokens[1]);
                    continue;
                }
                if (!validName(tokens[2])) { reportError(i + 1, "collection read needs a destination variable"); continue; }
                const std::size_t index = requiredType == "queue" ? queueHead : items->size() - 1;
                if (!items->at(index)) { reportError(i + 1, "collection item is invalid"); continue; }
                variables[tokens[2]] = *items->at(index);
                types[tokens[2]] = runtimeTypeName(*items->at(index));
                if (cmd == "stack_pop") {
                    items->pop_back();
                } else if (cmd == "queue_dequeue") {
                    auto& storedHead = (*queueStorage)->head;
                    ++storedHead;
                    if (storedHead == items->size()) {
                        items->clear();
                        storedHead = 0;
                    }
                }
            }
            continue;
        }

        if (cmd == "num_array" || cmd == "num_array_push" || cmd == "num_array_get" ||
            cmd == "num_array_set" || cmd == "num_array_length" || cmd == "num_array_sum") {
            if (cmd == "num_array") {
                if (tokens.size() != 2 || !validName(tokens[1])) {
                    reportError(i + 1, "use num_array NAME");
                    continue;
                }
                variables[tokens[1]].value = std::vector<double>{};
                types[tokens[1]] = "num_array";
                continue;
            }
            const std::size_t expected = cmd == "num_array_push" || cmd == "num_array_set" ? 3 :
                (cmd == "num_array_get" ? 4 : 3);
            if (tokens.size() != expected || !variables.count(tokens[1]) ||
                !types.count(tokens[1]) || types[tokens[1]] != "num_array") {
                reportError(i + 1, "use num_array_push NAME VALUE, num_array_get NAME INDEX RESULT, num_array_set NAME INDEX VALUE, num_array_length NAME RESULT, or num_array_sum NAME RESULT");
                continue;
            }
            auto* values = std::get_if<std::vector<double>>(&variables[tokens[1]].value);
            if (!values) { reportError(i + 1, "numeric array storage is invalid", tokens[1]); continue; }
            if (cmd == "num_array_push") {
                double number = 0;
                if (!parseNumber(valueFor(tokens[2], variables), number) || !std::isfinite(number)) {
                    reportError(i + 1, "numeric array values must be finite numbers", tokens[2]);
                    continue;
                }
                values->push_back(number);
            } else if (cmd == "num_array_get" || cmd == "num_array_set") {
                double parsedIndex = 0;
                if (!parseNumber(valueFor(tokens[2], variables), parsedIndex) ||
                    !std::isfinite(parsedIndex) || parsedIndex < 0 ||
                    std::floor(parsedIndex) != parsedIndex ||
                    parsedIndex >= static_cast<double>(values->size())) {
                    reportError(i + 1, "numeric array index is out of range", tokens[2]);
                    continue;
                }
                const std::size_t index = static_cast<std::size_t>(parsedIndex);
                if (cmd == "num_array_get") {
                    if (!validName(tokens[3])) { reportError(i + 1, "numeric array get needs a result variable", tokens[3]); continue; }
                    variables[tokens[3]] = (*values)[index];
                    types[tokens[3]] = "num";
                } else {
                    double number = 0;
                    if (!parseNumber(valueFor(tokens[3], variables), number) || !std::isfinite(number)) {
                        reportError(i + 1, "numeric array values must be finite numbers", tokens[3]);
                        continue;
                    }
                    (*values)[index] = number;
                }
            } else {
                if (!validName(tokens[2])) { reportError(i + 1, "numeric array operation needs a result variable", tokens[2]); continue; }
                double result = static_cast<double>(values->size());
                if (cmd == "num_array_sum") result = std::accumulate(values->begin(), values->end(), 0.0);
                if (!std::isfinite(result)) { reportError(i + 1, "numeric array sum is outside the finite numeric range"); continue; }
                variables[tokens[2]] = result;
                types[tokens[2]] = "num";
            }
            continue;
        }

        if (cmd == "list") {
            if (tokens.size() < 2 || !validName(tokens[1])) { reportError(i + 1, "use list NAME [VALUE, VALUE]", "list"); continue; }
            VariableList items;
            const std::size_t namePosition = positionAfterArgument(line, tokens[1]);
            if (namePosition == std::string::npos) { reportError(i + 1, "list needs a valid name", tokens[1]); continue; }
            std::string initial = trim(line.substr(namePosition));
            if (!initial.empty() && initial.front() == '=') {
                initial = trim(initial.substr(1));
                for (const std::string& item : tokenize(initial)) {
                    if (variables.count(item)) items.push_back(std::make_shared<VariableValue>(variables[item]));
                    else if (lower(item) == "true" || lower(item) == "false")
                        items.push_back(std::make_shared<VariableValue>(lower(item) == "true"));
                    else {
                        double numeric = 0;
                        if (parseNumber(item, numeric)) items.push_back(std::make_shared<VariableValue>(numeric));
                        else items.push_back(std::make_shared<VariableValue>(item));
                    }
                }
            }
            variables[tokens[1]] = std::move(items);
            types[tokens[1]] = "list";
            continue;
        }

        if (cmd == "sort" || cmd == "reverse" || cmd == "unique") {
            const bool validArguments = cmd == "sort"
                ? (tokens.size() == 2 || tokens.size() == 3)
                : tokens.size() == 2;
            if (!validArguments || !variables.count(tokens[1]) ||
                !types.count(tokens[1]) || types[tokens[1]] != "list") {
                reportError(i + 1, "use sort LIST [asc|desc], reverse LIST, or unique LIST");
                continue;
            }
            auto* items = std::get_if<VariableList>(&variables[tokens[1]].value);
            if (!items) { reportError(i + 1, "variable is not a list", tokens[1]); continue; }
            if (cmd == "reverse") {
                std::reverse(items->begin(), items->end());
            } else if (cmd == "unique") {
                std::unordered_set<std::string> seen;
                VariableList result;
                result.reserve(items->size());
                for (const auto& item : *items) {
                    if (!item) continue;
                    const std::string key = runtimeTypeName(*item) + "\x1f" + static_cast<std::string>(*item);
                    if (seen.insert(key).second) result.push_back(item);
                }
                *items = std::move(result);
            } else {
                const bool descending = tokens.size() == 3 && lower(tokens[2]) == "desc";
                const bool numeric = std::all_of(items->begin(), items->end(), [](const auto& item) {
                    return item && isNumericValue(*item);
                });
                std::stable_sort(items->begin(), items->end(), [&](const auto& left, const auto& right) {
                    if (!left || !right) return static_cast<bool>(left);
                    if (numeric) {
                        const double first = numericValue(*left);
                        const double second = numericValue(*right);
                        return descending ? first > second : first < second;
                    }
                    const std::string first = lower(static_cast<std::string>(*left));
                    const std::string second = lower(static_cast<std::string>(*right));
                    return descending ? first > second : first < second;
                });
            }
            continue;
        }
        if (cmd == "map" || cmd == "filter") {
            if (tokens.size() != 4 || !validName(tokens[3]) ||
                !variables.count(tokens[1]) || !types.count(tokens[1]) || types[tokens[1]] != "list") {
                reportError(i + 1, "use map LIST FUNCTION RESULT or filter LIST FUNCTION RESULT");
                continue;
            }
            auto* sourceItems = std::get_if<VariableList>(&variables[tokens[1]].value);
            if (!sourceItems) { reportError(i + 1, "map/filter needs a list", tokens[1]); continue; }
            const std::string callbackName = lower(valueFor(tokens[2], variables));
            if (!userFunctions.count(callbackName)) {
                reportError(i + 1, "map/filter callback function was not found", callbackName);
                continue;
            }
            const VariableList inputItems = *sourceItems;
            VariableList outputItems;
            outputItems.reserve(inputItems.size());
            const std::string itemName = "__trg_map_item";
            const std::string resultName = "__trg_map_result";
            const auto itemSaved = variables.find(itemName);
            const bool hadItem = itemSaved != variables.end();
            VariableValue oldItem;
            if (hadItem) oldItem = itemSaved->second;
            const auto itemTypeSaved = types.find(itemName);
            const bool hadItemType = itemTypeSaved != types.end();
            const std::string oldItemType = hadItemType ? itemTypeSaved->second : "";
            const auto resultSaved = variables.find(resultName);
            const bool hadResult = resultSaved != variables.end();
            VariableValue oldResult;
            if (hadResult) oldResult = resultSaved->second;
            const auto resultTypeSaved = types.find(resultName);
            const bool hadResultType = resultTypeSaved != types.end();
            const std::string oldResultType = hadResultType ? resultTypeSaved->second : "";
            auto restoreTemporaries = [&]() {
                if (hadItem) variables[itemName] = oldItem; else variables.erase(itemName);
                if (hadItemType) types[itemName] = oldItemType; else types.erase(itemName);
                if (hadResult) variables[resultName] = oldResult; else variables.erase(resultName);
                if (hadResultType) types[resultName] = oldResultType; else types.erase(resultName);
            };
            bool callbackFailed = false;
            try {
                for (const auto& item : inputItems) {
                    if (!item) continue;
                    variables[itemName] = *item;
                    types[itemName] = runtimeTypeName(*item);
                    variables.erase(resultName);
                    types.erase(resultName);
                    const std::vector<std::string> callbackProgram = {
                        callbackName + " " + itemName + " -> " + resultName
                    };
                    Flow callbackFlow;
                    executeBlock(callbackProgram, 0, callbackProgram.size(), variables, types, defaults,
                                 callbackFlow, manualMode, uiMode);
                    if (callbackFlow.stopped) { flow.stopped = true; callbackFailed = true; break; }
                    if (!variables.count(resultName)) {
                        reportError(i + 1, "map/filter callback did not return a value", callbackName);
                        callbackFailed = true;
                        break;
                    }
                    const VariableValue mapped = variables[resultName];
                    if (cmd == "map") outputItems.push_back(std::make_shared<VariableValue>(mapped));
                    else {
                        const auto* accepted = std::get_if<bool>(&mapped.value);
                        if (!accepted) {
                            reportError(i + 1, "filter callback must return true or false", callbackName);
                            callbackFailed = true;
                            break;
                        }
                        if (*accepted) outputItems.push_back(std::make_shared<VariableValue>(*item));
                    }
                }
            } catch (...) {
                restoreTemporaries();
                throw;
            }
            restoreTemporaries();
            if (!callbackFailed) {
                variables[tokens[3]] = std::move(outputItems);
                types[tokens[3]] = "list";
            }
            if (flow.stopped) return;
            continue;
        }

        if (cmd == "push" || cmd == "get" || cmd == "remove") {
            if (tokens.size() != (cmd == "get" ? 4u : 3u) || !variables.count(tokens[1]) || types[tokens[1]] != "list") {
                reportError(i + 1, cmd == "push" ? "use push LIST VALUE" : (cmd == "get" ? "use get LIST INDEX VARIABLE" : "use remove LIST INDEX"));
                continue;
            }
            auto* items = std::get_if<VariableList>(&variables[tokens[1]].value);
            if (!items) { reportError(i + 1, "variable is not a list", tokens[1]); continue; }
            if (cmd == "push") {
                if (variables.count(tokens[2])) items->push_back(std::make_shared<VariableValue>(variables[tokens[2]]));
                else if (lower(tokens[2]) == "true" || lower(tokens[2]) == "false")
                    items->push_back(std::make_shared<VariableValue>(lower(tokens[2]) == "true"));
                else {
                    double numeric = 0;
                    if (parseNumber(valueFor(tokens[2], variables), numeric)) items->push_back(std::make_shared<VariableValue>(numeric));
                    else items->push_back(std::make_shared<VariableValue>(valueFor(tokens[2], variables)));
                }
            }
            else {
                double parsedIndex = 0;
                if (!parseNumber(valueFor(tokens[2], variables), parsedIndex) || parsedIndex < 0 ||
                    parsedIndex >= static_cast<double>(items->size())) { reportError(i + 1, "list index is out of range", tokens[2]); continue; }
                const std::size_t index = static_cast<std::size_t>(parsedIndex);
                if (cmd == "get") {
                    if (!validName(tokens[3])) { reportError(i + 1, "get needs a valid destination variable", tokens[3]); continue; }
                    if (!(*items)[index]) { reportError(i + 1, "list item is invalid", tokens[2]); continue; }
                    variables[tokens[3]] = *(*items)[index];
                    types[tokens[3]] = runtimeTypeName(*(*items)[index]);
                } else items->erase(items->begin() + static_cast<std::ptrdiff_t>(index));
            }
            continue;
        }

        if (cmd == "pop" || cmd == "insert" || cmd == "index_of" || cmd == "split" || cmd == "join" || cmd == "trim" || cmd == "substring") {
            const std::size_t expected = cmd == "pop" || cmd == "trim" ? 3 :
                (cmd == "insert" || cmd == "index_of" || cmd == "split" ? 4 :
                 (cmd == "substring" ? 5 : 4));
            if (tokens.size() != expected || (cmd != "insert" && !validName(tokens.back()))) {
                reportError(i + 1, "invalid arguments for " + cmd, cmd);
                continue;
            }

            if (cmd == "pop" || cmd == "insert" || cmd == "join") {
                if (!variables.count(tokens[1]) || types[tokens[1]] != "list") {
                    reportError(i + 1, cmd + " needs a list variable", tokens[1]);
                    continue;
                }
                auto* items = std::get_if<VariableList>(&variables[tokens[1]].value);
                if (!items) { reportError(i + 1, "variable is not a list", tokens[1]); continue; }
                if (cmd == "pop") {
                    if (items->empty()) { reportError(i + 1, "cannot pop an empty list", tokens[1]); continue; }
                    if (!items->back()) { reportError(i + 1, "list item is invalid", tokens[1]); continue; }
                    variables[tokens[2]] = *items->back();
                    types[tokens[2]] = runtimeTypeName(*items->back());
                    items->pop_back();
                } else if (cmd == "insert") {
                    double parsedIndex = 0;
                    if (!parseNumber(valueFor(tokens[2], variables), parsedIndex) || parsedIndex < 0 ||
                        parsedIndex > static_cast<double>(items->size()) || std::floor(parsedIndex) != parsedIndex) {
                        reportError(i + 1, "insert index must be a whole number from 0 to list length", tokens[2]);
                        continue;
                    }
                    VariableValue inserted;
                    if (variables.count(tokens[3])) inserted = variables[tokens[3]];
                    else {
                        const std::string raw = valueFor(tokens[3], variables);
                        double numeric = 0;
                        if (lower(raw) == "true" || lower(raw) == "false") inserted = lower(raw) == "true";
                        else if (parseNumber(raw, numeric)) inserted = numeric;
                        else inserted = raw;
                    }
                    items->insert(items->begin() + static_cast<std::ptrdiff_t>(parsedIndex),
                                  std::make_shared<VariableValue>(std::move(inserted)));
                } else {
                    const std::string delimiter = valueFor(tokens[2], variables);
                    std::string joined;
                    for (std::size_t n = 0; n < items->size(); ++n) {
                        if (n) joined += delimiter;
                        if ((*items)[n]) joined += static_cast<std::string>(*(*items)[n]);
                    }
                    variables[tokens[3]] = joined;
                    types[tokens[3]] = "word";
                }
                continue;
            }

            if (cmd == "index_of") {
                const std::string source = valueFor(tokens[1], variables);
                const std::string search = valueFor(tokens[2], variables);
                const auto found = source.find(search);
                variables[tokens[3]] = found == std::string::npos ? -1.0 : static_cast<double>(found);
                types[tokens[3]] = "num";
                continue;
            }

            if (cmd == "split") {
                const std::string source = valueFor(tokens[1], variables);
                const std::string delimiter = valueFor(tokens[2], variables);
                if (delimiter.empty()) { reportError(i + 1, "split delimiter cannot be empty", tokens[2]); continue; }
                VariableList parts;
                std::size_t begin = 0;
                std::size_t found = 0;
                while ((found = source.find(delimiter, begin)) != std::string::npos) {
                    parts.push_back(std::make_shared<VariableValue>(source.substr(begin, found - begin)));
                    begin = found + delimiter.size();
                }
                parts.push_back(std::make_shared<VariableValue>(source.substr(begin)));
                variables[tokens[3]] = std::move(parts);
                types[tokens[3]] = "list";
                continue;
            }

            if (cmd == "trim") {
                variables[tokens[2]] = trim(valueFor(tokens[1], variables));
                types[tokens[2]] = "word";
                continue;
            }

            if (cmd == "substring") {
                const std::string source = valueFor(tokens[1], variables);
                double startValue = 0, lengthValue = 0;
                if (!parseNumber(valueFor(tokens[2], variables), startValue) ||
                    !parseNumber(valueFor(tokens[3], variables), lengthValue) ||
                    startValue < 0 || lengthValue < 0 ||
                    std::floor(startValue) != startValue || std::floor(lengthValue) != lengthValue ||
                    startValue > static_cast<double>(source.size())) {
                    reportError(i + 1, "substring needs non-negative whole-number START and LENGTH values", cmd);
                    continue;
                }
                variables[tokens[4]] = source.substr(static_cast<std::size_t>(startValue), static_cast<std::size_t>(lengthValue));
                types[tokens[4]] = "word";
                continue;
            }
        }

        if (cmd == "upper" || cmd == "lower" || cmd == "length" || cmd == "contains" || cmd == "replace") {
            const std::size_t expected = cmd == "replace" ? 5 : (cmd == "contains" ? 4 : 3);
            if (tokens.size() != expected || !validName(tokens.back())) {
                reportError(i + 1, cmd == "replace" ? "use replace VALUE SEARCH REPLACEMENT RESULT" :
                    (cmd == "contains" ? "use contains VALUE SEARCH RESULT" : "use " + cmd + " VALUE RESULT"));
                continue;
            }
            const std::string source = valueFor(tokens[1], variables);
            std::string result;
            if (cmd == "upper") { result = source; std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); }); }
            else if (cmd == "lower") result = lower(source);
            else if (cmd == "length") {
                const auto variable = variables.find(tokens[1]);
                const auto* listValue = variable == variables.end() ? nullptr : std::get_if<VariableList>(&variable->second.value);
                const auto* numericArray = variable == variables.end() ? nullptr : std::get_if<std::vector<double>>(&variable->second.value);
                const auto* queueValue = variable == variables.end() ? nullptr : std::get_if<std::shared_ptr<QueueData>>(&variable->second.value);
                const std::size_t queueLength = queueValue && *queueValue && (*queueValue)->head < (*queueValue)->items.size()
                    ? (*queueValue)->items.size() - (*queueValue)->head : 0;
                result = std::to_string(listValue ? listValue->size() :
                    (numericArray ? numericArray->size() : (queueValue ? queueLength : source.size())));
            } else if (cmd == "contains") result = source.find(valueFor(tokens[2], variables)) == std::string::npos ? "false" : "true";
            else {
                const std::string search = valueFor(tokens[2], variables);
                const std::string replacement = valueFor(tokens[3], variables);
                if (!search.empty()) {
                    result = source;
                    std::size_t position = 0;
                    while ((position = result.find(search, position)) != std::string::npos) {
                        result.replace(position, search.size(), replacement);
                        position += replacement.size();
                    }
                } else result = source;
            }
            if (cmd == "contains") { variables[tokens.back()] = result == "true"; types[tokens.back()] = "toggle"; }
            else if (cmd == "length" && !(variables.count(tokens[1]) && (types[tokens[1]] == "list" || types[tokens[1]] == "num_array" || types[tokens[1]] == "queue"))) {
                double numeric = 0; parseNumber(result, numeric); variables[tokens.back()] = numeric; types[tokens.back()] = "num";
            } else if (cmd == "length") { double numeric = 0; parseNumber(result, numeric); variables[tokens.back()] = numeric; types[tokens.back()] = "num"; }
            else { variables[tokens.back()] = result; if (!types.count(tokens.back())) types[tokens.back()] = "word"; }
            continue;
        }

        if (cmd == "read_file" || cmd == "write_file" || cmd == "append_file" || cmd == "delete_file" || cmd == "file_exists") {
            const std::size_t minimum = cmd == "write_file" || cmd == "append_file" ? 3 :
                (cmd == "read_file" || cmd == "file_exists" ? 3 : 2);
            if (!filesEnabled) { reportError(i + 1, "enable file commands with add (files)"); continue; }
            if (tokens.size() < minimum) { reportError(i + 1, "missing file command arguments", cmd); continue; }
            bool pathValid = false;
            const std::filesystem::path filePath = projectFilePath(valueFor(tokens[1], variables), pathValid);
            if (!pathValid) { reportError(i + 1, "file path must stay inside the TRG project folder", tokens[1]); continue; }
            try {
                if (cmd == "read_file") {
                    if (!validName(tokens[2])) { reportError(i + 1, "read_file needs a destination variable", tokens[2]); continue; }
                    std::ifstream input(filePath, std::ios::binary);
                    if (!input) { reportError(i + 1, "could not read file", tokens[1]); continue; }
                    std::ostringstream content; content << input.rdbuf();
                    variables[tokens[2]] = content.str();
                    types[tokens[2]] = "word";
                } else if (cmd == "file_exists") {
                    if (!validName(tokens[2])) { reportError(i + 1, "file_exists needs a destination variable", tokens[2]); continue; }
                    variables[tokens[2]] = std::filesystem::exists(filePath);
                    types[tokens[2]] = "toggle";
                } else if (cmd == "delete_file") {
                    if (!std::filesystem::remove(filePath)) reportError(i + 1, "file does not exist", tokens[1]);
                } else {
                    if (!filePath.parent_path().empty()) std::filesystem::create_directories(filePath.parent_path());
                    std::ofstream output(filePath, std::ios::binary | (cmd == "append_file" ? std::ios::app : std::ios::trunc));
                    if (!output) { reportError(i + 1, "could not write file", tokens[1]); continue; }
                    for (std::size_t n = 2; n < tokens.size(); ++n) { if (n > 2) output << ' '; output << valueFor(tokens[n], variables); }
                    output << '\n';
                    if (!output) reportError(i + 1, "failed while writing file", tokens[1]);
                }
            } catch (const std::filesystem::filesystem_error& error) { reportError(i + 1, error.what(), tokens[1]); }
            continue;
        }

        if (cmd == "create_directory" || cmd == "make_directory" || cmd == "copy_file" ||
            cmd == "move_file" || cmd == "rename_file" || cmd == "list_files" || cmd == "file_size") {
            if (!filesEnabled) { reportError(i + 1, "enable file commands with add (files)"); continue; }
            const std::size_t required = (cmd == "copy_file" || cmd == "move_file" ||
                cmd == "rename_file" || cmd == "list_files" || cmd == "file_size") ? 3 : 2;
            if (tokens.size() < required) { reportError(i + 1, "missing file command arguments", cmd); continue; }
            bool firstValid = false;
            const std::filesystem::path firstPath = projectFilePath(valueFor(tokens[1], variables), firstValid);
            if (!firstValid) { reportError(i + 1, "file path must stay inside the TRG project folder", tokens[1]); continue; }
            try {
                if (cmd == "create_directory" || cmd == "make_directory") {
                    std::filesystem::create_directories(firstPath);
                } else if (cmd == "list_files") {
                    if (!validName(tokens[2])) { reportError(i + 1, "list_files needs a destination variable", tokens[2]); continue; }
                    if (!std::filesystem::is_directory(firstPath)) { reportError(i + 1, "folder does not exist", tokens[1]); continue; }
                    std::vector<std::string> names;
                    for (const auto& entry : std::filesystem::directory_iterator(firstPath))
                        names.push_back(entry.path().filename().u8string());
                    std::sort(names.begin(), names.end());
                    std::string listing;
                    for (const auto& name : names) { if (!listing.empty()) listing += '\n'; listing += name; }
                    variables[tokens[2]] = listing;
                    types[tokens[2]] = "word";
                } else if (cmd == "file_size") {
                    if (!validName(tokens[2])) { reportError(i + 1, "file_size needs a destination variable", tokens[2]); continue; }
                    if (!std::filesystem::is_regular_file(firstPath)) { reportError(i + 1, "file does not exist", tokens[1]); continue; }
                    variables[tokens[2]] = static_cast<double>(std::filesystem::file_size(firstPath));
                    types[tokens[2]] = "num";
                } else {
                    bool secondValid = false;
                    std::filesystem::path secondPath;
                    if (cmd == "rename_file") {
                        const std::string newName = valueFor(tokens[2], variables);
                        if (newName.empty() || newName == "." || newName == ".." ||
                            newName.find('/') != std::string::npos || newName.find('\\') != std::string::npos) {
                            reportError(i + 1, "rename_file needs a simple new file name", tokens[2]); continue;
                        }
                        secondPath = firstPath.parent_path() / std::filesystem::u8path(newName);
                        secondValid = true;
                    } else {
                        secondPath = projectFilePath(valueFor(tokens[2], variables), secondValid);
                    }
                    if (!secondValid) { reportError(i + 1, "destination must stay inside the TRG project folder", tokens[2]); continue; }
                    if (!secondPath.parent_path().empty()) std::filesystem::create_directories(secondPath.parent_path());
                    if (cmd == "copy_file") {
                        std::filesystem::copy_file(firstPath, secondPath, std::filesystem::copy_options::overwrite_existing);
                    } else {
                        std::error_code moveError;
                        std::filesystem::rename(firstPath, secondPath, moveError);
                        if (moveError && cmd == "move_file") {
                            moveError.clear();
                            std::filesystem::copy_file(firstPath, secondPath, std::filesystem::copy_options::overwrite_existing, moveError);
                            if (!moveError) std::filesystem::remove(firstPath, moveError);
                        }
                        if (moveError) throw std::filesystem::filesystem_error("move/rename failed", firstPath, secondPath, moveError);
                    }
                }
            } catch (const std::exception& error) { reportError(i + 1, error.what(), tokens[1]); }
            continue;
        }

        if (cmd == "accessibility") {
            if (!accessibilityEnabled) { reportError(i + 1, "enable accessibility with add (accessibility)"); continue; }
            if (tokens.size() < 2) { reportError(i + 1, "use accessibility focused RESULT | value RESULT | set_text VALUE | activate"); continue; }
            const std::string operation = lower(tokens[1]);
#ifdef _WIN32
            if (operation == "focused" || operation == "value" || operation == "set_text" || operation == "activate") {
                if ((operation == "focused" || operation == "value") && (tokens.size()!=3 || !validName(tokens[2]))) { reportError(i+1,"use accessibility focused|value RESULT"); continue; }
                if ((operation == "set_text" && tokens.size()!=3) || (operation == "activate" && tokens.size()!=2)) { reportError(i+1,"use accessibility set_text VALUE or accessibility activate"); continue; }
                HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
                const bool uninitialize = SUCCEEDED(initialized);
                if (FAILED(initialized) && initialized != RPC_E_CHANGED_MODE) { reportError(i+1,"could not initialize Windows accessibility APIs"); continue; }
                GUITHREADINFO gui{}; gui.cbSize = sizeof(gui);
                HWND foreground = GetForegroundWindow();
                DWORD threadId = foreground ? GetWindowThreadProcessId(foreground, nullptr) : 0;
                HWND focused = GetGUIThreadInfo(threadId, &gui) ? gui.hwndFocus : nullptr;
                if (!focused) focused = foreground;
                IAccessible* accessible = nullptr;
                HRESULT result = focused ? AccessibleObjectFromWindow(focused, OBJID_CLIENT, IID_IAccessible, reinterpret_cast<void**>(&accessible)) : E_FAIL;
                if (FAILED(result) && focused) result = AccessibleObjectFromWindow(GetAncestor(focused, GA_ROOT), OBJID_CLIENT, IID_IAccessible, reinterpret_cast<void**>(&accessible));
                if (FAILED(result) || !accessible) {
                    if (uninitialize) CoUninitialize();
                    reportError(i+1,"Windows did not expose an accessible focused control"); continue;
                }
                VARIANT child; VariantInit(&child); child.vt=VT_I4; child.lVal=CHILDID_SELF;
                if (operation == "focused" || operation == "value") {
                    BSTR textValue = nullptr;
                    result = operation == "focused" ? accessible->get_accName(child,&textValue) : accessible->get_accValue(child,&textValue);
                    if (SUCCEEDED(result) && textValue) {
                        const int count=WideCharToMultiByte(CP_UTF8,0,textValue,-1,nullptr,0,nullptr,nullptr);
                        std::string converted(count>0?static_cast<std::size_t>(count):0,'\0');
                        if(count>0) { WideCharToMultiByte(CP_UTF8,0,textValue,-1,converted.data(),count,nullptr,nullptr); if(!converted.empty() && converted.back()=='\0') converted.pop_back(); }
                        variables[tokens[2]]=converted; types[tokens[2]]="word";
                        SysFreeString(textValue);
                    } else reportError(i+1,"focused control has no accessible name or value");
                } else if (operation == "set_text") {
                    const std::wstring newValue=std::filesystem::u8path(valueFor(tokens[2],variables)).wstring();
                    BSTR textValue=SysAllocStringLen(newValue.data(),static_cast<UINT>(newValue.size()));
                    result=accessible->put_accValue(child,textValue);
                    SysFreeString(textValue);
                    if(FAILED(result)) reportError(i+1,"focused accessible control does not support setting its value");
                } else {
                    result=accessible->accDoDefaultAction(child);
                    if(FAILED(result)) reportError(i+1,"focused accessible control has no default action");
                }
                accessible->Release();
                if (uninitialize) CoUninitialize();
            } else reportError(i+1,"unknown accessibility action",operation);
#elif defined(__ANDROID__)
            if (operation == "settings" && tokens.size()==2) trgStudioActionAndroid("android:accessibility_settings||");
            else if ((operation=="click" || operation=="set_text") && tokens.size()==3) {
                const std::string value=valueFor(tokens[2],variables);
                static const char hex[]="0123456789ABCDEF";
                std::string encoded;
                for(unsigned char ch:value) {
                    if((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z')||(ch>='0'&&ch<='9')||ch=='-'||ch=='_'||ch=='.'||ch=='~') encoded.push_back(static_cast<char>(ch));
                    else { encoded.push_back('%'); encoded.push_back(hex[ch>>4]); encoded.push_back(hex[ch&15]); }
                }
                trgStudioActionAndroid("android:accessibility_"+operation+"|"+encoded+"|");
            } else if ((operation=="back" || operation=="home" || operation=="notifications" || operation=="quick_settings") && tokens.size()==2)
                trgStudioActionAndroid("android:global_action|"+operation+"|");
            else reportError(i+1,"use accessibility settings|click TEXT|set_text VALUE|back|home");
#else
            reportError(i+1,"accessibility APIs are not available on this platform");
#endif
            continue;
        }

        if (cmd == "linux") {
            if (!linuxEnabled) { reportError(i + 1, "enable Linux commands with add (linux)"); continue; }
            if (tokens.size() < 3) {
                reportError(i + 1, "use linux info|home|user|cwd|temp RESULT, linux exists PATH RESULT, or linux open PATH_OR_URL");
                continue;
            }
            const std::string action = lower(tokens[1]);
#ifdef __linux__
            if (action == "info" || action == "home" || action == "user" ||
                action == "cwd" || action == "temp") {
                if (tokens.size() != 3 || !validName(tokens[2])) {
                    reportError(i + 1, "Linux information commands need a result variable");
                    continue;
                }
                std::string value;
                if (action == "info") {
                    struct utsname details {};
                    if (uname(&details) != 0) {
                        reportError(i + 1, "could not read Linux system information");
                        continue;
                    }
                    value = std::string(details.sysname) + " " + details.release + " " + details.machine;
                } else if (action == "cwd") {
                    std::error_code error;
                    const auto path = std::filesystem::current_path(error);
                    if (error) { reportError(i + 1, "could not read the current directory: " + error.message()); continue; }
                    value = path.u8string();
                } else {
                    const char* environmentName = action == "home" ? "HOME" :
                        action == "user" ? "USER" : "TMPDIR";
                    const char* environmentValue = std::getenv(environmentName);
                    value = environmentValue ? environmentValue : (action == "temp" ? "/tmp" : "");
                }
                variables[tokens[2]] = value;
                types[tokens[2]] = "word";
            } else if (action == "exists") {
                if (tokens.size() != 4 || !validName(tokens[3])) {
                    reportError(i + 1, "use linux exists PATH RESULT");
                    continue;
                }
                std::filesystem::path path = std::filesystem::u8path(valueFor(tokens[2], variables));
                if (path.is_relative()) path = projectRoot / path;
                std::error_code error;
                const bool found = std::filesystem::exists(path, error);
                if (error) { reportError(i + 1, "could not check Linux path: " + error.message()); continue; }
                variables[tokens[3]] = found;
                types[tokens[3]] = "toggle";
            } else if (action == "open") {
                if (tokens.size() != 3) {
                    reportError(i + 1, "use linux open PATH_OR_URL");
                    continue;
                }
                std::string target = valueFor(tokens[2], variables);
                if (target.empty()) { reportError(i + 1, "linux open needs a path or URL"); continue; }
                if (target.find("://") == std::string::npos) {
                    std::filesystem::path path = std::filesystem::u8path(target);
                    if (path.is_relative()) path = projectRoot / path;
                    target = path.u8string();
                }
                const pid_t child = fork();
                if (child < 0) {
                    reportError(i + 1, "could not start the Linux file opener");
                    continue;
                }
                if (child == 0) {
                    execlp("xdg-open", "xdg-open", target.c_str(), static_cast<char*>(nullptr));
                    _exit(127);
                }
                int status = 0;
                pid_t waited = -1;
                do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
                if (waited < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0)
                    reportError(i + 1, "xdg-open could not open the requested path or URL");
            } else {
                reportError(i + 1, "unknown Linux action", action);
            }
#else
            reportError(i + 1, "Linux commands are only available in Linux builds");
#endif
            continue;
        }

        if (cmd == "windows") {
            if (!windowsEnabled) { reportError(i + 1, "enable Windows commands with add (windows)"); continue; }
            if (tokens.size() < 3) { reportError(i + 1, "use windows info|open|run|process_list|process_exists|process_terminate|window_list|window|input|registry_read ..."); continue; }
            const std::string action = lower(tokens[1]);
#ifdef _WIN32
            if (action == "info") {
                if (tokens.size() != 4 || !validName(tokens[3])) { reportError(i + 1, "use windows info computer_name|user_name|windows_dir|temp_dir RESULT"); continue; }
                const std::string key = lower(tokens[2]);
                const char* envName = key == "computer_name" ? "COMPUTERNAME" :
                    key == "user_name" ? "USERNAME" : key == "windows_dir" ? "WINDIR" :
                    key == "temp_dir" ? "TEMP" : key == "program_files" ? "ProgramFiles" : nullptr;
                if (!envName) { reportError(i + 1, "unknown Windows information field", tokens[2]); continue; }
                const char* value = std::getenv(envName);
                variables[tokens[3]] = value ? value : "";
                types[tokens[3]] = "word";
            } else if (action == "process_list" || action == "process_exists") {
                if ((action == "process_list" && (tokens.size() != 3 || !validName(tokens[2]))) ||
                    (action == "process_exists" && (tokens.size() != 4 || !validName(tokens[3])))) {
                    reportError(i + 1, action == "process_list" ? "use windows process_list RESULT" : "use windows process_exists IMAGE_NAME RESULT"); continue;
                }
                HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
                if (snapshot == INVALID_HANDLE_VALUE) { reportError(i + 1, "could not enumerate Windows processes"); continue; }
                PROCESSENTRY32W entry{}; entry.dwSize = sizeof(entry);
                bool found = false; std::ostringstream listing;
                if (Process32FirstW(snapshot, &entry)) do {
                    std::wstring wideName(entry.szExeFile);
                    std::string name(wideName.begin(), wideName.end());
                    if (action == "process_list") listing << entry.th32ProcessID << " " << name << "\n";
                    else if (_wcsicmp(entry.szExeFile, std::filesystem::u8path(valueFor(tokens[2], variables)).wstring().c_str()) == 0) found = true;
                } while (Process32NextW(snapshot, &entry));
                CloseHandle(snapshot);
                if (action == "process_list") { variables[tokens[2]] = listing.str(); types[tokens[2]] = "word"; appendOutput(listing.str()); }
                else { variables[tokens[3]] = found; types[tokens[3]] = "toggle"; }
            } else if (action == "process_terminate") {
                if (tokens.size() != 3) { reportError(i + 1, "use windows process_terminate PID"); continue; }
                double parsedPid = 0;
                if (!parseNumber(valueFor(tokens[2], variables), parsedPid) || parsedPid <= 0 || parsedPid > 4294967295.0) { reportError(i + 1, "PID must be a positive process ID"); continue; }
                const DWORD pid = static_cast<DWORD>(parsedPid);
                const std::wstring prompt = L"Terminate process " + std::to_wstring(pid) + L"? Unsaved work in that process may be lost.";
                if (MessageBoxW(mainWindow, prompt.c_str(), L"Confirm process termination", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES) continue;
                HANDLE process = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                if (!process) { reportError(i + 1, "could not open process; permission may be required", std::to_string(pid)); continue; }
                const BOOL terminated = TerminateProcess(process, 1);
                CloseHandle(process);
                if (!terminated) reportError(i + 1, "Windows refused to terminate process", std::to_string(pid));
            } else if (action == "window_list") {
                if (tokens.size() != 3 || !validName(tokens[2])) { reportError(i + 1, "use windows window_list RESULT"); continue; }
                std::ostringstream listing;
                for (HWND window = GetTopWindow(nullptr); window; window = GetWindow(window, GW_HWNDNEXT)) {
                    if (!IsWindowVisible(window)) continue;
                    wchar_t title[512] = {};
                    const int length = GetWindowTextW(window, title, 512);
                    if (length <= 0) continue;
                    DWORD pid = 0; GetWindowThreadProcessId(window, &pid);
                    const std::string handle = std::to_string(reinterpret_cast<std::uintptr_t>(window));
                    listing << handle << " | PID " << pid << " | ";
                    std::wstring name(title, static_cast<std::size_t>(length));
                    listing << std::string(name.begin(), name.end()) << '\n';
                }
                variables[tokens[2]] = listing.str(); types[tokens[2]] = "word"; appendOutput(listing.str());
            } else if (action == "window") {
                if (tokens.size() != 4) { reportError(i + 1, "use windows window close|minimize|maximize|restore|activate HWND"); continue; }
                double raw = 0;
                if (!parseNumber(valueFor(tokens[3], variables), raw) || raw <= 0) { reportError(i + 1, "HWND must be a numeric handle"); continue; }
                HWND window = reinterpret_cast<HWND>(static_cast<std::uintptr_t>(raw));
                if (!IsWindow(window)) { reportError(i + 1, "window handle is no longer valid"); continue; }
                const std::string operation = lower(tokens[2]);
                if (operation == "close") PostMessageW(window, WM_CLOSE, 0, 0);
                else if (operation == "minimize") ShowWindow(window, SW_MINIMIZE);
                else if (operation == "maximize") ShowWindow(window, SW_MAXIMIZE);
                else if (operation == "restore") ShowWindow(window, SW_RESTORE);
                else if (operation == "activate") { ShowWindow(window, SW_RESTORE); SetForegroundWindow(window); }
                else reportError(i + 1, "unknown window operation", operation);
            } else if (action == "input") {
                const std::string operation = lower(tokens[2]);
                if (operation == "mouse_move" && tokens.size() == 5) {
                    double x=0,y=0;
                    if (!parseNumber(valueFor(tokens[3],variables),x) || !parseNumber(valueFor(tokens[4],variables),y)) { reportError(i+1,"mouse_move needs numeric X Y"); continue; }
                    if (!SetCursorPos(static_cast<int>(x),static_cast<int>(y))) reportError(i+1,"could not move the mouse pointer");
                } else if (operation == "mouse_click" && tokens.size() == 4) {
                    const std::string button = lower(tokens[3]);
                    INPUT events[2]{}; events[0].type=INPUT_MOUSE; events[1].type=INPUT_MOUSE;
                    if (button=="left") { events[0].mi.dwFlags=MOUSEEVENTF_LEFTDOWN; events[1].mi.dwFlags=MOUSEEVENTF_LEFTUP; }
                    else if (button=="right") { events[0].mi.dwFlags=MOUSEEVENTF_RIGHTDOWN; events[1].mi.dwFlags=MOUSEEVENTF_RIGHTUP; }
                    else if (button=="middle") { events[0].mi.dwFlags=MOUSEEVENTF_MIDDLEDOWN; events[1].mi.dwFlags=MOUSEEVENTF_MIDDLEUP; }
                    else { reportError(i+1,"mouse_click button must be left, right or middle"); continue; }
                    if (SendInput(2,events,sizeof(INPUT))!=2) reportError(i+1,"Windows blocked mouse input");
                } else if (operation == "key_press" && tokens.size() == 4) {
                    double key=0;
                    if (!parseNumber(valueFor(tokens[3],variables),key) || key<1 || key>255) { reportError(i+1,"key_press needs a virtual-key code from 1 to 255"); continue; }
                    INPUT events[2]{}; events[0].type=INPUT_KEYBOARD; events[1].type=INPUT_KEYBOARD;
                    events[0].ki.wVk=static_cast<WORD>(key); events[1].ki.wVk=static_cast<WORD>(key); events[1].ki.dwFlags=KEYEVENTF_KEYUP;
                    if (SendInput(2,events,sizeof(INPUT))!=2) reportError(i+1,"Windows blocked keyboard input");
                } else reportError(i+1,"use windows input mouse_move X Y | mouse_click left|right|middle | key_press VK");
            } else if (action == "registry_read") {
                if (tokens.size()!=5 || !validName(tokens[4])) { reportError(i+1,"use windows registry_read HKCU\\Path VALUE_NAME RESULT"); continue; }
                std::string path=valueFor(tokens[2],variables);
                const std::size_t slash=path.find('\\');
                if(slash==std::string::npos){reportError(i+1,"registry path must include a root and subkey");continue;}
                const std::string root=lower(path.substr(0,slash));
                HKEY hive=root=="hkcu"?HKEY_CURRENT_USER:root=="hklm"?HKEY_LOCAL_MACHINE:root=="hkcr"?HKEY_CLASSES_ROOT:root=="hku"?HKEY_USERS:nullptr;
                if(!hive){reportError(i+1,"registry root must be HKCU, HKLM, HKCR or HKU");continue;}
                HKEY key=nullptr; const std::wstring subkey=std::filesystem::u8path(path.substr(slash+1)).wstring();
                LONG status=RegOpenKeyExW(hive,subkey.c_str(),0,KEY_QUERY_VALUE,&key);
                if(status!=ERROR_SUCCESS){reportError(i+1,"could not open registry key",std::to_string(status));continue;}
                DWORD type=0,size=0; const std::wstring valueName=std::filesystem::u8path(valueFor(tokens[3],variables)).wstring();
                status=RegQueryValueExW(key,valueName.c_str(),nullptr,&type,nullptr,&size);
                if(status==ERROR_SUCCESS && (type==REG_SZ || type==REG_EXPAND_SZ)){
                    std::vector<wchar_t> buffer(size/sizeof(wchar_t)+2,L'\0');
                    status=RegQueryValueExW(key,valueName.c_str(),nullptr,&type,reinterpret_cast<LPBYTE>(buffer.data()),&size);
                    if(status==ERROR_SUCCESS){std::wstring value(buffer.data()); variables[tokens[4]]=std::string(value.begin(),value.end()); types[tokens[4]]="word";}
                } else if(status==ERROR_SUCCESS && type==REG_DWORD && size==sizeof(DWORD)){
                    DWORD value=0; status=RegQueryValueExW(key,valueName.c_str(),nullptr,&type,reinterpret_cast<LPBYTE>(&value),&size);
                    if(status==ERROR_SUCCESS){variables[tokens[4]]=static_cast<double>(value);types[tokens[4]]="num";}
                }
                RegCloseKey(key);
                if(status!=ERROR_SUCCESS) reportError(i+1,"registry value missing, unsupported type or access denied",std::to_string(status));
            } else if (action == "open_url") {
                const std::string url = valueFor(tokens[2], variables);
                if (url.rfind("https://", 0) != 0 && url.rfind("http://", 0) != 0) { reportError(i + 1, "windows open_url only accepts http:// or https:// addresses", tokens[2]); continue; }
                const std::wstring target = std::filesystem::u8path(url).wstring();
                const HINSTANCE result = ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                if (reinterpret_cast<INT_PTR>(result) <= 32) reportError(i + 1, "could not open URL", tokens[2]);
            } else if (action == "open_file" || action == "open_folder") {
                bool pathValid = false;
                const std::filesystem::path targetPath = projectFilePath(valueFor(tokens[2], variables), pathValid);
                if (!pathValid) { reportError(i + 1, "path must stay inside the TRG project folder", tokens[2]); continue; }
                if (action == "open_folder" && !std::filesystem::is_directory(targetPath)) { reportError(i + 1, "folder does not exist", tokens[2]); continue; }
                if (action == "open_file" && !std::filesystem::is_regular_file(targetPath)) { reportError(i + 1, "file does not exist", tokens[2]); continue; }
                const std::wstring target = targetPath.wstring();
                const HINSTANCE result = ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, projectRoot.wstring().c_str(), SW_SHOWNORMAL);
                if (reinterpret_cast<INT_PTR>(result) <= 32) reportError(i + 1, "could not open item", tokens[2]);
            } else if (action == "open" || action == "run") {
                const std::string appText = valueFor(tokens[2], variables);
                const std::wstring app = std::filesystem::u8path(appText).wstring();
                std::string parameterText;
                for (std::size_t n = 3; n < tokens.size(); ++n) { if (!parameterText.empty()) parameterText += ' '; parameterText += valueFor(tokens[n], variables); }
                const std::wstring parameters = parameterText.empty() ? std::wstring() : std::filesystem::u8path(parameterText).wstring();
                const HINSTANCE result = ShellExecuteW(nullptr, L"open", app.c_str(), parameters.empty() ? nullptr : parameters.c_str(), projectRoot.wstring().c_str(), SW_SHOWNORMAL);
                if (reinterpret_cast<INT_PTR>(result) <= 32) reportError(i + 1, "could not launch application or program", tokens[2]);
            } else reportError(i + 1, "unknown Windows action", tokens[1]);
#else
            reportError(i + 1, "the Windows library is only available in the Windows runtime");
#endif
            continue;
        }



        if (cmd == "sound") {
            if (!audioEnabled) { reportError(i + 1, "sound variables need add (audio)"); continue; }
            if (tokens.size() < 2) {
                reportError(i + 1, "use sound NAME | sound save [NAME] | sound play NAME | sound use NAME | sound list | sound clear NAME");
                continue;
            }
            const std::string action = lower(tokens[1]);
            if (action == "save") {
                if (tokens.size() > 3 || !trgAudioProject.hasAudio()) {
                    reportError(i + 1, "use sound save [NAME] after adding audio events");
                } else {
                    const std::string name = tokens.size() == 3 ? valueFor(tokens[2], variables) : trgActiveSound;
                    if (name.empty()) reportError(i + 1, "start a sound with sound NAME or provide a name");
                    else {
                        trgSounds[name] = trgAudioProject;
                        trgActiveSound = name;
                        trgSoundRecording = false;
                        appendOutput("Saved sound: " + name + "\r\n");
                    }
                }
            } else if (action == "play") {
                if (tokens.size() != 3) { reportError(i + 1, "use sound play NAME"); continue; }
                const std::string name = valueFor(tokens[2], variables);
                const auto found = trgSounds.find(name);
                if (found == trgSounds.end()) reportError(i + 1, "unknown sound variable", tokens[2]);
                else {
                    std::string audioError;
                    trgAudioExplicitPlayback = true;
                    if (!playTrgAudioProject(found->second, audioError)) reportError(i + 1, audioError);
                }
            } else if (action == "use") {
                if (tokens.size() != 3) { reportError(i + 1, "use sound use NAME"); continue; }
                const std::string name = valueFor(tokens[2], variables);
                const auto found = trgSounds.find(name);
                if (found == trgSounds.end()) reportError(i + 1, "unknown sound variable", tokens[2]);
                else { trgAudioProject = found->second; trgActiveSound = name; trgSoundRecording = true; trgSoundModeUsed = true; }
            } else if (action == "list") {
                if (tokens.size() != 2) { reportError(i + 1, "use sound list"); continue; }
                std::string names;
                for (const auto& entry : trgSounds) { if (!names.empty()) names += ", "; names += entry.first; }
                appendOutput("Sounds: " + (names.empty() ? std::string("(none)") : names) + "\r\n");
            } else if (action == "clear" || action == "delete") {
                if (tokens.size() != 3) { reportError(i + 1, "use sound clear NAME"); continue; }
                const std::string name = valueFor(tokens[2], variables);
                if (!trgSounds.erase(name)) reportError(i + 1, "unknown sound variable", tokens[2]);
                else appendOutput("Deleted sound: " + name + "\r\n");
            } else {
                if (tokens.size() != 2) { reportError(i + 1, "use sound NAME to begin a sound variable"); continue; }
                const std::string name = valueFor(tokens[1], variables);
                if (name.empty()) { reportError(i + 1, "sound name cannot be empty"); continue; }
                trgActiveSound = name; trgAudioProject.reset(); trgSoundRecording = true; trgSoundModeUsed = true; trgSounds.erase(name);
            }
            continue;
        }

        if (cmd == "audio") {
            if (!audioEnabled) { reportError(i + 1, "audio commands need add (audio)"); continue; }
            if (tokens.size() < 2) {
                reportError(i + 1, "use audio bpm|wave|volume|tone|note|chord|drum|rest|step|render|play|clear|info");
                continue;
            }
            const std::string action = lower(tokens[1]);
            auto numericArg = [&](std::size_t index, double fallback, double& result) {
                if (tokens.size() <= index) { result = fallback; return true; }
                return parseNumber(valueFor(tokens[index], variables), result);
            };
            if (action == "bpm" || action == "tempo") {
                double bpm = 0;
                if (tokens.size() != 3 || !numericArg(2, 0, bpm) || !trgAudioProject.setTempo(bpm))
                    reportError(i + 1, "use audio bpm 30..300");
            } else if (action == "wave") {
                if (tokens.size() != 3 || !trgAudioProject.setWaveform(valueFor(tokens[2], variables)))
                    reportError(i + 1, "use audio wave sine|square|triangle|saw|noise");
            } else if (action == "volume") {
                double volume = 0;
                if (tokens.size() != 3 || !numericArg(2, 0, volume) || !trgAudioProject.setVolume(volume))
                    reportError(i + 1, "use audio volume 0..1");
            } else if (action == "tone") {
                double frequency = 0, beats = 1, volume = -1;
                if (tokens.size() < 3 || tokens.size() > 5 ||
                    !numericArg(2, 0, frequency) || !numericArg(3, 1, beats) ||
                    !numericArg(4, -1, volume) || !trgAudioProject.addTone(frequency, beats, volume))
                    reportError(i + 1, "use audio tone FREQUENCY_HZ [BEATS] [VOLUME]");
            } else if (action == "note") {
                double beats = 1, volume = -1;
                if (tokens.size() < 3 || tokens.size() > 5 ||
                    !numericArg(3, 1, beats) || !numericArg(4, -1, volume) ||
                    !trgAudioProject.addNote(valueFor(tokens[2], variables), beats, volume))
                    reportError(i + 1, "use audio note C4 [BEATS] [VOLUME]");
            } else if (action == "chord") {
                double beats = 1, volume = -1;
                if (tokens.size() < 3 || tokens.size() > 5 ||
                    !numericArg(3, 1, beats) || !numericArg(4, -1, volume) ||
                    !trgAudioProject.addChord(valueFor(tokens[2], variables), beats, volume))
                    reportError(i + 1, "use audio chord C4,E4,G4 [BEATS] [VOLUME]");
            } else if (action == "rest" || action == "step") {
                double beats = 1;
                if (tokens.size() > 3 || !numericArg(2, 1, beats) || !trgAudioProject.rest(beats))
                    reportError(i + 1, "use audio rest|step [BEATS]");
            } else if (action == "drum" || action == "kick" || action == "snare" || action == "hat") {
                const std::string drum = action == "drum" ? (tokens.size() > 2 ? lower(valueFor(tokens[2], variables)) : "") : action;
                const std::size_t volumeAt = action == "drum" ? 3 : 2;
                double volume = -1;
                if ((action == "drum" && (tokens.size() < 3 || tokens.size() > 4)) ||
                    (action != "drum" && tokens.size() > 3) ||
                    !numericArg(volumeAt, -1, volume) || !trgAudioProject.addDrum(drum, volume))
                    reportError(i + 1, "use audio drum kick|snare|hat [VOLUME]");
            } else if (action == "render" || action == "export") {
                if (tokens.size() != 3) { reportError(i + 1, "use audio render FILE.wav"); continue; }
                bool pathValid = false;
                const std::filesystem::path outputPath = projectFilePath(valueFor(tokens[2], variables), pathValid);
                if (!pathValid) { reportError(i + 1, "audio output must stay inside the TRG project folder", tokens[2]); continue; }
                std::string audioError;
                if (!trgAudioProject.renderWav(outputPath.u8string(), audioError)) reportError(i + 1, audioError, tokens[2]);
                else appendOutput("Audio rendered: " + outputPath.filename().u8string() + "\r\n");
            } else if (action == "play") {
                if (tokens.size() != 2) { reportError(i + 1, "use audio play"); continue; }
                std::string audioError;
                trgAudioExplicitPlayback = true;
                if (!playTrgAudioProject(trgAudioProject, audioError)) reportError(i + 1, audioError);
            } else if (action == "clear") {
                if (tokens.size() != 2) reportError(i + 1, "use audio clear");
                else trgAudioProject.clear();
            } else if (action == "info") {
                appendOutput("Audio: " + numberString(trgAudioProject.tempo()) + " BPM, " +
                    numberString(trgAudioProject.volume()) + " master volume, 44100 Hz stereo real-time PCM.\r\n");
            } else {
                reportError(i + 1, "unknown audio command", tokens[1]);
            }
            if (trgSoundRecording && !trgActiveSound.empty()) trgSounds[trgActiveSound] = trgAudioProject;
            continue;
        }

        if (cmd == "play_audio" || cmd == "show_image" || cmd == "play_video") {
            if (tokens.size() != 2) { reportError(i + 1, "use " + cmd + " PROJECT_FILE"); continue; }
            bool pathValid = false;
            const std::filesystem::path mediaPath = projectFilePath(valueFor(tokens[1], variables), pathValid);
            if (!pathValid || !std::filesystem::is_regular_file(mediaPath)) {
                reportError(i + 1, "media file must exist inside the TRG project folder", tokens[1]);
                continue;
            }
#ifdef __ANDROID__
            trgStudioActionAndroid("media:" + cmd + ":" + mediaPath.u8string());
#elif defined(_WIN32)
            const std::wstring widePath = mediaPath.wstring();
            const HINSTANCE result = ShellExecuteW(mainWindow, L"open", widePath.c_str(), nullptr,
                                                    projectRoot.wstring().c_str(), SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(result) <= 32) reportError(i + 1, "could not open media file", tokens[1]);
#else
            reportError(i + 1, "media playback is not supported on this platform", tokens[1]);
#endif
            continue;
        }

        if (cmd == "web_page") {
            if (!webEnabled) { reportError(i + 1, "enable TRG Web with add (web)"); continue; }
            if (tokens.size() < 2) { reportError(i + 1, "use page TITLE"); continue; }
            std::string title; for(std::size_t n=1;n<tokens.size();++n){if(n>1)title+=' ';title+=valueFor(tokens[n],variables);}
            const std::string safeTitle=htmlEscape(title); webRowOpen=false;
            webPageHtml="<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width,initial-scale=1,viewport-fit=cover\"><meta name=\"color-scheme\" content=\"dark light\"><title>"+safeTitle+"</title><style>";
            webPageHtml += R"TRG(
:root{color-scheme:dark;--trg-bg:#0b0b12;--trg-panel:#151522;--trg-panel-2:#1d1b2b;--trg-text:#f6f3ff;--trg-muted:#aaa4bd;--trg-accent:#9b72ff;--trg-accent-2:#6f4bd8;--trg-border:rgba(255,255,255,.11);--trg-radius:18px;--trg-shadow:0 18px 55px rgba(0,0,0,.28)}
*{box-sizing:border-box}html{min-height:100%;scroll-behavior:smooth}
body{margin:0;min-height:100vh;padding:clamp(18px,4vw,56px);font:16px/1.65 system-ui,-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif;background:radial-gradient(ellipse at 15% 0%,rgba(111,75,216,.22),transparent 42%),var(--trg-bg);color:var(--trg-text);-webkit-font-smoothing:antialiased}
.trg-page{width:min(100%,1040px);margin:0 auto}.trg-hero{padding:clamp(20px,5vw,56px) 0 30px}
.trg-eyebrow{margin:0 0 10px;color:var(--trg-accent);font-size:12px;font-weight:800;letter-spacing:.18em;text-transform:uppercase}
h1,h2,h3{line-height:1.15;letter-spacing:-.035em}h1{font-size:clamp(34px,7vw,64px);margin:0 0 16px;font-weight:800}h2{font-size:clamp(24px,4vw,34px);margin:28px 0 12px}
p{color:var(--trg-muted);margin:0 0 18px}
button,.trg-button{display:inline-flex;align-items:center;justify-content:center;min-height:46px;padding:11px 20px;border:1px solid transparent;border-radius:12px;background:linear-gradient(135deg,var(--trg-accent),var(--trg-accent-2));color:#fff;font:700 15px system-ui;cursor:pointer;box-shadow:0 8px 24px rgba(111,75,216,.24);transition:transform .18s ease,filter .18s ease}
button:hover,.trg-button:hover{transform:translateY(-2px);filter:brightness(1.1)}a{color:#c3aaff;text-decoration:none}a:hover{text-decoration:underline}:focus-visible{outline:3px solid #c3aaff;outline-offset:3px}
.trg-card{min-width:0;padding:clamp(18px,3vw,28px);margin:0;border:1px solid var(--trg-border);border-radius:var(--trg-radius);background:linear-gradient(145deg,var(--trg-panel-2),var(--trg-panel));box-shadow:var(--trg-shadow)}
.trg-card h3{margin:0 0 9px;font-size:21px}.trg-card p{margin:0}
.trg-row{display:grid;grid-template-columns:repeat(var(--trg-cols,2),minmax(0,1fr));gap:18px;margin:18px 0}
.trg-badge{display:inline-flex;padding:5px 11px;border:1px solid var(--trg-border);border-radius:999px;background:rgba(155,114,255,.12);color:#d5c5ff;font-size:12px;font-weight:750}
.trg-link{display:inline-flex;gap:7px;padding:8px 0;font-weight:700}.trg-divider{height:1px;border:0;margin:28px 0;background:var(--trg-border)}
.trg-input{display:grid;gap:7px;margin:16px 0;color:var(--trg-muted);font-size:14px;font-weight:650}.trg-input input{width:100%;min-height:46px;padding:11px 14px;border:1px solid var(--trg-border);border-radius:11px;background:var(--trg-panel);color:var(--trg-text);font:inherit}
.trg-note{padding:16px 18px;margin:18px 0;border:1px solid var(--trg-border);border-left:4px solid var(--trg-accent);border-radius:12px;background:var(--trg-panel);color:var(--trg-text)}
.trg-quote{margin:22px 0;padding:8px 0 8px 20px;border-left:3px solid var(--trg-accent);font-size:20px;font-weight:650;color:var(--trg-text)}
.trg-progress{height:10px;overflow:hidden;border-radius:99px;background:var(--trg-panel-2);margin:12px 0 20px}.trg-progress span{display:block;height:100%;border-radius:99px;background:linear-gradient(90deg,var(--trg-accent),var(--trg-accent-2))}
.trg-footer{margin-top:48px;padding-top:22px;border-top:1px solid var(--trg-border);color:var(--trg-muted);font-size:14px}
.trg-hero-block{padding:28px;margin:18px 0;border-radius:24px;background:linear-gradient(125deg,rgba(155,114,255,.2),rgba(111,75,216,.04));border:1px solid var(--trg-border)}
.trg-nav{display:flex;align-items:center;justify-content:space-between;gap:16px;padding:14px 0 24px;border-bottom:1px solid var(--trg-border);margin-bottom:20px}
img,video{display:block;max-width:100%;height:auto;border-radius:14px;margin:18px 0}
@media(max-width:680px){.trg-row{grid-template-columns:1fr}body{padding:18px}.trg-hero{padding-top:22px}button{width:100%}.trg-nav{align-items:flex-start;flex-direction:column}}
@media(prefers-reduced-motion:reduce){*,*::before,*::after{scroll-behavior:auto!important;transition:none!important;animation:none!important}}
)TRG";
            webPageHtml+="</style></head><body><main class=\"trg-page\"><header class=\"trg-hero\"><p class=\"trg-eyebrow\">TRG WEB</p><h1>"+safeTitle+"</h1></header>"; continue;
        }

        if (cmd == "web_text" || cmd == "web_heading") {
            if (!webEnabled || webPageHtml.empty()) { reportError(i + 1, "start a page with add (web) and page TITLE"); continue; }
            if (tokens.size() < 2) { reportError(i + 1, "web text needs a value"); continue; }
            std::string value; for(std::size_t n=1;n<tokens.size();++n){if(n>1)value+=' ';value+=valueFor(tokens[n],variables);}
            const std::string escaped=htmlEscape(value);
            webPageHtml += cmd=="web_heading" ? "<h2>"+escaped+"</h2>" : "<p>"+escaped+"</p>"; continue;
        }

        if (cmd == "web_theme") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=2){reportError(i+1,"use theme dark|light");continue;}
            const std::string theme=lower(valueFor(tokens[1],variables));
            const std::string css=theme=="dark"?":root{color-scheme:dark;--trg-bg:#0b0b12;--trg-panel:#151522;--trg-panel-2:#1d1b2b;--trg-text:#f6f3ff;--trg-muted:#aaa4bd;--trg-accent:#9b72ff;--trg-accent-2:#6f4bd8;--trg-border:rgba(255,255,255,.11)}":theme=="light"?":root{color-scheme:light;--trg-bg:#f5f3fb;--trg-panel:#fff;--trg-panel-2:#fff;--trg-text:#211b31;--trg-muted:#655d75;--trg-accent:#7043be;--trg-accent-2:#56319e;--trg-border:rgba(35,24,55,.14);--trg-shadow:0 16px 42px rgba(40,25,70,.10)}":"";
            if(css.empty()){reportError(i+1,"theme must be dark or light",theme);continue;}const auto at=webPageHtml.find("</style>");if(at!=std::string::npos)webPageHtml.insert(at,css);continue;
        }
        if (cmd == "web_grid") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=2){reportError(i+1,"use row [1-4]");continue;}
            double cols=0;if(!parseNumber(valueFor(tokens[1],variables),cols)||cols<1||cols>4||std::floor(cols)!=cols){reportError(i+1,"row columns must be 1 to 4");continue;}
            if(webRowOpen)webPageHtml+="</div>";webPageHtml+="<div class=\"trg-row\" style=\"--trg-cols:"+std::to_string(static_cast<int>(cols))+"\">";webRowOpen=true;continue;
        }
        if (cmd == "web_grid_end") {if(!webEnabled||webPageHtml.empty()||!webRowOpen){reportError(i+1,"endrow needs an open row");continue;}webPageHtml+="</div>";webRowOpen=false;continue;}
        if (cmd == "web_card") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()<2){reportError(i+1,"use card TITLE [TEXT]");continue;}
            const std::string title=htmlEscape(valueFor(tokens[1],variables));std::string body;for(std::size_t n=2;n<tokens.size();++n){if(!body.empty())body+=' ';body+=valueFor(tokens[n],variables);}
            webPageHtml+="<article class=\"trg-card\"><h3>"+title+"</h3>";if(!body.empty())webPageHtml+="<p>"+htmlEscape(body)+"</p>";webPageHtml+="</article>";continue;
        }
        if (cmd == "web_badge" || cmd == "web_note" || cmd == "web_quote" || cmd == "web_bullet" || cmd == "web_footer" || cmd == "web_hero" || cmd == "web_section") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()<2){reportError(i+1,"component needs text");continue;}
            std::string value;for(std::size_t n=1;n<tokens.size();++n){if(n>1)value+=' ';value+=valueFor(tokens[n],variables);}const std::string safe=htmlEscape(value);
            if(cmd=="web_badge")webPageHtml+="<span class=\"trg-badge\">"+safe+"</span> ";
            else if(cmd=="web_note")webPageHtml+="<aside class=\"trg-note\">"+safe+"</aside>";
            else if(cmd=="web_quote")webPageHtml+="<blockquote class=\"trg-quote\">"+safe+"</blockquote>";
            else if(cmd=="web_bullet")webPageHtml+="<p>• "+safe+"</p>";
            else if(cmd=="web_footer")webPageHtml+="<footer class=\"trg-footer\">"+safe+"</footer>";
            else if(cmd=="web_hero")webPageHtml+="<section class=\"trg-hero-block\"><h2>"+safe+"</h2></section>";
            else webPageHtml+="<h2>"+safe+"</h2>";continue;
        }
        if (cmd == "web_navbar") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=3){reportError(i+1,"use navbar LABEL URL");continue;}
            const std::string label=htmlEscape(valueFor(tokens[1],variables));const std::string url=valueFor(tokens[2],variables);const std::string low=lower(url);
            if(!(low.rfind("https://",0)==0||low.rfind("http://",0)==0||(!url.empty()&&url.front()=='#')||(!url.empty()&&url.front()=='/'))||url.find_first_of("\\\"\\r\\n\\t")!=std::string::npos){reportError(i+1,"invalid navbar URL");continue;}
            webPageHtml+="<nav class=\"trg-nav\"><strong>"+label+"</strong><a href=\""+htmlEscape(url)+"\">"+label+" ↗</a></nav>";continue;
        }
        if (cmd == "web_link") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=3){reportError(i+1,"use link LABEL URL");continue;}
            const std::string label=htmlEscape(valueFor(tokens[1],variables));const std::string url=valueFor(tokens[2],variables);const std::string low=lower(url);
            const bool safe=low.rfind("https://",0)==0||low.rfind("http://",0)==0||low.rfind("mailto:",0)==0||(!url.empty()&&(url.front()=='#'||url.front()=='/'));
            if(!safe||url.find_first_of("\\\"\\r\\n\\t")!=std::string::npos){reportError(i+1,"invalid link URL");continue;}
            webPageHtml+="<a class=\"trg-link\" href=\""+htmlEscape(url)+"\" rel=\"noopener noreferrer\">"+label+" ↗</a> ";continue;
        }
        if (cmd == "web_input") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()<3){reportError(i+1,"use input NAME PLACEHOLDER");continue;}
            const std::string name=valueFor(tokens[1],variables),placeholder=valueFor(tokens[2],variables);
            if(name.empty()||name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=std::string::npos){reportError(i+1,"invalid input name",name);continue;}
            webPageHtml+="<label class=\"trg-input\">"+htmlEscape(name)+"<input name=\""+htmlEscape(name)+"\" placeholder=\""+htmlEscape(placeholder)+"\" autocomplete=\"off\"></label>";continue;
        }
        if (cmd == "web_divider") {if(!webEnabled||webPageHtml.empty()){reportError(i+1,"divider needs a page");continue;}webPageHtml+="<hr class=\"trg-divider\">";continue;}
        if (cmd == "web_spacer") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=2){reportError(i+1,"use spacer HEIGHT");continue;}double h=0;
            if(!parseNumber(valueFor(tokens[1],variables),h)||!std::isfinite(h)||h<0||h>300){reportError(i+1,"spacer height must be 0 to 300");continue;}
            webPageHtml+="<div aria-hidden=\"true\" style=\"height:"+std::to_string(h)+"px\"></div>";continue;
        }
        if (cmd == "web_style") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=4){reportError(i+1,"use style SELECTOR PROPERTY VALUE");continue;}
            const std::string selector=valueFor(tokens[1],variables),property=lower(valueFor(tokens[2],variables)),value=valueFor(tokens[3],variables);
            const std::string allowed[]={"color","background","background-color","padding","margin","border","border-radius","box-shadow","font-size","font-weight","text-align","max-width","width","gap","opacity","display"};
            bool ok=false;for(const auto& prop:allowed)if(property==prop)ok=true;
            const bool validSelector=!selector.empty()&&selector.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789#._: >-*")==std::string::npos;
            const bool validValue=!value.empty()&&value.find_first_of(";{}<>\\r\\n")==std::string::npos&&lower(value).find("url(")==std::string::npos&&lower(value).find("expression")==std::string::npos;
            if(!ok||!validSelector||!validValue){reportError(i+1,"invalid or unsafe style rule");continue;}
            const auto at=webPageHtml.find("</style>");if(at!=std::string::npos)webPageHtml.insert(at,selector+"{"+property+":"+value+";}");continue;
        }
        if (cmd == "web_color" || cmd == "web_accent") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=2){reportError(i+1,"use background COLOR or accent COLOR");continue;}
            unsigned red=0,green=0,blue=0;const std::string color=valueFor(tokens[1],variables);
            if(!parseColor(color,red,green,blue)){reportError(i+1,"invalid color",color);continue;}
            const auto at=webPageHtml.find("</style>");if(at!=std::string::npos)webPageHtml.insert(at,cmd=="web_color"?"body{background:"+color+";}":":root{--trg-accent:"+color+";--trg-accent-2:"+color+";}");continue;
        }
        if (cmd == "web_description") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()<2){reportError(i+1,"use description TEXT");continue;}
            std::string value;for(std::size_t n=1;n<tokens.size();++n){if(n>1)value+=' ';value+=valueFor(tokens[n],variables);}
            const auto at=webPageHtml.find("</head>");if(at!=std::string::npos)webPageHtml.insert(at,"<meta name=\"description\" content=\""+htmlEscape(value)+"\">");continue;
        }
        if (cmd == "web_progress") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=2){reportError(i+1,"use progress PERCENT");continue;}
            double pct=0;if(!parseNumber(valueFor(tokens[1],variables),pct)||!std::isfinite(pct)||pct<0||pct>100){reportError(i+1,"progress must be 0 to 100");continue;}
            webPageHtml+="<div class=\"trg-progress\" role=\"progressbar\" aria-valuemin=\"0\" aria-valuemax=\"100\" aria-valuenow=\""+std::to_string(static_cast<int>(pct))+"\"><span style=\"width:"+std::to_string(pct)+"%\"></span></div>";continue;
        }
        if (cmd == "web_video") {
            if(!webEnabled||webPageHtml.empty()||tokens.size()!=2){reportError(i+1,"use video PROJECT_FILE");continue;}
            bool valid=false;const auto path=projectFilePath(valueFor(tokens[1],variables),valid);
            if(!valid||!std::filesystem::is_regular_file(path)){reportError(i+1,"video must be inside the TRG project folder");continue;}
            std::ifstream file(path,std::ios::binary);std::ostringstream bytes;bytes<<file.rdbuf();const std::string ext=lower(path.extension().u8string());
            const std::string mime=ext==".webm"?"video/webm":"video/mp4";
            webPageHtml+="<video controls playsinline preload=\"metadata\" src=\"data:"+mime+";base64,"+base64Encode(bytes.str())+"\"></video>";continue;
        }

        if (cmd == "web_button") {
            if (!webEnabled || webPageHtml.empty() || tokens.size() < 2) { reportError(i + 1, "use web_button LABEL [MESSAGE] after web_page"); continue; }
            const std::string label = htmlEscape(valueFor(tokens[1], variables));
            const std::string message = htmlEscape(tokens.size() > 2 ? valueFor(tokens[2], variables) : valueFor(tokens[1], variables));
            webPageHtml += "<button data-message=\"" + message + "\" onclick=\"alert(this.dataset.message)\">" + label + "</button> ";
            continue;
        }

        if (cmd == "web_color") {
            if (!webEnabled || webPageHtml.empty() || tokens.size() != 2) { reportError(i + 1, "use web_color COLOR after web_page"); continue; }
            unsigned red = 0, green = 0, blue = 0;
            const std::string color = valueFor(tokens[1], variables);
            if (!parseColor(color, red, green, blue)) { reportError(i + 1, "invalid TRG Web background color", color); continue; }
            const std::size_t styleEnd = webPageHtml.find("</style>");
            if (styleEnd != std::string::npos) webPageHtml.insert(styleEnd, "body{background:" + color + ";}");
            continue;
        }

        if (cmd == "web_image") {
            if (!webEnabled || webPageHtml.empty() || tokens.size() != 2) { reportError(i + 1, "use web_image PROJECT_FILE after web_page"); continue; }
            bool pathValid = false;
            const auto imagePath = projectFilePath(valueFor(tokens[1], variables), pathValid);
            if (!pathValid || !std::filesystem::is_regular_file(imagePath)) { reportError(i + 1, "image must be inside the TRG project folder", tokens[1]); continue; }
            std::ifstream imageFile(imagePath, std::ios::binary);
            std::ostringstream bytes; bytes << imageFile.rdbuf();
            const std::string extension = lower(imagePath.extension().u8string());
            const std::string mime = extension == ".png" ? "image/png" : extension == ".gif" ? "image/gif" :
                extension == ".webp" ? "image/webp" : "image/jpeg";
            webPageHtml += "<img style=\"max-width:100%;height:auto\" src=\"data:" + mime + ";base64," + base64Encode(bytes.str()) + "\">";
            continue;
        }

        if (cmd == "web_show") {
            if (!webEnabled || webPageHtml.empty()) { reportError(i + 1, "create a TRG Web page before web_show"); continue; }
            std::string html = webPageHtml;
            if (webRowOpen) { html += "</div>"; webRowOpen = false; }
            html += "</main></body></html>";
#ifdef __ANDROID__
            trgStudioActionAndroid("webpage:" + html);
#elif defined(_WIN32)
            const std::filesystem::path previewPath = std::filesystem::temp_directory_path() / "trg_web_preview.html";
            { std::ofstream previewFile(previewPath, std::ios::binary); previewFile << html; }
            const HINSTANCE opened = ShellExecuteW(mainWindow, L"open", previewPath.wstring().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(opened) <= 32) reportError(i + 1, "could not open the TRG Web preview");
#else
            appendOutput("TRG Web preview is available in TRG Studio.\r\n");
#endif
            continue;
        }

        if (cmd == "run_wasm") {
            if (!webEnabled) { reportError(i + 1, "enable WebAssembly with add (web)"); continue; }
            if (tokens.size() != 2) { reportError(i + 1, "use run_wasm PROJECT_FILE"); continue; }
            bool pathValid = false;
            const std::filesystem::path wasmPath = projectFilePath(valueFor(tokens[1], variables), pathValid);
            if (!pathValid || !std::filesystem::is_regular_file(wasmPath) || lower(wasmPath.extension().u8string()) != ".wasm") {
                reportError(i + 1, "run_wasm needs an existing .wasm file inside the TRG project folder", tokens[1]);
                continue;
            }
#ifdef __ANDROID__
            trgStudioActionAndroid("wasm:" + wasmPath.u8string());
#elif defined(_WIN32)
            std::ifstream moduleFile(wasmPath, std::ios::binary);
            std::ostringstream moduleBytes; moduleBytes << moduleFile.rdbuf();
            const std::string encoded = base64Encode(moduleBytes.str());
            const std::string html = "<!doctype html><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\"><body style=\"background:#20202a;color:#fff;font:16px sans-serif;padding:24px\"><h2>TRG WebAssembly</h2><p>" +
                htmlEscape(wasmPath.filename().u8string()) + "</p><pre id=\"status\">Loading module…</pre><script>try{const b=Uint8Array.from(atob('" + encoded +
                "'),c=>c.charCodeAt(0));WebAssembly.instantiate(b,{env:{}}).then(r=>{window.trgWasm=r.instance;document.getElementById('status').textContent='Module loaded and its start function ran.';}).catch(e=>document.getElementById('status').textContent='Module error: '+e)}catch(e){document.getElementById('status').textContent='Module error: '+e}</script></body>";
            const auto previewPath = std::filesystem::temp_directory_path() / "trg_wasm_preview.html";
            { std::ofstream previewFile(previewPath, std::ios::binary); previewFile << html; }
            const HINSTANCE opened = ShellExecuteW(mainWindow, L"open", previewPath.wstring().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(opened) <= 32) reportError(i + 1, "could not open the WebAssembly preview");
#else
            reportError(i + 1, "WebAssembly preview is not supported on this platform", tokens[1]);
#endif
            continue;
        }

        
        if (cmd == "word" || cmd == "num" || cmd == "toggle" || cmd == "color" || cmd == "code") {
            if (tokens.size() < 2 || !validName(tokens[1])) {
                reportError(i + 1, "invalid declaration", tokens.size() > 1 ? tokens[1] : "");
                continue;
            }
            const std::string name = tokens[1];
            std::string rawValue;
            const std::size_t namePos = positionAfterArgument(line, name);
            if (namePos == std::string::npos) { reportError(i + 1, "invalid declaration", name); continue; }
            rawValue = trim(line.substr(namePos));
            if (!rawValue.empty() && rawValue[0] == '=') rawValue = trim(rawValue.substr(1));
            else if (!rawValue.empty()) { reportError(i + 1, "expected '=' before value", name); continue; }

            // Parenthesized code variable declaration:
            // code name = (
            //     command
            //     command
            // )
            if (cmd == "code" && rawValue == "(") {
                std::vector<std::string> body;
                std::size_t depth = 1;
                std::size_t closeLine = i + 1;
                for (; closeLine < end; ++closeLine) {
                    const std::string candidate = trim(program[closeLine]);
                    if (!candidate.empty() && candidate.back() == '(') {
                        ++depth;
                        body.push_back(program[closeLine]);
                    } else if (candidate == ")") {
                        if (--depth == 0) break;
                        body.push_back(program[closeLine]);
                    } else {
                        body.push_back(program[closeLine]);
                    }
                }
                if (closeLine >= end) {
                    reportError(i + 1, "code block is missing its closing ')'", name);
                    continue;
                }
                std::string source;
                for (const std::string& bodyLine : body) {
                    if (!source.empty()) source += '\n';
                    source += bodyLine;
                }
                variables[name] = std::move(source);
                types[name] = "code";
                i = closeLine;
                continue;
            }

            std::string value = defaults[cmd];
            if (!rawValue.empty()) {
                const std::vector<std::string> valueTokens = tokenize(rawValue);
                if (valueTokens.size() == 1) value = valueFor(valueTokens[0], variables);
                else value = rawValue;
                if (cmd == "word" && rawValue.front() == '"') value = valueTokens.empty() ? "" : valueTokens[0];
                if (cmd == "code") value = rawValue;
                if (cmd == "num") {
                    double numeric = 0;
                    bool evaluated = false;
                    if (valueTokens.size() == 1) {
                        const auto expression = variables.find(valueTokens.front());
                        if (expression != variables.end() && types.count(valueTokens.front()) &&
                            types[valueTokens.front()] == "code") {
                            evaluated = evaluateExpression(static_cast<std::string>(expression->second), variables, numeric);
                        }
                    }
                    if (!evaluated) evaluated = evaluateExpression(rawValue, variables, numeric);
                    if (!evaluated) { reportError(i + 1, "invalid number", rawValue); continue; }
                    value = numberString(numeric);
                } else if (cmd == "toggle") {
                    value = lower(value);
                    if (value != "true" && value != "false") { reportError(i + 1, "toggle must be true or false", value); continue; }
                } else if (cmd == "color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "color must be #RRGGBB or 0xRRGGBB", value); continue; }
                }
            }
            if (cmd == "num") { double numeric = 0; parseNumber(value, numeric); variables[name] = numeric; }
            else if (cmd == "toggle") variables[name] = value == "true";
            else variables[name] = value;
            types[name] = cmd;
            continue;
        }

        
        if (cmd == "default") {
            if (tokens.size() < 3 || defaults.count(tokens[1]) == 0) {
                reportError(i + 1, "use default TYPE VALUE");
                continue;
            }
            const std::size_t typePos = positionAfterArgument(line, tokens[1]);
            if (typePos == std::string::npos) { reportError(i + 1, "use default TYPE VALUE"); continue; }
            std::string valueText = trim(line.substr(typePos));
            if (!valueText.empty() && valueText.front() == '=') valueText = trim(valueText.substr(1));
            const std::vector<std::string> valueTokens = tokenize(valueText);
            const std::string value = valueTokens.size() == 1 ? valueFor(valueTokens[0], variables) : valueText;
            if (tokens[1] == "num") {
                double numeric = 0;
                if (!evaluateExpression(valueText, variables, numeric)) { reportError(i + 1, "invalid number", valueText); continue; }
                defaults[tokens[1]] = numberString(numeric);
            } else if (tokens[1] == "toggle") {
                const std::string toggleValue = lower(value);
                if (toggleValue != "true" && toggleValue != "false") { reportError(i + 1, "toggle must be true or false", value); continue; }
                defaults[tokens[1]] = toggleValue;
            } else if (tokens[1] == "color") {
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(value, red, green, blue)) { reportError(i + 1, "invalid color", value); continue; }
                defaults[tokens[1]] = value;
            } else {
                defaults[tokens[1]] = value;
            }
            continue;
        }

        
        if (cmd == "try" || cmd == "group" || cmd == "if" || cmd == "loop" || cmd == "while" || cmd == "every" || cmd == "for" || cmd == "repeat" || cmd == "switch" || cmd == "choose") {
            std::size_t open = 0, close = 0;
            if (!findBlock(program, i, end, open, close, blockIndex)) { reportError(i + 1, "missing block"); continue; }
            if (cmd == "switch" || cmd == "choose") {
                const std::string branchCommand = cmd == "choose" ? "choose" : "switch";
                std::string selectorExpression = trim(line.substr(branchCommand.size()));
                if (!selectorExpression.empty() &&
                    (selectorExpression.back() == '(' || selectorExpression.back() == '{'))
                    selectorExpression = trim(selectorExpression.substr(0, selectorExpression.size() - 1));
                if (selectorExpression.empty()) {
                    reportError(i + 1, "use switch VALUE ( with case VALUE ( ... ) branches");
                    i = close;
                    continue;
                }

                bool branchTaken = false;
                bool sawDefault = false;
                std::size_t defaultOpen = 0, defaultClose = 0;
                bool malformedBranch = false;
                Flow switchFlow;
                std::size_t branchLine = open + 1;
                while (branchLine < close) {
                    while (branchLine < close) {
                        const std::string candidate = trim(program[branchLine]);
                        if (candidate.empty() || candidate.rfind("//", 0) == 0) ++branchLine;
                        else break;
                    }
                    if (branchLine >= close) break;

                    const std::string branchHeader = trim(program[branchLine]);
                    const std::string loweredBranch = lower(branchHeader);
                    const bool isChoose = cmd == "choose";
                    const bool isCase = !isChoose && loweredBranch.rfind("case", 0) == 0 &&
                        (loweredBranch.size() == 4 ||
                         std::isspace(static_cast<unsigned char>(loweredBranch[4])) ||
                         loweredBranch[4] == '(');
                    const bool isDefault = (!isChoose && (loweredBranch == "default" ||
                        loweredBranch.rfind("default(", 0) == 0 ||
                        (loweredBranch.rfind("default", 0) == 0 && loweredBranch.size() > 7 &&
                         std::isspace(static_cast<unsigned char>(loweredBranch[7]))))) ||
                        (isChoose && loweredBranch.rfind("otherwise", 0) == 0 &&
                         (loweredBranch.size() == 9 || loweredBranch[9] == '(' ||
                          std::isspace(static_cast<unsigned char>(loweredBranch[9]))));
                    const bool isValueBranch = isChoose
                        ? (!branchHeader.empty() && branchHeader.front() == '"')
                        : isCase;
                    if (!isValueBranch && !isDefault) {
                        reportError(branchLine + 1, isChoose
                            ? "choose blocks use quoted values or otherwise ( ... ) branches"
                            : "switch blocks may contain only case VALUE ( ... ) or default ( ... ) branches");
                        malformedBranch = true;
                        break;
                    }

                    std::size_t branchOpen = 0, branchClose = 0;
                    if (!findBlock(program, branchLine, close, branchOpen, branchClose, blockIndex) ||
                        branchClose >= close) {
                        reportError(branchLine + 1, "switch branch needs a code block");
                        malformedBranch = true;
                        break;
                    }

                    bool matches = false;
                    if (isDefault) {
                        if (sawDefault) {
                            reportError(branchLine + 1, cmd == "choose"
                                ? "choose can contain only one otherwise branch"
                                : "switch can contain only one default branch");
                            malformedBranch = true;
                            break;
                        }
                        sawDefault = true;
                        defaultOpen = branchOpen;
                        defaultClose = branchClose;
                    } else {
                        std::string caseExpression = isChoose
                            ? branchHeader
                            : trim(branchHeader.substr(4));
                        if (!caseExpression.empty() &&
                            (caseExpression.back() == '(' || caseExpression.back() == '{'))
                            caseExpression = trim(caseExpression.substr(0, caseExpression.size() - 1));
                        if (caseExpression.empty() || (isChoose &&
                            (caseExpression.size() < 2 || caseExpression.front() != '"' ||
                             caseExpression.back() != '"'))) {
                            reportError(branchLine + 1, isChoose
                                ? "choose value branches must use quoted text, such as \"north\" ("
                                : "case needs a value");
                            malformedBranch = true;
                            break;
                        }
                        matches = !branchTaken &&
                            conditionIsTrue(selectorExpression + " = " + caseExpression, variables, &types);
                    }

                    if (matches) {
                        branchTaken = true;
                        executeBlock(program, branchOpen + 1, branchClose, variables, types,
                                     defaults, switchFlow, manualMode, uiMode, blockIndex);
                    }
                    branchLine = branchClose + 1;
                }

                // Default is order-independent: run it only after every case has been checked.
                if (!malformedBranch && !branchTaken && sawDefault) {
                    executeBlock(program, defaultOpen + 1, defaultClose, variables, types,
                                 defaults, switchFlow, manualMode, uiMode, blockIndex);
                }

                if (switchFlow.stopped) { flow.stopped = true; return; }
                if (switchFlow.returned) {
                    flow.returned = true;
                    flow.returnValue = switchFlow.returnValue;
                    return;
                }
                if (switchFlow.continued) { flow.continued = true; return; }
                // A break inside a selected case exits this switch, not its parent loop.
                i = close;
                if (malformedBranch) continue;
                continue;
            }
            if (cmd == "repeat") {
                std::string countExpression = trim(line.substr(std::string("repeat").size()));
                if (!countExpression.empty() && (countExpression.back() == '(' || countExpression.back() == '{'))
                    countExpression = trim(countExpression.substr(0, countExpression.size() - 1));
                double requestedCount = 0;
                if (countExpression.empty() || !evaluateExpression(countExpression, variables, requestedCount) ||
                    !std::isfinite(requestedCount) || requestedCount < 0 ||
                    std::floor(requestedCount) != requestedCount || requestedCount > 100000.0) {
                    reportError(i + 1, "use repeat WHOLE_NUMBER ( ... ); the count must be between 0 and 100000");
                    i = close;
                    continue;
                }
                const std::uint64_t repeatCount = static_cast<std::uint64_t>(requestedCount);
                for (std::uint64_t iteration = 0; iteration < repeatCount; ++iteration) {
#ifdef __ANDROID__
                    if (androidStopRequested.load()) { flow.stopped = true; return; }
#endif
                    Flow inner;
                    executeBlock(program, open + 1, close, variables, types, defaults,
                                 inner, manualMode, uiMode, blockIndex);
                    if (inner.stopped) { flow.stopped = true; return; }
                    if (inner.returned) {
                        flow.returned = true;
                        flow.returnValue = inner.returnValue;
                        return;
                    }
                    if (inner.broke) break;
                    // A continue only skips the remainder of this repetition.
                }
                i = close;
                continue;
            }
            if (cmd == "try") {
                std::size_t catchLine = close + 1;
                while (catchLine < end && trim(program[catchLine]).empty()) ++catchLine;
                std::vector<std::string> catchTokens;
                std::size_t catchOpen = 0, catchClose = 0;
                bool hasCatch = false;
                if (catchLine < end) {
                    catchTokens = tokenize(trim(program[catchLine]));
                    hasCatch = !catchTokens.empty() && lower(catchTokens[0]) == "catch";
                }
                if (hasCatch && !findBlock(program, catchLine, end, catchOpen, catchClose, blockIndex)) {
                    reportError(catchLine + 1, "catch needs a code block");
                    i = close;
                    continue;
                }

                Flow tryFlow;
                bool threw = false;
                std::string errorMessage;
                try {
                    TrgTryDepthGuard tryGuard;
                    executeBlock(program, open + 1, close, variables, types, defaults,
                                 tryFlow, manualMode, uiMode, blockIndex);
                } catch (const std::exception& error) {
                    threw = true;
                    errorMessage = error.what();
                }

                if (threw) {
                    if (!hasCatch) throw TrgScriptException(errorMessage);
                    const std::string errorName = catchTokens.size() >= 2 && validName(catchTokens[1])
                        ? catchTokens[1] : "error";
                    const auto previousValue = variables.find(errorName);
                    const bool hadPreviousValue = previousValue != variables.end();
                    VariableValue savedValue;
                    if (hadPreviousValue) savedValue = previousValue->second;
                    const auto previousType = types.find(errorName);
                    const bool hadPreviousType = previousType != types.end();
                    const std::string savedType = hadPreviousType ? previousType->second : "";
                    variables[errorName] = errorMessage;
                    types[errorName] = "word";

                    Flow catchFlow;
                    executeBlock(program, catchOpen + 1, catchClose, variables, types, defaults,
                                 catchFlow, manualMode, uiMode, blockIndex);
                    if (hadPreviousValue) variables[errorName] = savedValue;
                    else variables.erase(errorName);
                    if (hadPreviousType) types[errorName] = savedType;
                    else types.erase(errorName);

                    if (catchFlow.stopped) { flow.stopped = true; return; }
                    if (catchFlow.returned) { flow.returned = true; flow.returnValue = catchFlow.returnValue; return; }
                    if (catchFlow.broke) { flow.broke = true; return; }
                    if (catchFlow.continued) { flow.continued = true; return; }
                    i = catchClose;
                } else {
                    if (tryFlow.stopped) { flow.stopped = true; return; }
                    if (tryFlow.returned) { flow.returned = true; flow.returnValue = tryFlow.returnValue; return; }
                    if (tryFlow.broke) { flow.broke = true; return; }
                    if (tryFlow.continued) { flow.continued = true; return; }
                    i = hasCatch ? catchClose : close;
                }
                continue;
            }
            if (cmd == "group") {
                const bool namedGroup = tokens.size() >= 2 && validName(tokens[1]);
                const std::string groupName = namedGroup ? tokens[1] : "";
                std::unordered_set<std::string> before;
                for (const auto& item : variables) before.insert(item.first);
                const std::string previousGroup = currentUiGroup;
                Defaults localDefaults = defaults;
                if (namedGroup && uiMode) {
                    bool initiallyVisible = true;
                    for (std::size_t part = 2; part + 1 < tokens.size(); part += 2)
                        if (lower(tokens[part]) == "visible") initiallyVisible = lower(valueFor(tokens[part + 1], variables)) == "true";
                    auto group = std::find_if(uiGroups.begin(), uiGroups.end(), [&](const UiGroup& item) { return item.name == groupName; });
                    const std::string parentGroup = currentUiGroup == groupName ? "default" : currentUiGroup;
                    if (group == uiGroups.end()) uiGroups.push_back({groupName, initiallyVisible, parentGroup});
                    else { group->visible = initiallyVisible; group->parent = parentGroup; }
                    currentUiGroup = groupName;
                }
                if (!groupName.empty()) { groupStack.push_back(groupName); groupSnapshots.push_back(before); }
                const std::vector<std::string> membership = groupStack;
                Flow inner;
                executeBlock(program, open + 1, close, variables, types, localDefaults, inner, manualMode,
                             namedGroup && uiMode ? true : uiMode, blockIndex);
                if (!groupName.empty()) { groupStack.pop_back(); groupSnapshots.pop_back(); }
                currentUiGroup = previousGroup;
                if (!groupName.empty()) {
                    
                    
                    for (const auto& item : variables) {
                        if (before.count(item.first) || variableGroups.count(item.first)) continue;
                        variableGroups[item.first] = membership;
                    }
                }
                if (inner.stopped) { flow.stopped = true; return; }
                if (inner.returned) { flow.returned = true; flow.returnValue = inner.returnValue; return; }
            } else if (cmd == "for") {
                if (tokens.size() != 6 || lower(tokens[1]) != "each" ||
                    !validName(tokens[2]) || lower(tokens[3]) != "in" ||
                    !variables.count(tokens[4]) || !types.count(tokens[4]) ||
                    (types[tokens[4]] != "list" && types[tokens[4]] != "stack" && types[tokens[4]] != "queue" && types[tokens[4]] != "num_array")) {
                    reportError(i + 1, "use for each ITEM in LIST ( ... )");
                    i = close;
                    continue;
                }
                const auto* sourceItems = std::get_if<VariableList>(&variables[tokens[4]].value);
                const auto* numericSource = std::get_if<std::vector<double>>(&variables[tokens[4]].value);
                const auto* queueSource = std::get_if<std::shared_ptr<QueueData>>(&variables[tokens[4]].value);
                if (!sourceItems && !numericSource && (!queueSource || !*queueSource)) {
                    reportError(i + 1, "for each needs a list, stack, queue, or numeric array", tokens[4]);
                    i = close;
                    continue;
                }
                VariableList items;
                if (numericSource) {
                    items.reserve(numericSource->size());
                    for (double value : *numericSource) items.push_back(std::make_shared<VariableValue>(value));
                } else if (queueSource && *queueSource) {
                    const std::size_t first = (*queueSource)->head;
                    const auto& queueItems = (*queueSource)->items;
                    if (first < queueItems.size())
                        items.assign(queueItems.begin() + static_cast<std::ptrdiff_t>(first), queueItems.end());
                } else {
                    items = *sourceItems;
                }
                const std::string itemName = tokens[2];
                const auto previousValue = variables.find(itemName);
                const bool hadPreviousValue = previousValue != variables.end();
                VariableValue savedValue;
                if (hadPreviousValue) savedValue = previousValue->second;
                const auto previousType = types.find(itemName);
                const bool hadPreviousType = previousType != types.end();
                const std::string savedType = hadPreviousType ? previousType->second : "";
                for (const auto& item : items) {
                    if (!item) continue;
                    variables[itemName] = *item;
                    types[itemName] = runtimeTypeName(*item);
                    Flow iteration;
                    executeBlock(program, open + 1, close, variables, types, defaults,
                                 iteration, manualMode, uiMode, blockIndex);
                    if (iteration.stopped) { flow.stopped = true; break; }
                    if (iteration.returned) {
                        flow.returned = true;
                        flow.returnValue = iteration.returnValue;
                        break;
                    }
                    if (iteration.broke) break;
                    // continue intentionally advances to the next item.
                }
                if (hadPreviousValue) variables[itemName] = savedValue;
                else variables.erase(itemName);
                if (hadPreviousType) types[itemName] = savedType;
                else types.erase(itemName);
                if (flow.stopped || flow.returned) return;
            } else if (cmd == "every") {
                long long interval = 0;
                if (tokens.size() < 2 || !parseDurationMilliseconds(valueFor(tokens[1], variables), interval) || interval <= 0) {
                    reportError(i + 1, "use every 1s ( ... ) or every 100ms ( ... )");
                    i = close;
                    continue;
                }
                EveryTask task;
                task.body.assign(program.begin() + static_cast<std::ptrdiff_t>(open + 1),
                                 program.begin() + static_cast<std::ptrdiff_t>(close));
                task.blockIndex = std::make_shared<ProgramBlockIndex>(task.body);
                task.interval = std::chrono::milliseconds(interval);
                task.nextRun = std::chrono::steady_clock::now() + task.interval;
                task.manualMode = manualMode;
                task.uiMode = uiMode;
                everyTasks.push_back(task);
                appendOutput("Scheduled repeating code every " + std::to_string(interval) + " ms.\r\n");
            } else if (cmd == "if") {
                const auto conditionFromHeader = [](const std::string& header, const std::string& keyword) {
                    std::string condition = trim(header.substr(keyword.size()));
                    if (!condition.empty() && (condition.back() == '(' || condition.back() == '{')) condition = trim(condition.substr(0, condition.size() - 1));
                    return condition;
                };
                bool branchTaken = false;
                Flow branchFlow;
                const std::string firstHeader = trim(line);
                if (conditionIsTrue(conditionFromHeader(firstHeader, "if"), variables, &types)) {
                    branchTaken = true;
                    executeBlock(program, open + 1, close, variables, types, defaults, branchFlow, manualMode, uiMode, blockIndex);
                }
                std::size_t chainLine = close + 1;
                std::size_t finalChainClose = close;
                while (chainLine < end) {
                    while (chainLine < end && trim(program[chainLine]).empty()) ++chainLine;
                    if (chainLine >= end) break;
                    const std::string chainHeader = trim(program[chainLine]);
                    const std::string loweredHeader = lower(chainHeader);
                    const bool isElseIf = loweredHeader.rfind("else if", 0) == 0 &&
                        (loweredHeader.size() == 7 || std::isspace(static_cast<unsigned char>(loweredHeader[7])) ||
                         loweredHeader[7] == '(');
                    const bool isElse = !isElseIf && (loweredHeader == "else" || loweredHeader.rfind("else(", 0) == 0 ||
                        (loweredHeader.rfind("else", 0) == 0 && loweredHeader.size() > 4 &&
                         std::isspace(static_cast<unsigned char>(loweredHeader[4]))));
                    if (!isElseIf && !isElse) break;
                    std::size_t chainOpen = 0, chainClose = 0;
                    if (!findBlock(program, chainLine, end, chainOpen, chainClose, blockIndex)) break;
                    finalChainClose = chainClose;
                    const bool matches = isElse || conditionIsTrue(conditionFromHeader(chainHeader, "else if"), variables, &types);
                    if (!branchTaken && matches) {
                        branchTaken = true;
                        executeBlock(program, chainOpen + 1, chainClose, variables, types, defaults, branchFlow, manualMode, uiMode, blockIndex);
                    }
                    chainLine = chainClose + 1;
                    if (isElse) break;
                }
                if (branchFlow.stopped) { flow.stopped = true; return; }
                if (branchFlow.returned) { flow.returned = true; flow.returnValue = branchFlow.returnValue; return; }
                if (branchFlow.broke) { flow.broke = true; return; }
                if (branchFlow.continued) { flow.continued = true; return; }
                if (finalChainClose > close) close = finalChainClose;
            } else {
                const std::size_t conditionStart = line.find_first_of(" \t");
                std::string condition = conditionStart == std::string::npos ? "" : trim(line.substr(conditionStart + 1));
                if (!condition.empty() && condition.back() == '(') condition = trim(condition.substr(0, condition.size() - 1));
                // TRG_LOOP_LIMIT controls the per-loop iteration guard.
                // The default remains 100000; setting it to 0 explicitly disables
                // the iteration cap for trusted local programs.
                std::uint64_t loopLimit = 100000;
                if (const char* configuredLimit = std::getenv("TRG_LOOP_LIMIT")) {
                    char* end = nullptr;
                    errno = 0;
                    const unsigned long long parsedLimit = std::strtoull(configuredLimit, &end, 10);
                    if (end != configuredLimit && *end == '\0' && errno != ERANGE)
                        loopLimit = static_cast<std::uint64_t>(parsedLimit);
                }
                std::uint64_t guard = 0;
                while (conditionIsTrue(condition, variables, &types)) {
                    if (loopLimit != 0 && ++guard > loopLimit) {
                        reportError(i + 1, "loop limit reached (set TRG_LOOP_LIMIT to change it; 0 disables the cap)");
                        break;
                    }
                    Flow inner;
                    executeBlock(program, open + 1, close, variables, types, defaults, inner, manualMode, uiMode, blockIndex);
                    if (inner.stopped) { flow.stopped = true; return; }
                if (inner.returned) { flow.returned = true; flow.returnValue = inner.returnValue; return; }
                    if (inner.broke) break;
#ifdef _WIN32
                    if (controlsEnabled) Sleep(10);
#elif defined(__ANDROID__)
                    if (controlsEnabled) std::this_thread::sleep_for(std::chrono::milliseconds(10));
#endif
                }
            }
            i = close;
            continue;
        }

        if (cmd == "throw") {
            const std::size_t messageStart = line.find_first_of(" \t");
            std::string message = messageStart == std::string::npos
                ? "TRG exception" : trim(line.substr(messageStart + 1));
            if (message.empty()) message = "TRG exception";
            if (trgTryDepth > 0) throw TrgScriptException(message);
            reportError(i + 1, message, "throw");
            continue;
        }

        if (cmd == "type_of" || cmd == "exists") {
            if (tokens.size() != 3 || !validName(tokens[2])) {
                reportError(i + 1, cmd == "type_of"
                    ? "use type_of VARIABLE RESULT" : "use exists VARIABLE RESULT");
                continue;
            }
            const auto found = variables.find(tokens[1]);
            if (cmd == "exists") {
                variables[tokens[2]] = found != variables.end();
                types[tokens[2]] = "toggle";
            } else {
                if (found == variables.end()) {
                    reportError(i + 1, "cannot inspect undefined variable", tokens[1]);
                    continue;
                }
                variables[tokens[2]] = types.count(tokens[1])
                    ? types[tokens[1]] : runtimeTypeName(found->second);
                types[tokens[2]] = "word";
            }
            continue;
        }

        if (cmd == "assert" || cmd == "assert_equal") {
            if (cmd == "assert") {
                const std::size_t start = line.find_first_of(" \t");
                const std::string condition = start == std::string::npos
                    ? "" : trim(line.substr(start + 1));
                if (condition.empty() || !conditionIsTrue(condition, variables, &types))
                    reportError(i + 1, "assertion failed", condition);
            } else {
                if (tokens.size() != 3) {
                    reportError(i + 1, "use assert_equal ACTUAL EXPECTED");
                    continue;
                }
                const std::string actual = valueFor(tokens[1], variables);
                const std::string expected = valueFor(tokens[2], variables);
                double actualNumber = 0, expectedNumber = 0;
                const bool equal = parseNumber(actual, actualNumber) &&
                    parseNumber(expected, expectedNumber)
                    ? std::fabs(actualNumber - expectedNumber) <= 1e-12
                    : actual == expected;
                if (!equal)
                    reportError(i + 1, "assert_equal failed: " + actual + " != " + expected);
            }
            continue;
        }

        if (cmd == "test") {
            if (tokens.size() < 2) {
                reportError(i + 1, "use test begin|assert|equal|summary");
                continue;
            }
            const std::string action = lower(tokens[1]);
            if (action == "begin") {
                trgTestRunner = {};
                trgTestRunner.active = true;
                trgTestRunner.suite = tokens.size() >= 3
                    ? valueFor(tokens[2], variables) : "TRG tests";
                appendOutput("TEST SUITE: " + trgTestRunner.suite + "\r\n");
            } else if (action == "assert") {
                if (!trgTestRunner.active) {
                    reportError(i + 1, "use test begin before test assert");
                    continue;
                }
                const std::size_t conditionStart = positionAfterArgument(line, tokens[1]);
                const std::string condition = conditionStart == std::string::npos
                    ? "" : trim(line.substr(conditionStart));
                const bool passed = !condition.empty() && conditionIsTrue(condition, variables, &types);
                if (passed) ++trgTestRunner.passed;
                else ++trgTestRunner.failed;
                appendOutput(std::string(passed ? "PASS " : "FAIL ") + condition + "\r\n");
            } else if (action == "equal") {
                if (!trgTestRunner.active || tokens.size() != 4) {
                    reportError(i + 1, "use test begin, then test equal ACTUAL EXPECTED");
                    continue;
                }
                const std::string actual = valueFor(tokens[2], variables);
                const std::string expected = valueFor(tokens[3], variables);
                double actualNumber = 0, expectedNumber = 0;
                const bool passed = parseNumber(actual, actualNumber) &&
                    parseNumber(expected, expectedNumber)
                    ? std::fabs(actualNumber - expectedNumber) <= 1e-12
                    : actual == expected;
                if (passed) ++trgTestRunner.passed;
                else ++trgTestRunner.failed;
                appendOutput(std::string(passed ? "PASS " : "FAIL ") +
                             actual + " == " + expected + "\r\n");
            } else if (action == "summary") {
                if (!trgTestRunner.active) {
                    reportError(i + 1, "no test suite is active");
                    continue;
                }
                appendOutput("TEST SUMMARY: " + std::to_string(trgTestRunner.passed) +
                             " passed, " + std::to_string(trgTestRunner.failed) + " failed\r\n");
                const bool failed = trgTestRunner.failed != 0;
                const std::string suite = trgTestRunner.suite;
                trgTestRunner.active = false;
                if (failed) reportError(i + 1, "test suite contains failed checks", suite);
            } else {
                reportError(i + 1, "unknown test action", action);
            }
            continue;
        }

        if (cmd == "export") {
            if (!activeModuleExportState || tokens.size() != 2 || !validName(tokens[1])) {
                reportError(i + 1, "export NAME is only valid inside an imported module");
                continue;
            }
            const std::string name = lower(tokens[1]);
            if (userFunctions.count(name)) activeModuleExportState->functions.insert(name);
            else if (variables.count(tokens[1])) activeModuleExportState->values.insert(tokens[1]);
            else reportError(i + 1, "cannot export an undefined module member", tokens[1]);
            continue;
        }

        if (cmd == "return") {
            if (tokens.size() < 2) {
                flow.returnValue = VariableValue();
            } else {
                const std::string raw = trim(line.substr(line.find_first_of(" \t") + 1));
                double numeric = 0;
                if (evaluateExpression(raw, variables, numeric)) {
                    flow.returnValue = numeric;
                } else if (tokens.size() == 2 && variables.count(tokens[1])) {
                    flow.returnValue = variables[tokens[1]];
                } else if (tokens.size() == 2 &&
                           (lower(tokens[1]) == "true" || lower(tokens[1]) == "false")) {
                    flow.returnValue = lower(tokens[1]) == "true";
                } else {
                    std::string textValue;
                    for (std::size_t part = 1; part < tokens.size(); ++part) {
                        if (part > 1) textValue += ' ';
                        textValue += valueFor(tokens[part], variables);
                    }
                    flow.returnValue = textValue;
                }
            }
            flow.returned = true;
            return;
        }
        if (cmd == "break") { flow.broke = true; return; }
        if (cmd == "continue") { flow.continued = true; return; }
        if (cmd == "stop" || cmd == "exit") { flow.stopped = true; return; }

        
        // Short UI transforms: move NAME y +10, dupe NAME y +10,
        // and center NAME (or center screen NAME).
        if (uiMode && ((cmd == "move" && tokens.size() == 4 &&
                (lower(tokens[2]) == "x" || lower(tokens[2]) == "y")) ||
                cmd == "dupe" || cmd == "center")) {
            const bool centerCommand = cmd == "center";
            const std::string objectName = centerCommand
                ? (tokens.size() == 3 && lower(tokens[1]) == "screen" ? tokens[2] :
                   tokens.size() == 2 ? tokens[1] : "")
                : tokens.size() == 4 ? tokens[1] : "";
            if (objectName.empty()) {
                reportError(i + 1, centerCommand ? "use center NAME or center screen NAME" :
                    (cmd == "move" ? "use move NAME x|y OFFSET" : "use dupe NAME x|y OFFSET"));
                continue;
            }
            auto block = std::find_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == objectName; });
            auto sprite = std::find_if(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == objectName; });
            auto button = std::find_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == objectName; });
            auto text = std::find_if(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == objectName; });
            const bool exists = block != uiBlocks.end() || sprite != uiSprites.end() ||
                button != uiButtons.end() || text != uiTexts.end();
            if (!exists) { reportError(i + 1, "unknown UI object", objectName); continue; }
            if (centerCommand) {
                if (block != uiBlocks.end()) { block->x = (100.0 - block->width) * 0.5; block->y = (100.0 - block->height) * 0.5; }
                else if (sprite != uiSprites.end()) { sprite->x = (100.0 - sprite->width) * 0.5; sprite->y = (100.0 - sprite->height) * 0.5; }
                else if (button != uiButtons.end()) { button->x = (100.0 - button->width) * 0.5; button->y = (100.0 - button->height) * 0.5; button->autoLayout = false; }
                else { text->x = 50.0; text->y = 50.0 - text->size * 0.3; text->align = "center"; }
                refreshCollisionWatches(variables, types);
                continue;
            }
            const std::string axis = lower(tokens[2]);
            if (axis != "x" && axis != "y") {
                reportError(i + 1, "move/dupe axis must be x or y", axis);
                continue;
            }
            double offset = 0;
            if (!parseUiMeasurement(valueFor(tokens[3], variables), axis == "x" ? 0 : 1, offset)) {
                reportError(i + 1, "move/dupe offset must be a number, px, or s measurement", tokens[3]);
                continue;
            }
            if (cmd == "move") {
                if (block != uiBlocks.end()) { if (axis == "x") block->x += offset; else block->y += offset; }
                else if (sprite != uiSprites.end()) { if (axis == "x") sprite->x += offset; else sprite->y += offset; }
                else if (button != uiButtons.end()) { if (axis == "x") button->x += offset; else button->y += offset; button->autoLayout = false; }
                else { if (axis == "x") text->x += offset; else text->y += offset; }
                refreshCollisionWatches(variables, types);
                continue;
            }
            std::string newName = objectName + "_copy";
            for (int suffix = 2; ; ++suffix) {
                const bool used = std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == newName; }) ||
                    std::any_of(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == newName; }) ||
                    std::any_of(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == newName; }) ||
                    std::any_of(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == newName; });
                if (!used) break;
                newName = objectName + "_copy" + std::to_string(suffix);
            }
            if (block != uiBlocks.end()) {
                UiBlock copy = *block; copy.name = newName; copy.group = currentUiGroup;
                if (axis == "x") copy.x += offset; else copy.y += offset;
                copy.visible = true; uiBlocks.push_back(std::move(copy));
            } else if (sprite != uiSprites.end()) {
                UiSprite copy = *sprite; copy.name = newName; copy.group = currentUiGroup;
                if (axis == "x") copy.x += offset; else copy.y += offset;
                copy.visible = true; uiSprites.push_back(std::move(copy));
            } else if (button != uiButtons.end()) {
                UiButton copy = *button; copy.name = newName; copy.group = currentUiGroup;
                if (axis == "x") copy.x += offset; else copy.y += offset;
                copy.autoLayout = false; copy.visible = true; uiButtons.push_back(std::move(copy));
            } else {
                UiText copy = *text; copy.name = newName; copy.group = currentUiGroup;
                if (axis == "x") copy.x += offset; else copy.y += offset;
                copy.visible = true; uiTexts.push_back(std::move(copy));
            }
            variables["last_ui_object"] = newName;
            types["last_ui_object"] = "word";
            refreshCollisionWatches(variables, types);
            continue;
        }

        if (cmd == "register" || cmd == "registry" || cmd == "move" ||
            cmd == "register_add" || cmd == "add" || cmd == "subtract" ||
            cmd == "multiply" || cmd == "divide") {
            if (!manualMode) { reportError(i + 1, "low-level commands need add (manual)", cmd); continue; }
            if (cmd == "register" || cmd == "registry") {
                const std::string name = tokens.size() > 1 ? unbraced(tokens[1]) : "";
                if (tokens.size() < 2 || tokens.size() > 3 || !validName(name)) {
                    reportError(i + 1, "use register NAME [num|word|toggle|color]");
                    continue;
                }
                const std::string type = tokens.size() == 3 ? tokens[2] : "num";
                if (!defaults.count(type)) { reportError(i + 1, "unknown register type", type); continue; }
                if (type == "num") { double numeric = 0; parseNumber(defaults[type], numeric); variables[name] = numeric; }
                else if (type == "toggle") variables[name] = defaults[type] == "true";
                else variables[name] = defaults[type];
                types[name] = type;
                continue;
            }
            const std::string name = tokens.size() > 1 ? unbraced(tokens[1]) : "";
            if (tokens.size() != 3 || !variables.count(name)) {
                reportError(i + 1, "register instruction needs an existing register and value");
                continue;
            }
            const std::string type = types.count(name) ? types[name] : "num";
            if (cmd == "move") {
                const std::string value = valueFor(tokens[2], variables);
                if (type == "num") {
                    double numeric = 0;
                    if (!evaluateExpression(tokens[2], variables, numeric)) { reportError(i + 1, "invalid number", tokens[2]); continue; }
                    variables[name] = numeric;
                } else if (type == "toggle") {
                    const std::string toggleValue = lower(value);
                    if (toggleValue != "true" && toggleValue != "false") { reportError(i + 1, "toggle must be true or false", value); continue; }
                    variables[name] = toggleValue == "true";
                } else if (type == "color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "invalid color", value); continue; }
                    variables[name] = value;
                } else variables[name] = value;
                continue;
            }
            double left = 0, right = 0;
            if (type != "num" || !parseNumber(static_cast<std::string>(variables[name]), left) ||
                !evaluateExpression(tokens[2], variables, right)) {
                reportError(i + 1, "arithmetic instructions need numeric registers and values");
                continue;
            }
            if (cmd == "add" || cmd == "register_add") left += right;
            else if (cmd == "subtract") left -= right;
            else if (cmd == "multiply") left *= right;
            else if (right == 0) { reportError(i + 1, "division by zero"); continue; }
            else left /= right;
            variables[name] = left;
            continue;
        }

        
        if (cmd == "ui") {
            if (!uiMode) { reportError(i + 1, "UI editing commands need add (ui)"); continue; }
            if (tokens.size() < 3) { reportError(i + 1, "use ui create|duplicate|delete|rename|move|resize|color|shape"); continue; }
            const std::string action = lower(tokens[1]);
            const auto uniqueUiName = [&]() {
                std::string candidate;
                do { candidate = "object_" + std::to_string(uiAutoNameCounter++); }
                while (std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == candidate; }) ||
                       std::any_of(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == candidate; }));
                return candidate;
            };
            if (action == "create") {
                if (tokens.size() < 14 || lower(tokens[2]) != "block") {
                    reportError(i + 1, "use ui create block NAME x X y Y w W h H color COLOR [shape SHAPE]");
                    continue;
                }
                UiBlock item;
                item.group = currentUiGroup;
                item.name = valueFor(tokens[3], variables);
                if (lower(item.name) == "auto") item.name = uniqueUiName();
                bool valid = validName(item.name);
                bool hasX = false, hasY = false, hasW = false, hasH = false, hasColor = false;
                for (std::size_t part = 4; valid && part + 1 < tokens.size(); part += 2) {
                    const std::string key = lower(tokens[part]);
                    const std::string value = valueFor(tokens[part + 1], variables);
                    double number = 0;
                    if (key == "x") { valid = parseNumber(value, item.x); hasX = valid; }
                    else if (key == "y") { valid = parseNumber(value, item.y); hasY = valid; }
                    else if (key == "w") { valid = parseNumber(value, item.width) && item.width > 0; hasW = valid; }
                    else if (key == "h") { valid = parseNumber(value, item.height) && item.height > 0; hasH = valid; }
                    else if (key == "z") { valid = parseNumber(value, number); if (valid) item.z = static_cast<int>(number); }
                    else if (key == "color") {
                        unsigned red = 0, green = 0, blue = 0;
                        valid = parseColor(value, red, green, blue);
                        if (valid) { item.color = value; hasColor = true; }
                    } else if (key == "label") {
                        item.label = value;
                    } else if (key == "noclip" || key == "no_clip") {
                        const std::string flag = lower(value);
                        valid = flag == "true" || flag == "false" || flag == "1" || flag == "0";
                        item.noClip = flag == "true" || flag == "1";
                    } else if (key == "shape") {
                        const std::string shape = lower(value);
                        valid = shape == "square" || shape == "rect" || shape == "circle" ||
                                shape == "triangle" || shape == "pentagon" || shape == "hexagon" || shape == "star";
                        if (valid) item.shape = shape == "rect" ? "square" : shape;
                    } else valid = false;
                }
                const bool exists = std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& other) { return other.name == item.name; });
                if (!valid || !hasX || !hasY || !hasW || !hasH || !hasColor || exists) {
                    reportError(i + 1, "ui create needs a unique name, x/y/w/h, a valid color, and an optional supported shape", item.name);
                    continue;
                }
                uiBlocks.push_back(item);
                variables["last_ui_object"] = item.name;
                types["last_ui_object"] = "word";
                continue;
            }
            if (action == "duplicate" || action == "copy") {
                if (tokens.size() != 4) { reportError(i + 1, "use ui duplicate SOURCE NAME"); continue; }
                const std::string sourceName = valueFor(tokens[2], variables);
                std::string newName = valueFor(tokens[3], variables);
                if (lower(newName) == "auto") newName = uniqueUiName();
                if (!validName(newName)) { reportError(i + 1, "duplicate name must be a valid identifier", newName); continue; }
                const bool nameUsed = std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == newName; }) ||
                                      std::any_of(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == newName; }) ||
                                      std::any_of(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == newName; }) ||
                                      std::any_of(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == newName; });
                if (nameUsed) { reportError(i + 1, "ui duplicate name already exists", newName); continue; }
                bool created = false;
                for (const UiBlock& source : uiBlocks) if (source.name == sourceName) {
                    UiBlock copy = source; copy.name = newName; copy.group = currentUiGroup;
                    copy.x += 3.0;
                    copy.y += 35.0;
                    copy.visible = true; uiBlocks.push_back(copy); created = true; break;
                }
                if (!created) for (const UiSprite& source : uiSprites) if (source.name == sourceName) {
                    UiSprite copy = source; copy.name = newName; copy.group = currentUiGroup;
                    copy.x += 3.0;
                    copy.y += 35.0;
                    copy.visible = true; uiSprites.push_back(copy); created = true; break;
                }
                if (!created) for (const UiButton& source : uiButtons) if (source.name == sourceName) {
                    UiButton copy = source; copy.name = newName; copy.group = currentUiGroup;
                    copy.x += 3.0;
                    copy.y += 35.0;
                    copy.visible = true; uiButtons.push_back(copy); created = true; break;
                }
                if (!created) for (const UiText& source : uiTexts) if (source.name == sourceName) {
                    UiText copy = source; copy.name = newName; copy.group = currentUiGroup;
                    copy.x += 3.0;
                    copy.y += 35.0;
                    copy.visible = true; uiTexts.push_back(copy); created = true; break;
                }
                if (!created) reportError(i + 1, "ui duplicate needs an existing UI object", sourceName);
                else {
                    variables["last_ui_object"] = newName;
                    types["last_ui_object"] = "word";
                }
                continue;
            }
            if (action == "delete" && tokens.size() == 3) {
                const std::string name = valueFor(tokens[2], variables);
                const auto oldBlocks = uiBlocks.size(); const auto oldSprites = uiSprites.size();
                const auto oldButtons = uiButtons.size(); const auto oldTexts = uiTexts.size();
                uiBlocks.erase(std::remove_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == name; }), uiBlocks.end());
                uiSprites.erase(std::remove_if(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == name; }), uiSprites.end());
                uiButtons.erase(std::remove_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == name; }), uiButtons.end());
                uiTexts.erase(std::remove_if(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == name; }), uiTexts.end());
                if (uiBlocks.size() == oldBlocks && uiSprites.size() == oldSprites && uiButtons.size() == oldButtons && uiTexts.size() == oldTexts)
                    reportError(i + 1, "unknown UI object", name);
                else physicsBodies.erase(name);
                continue;
            }
            if (action == "rename" && tokens.size() == 4) {
                const std::string oldName = valueFor(tokens[2], variables);
                const std::string newName = valueFor(tokens[3], variables);
                if (!validName(newName)) { reportError(i + 1, "new UI name must be a valid identifier", newName); continue; }
                const bool nameUsed = std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == newName && item.name != oldName; }) ||
                                      std::any_of(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == newName && item.name != oldName; }) ||
                                      std::any_of(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == newName && item.name != oldName; }) ||
                                      std::any_of(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == newName && item.name != oldName; });
                if (nameUsed) { reportError(i + 1, "UI name already exists", newName); continue; }
                bool renamed = false;
                for (UiBlock& item : uiBlocks) if (item.name == oldName) { item.name = newName; renamed = true; break; }
                if (!renamed) for (UiSprite& item : uiSprites) if (item.name == oldName) { item.name = newName; renamed = true; break; }
                if (!renamed) for (UiButton& item : uiButtons) if (item.name == oldName) { item.name = newName; renamed = true; break; }
                if (!renamed) for (UiText& item : uiTexts) if (item.name == oldName) { item.name = newName; renamed = true; break; }
                if (!renamed) reportError(i + 1, "unknown UI object", oldName);
                else {
                    auto body = physicsBodies.find(oldName);
                    if (body != physicsBodies.end()) {
                        PhysicsBody moved = body->second;
                        physicsBodies.erase(body);
                        moved.name = newName;
                        physicsBodies[newName] = moved;
                        for (auto& constraint : physicsConstraints) {
                            if (constraint.second.first == oldName) constraint.second.first = newName;
                            if (constraint.second.second == oldName) constraint.second.second = newName;
                        }
                    }
                    for (CollisionWatch& watch : collisionWatches) { if (watch.first == oldName) watch.first = newName; if (watch.second == oldName) watch.second = newName; }
                }
                continue;
            }
            const std::string name = tokens.size() > 2 ? valueFor(tokens[2], variables) : "";
            auto block = std::find_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == name; });
            auto sprite = std::find_if(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == name; });
            if (action == "move" && tokens.size() == 5) {
                double dx = 0, dy = 0;
                if (!evaluateExpression(tokens[3], variables, dx) || !evaluateExpression(tokens[4], variables, dy)) {
                    reportError(i + 1, "use ui move NAME DX DY"); continue;
                }
                if (block != uiBlocks.end()) { block->x += dx; block->y += dy; }
                else if (sprite != uiSprites.end()) { sprite->x += dx; sprite->y += dy; }
                else {
                    auto button = std::find_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == name; });
                    auto text = std::find_if(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == name; });
                    if (button != uiButtons.end()) { button->x += dx; button->y += dy; }
                    else if (text != uiTexts.end()) { text->x += dx; text->y += dy; }
                    else { reportError(i + 1, "unknown movable UI object", name); continue; }
                }
                refreshCollisionWatches(variables, types);
                continue;
            }
            if (action == "resize" && tokens.size() == 5) {
                double dw = 0, dh = 0;
                if (!evaluateExpression(tokens[3], variables, dw) || !evaluateExpression(tokens[4], variables, dh)) {
                    reportError(i + 1, "use ui resize NAME WIDTH_CHANGE HEIGHT_CHANGE"); continue;
                }
                if (block != uiBlocks.end() && block->width + dw > 0 && block->height + dh > 0) { block->width += dw; block->height += dh; }
                else if (sprite != uiSprites.end() && sprite->width + dw > 0 && sprite->height + dh > 0) { sprite->width += dw; sprite->height += dh; }
                else {
                    auto button = std::find_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == name; });
                    auto text = std::find_if(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == name; });
                    if (button != uiButtons.end() && button->width + dw > 0 && button->height + dh > 0) { button->width += dw; button->height += dh; }
                    else if (text != uiTexts.end() && text->size + dw > 0) { text->size += dw; }
                    else { reportError(i + 1, "resize needs a UI object and a positive result", name); continue; }
                }
                refreshCollisionWatches(variables, types);
                continue;
            }
            if (action == "color" && tokens.size() == 4) {
                const std::string color = valueFor(tokens[3], variables);
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(color, red, green, blue)) { reportError(i + 1, "ui color needs #RRGGBB or 0xRRGGBB", color); continue; }
                bool changed = false;
                for (UiBlock& item : uiBlocks) if (item.name == name) { item.color = color; changed = true; }
                for (UiButton& item : uiButtons) if (item.name == name) { item.color = color; changed = true; }
                for (UiText& item : uiTexts) if (item.name == name) { item.color = color; changed = true; }
                if (!changed) reportError(i + 1, "unknown recolorable UI object", name);
                continue;
            }
            if (action == "shape" && tokens.size() == 4) {
                const std::string shape = lower(valueFor(tokens[3], variables));
                if (block == uiBlocks.end() || (shape != "square" && shape != "rect" && shape != "circle" &&
                    shape != "triangle" && shape != "pentagon" && shape != "hexagon" && shape != "star")) {
                    reportError(i + 1, "ui shape needs a block and a supported shape", name); continue;
                }
                block->shape = shape == "rect" ? "square" : shape;
                block->cornerRadius = 0;
                continue;
            }
            reportError(i + 1, "unknown or invalid ui operation", action);
            continue;
        }

        if (cmd == "3d") {
            if (!threeDEnabled) { reportError(i + 1, "3D commands need add (3d)"); continue; }
            if (tokens.size() < 2) { reportError(i + 1, "use 3d box|sphere|camera|spawn|plane|texture|move|rotate|scale|color|rename|delete|clear"); continue; }
            const std::string action = lower(tokens[1]);
            const auto unique3DName = [&]() {
                std::string candidate;
                do { candidate = "model_" + std::to_string(threeDAutoNameCounter++); }
                while (std::any_of(ui3DObjects.begin(), ui3DObjects.end(), [&](const Ui3DObject& item) { return item.name == candidate; }));
                return candidate;
            };
            if (action == "box" || action == "sphere" || action == "camera" ||
                action == "spawn" || action == "plane") {
                Ui3DObject object;
                object.group = currentUiGroup;
                object.shape = action;
                object.name = tokens.size() > 2 ? valueFor(tokens[2], variables) : "";
                if (lower(object.name) == "auto") object.name = unique3DName();
                if (action == "camera") object.width = 1.1, object.height = 0.8, object.depth = 1.4;
                else if (action == "spawn") object.width = object.height = object.depth = 1.0;
                else if (action == "plane") object.width = object.depth = 6.0, object.height = 0.15;
                bool valid = validName(object.name);
                bool hasColor = false;
                for (std::size_t part = 3; valid && part + 1 < tokens.size(); part += 2) {
                    const std::string key = lower(tokens[part]);
                    const std::string value = valueFor(tokens[part + 1], variables);
                    double number = 0;
                    if (key == "x") valid = parseNumber(value, object.x);
                    else if (key == "y") valid = parseNumber(value, object.y);
                    else if (key == "z") valid = parseNumber(value, object.z);
                    else if (key == "w") valid = parseNumber(value, object.width) && object.width > 0;
                    else if (key == "h") valid = parseNumber(value, object.height) && object.height > 0;
                    else if (key == "d") valid = parseNumber(value, object.depth) && object.depth > 0;
                    else if (key == "size") {
                        valid = parseNumber(value, number) && number > 0;
                        if (valid) object.width = object.height = object.depth = number;
                    } else if (key == "color") {
                        unsigned red = 0, green = 0, blue = 0;
                        valid = parseColor(value, red, green, blue);
                        if (valid) { object.color = value; hasColor = true; }
                    } else valid = false;
                }
                const bool exists = std::any_of(ui3DObjects.begin(), ui3DObjects.end(), [&](const Ui3DObject& item) { return item.name == object.name; });
                if (!valid || !hasColor || exists) {
                    reportError(i + 1, "use 3d box|sphere|camera|spawn|plane NAME x X y Y z Z ... color COLOR", object.name);
                    continue;
                }
                ui3DObjects.push_back(object);
                variables["last_3d_object"] = object.name;
                types["last_3d_object"] = "word";
                continue;
            }
            if ((action == "duplicate" || action == "copy") && tokens.size() == 4) {
                const std::string sourceName = valueFor(tokens[2], variables);
                std::string newName = valueFor(tokens[3], variables);
                if (lower(newName) == "auto") newName = unique3DName();
                const bool nameUsed = std::any_of(ui3DObjects.begin(), ui3DObjects.end(),
                    [&](const Ui3DObject& item) { return item.name == newName; });
                auto source = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                    [&](const Ui3DObject& item) { return item.name == sourceName; });
                if (source == ui3DObjects.end() || !validName(newName) || nameUsed) {
                    reportError(i + 1, "use 3d duplicate EXISTING_NAME NEW_UNIQUE_NAME", sourceName);
                    continue;
                }
                Ui3DObject copy = *source;
                copy.name = newName;
                copy.group = currentUiGroup;
                copy.x += 1.0;
                copy.z += 1.0;
                copy.visible = true;
                ui3DObjects.push_back(copy);
                variables["last_3d_object"] = newName;
                types["last_3d_object"] = "word";
                continue;
            }
            if (action == "save" && tokens.size() == 3) {
                bool validPath = false;
                const std::filesystem::path scenePath = projectFilePath(valueFor(tokens[2], variables), validPath);
                if (!validPath) { reportError(i + 1, "3d save needs a project-relative .trgscene path"); continue; }
                const std::filesystem::path canonicalRoot = canonicalProjectPath(projectRoot);
                const std::filesystem::path canonicalTarget = canonicalProjectPath(scenePath);
                const std::filesystem::path relativeTarget = canonicalTarget.lexically_relative(canonicalRoot);
                if (relativeTarget.empty() || relativeTarget == ".." || *relativeTarget.begin() == "..") {
                    reportError(i + 1, "3d save cannot write outside the project directory"); continue;
                }
                std::error_code directoryError;
                if (!scenePath.parent_path().empty())
                    std::filesystem::create_directories(scenePath.parent_path(), directoryError);
                if (directoryError) { reportError(i + 1, "could not create the scene directory", directoryError.message()); continue; }
                std::ofstream sceneFile(scenePath, std::ios::binary | std::ios::trunc);
                if (!sceneFile) { reportError(i + 1, "could not write the 3D scene", scenePath.string()); continue; }
                sceneFile << "TRGSCENE 2\n" << ui3DObjects.size() << "\n";
                for (const Ui3DObject& item : ui3DObjects) {
                    sceneFile << std::quoted(item.name) << ' ' << std::quoted(item.group) << ' '
                              << std::quoted(item.shape) << ' ' << std::quoted(item.color) << ' '
                              << std::quoted(item.texture) << ' ' << std::setprecision(17)
                              << item.x << ' ' << item.y << ' ' << item.z << ' '
                              << item.width << ' ' << item.height << ' ' << item.depth << ' '
                              << item.rotateX << ' ' << item.rotateY << ' ' << item.rotateZ << ' '
                              << item.opacity << ' ' << (item.visible ? 1 : 0) << '\n';
                }
                if (!sceneFile) { reportError(i + 1, "failed while writing the 3D scene", scenePath.string()); continue; }
                appendOutput("Saved 3D scene: " + scenePath.string() + "\r\n");
                continue;
            }
            if (action == "load" && tokens.size() == 3) {
                bool validPath = false;
                const std::filesystem::path scenePath = projectExistingFile(valueFor(tokens[2], variables), validPath);
                if (!validPath || !std::filesystem::is_regular_file(scenePath)) {
                    reportError(i + 1, "3d load needs an existing project-relative .trgscene file", tokens[2]); continue;
                }
                std::ifstream sceneFile(scenePath, std::ios::binary);
                std::string magic;
                unsigned version = 0;
                std::size_t objectCount = 0;
                if (!sceneFile || !(sceneFile >> magic >> version >> objectCount) ||
                    magic != "TRGSCENE" || (version != 1 && version != 2) || objectCount > 100000) {
                    reportError(i + 1, "invalid or unsupported 3D scene file", scenePath.string()); continue;
                }
                std::vector<Ui3DObject> loadedObjects;
                loadedObjects.reserve(objectCount);
                std::unordered_set<std::string> loadedNames;
                bool validScene = true;
                for (std::size_t objectIndex = 0; objectIndex < objectCount; ++objectIndex) {
                    Ui3DObject item;
                    int visible = 0;
                    if (!(sceneFile >> std::quoted(item.name) >> std::quoted(item.group)
                          >> std::quoted(item.shape) >> std::quoted(item.color)) ||
                        (version >= 2 && !(sceneFile >> std::quoted(item.texture))) ||
                        !(sceneFile >> item.x >> item.y >> item.z
                          >> item.width >> item.height >> item.depth
                          >> item.rotateX >> item.rotateY >> item.rotateZ
                          >> item.opacity >> visible) ||
                        !validName(item.name) ||
                        (item.shape != "box" && item.shape != "sphere" && item.shape != "camera" &&
                         item.shape != "spawn" && item.shape != "plane") ||
                        (item.texture != "smooth" && item.texture != "grid" && item.texture != "metal" &&
                         item.texture != "wood" && item.texture != "stone") ||
                        item.width <= 0 || item.height <= 0 || item.depth <= 0 ||
                        item.opacity < 0 || item.opacity > 1 ||
                        (visible != 0 && visible != 1) ||
                        !loadedNames.insert(item.name).second) {
                        validScene = false;
                        break;
                    }
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(item.color, red, green, blue)) { validScene = false; break; }
                    item.visible = visible != 0;
                    loadedObjects.push_back(std::move(item));
                }
                std::string trailing;
                if (validScene && (sceneFile >> trailing)) validScene = false;
                if (!validScene || loadedObjects.size() != objectCount) {
                    reportError(i + 1, "3D scene contains invalid or incomplete object data", scenePath.string()); continue;
                }
                ui3DObjects = std::move(loadedObjects);
                if (variables.count("objects") && types["objects"] == "list") {
                    if (auto* names = std::get_if<VariableList>(&variables["objects"].value)) {
                        names->clear();
                        names->reserve(ui3DObjects.size());
                        for (const Ui3DObject& item : ui3DObjects)
                            names->push_back(std::make_shared<VariableValue>(item.name));
                    }
                }
                if (variables.count("objectCount")) {
                    variables["objectCount"] = static_cast<double>(ui3DObjects.size());
                    types["objectCount"] = "num";
                }
                if (variables.count("selectedIndex")) {
                    variables["selectedIndex"] = 0.0;
                    types["selectedIndex"] = "num";
                }
                if (variables.count("selectedName")) {
                    variables["selectedName"] = ui3DObjects.empty() ? std::string() : ui3DObjects.front().name;
                    types["selectedName"] = "word";
                }
                if (!ui3DObjects.empty()) {
                    const Ui3DObject& selected = ui3DObjects.front();
                    variables["currentColor"] = selected.color;
                    variables["posX"] = selected.x;
                    variables["posY"] = selected.y;
                    variables["posZ"] = selected.z;
                    variables["scaleX"] = selected.width / 2.0;
                    variables["scaleY"] = selected.height / 2.0;
                    variables["scaleZ"] = selected.depth / 2.0;
                    types["currentColor"] = "word";
                    types["posX"] = types["posY"] = types["posZ"] = "num";
                    types["scaleX"] = types["scaleY"] = types["scaleZ"] = "num";
                }
                appendOutput("Loaded 3D scene: " + scenePath.string() + "\r\n");
                continue;
            }
            if (action == "clear" && tokens.size() == 2) { ui3DObjects.clear(); continue; }
            const std::string name = tokens.size() > 2 ? valueFor(tokens[2], variables) : "";
            auto object = std::find_if(ui3DObjects.begin(), ui3DObjects.end(), [&](const Ui3DObject& item) { return item.name == name; });
            if (action == "delete" && tokens.size() == 3) {
                if (object == ui3DObjects.end()) reportError(i + 1, "unknown 3D object", name);
                else ui3DObjects.erase(object);
                continue;
            }
            if (action == "rename" && tokens.size() == 4) {
                const std::string newName = valueFor(tokens[3], variables);
                const bool nameUsed = std::any_of(ui3DObjects.begin(), ui3DObjects.end(),
                    [&](const Ui3DObject& item) { return item.name == newName && item.name != name; });
                if (object == ui3DObjects.end() || !validName(newName) || nameUsed) {
                    reportError(i + 1, "use 3d rename EXISTING_NAME NEW_UNIQUE_NAME");
                    continue;
                }
                object->name = newName;
                continue;
            }
            if (object == ui3DObjects.end()) { reportError(i + 1, "unknown 3D object", name); continue; }
            if (action == "move" && tokens.size() == 6) {
                double dx = 0, dy = 0, dz = 0;
                if (!evaluateExpression(tokens[3], variables, dx) ||
                    !evaluateExpression(tokens[4], variables, dy) ||
                    !evaluateExpression(tokens[5], variables, dz)) { reportError(i + 1, "use 3d move NAME DX DY DZ"); continue; }
                object->x += dx; object->y += dy; object->z += dz;
                continue;
            }
            if (action == "rotate" && tokens.size() == 6) {
                double rx = 0, ry = 0, rz = 0;
                if (!evaluateExpression(tokens[3], variables, rx) ||
                    !evaluateExpression(tokens[4], variables, ry) ||
                    !evaluateExpression(tokens[5], variables, rz)) { reportError(i + 1, "use 3d rotate NAME RX RY RZ"); continue; }
                object->rotateX += rx; object->rotateY += ry; object->rotateZ += rz;
                continue;
            }
            if (action == "scale" && (tokens.size() == 4 || tokens.size() == 6)) {
                double scaleX = 1, scaleY = 1, scaleZ = 1;
                if (tokens.size() == 4) {
                    if (!evaluateExpression(tokens[3], variables, scaleX)) {
                        reportError(i + 1, "3d scale needs a numeric factor"); continue;
                    }
                    scaleY = scaleX;
                    scaleZ = scaleX;
                } else if (!evaluateExpression(tokens[3], variables, scaleX) ||
                           !evaluateExpression(tokens[4], variables, scaleY) ||
                           !evaluateExpression(tokens[5], variables, scaleZ)) {
                    reportError(i + 1, "use 3d scale NAME FACTOR or 3d scale NAME X Y Z"); continue;
                }
                if (scaleX <= 0 || scaleX > 10 || scaleY <= 0 || scaleY > 10 ||
                    scaleZ <= 0 || scaleZ > 10) {
                    reportError(i + 1, "3d scale factors must be greater than 0 and at most 10"); continue;
                }
                object->width *= scaleX;
                object->height *= scaleY;
                object->depth *= scaleZ;
                continue;
            }
            if (action == "color" && tokens.size() == 4) {
                const std::string color = valueFor(tokens[3], variables);
                unsigned red = 0, green = 0, blue = 0;
                if (!parseColor(color, red, green, blue)) { reportError(i + 1, "3d color needs a valid color", color); continue; }
                object->color = color;
                continue;
            }
            if (action == "texture" && tokens.size() == 4) {
                const std::string texture = lower(valueFor(tokens[3], variables));
                static const std::unordered_set<std::string> textures = {"smooth","grid","metal","wood","stone"};
                if (!textures.count(texture)) {
                    reportError(i + 1, "3d texture must be smooth, grid, metal, wood, or stone", texture);
                    continue;
                }
                object->texture = texture;
                continue;
            }
            reportError(i + 1, "unknown or invalid 3D operation", action);
            continue;
        }

        if (cmd == "style") {
            if (!styleEnabled) { reportError(i + 1, "style needs add (style)"); continue; }
            if (tokens.size() >= 4 && lower(tokens[1]) == "apply") {
                const std::string targetName = tokens[2], styleName = lower(tokens[3]);
                const auto styleIt = uiStyles.find(styleName);
                if (styleIt == uiStyles.end()) { reportError(i + 1, "unknown style", styleName); continue; }
                const UiStyle& style = styleIt->second;
                bool targetFound = false;
                for (UiBlock& item : uiBlocks) if (item.name == targetName) {
                    if (style.hasBackground) item.color = style.background;
                    if (style.hasLabel) item.label = style.label;
                    if (style.hasGlow) { item.glowColor = style.glow; item.glowIntensity = style.glowIntensity; }
                    if (style.hasGradient) item.gradientColor = style.gradient;
                    if (style.hasGradientAngle) item.gradientAngle = style.gradientAngle;
                    if (style.hasShadow) item.shadowColor = style.shadow;
                    if (style.hasShadowBlur) item.shadowBlur = style.shadowBlur;
                    if (style.hasShadowX) item.shadowX = style.shadowX;
                    if (style.hasShadowY) item.shadowY = style.shadowY;
                    if (style.hasGrid) item.gridSize = style.gridSize;
                    if (style.hasGridColor) item.gridColor = style.gridColor;
                    if (style.hasZ) item.z = style.z;
                    if (style.hasAngle) item.angle = style.angle;
                    if (style.hasLineWidth) item.lineWidth = style.lineWidth;
                    if (style.hasVisible) item.visible = style.visible;
                    if (style.hasNoClip) item.noClip = style.noClip;
                    if (style.hasRadius) item.cornerRadius = style.radius;
                    if (style.hasOpacity) item.opacity = style.opacity;
                    if (style.hasX) item.x = style.x;
                    if (style.hasY) item.y = style.y;
                    if (style.hasWidth) item.width = style.width;
                    if (style.hasHeight) item.height = style.height;
                    targetFound = true; break;
                }
                if (!targetFound) for (UiButton& item : uiButtons) if (item.name == targetName) {
                    if (style.hasBackground) item.color = style.background;
                    if (style.hasText) item.textColor = style.text;
                    if (style.hasGradient) item.gradientColor = style.gradient;
                    if (style.hasGradientAngle) item.gradientAngle = style.gradientAngle;
                    if (style.hasShadow) item.shadowColor = style.shadow;
                    if (style.hasShadowBlur) item.shadowBlur = style.shadowBlur;
                    if (style.hasShadowX) item.shadowX = style.shadowX;
                    if (style.hasShadowY) item.shadowY = style.shadowY;
                    if (style.hasLabel) item.label = style.label;
                    if (style.hasX) { item.x = style.x; item.autoLayout = false; }
                    if (style.hasY) { item.y = style.y; item.autoLayout = false; }
                    if (style.hasWidth) item.width = style.width;
                    if (style.hasHeight) item.height = style.height;
                    if (style.hasRadius) item.cornerRadius = style.radius;
                    if (style.hasOpacity) item.opacity = style.opacity;
                    if (style.hasFont) item.font = style.font;
                    if (style.hasSize) item.textSize = std::clamp(style.size, 0.05, 1.0);
                    if (style.hasBold) item.textBold = style.bold;
                    if (style.hasGlow) reportError(i + 1, "glow styles currently apply to blocks, not buttons", targetName);
                    targetFound = true; break;
                }
                if (!targetFound) for (UiText& item : uiTexts) if (item.name == targetName) {
                    if (style.hasText) item.color = style.text;
                    if (style.hasOpacity) item.opacity = style.opacity;
                    if (style.hasX) item.x = style.x;
                    if (style.hasY) item.y = style.y;
                    if (style.hasFont) item.font = style.font;
                    if (style.hasSize) item.size = style.size;
                    if (style.hasBold) item.bold = style.bold;
                    if (style.hasAlign) item.align = style.align;
                    if (style.hasBackground || style.hasGlow || style.hasRadius)
                        reportError(i + 1, "background, glow, and radius styles apply to blocks or buttons", targetName);
                    targetFound = true; break;
                }
                if (!targetFound) reportError(i + 1, "unknown UI object for style", targetName);
                continue;
            }
            const std::size_t nameIndex = tokens.size() > 1 && lower(tokens[1]) == "name" ? 2 : 1;
            const auto validStyleName = [](const std::string& value) {
                if (value.empty() || !(std::isalpha(static_cast<unsigned char>(value[0])) || value[0] == '_')) return false;
                return std::all_of(value.begin(), value.end(), [](unsigned char ch) {
                    return std::isalnum(ch) || ch == '_' || ch == '-';
                });
            };
            if (nameIndex >= tokens.size() || !validStyleName(tokens[nameIndex])) {
                reportError(i + 1, "use style NAME ( ... ), style name NAME ( ... ), or style apply OBJECT NAME");
                continue;
            }
            std::size_t open = 0, close = 0;
            if (!findBlock(program, i, end, open, close, blockIndex)) {
                reportError(i + 1, "style definition needs a ( ... ) block", tokens[nameIndex]);
                continue;
            }
            UiStyle style;
            bool validStyle = true;
            for (std::size_t row = open + 1; row < close; ++row) {
                const auto parts = tokenize(trim(program[row]));
                if (parts.empty()) continue;
                std::string property = lower(parts[0]);
                if (property == "color" || property == "background-color") property = "background";
                if (property == "text_color" || property == "font_color" || property == "font-color" || property == "text-color") property = "text";
                if (property == "font-size") property = "size";
                if (property == "font-family") property = "font";
                if (property == "text-align") property = "align";
                if (property == "text-bold" || property == "font-weight") property = "bold";
                if (property == "border-radius") property = "radius";
                if (property == "z-index" || property == "layer") property = "z";
                if (property == "rotation") property = "angle";
                if (property == "stroke-width") property = "line_width";
                if (property == "no_clip") property = "noclip";
                auto getValue = [&](std::size_t index) -> std::string {
                    return index < parts.size() ? valueFor(parts[index], variables) : std::string();
                };
                double number = 0; unsigned red = 0, green = 0, blue = 0;
                if (property == "background" && parts.size() == 2) {
                    style.background = getValue(1); validStyle = parseColor(style.background, red, green, blue); style.hasBackground = validStyle;
                } else if (property == "text" && parts.size() == 2) {
                    style.text = getValue(1); validStyle = parseColor(style.text, red, green, blue); style.hasText = validStyle;
                } else if (property == "label" && parts.size() == 2) {
                    style.label = getValue(1); validStyle = !style.label.empty(); style.hasLabel = validStyle;
                } else if ((property == "x" || property == "y" || property == "w" || property == "h") && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), number);
                    if (validStyle && property == "x") { style.x = number; style.hasX = true; }
                    else if (validStyle && property == "y") { style.y = number; style.hasY = true; }
                    else if (validStyle && property == "w") { validStyle = number > 0; style.width = number; style.hasWidth = validStyle; }
                    else if (validStyle && property == "h") { validStyle = number > 0; style.height = number; style.hasHeight = validStyle; }
                } else if (property == "glow" && (parts.size() == 2 || parts.size() == 3)) {
                    style.glow = getValue(1); validStyle = parseColor(style.glow, red, green, blue);
                    if (validStyle && parts.size() == 3) validStyle = parseNumber(getValue(2), style.glowIntensity) && style.glowIntensity >= 0 && style.glowIntensity <= 5;
                    style.hasGlow = validStyle;
                } else if (property == "gradient" && parts.size() == 2) {
                    style.gradient = getValue(1); validStyle = parseColor(style.gradient, red, green, blue); style.hasGradient = validStyle;
                } else if (property == "gradient_angle" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.gradientAngle); style.hasGradientAngle = validStyle;
                } else if (property == "shadow" && parts.size() == 2) {
                    style.shadow = getValue(1); validStyle = parseColor(style.shadow, red, green, blue); style.hasShadow = validStyle;
                } else if (property == "shadow_blur" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.shadowBlur) && style.shadowBlur >= 0 && style.shadowBlur <= 100; style.hasShadowBlur = validStyle;
                } else if (property == "shadow_x" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.shadowX) && std::abs(style.shadowX) <= 100; style.hasShadowX = validStyle;
                } else if (property == "shadow_y" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.shadowY) && std::abs(style.shadowY) <= 100; style.hasShadowY = validStyle;
                } else if (property == "grid" && parts.size() == 2) {
                    validStyle = parseUiMeasurement(getValue(1), 2, style.gridSize) && style.gridSize > 0; style.hasGrid = validStyle;
                } else if (property == "grid_color" && parts.size() == 2) {
                    style.gridColor = getValue(1); validStyle = parseColor(style.gridColor, red, green, blue); style.hasGridColor = validStyle;
                } else if (property == "z" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), number) && number >= -100000 && number <= 100000;
                    if (validStyle) { style.z = static_cast<int>(number); style.hasZ = true; }
                } else if (property == "angle" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.angle) && std::abs(style.angle) <= 360000; style.hasAngle = validStyle;
                } else if (property == "line_width" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.lineWidth) && style.lineWidth > 0 && style.lineWidth <= 100; style.hasLineWidth = validStyle;
                } else if (property == "visible" && parts.size() == 2) {
                    const std::string flag = lower(getValue(1)); validStyle = flag == "true" || flag == "false" || flag == "1" || flag == "0";
                    style.visible = flag == "true" || flag == "1"; style.hasVisible = validStyle;
                } else if (property == "noclip" && parts.size() == 2) {
                    const std::string flag = lower(getValue(1)); validStyle = flag == "true" || flag == "false" || flag == "1" || flag == "0";
                    style.noClip = flag == "true" || flag == "1"; style.hasNoClip = validStyle;
                } else if (property == "radius" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.radius) && style.radius >= 0; style.hasRadius = validStyle;
                } else if (property == "opacity" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.opacity) && style.opacity >= 0 && style.opacity <= 1; style.hasOpacity = validStyle;
                } else if (property == "font" && parts.size() == 2) {
                    style.font = lower(getValue(1)); if (style.font == "monospace") style.font = "mono";
                    validStyle = style.font == "sans" || style.font == "serif" || style.font == "mono"; style.hasFont = validStyle;
                } else if (property == "size" && parts.size() == 2) {
                    validStyle = parseNumber(getValue(1), style.size) && style.size > 0; style.hasSize = validStyle;
                } else if (property == "bold" && parts.size() == 2) {
                    const std::string flag = lower(getValue(1)); validStyle = flag == "true" || flag == "false" || flag == "1" || flag == "0" || flag == "bold" || flag == "normal";
                    style.bold = flag == "true" || flag == "1" || flag == "bold"; style.hasBold = validStyle;
                } else if (property == "align" && parts.size() == 2) {
                    style.align = lower(getValue(1)); validStyle = style.align == "left" || style.align == "center" || style.align == "right"; style.hasAlign = validStyle;
                } else validStyle = false;
                if (!validStyle) { reportError(row + 1, "invalid style property or value", property); break; }
            }
            if (validStyle) uiStyles[lower(tokens[nameIndex])] = style;
            i = close;
            continue;
        }

        if (cmd == "layout") {
            if (!uiMode || tokens.size() < 4 || !validName(tokens[1]) ||
                (tokens.size() - 2) % 2 != 0) {
                reportError(i + 1, "use layout PARENT mode horizontal|vertical|grid|absolute [gap N] [padding N] [columns N] [align start|center|end|stretch]");
                continue;
            }
            trg::ui::LayoutSpec spec;
            spec.parent = tokens[1];
            const auto layoutParent = std::find_if(uiBlocks.begin(), uiBlocks.end(),
                [&](const UiBlock& item) { return item.name == spec.parent; });
            if (layoutParent == uiBlocks.end()) {
                reportError(i + 1, "layout parent must be an existing named block", spec.parent);
                continue;
            }
            bool validLayout = true, hasMode = false;
            for (std::size_t a = 2; a + 1 < tokens.size(); a += 2) {
                const std::string key = lower(tokens[a]);
                const std::string value = valueFor(tokens[a + 1], variables);
                double number = 0;
                if (key == "mode") {
                    const std::string mode = lower(value);
                    if (mode == "absolute") spec.mode = trg::ui::LayoutMode::Absolute;
                    else if (mode == "horizontal" || mode == "row") spec.mode = trg::ui::LayoutMode::Horizontal;
                    else if (mode == "vertical" || mode == "column") spec.mode = trg::ui::LayoutMode::Vertical;
                    else if (mode == "grid") spec.mode = trg::ui::LayoutMode::Grid;
                    else validLayout = false;
                    hasMode = true;
                } else if (key == "gap" || key == "padding" || key == "padding_left" ||
                           key == "padding_right" || key == "padding_top" || key == "padding_bottom") {
                    if (!parseNumber(value, number) || number < 0 || !std::isfinite(number)) validLayout = false;
                    else if (key == "gap") spec.gap = number;
                    else if (key == "padding") spec.paddingLeft = spec.paddingRight =
                        spec.paddingTop = spec.paddingBottom = number;
                    else if (key == "padding_left") spec.paddingLeft = number;
                    else if (key == "padding_right") spec.paddingRight = number;
                    else if (key == "padding_top") spec.paddingTop = number;
                    else spec.paddingBottom = number;
                } else if (key == "columns") {
                    if (!parseNumber(value, number) || number < 1 || number > 64 ||
                        std::floor(number) != number) validLayout = false;
                    else spec.columns = static_cast<unsigned>(number);
                } else if (key == "align" || key == "align_x" || key == "align_y") {
                    const std::string align = lower(value);
                    trg::ui::LayoutAlign parsed;
                    if (align == "start" || align == "left" || align == "top") parsed = trg::ui::LayoutAlign::Start;
                    else if (align == "center") parsed = trg::ui::LayoutAlign::Center;
                    else if (align == "end" || align == "right" || align == "bottom") parsed = trg::ui::LayoutAlign::End;
                    else if (align == "stretch" || align == "fill") parsed = trg::ui::LayoutAlign::Stretch;
                    else { validLayout = false; continue; }
                    if (key == "align_y") spec.vertical = parsed;
                    else if (key == "align_x") spec.horizontal = parsed;
                    else spec.horizontal = spec.vertical = parsed;
                } else validLayout = false;
                if (!validLayout) break;
            }
            if (!hasMode || !validLayout) {
                reportError(i + 1, "invalid layout mode, spacing, columns, or alignment", spec.parent);
                continue;
            }
            auto existing = std::find_if(uiLayouts.begin(), uiLayouts.end(),
                [&](const trg::ui::LayoutSpec& item) { return item.parent == spec.parent; });
            if (existing == uiLayouts.end()) uiLayouts.push_back(spec);
            else *existing = spec;
            continue;
        }

        if (cmd == "text" || cmd == "input") {
            const bool isInput = cmd == "input";
            if (!uiMode || tokens.size() < (isInput ? 2u : 2u)) {
                reportError(i + 1, "use text [NAME] VALUE [x X] [y Y] [size SIZE] [z LAYER] [color COLOR] [parent PANEL] [font sans|serif|mono] [align left|center|right]");
                continue;
            }
            UiText text;
            text.group = currentUiGroup;
            text.isInput = isInput;
            if (isInput) { text.color = "#20202A"; text.background = "#FFFFFFFF"; }
            std::size_t firstProperty = 2;
            if (isInput) {
                const std::string first = lower(tokens[1]);
                if (first == "name" && tokens.size() >= 3) {
                    text.name = valueFor(tokens[2], variables);
                    firstProperty = 3;
                } else if (first == "label" || first == "placeholder" || first == "value" ||
                           first == "text" || first == "x" || first == "y" || first == "w" ||
                           first == "h" ||
                           first == "size" || first == "color" || first == "background" ||
                           first == "parent" || first == "z" || first == "noclip") {
                    firstProperty = 1;
                } else {
                    text.name = valueFor(tokens[1], variables);
                }
                text.value.clear();
                if (text.name.empty()) {
                    do { text.name = "input_" + std::to_string(uiAutoNameCounter++); }
                    while (std::any_of(uiTexts.begin(), uiTexts.end(),
                        [&](const UiText& item) { return item.name == text.name; }));
                }
            }
            const bool explicitTextName = !isInput && lower(tokens[1]) == "name" && tokens.size() >= 4;
            const bool named = !isInput && !explicitTextName && tokens.size() >= 3 && validName(tokens[1]) &&
                lower(tokens[2]) != "x" && lower(tokens[2]) != "y" &&
                lower(tokens[2]) != "size" && lower(tokens[2]) != "color" &&
                lower(tokens[2]) != "font" && lower(tokens[2]) != "align" &&
                lower(tokens[2]) != "parent" && lower(tokens[2]) != "z" &&
                lower(tokens[2]) != "placeholder" && lower(tokens[2]) != "value" &&
                lower(tokens[2]) != "background" && lower(tokens[2]) != "w" &&
                lower(tokens[2]) != "h" && lower(tokens[2]) != "name";
            if (explicitTextName) {
                text.name = valueFor(tokens[2], variables);
                text.value = valueFor(tokens[3], variables);
                firstProperty = 4;
            } else if (named) {
                text.name = valueFor(tokens[1], variables);
                text.value = valueFor(tokens[2], variables);
                firstProperty = 3;
            } else if (!isInput) {
                text.name = "text_" + std::to_string(uiTexts.size());
                text.value = valueFor(tokens[1], variables);
                firstProperty = 2;
            }
            unsigned red = 0, green = 0, blue = 0;
            bool validText = ((tokens.size() - firstProperty) % 2 == 0);
            for (std::size_t part = firstProperty; validText && part + 1 < tokens.size(); part += 2) {
                std::string key = lower(tokens[part]);
                if (key == "font_color" || key == "font-color") key = "color";
                if (key == "font_size" || key == "font-size") key = "size";
                if (key == "text_align" || key == "text-align") key = "align";
                if (key == "text_bold" || key == "text-bold") key = "bold";
                const std::string value = valueFor(tokens[part + 1], variables);
                if (key == "name") text.name = value;
                else if (key == "parent") text.parent = value;
                else if (key == "label" && isInput) text.label = value;
                else if (key == "placeholder" && isInput) text.placeholder = value;
                else if ((key == "value" || key == "text") && isInput) text.value = value;
                else if (key == "background" && isInput) { text.background = value; validText = parseColor(value, red, green, blue); }
                else if (key == "w" && isInput) validText = parseUiMeasurement(value, 0, text.width) && text.width > 0;
                else if (key == "h" && isInput) validText = parseUiMeasurement(value, 1, text.height) && text.height > 0;
                else if (key == "noclip" || key == "no_clip") {
                    const std::string flag = lower(value);
                    validText = flag == "true" || flag == "false" || flag == "1" || flag == "0";
                    text.noClip = flag == "true" || flag == "1";
                }
                else if (key == "x") validText = parseUiMeasurement(value, 0, text.x);
                else if (key == "y") validText = parseUiMeasurement(value, 1, text.y);
                else if (key == "size") validText = parseUiMeasurement(value, 2, text.size) && text.size > 0;
                else if (key == "z") { double layer = 0; validText = parseNumber(value, layer) && layer >= -50000 && layer <= 50000; if (validText) text.z = static_cast<int>(layer); }
                else if (key == "color") { text.color = value; validText = parseColor(value, red, green, blue); }
                else if (key == "font") {
                    text.font = lower(value);
                    if (text.font == "monospace") text.font = "mono";
                    validText = text.font == "sans" || text.font == "serif" || text.font == "mono";
                } else if (key == "align") {
                    text.align = lower(value);
                    validText = text.align == "left" || text.align == "center" || text.align == "right";
                } else if (key == "bold") text.bold = lower(value) == "true" || value == "1";
                else if (key == "opacity") validText = parseNumber(value, text.opacity) && text.opacity >= 0 && text.opacity <= 1;
                else validText = false;
                if (!validText) break;
            }
            if (!validText || text.color.empty() || text.size <= 0 ||
                (isInput && (text.width <= 0 || text.height <= 0 || !validName(text.name)))) {
                reportError(i + 1, "invalid text position, size, color, font, alignment, or opacity", text.name);
                continue;
            }
            // Text labels are allowed to repeat (for example, multiple objects named
            // "title"). Keep internal object identifiers unique by suffixing later
            // occurrences instead of rejecting an otherwise valid UI declaration.
            const std::string requestedName = text.name;
            auto textNameExists = [&](const std::string& candidate) {
                return std::any_of(uiTexts.begin(), uiTexts.end(),
                    [&](const UiText& item) { return item.name == candidate; });
            };
            if (text.name.empty()) {
                do { text.name = std::string(isInput ? "input_" : "text_") + std::to_string(uiAutoNameCounter++); }
                while (textNameExists(text.name));
            }
            if (isInput) {
                const bool nameUsed = textNameExists(text.name) ||
                    std::any_of(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == text.name; }) ||
                    std::any_of(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == text.name; }) ||
                    std::any_of(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == text.name; });
                if (nameUsed) {
                    reportError(i + 1, "input name must be unique across UI objects", text.name);
                    continue;
                }
                variables[text.name] = text.value;
                types[text.name] = "word";
            } else if (textNameExists(text.name)) {
                std::size_t suffix = 2;
                do {
                    text.name = requestedName + "_" + std::to_string(suffix++);
                } while (textNameExists(text.name));
            }
            uiTexts.push_back(std::move(text));
            continue;
        }
        if (cmd == "pixel_buffer") {
            if (!uiMode || !manualMode) {
                reportError(i + 1, "pixel_buffer requires both add (ui) and add (manual)");
                continue;
            }
            if (tokens.size() < 3) {
                reportError(i + 1, "use pixel_buffer create|clear|write|read|set|get|fill|line|address|row|present|show|hide|remove");
                continue;
            }
            const std::string action = lower(tokens[1]);
            auto findPixelBuffer = [&](const std::string& name) {
                return std::find_if(uiPixelBuffers.begin(), uiPixelBuffers.end(),
                    [&](const UiPixelBuffer& item) { return item.name == name; });
            };
            auto readInteger = [&](std::size_t at, int low, int high, int& out) {
                return at < tokens.size() && parsePixelBufferInteger(tokens[at], variables, low, high, out);
            };
            auto readColor = [&](std::size_t at, std::uint32_t& out) {
                return at < tokens.size() && parsePixelBufferColor(tokens[at], variables, out);
            };

            if (action == "create") {
                if ((tokens.size() != 5 && tokens.size() != 6) || !validName(tokens[2])) {
                    reportError(i + 1, "use pixel_buffer create NAME WIDTH HEIGHT [ARGB32]");
                    continue;
                }
                if (findPixelBuffer(tokens[2]) != uiPixelBuffers.end()) {
                    reportError(i + 1, "pixel buffer name already exists", tokens[2]);
                    continue;
                }
                int width = 0, height = 0;
                if (!readInteger(3, 1, MaximumPixelBufferDimension, width) ||
                    !readInteger(4, 1, MaximumPixelBufferDimension, height)) {
                    reportError(i + 1, "pixel buffer dimensions must be whole numbers from 1 to 2048");
                    continue;
                }
                const std::size_t count = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
                std::size_t used = 0;
                for (const UiPixelBuffer& item : uiPixelBuffers) used += item.pixels.size();
                if (count > MaximumPixelBufferPixels || used > MaximumPixelBufferPixels - count) {
                    reportError(i + 1, "pixel buffers are limited to 262144 total pixels per scene");
                    continue;
                }
                std::uint32_t initial = 0;
                if (tokens.size() == 6 && !readColor(5, initial)) {
                    reportError(i + 1, "invalid ARGB32 initial pixel colour", tokens[5]);
                    continue;
                }
                try {
                    UiPixelBuffer item;
                    item.name = tokens[2];
                    item.group = currentUiGroup;
                    item.width = width;
                    item.height = height;
                    item.pixels.assign(count, initial);
                    item.dirty = true;
                    uiPixelBuffers.push_back(std::move(item));
                } catch (const std::exception&) {
                    reportError(i + 1, "could not allocate the requested pixel buffer", tokens[2]);
                }
                continue;
            }

            auto buffer = findPixelBuffer(tokens[2]);
            if (action == "remove") {
                if (tokens.size() != 3 || buffer == uiPixelBuffers.end()) {
                    reportError(i + 1, "use pixel_buffer remove NAME for an existing buffer");
                    continue;
                }
                uiPixelBuffers.erase(buffer);
                continue;
            }
            if (buffer == uiPixelBuffers.end()) {
                reportError(i + 1, "unknown pixel buffer", tokens[2]);
                continue;
            }

            if (action == "clear") {
                std::uint32_t color = 0;
                if (tokens.size() != 4 || !readColor(3, color)) {
                    reportError(i + 1, "use pixel_buffer clear NAME ARGB32");
                    continue;
                }
                std::fill(buffer->pixels.begin(), buffer->pixels.end(), color);
                buffer->dirty = true;
                continue;
            }

            if (action == "write" || action == "read") {
                const bool writing = action == "write";
                if (tokens.size() != 5) {
                    reportError(i + 1, writing ? "use pixel_buffer write NAME INDEX ARGB32" :
                        "use pixel_buffer read NAME INDEX RESULT");
                    continue;
                }
                int index = 0;
                if (!readInteger(3, 0, static_cast<int>(buffer->pixels.size() - 1), index)) {
                    reportError(i + 1, "pixel index is outside the buffer", tokens[3]);
                    continue;
                }
                std::uint32_t* pixels = buffer->pixels.data(); // pixels[index], like a uint32_t*.
                if (writing) {
                    std::uint32_t color = 0;
                    if (!readColor(4, color)) {
                        reportError(i + 1, "pixel_buffer write needs a valid ARGB32 value", tokens[4]);
                        continue;
                    }
                    pixels[index] = color;
                    buffer->dirty = true;
                } else {
                    if (!validName(tokens[4])) {
                        reportError(i + 1, "pixel_buffer read needs a valid result variable", tokens[4]);
                        continue;
                    }
                    variables[tokens[4]] = static_cast<double>(pixels[index]);
                    types[tokens[4]] = "num";
                }
                continue;
            }

            if (action == "set" || action == "get") {
                const bool writing = action == "set";
                if (tokens.size() != 6) {
                    reportError(i + 1, writing ? "use pixel_buffer set NAME X Y ARGB32" :
                        "use pixel_buffer get NAME X Y RESULT");
                    continue;
                }
                int x = 0, y = 0;
                if (!readInteger(3, 0, buffer->width - 1, x) ||
                    !readInteger(4, 0, buffer->height - 1, y)) {
                    reportError(i + 1, "pixel coordinates are outside the buffer");
                    continue;
                }
                const std::size_t offset = static_cast<std::size_t>(y) *
                    static_cast<std::size_t>(buffer->width) + static_cast<std::size_t>(x);
                std::uint32_t* pixels = buffer->pixels.data();
                if (writing) {
                    std::uint32_t color = 0;
                    if (!readColor(5, color)) {
                        reportError(i + 1, "pixel_buffer set needs a valid ARGB32 value", tokens[5]);
                        continue;
                    }
                    pixels[offset] = color;
                    buffer->dirty = true;
                } else {
                    if (!validName(tokens[5])) {
                        reportError(i + 1, "pixel_buffer get needs a valid result variable", tokens[5]);
                        continue;
                    }
                    variables[tokens[5]] = static_cast<double>(pixels[offset]);
                    types[tokens[5]] = "num";
                }
                continue;
            }

            if (action == "address" || action == "row") {
                const bool address = action == "address";
                if (tokens.size() != (address ? 6u : 5u) || !validName(tokens.back())) {
                    reportError(i + 1, address ? "use pixel_buffer address NAME X Y RESULT" :
                        "use pixel_buffer row NAME Y RESULT");
                    continue;
                }
                int x = 0, y = 0;
                if (address) {
                    if (!readInteger(3, 0, buffer->width - 1, x) ||
                        !readInteger(4, 0, buffer->height - 1, y)) {
                        reportError(i + 1, "pixel coordinates are outside the buffer");
                        continue;
                    }
                    variables[tokens[5]] = static_cast<double>(
                        static_cast<std::size_t>(y) * static_cast<std::size_t>(buffer->width) +
                        static_cast<std::size_t>(x));
                } else {
                    if (!readInteger(3, 0, buffer->height - 1, y)) {
                        reportError(i + 1, "pixel row is outside the buffer", tokens[3]);
                        continue;
                    }
                    variables[tokens[4]] = static_cast<double>(
                        static_cast<std::size_t>(y) * static_cast<std::size_t>(buffer->width));
                }
                types[tokens.back()] = "num";
                continue;
            }

            if (action == "fill") {
                if (tokens.size() != 8) {
                    reportError(i + 1, "use pixel_buffer fill NAME X Y WIDTH HEIGHT ARGB32");
                    continue;
                }
                int x = 0, y = 0, fillWidth = 0, fillHeight = 0;
                std::uint32_t color = 0;
                if (!readInteger(3, 0, buffer->width - 1, x) ||
                    !readInteger(4, 0, buffer->height - 1, y) ||
                    !readInteger(5, 1, MaximumPixelBufferDimension, fillWidth) ||
                    !readInteger(6, 1, MaximumPixelBufferDimension, fillHeight) ||
                    !readColor(7, color)) {
                    reportError(i + 1, "pixel_buffer fill needs an in-range origin, positive size and valid ARGB32");
                    continue;
                }
                const int right = std::min(buffer->width, x + fillWidth);
                const int bottom = std::min(buffer->height, y + fillHeight);
                for (int row = y; row < bottom; ++row) {
                    std::uint32_t* pixels = buffer->pixels.data() +
                        static_cast<std::size_t>(row) * static_cast<std::size_t>(buffer->width);
                    std::fill(pixels + x, pixels + right, color);
                }
                buffer->dirty = true;
                continue;
            }

            if (action == "line") {
                if (tokens.size() != 8) {
                    reportError(i + 1, "use pixel_buffer line NAME X1 Y1 X2 Y2 ARGB32");
                    continue;
                }
                int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
                std::uint32_t color = 0;
                if (!readInteger(3, 0, buffer->width - 1, x1) ||
                    !readInteger(4, 0, buffer->height - 1, y1) ||
                    !readInteger(5, 0, buffer->width - 1, x2) ||
                    !readInteger(6, 0, buffer->height - 1, y2) ||
                    !readColor(7, color)) {
                    reportError(i + 1, "pixel_buffer line needs in-range endpoints and valid ARGB32");
                    continue;
                }
                int dx = std::abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
                int dy = -std::abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
                int error = dx + dy;
                std::uint32_t* pixels = buffer->pixels.data();
                while (true) {
                    pixels[static_cast<std::size_t>(y1) * static_cast<std::size_t>(buffer->width) +
                           static_cast<std::size_t>(x1)] = color;
                    if (x1 == x2 && y1 == y2) break;
                    const int twiceError = 2 * error;
                    if (twiceError >= dy) { error += dy; x1 += sx; }
                    if (twiceError <= dx) { error += dx; y1 += sy; }
                }
                buffer->dirty = true;
                continue;
            }

            if (action == "present") {
                if (tokens.size() != 7) {
                    reportError(i + 1, "use pixel_buffer present NAME X Y WIDTH HEIGHT");
                    continue;
                }
                double x = 0, y = 0, width = 0, height = 0;
                if (!evaluateExpression(tokens[3], variables, x) ||
                    !evaluateExpression(tokens[4], variables, y) ||
                    !evaluateExpression(tokens[5], variables, width) ||
                    !evaluateExpression(tokens[6], variables, height) ||
                    !std::isfinite(x) || !std::isfinite(y) ||
                    !std::isfinite(width) || !std::isfinite(height) ||
                    width <= 0 || height <= 0 || std::abs(x) > 10000 ||
                    std::abs(y) > 10000 || width > 10000 || height > 10000) {
                    reportError(i + 1, "pixel_buffer present needs finite coordinates and positive display dimensions");
                    continue;
                }
                buffer->x = x;
                buffer->y = y;
                buffer->displayWidth = width;
                buffer->displayHeight = height;
                buffer->visible = true;
                continue;
            }

            if (action == "show" || action == "hide") {
                buffer->visible = action == "show";
                continue;
            }

            reportError(i + 1, "unknown pixel_buffer action", action);
            continue;
        }
        if (cmd == "button") {
            if (!uiMode) { reportError(i + 1, "button needs add (ui)"); continue; }
            std::size_t open = i, close = i;
            bool headerHasBlock = false;
            const std::string buttonHeader = trim(program[i]);
            if (!buttonHeader.empty() && (buttonHeader.back() == '(' || buttonHeader.back() == '{')) headerHasBlock = true;
            if (!headerHasBlock) {
                for (std::size_t next = i + 1; next < end; ++next) {
                    const std::string candidate = trim(program[next]);
                    if (candidate.empty() || candidate.rfind("//", 0) == 0) continue;
                    headerHasBlock = !candidate.empty() && (candidate[0] == '(' || candidate[0] == '{');
                    break;
                }
            }
            const bool hasBody = headerHasBlock && findBlock(program, i, end, open, close, blockIndex);
            UiButton button;
            button.group = currentUiGroup;
            button.manualMode = manualMode;
            button.color = "#FFFFFFFF";
            button.textColor = "#FFFFFF";
            // The opening parenthesis belongs to the block syntax, not to
            // the button's key/value property list.
            const std::size_t buttonHeaderEnd =
                !tokens.empty() && (tokens.back() == "(" || tokens.back() == "{")
                    ? tokens.size() - 1 : tokens.size();
            std::string referencedStyle;
            for (std::size_t a = 1; a + 1 < buttonHeaderEnd; ++a)
                if (lower(tokens[a]) == "style") { referencedStyle = lower(tokens[a + 1]); break; }
            bool validButton = true, hasX = false, hasY = false;
            if (!referencedStyle.empty()) {
                const auto styleIt = uiStyles.find(referencedStyle);
                if (styleIt == uiStyles.end()) { reportError(i + 1, "unknown button style", referencedStyle); validButton = false; }
                else {
                    const UiStyle& style = styleIt->second;
                    if (style.hasBackground) button.color = style.background;
                    if (style.hasText) button.textColor = style.text;
                    if (style.hasGradient) button.gradientColor = style.gradient;
                    if (style.hasGradientAngle) button.gradientAngle = style.gradientAngle;
                    if (style.hasShadow) button.shadowColor = style.shadow;
                    if (style.hasShadowBlur) button.shadowBlur = style.shadowBlur;
                    if (style.hasShadowX) button.shadowX = style.shadowX;
                    if (style.hasShadowY) button.shadowY = style.shadowY;
                    if (style.hasVisible) button.visible = style.visible;
                    if (style.hasNoClip) button.noClip = style.noClip;
                    if (style.hasLabel) button.label = style.label;
                    if (style.hasX) { button.x = style.x; hasX = true; }
                    if (style.hasY) { button.y = style.y; hasY = true; }
                    if (style.hasWidth) button.width = style.width;
                    if (style.hasHeight) button.height = style.height;
                    if (style.hasRadius) button.cornerRadius = style.radius;
                    if (style.hasOpacity) button.opacity = style.opacity;
                    if (style.hasFont) button.font = style.font;
                    if (style.hasSize) button.textSize = std::clamp(style.size, 0.05, 1.0);
                    if (style.hasBold) button.textBold = style.bold;
                }
            }
            for (std::size_t a = 1; validButton && a < buttonHeaderEnd;) {
                const std::string key = lower(tokens[a]);
                if (key == "style") { a += 2; continue; }
                if (a + 1 >= buttonHeaderEnd) { reportError(i + 1, "button properties need a value", key); validButton = false; break; }
                std::size_t valueIndex = a + 1;
                if (tokens[valueIndex] == "=" && valueIndex + 1 < buttonHeaderEnd) ++valueIndex;
                const std::string property = valueFor(tokens[valueIndex], variables);
                std::string k = key;
                if (k == "background") k = "color";
                if (k == "font_color" || k == "font-color") k = "text_color";
                if (k == "font_size" || k == "font-size") k = "text_size";
                if (k == "text-bold") k = "bold";
                if (k == "rounding") k = "edges";
                if (k == "text_bold") k = "bold";
                double number = 0;
                if (k == "parent") button.parent = property;
                else if (k == "name") button.name = property;
                else if (k == "label") button.label = property;
                else if (k == "noclip" || k == "no_clip") {
                    const std::string flag = lower(property);
                    if (flag != "true" && flag != "false" && flag != "1" && flag != "0") validButton = false;
                    else button.noClip = flag == "true" || flag == "1";
                }
                else if (k == "color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(property, red, green, blue)) { reportError(i + 1, "button color must be #RRGGBB or 0xRRGGBB", property); validButton = false; }
                    else button.color = property;
                } else if (k == "text_color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(property, red, green, blue)) { reportError(i + 1, "button text_color must be a color", property); validButton = false; }
                    else button.textColor = property;
                } else if (k == "gradient" || k == "shadow") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(property, red, green, blue)) { reportError(i + 1, "button gradient or shadow must be a color", property); validButton = false; }
                    else if (k == "gradient") button.gradientColor = property;
                    else button.shadowColor = property;
                } else if (k == "gradient_angle" || k == "shadow_blur" || k == "shadow_x" || k == "shadow_y") {
                    if (!parseNumber(property, number)) validButton = false;
                    else if (k == "gradient_angle") button.gradientAngle = number;
                    else if (k == "shadow_blur" && number >= 0 && number <= 100) button.shadowBlur = number;
                    else if (k == "shadow_x" && std::abs(number) <= 100) button.shadowX = number;
                    else if (k == "shadow_y" && std::abs(number) <= 100) button.shadowY = number;
                    else validButton = false;
                } else if (k == "font") {
                    button.font = lower(property); if (button.font == "monospace") button.font = "mono";
                    if (button.font != "sans" && button.font != "serif" && button.font != "mono") validButton = false;
                } else if (k == "bold") {
                    const std::string flag = lower(property);
                    if (flag != "true" && flag != "false" && flag != "1" && flag != "0") validButton = false;
                    else button.textBold = flag == "true" || flag == "1";
                } else if (k == "text_size") {
                    const bool screenUnit = property.size() > 1 &&
                        (lower(property.substr(property.size() - 2)) == "px" ||
                         lower(property.substr(property.size() - 1)) == "s");
                    if (screenUnit) {
                        double measured = 0;
                        if (!parseUiMeasurement(property, 2, measured) || measured <= 0) validButton = false;
                        else {
                            const double targetPixels = measured * std::min(trgScreenWidth, trgScreenHeight) / 100.0;
                            const double buttonPixels = std::max(1.0, std::min(
                                button.width * trgScreenWidth / 100.0,
                                button.height * trgScreenHeight / 100.0));
                            button.textSize = targetPixels / buttonPixels;
                        }
                    } else if (!parseNumber(property, number) || number <= 0 || number > 1) validButton = false;
                    else button.textSize = number;
                } else if (k == "opacity") {
                    if (!parseNumber(property, number) || number < 0 || number > 1) validButton = false; else button.opacity = number;
                } else if (k == "edges" || k == "shape") {
                    const std::string edge = lower(property);
                    if (edge == "round" || edge == "rounded") button.cornerRadius = 7;
                    else if (edge == "square") button.cornerRadius = 0;
                    else { reportError(i + 1, "button edges must be round or square", property); validButton = false; }
                } else if (k == "radius") {
                    if (!parseNumber(property, number) || number < 0) { reportError(i + 1, "button radius must be zero or more", property); validButton = false; }
                    else button.cornerRadius = number;
                } else if (k == "x" || k == "y" || k == "w" || k == "h") {
                    if (lower(property) != "auto") {
                        if (!(k == "x" ? parseUiMeasurement(property, 0, number) :
                              k == "y" ? parseUiMeasurement(property, 1, number) :
                              parseUiMeasurement(property, k == "w" ? 0 : 1, number))) {
                            reportError(i + 1, "invalid button coordinate or measurement", tokens[a + 1]); validButton = false;
                        } else if (k == "x") { button.x = number; hasX = true; }
                        else if (k == "y") { button.y = number; hasY = true; }
                        else if (k == "w") button.width = number;
                        else button.height = number;
                    }
                } else { reportError(i + 1, "unknown button property", k); validButton = false; }
                a = valueIndex + 1;
            }
            if (button.name.empty()) {
                do {
                    button.name = "button_" + std::to_string(uiAutoNameCounter++);
                } while (std::any_of(uiButtons.begin(), uiButtons.end(),
                    [&](const UiButton& item) { return item.name == button.name; }));
            }
            if (button.label.empty()) {
                reportError(i + 1, "button label is required");
                validButton = false;
            }
            if (!validName(button.name)) {
                reportError(i + 1, "button name must be a valid identifier", button.name);
                validButton = false;
            }
            if (button.width <= 0 || button.height <= 0 || button.opacity < 0 || button.opacity > 1) {
                reportError(i + 1, "button size and opacity are outside their valid range", button.name); validButton = false;
            }
            if (!validButton) { if (hasBody) i = close; continue; }
            const std::size_t flowIndex = static_cast<std::size_t>(std::count_if(
                uiButtons.begin(), uiButtons.end(), [](const UiButton& item) { return item.autoLayout; }));
            if (!hasX) button.x = 5.0 + static_cast<double>(flowIndex % 4) * 23.0;
            if (!hasY) button.y = 100.0 - (5.0 + static_cast<double>(flowIndex / 4) * 13.0) - button.height;
            button.autoLayout = !(hasX || hasY);
            if (std::any_of(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == button.name; })) {
                reportError(i + 1, "duplicate button name", button.name);
                if (hasBody) i = close;
                continue;
            }
            if (hasBody) {
                button.body.assign(program.begin() + static_cast<std::ptrdiff_t>(open + 1), program.begin() + static_cast<std::ptrdiff_t>(close));
                button.blockIndex = std::make_shared<ProgramBlockIndex>(button.body);
            }
            uiButtons.push_back(std::move(button));
            if (hasBody) i = close;
            continue;
        }
        
        if (cmd == "joystick") {
            if (!uiMode || !controlsEnabled || tokens.size() < 7) {
                reportError(i + 1, "use joystick [NAME] x X y Y size SIZE [color COLOR] [thumb COLOR] inside add (ui) and add (controls)");
                continue;
            }
            UiJoystick joystick;
            std::size_t firstProperty = 1;
            const std::string first = lower(tokens[1]);
            if (first == "name" && tokens.size() >= 3) {
                joystick.name = valueFor(tokens[2], variables);
                firstProperty = 3;
            } else if (first == "x" || first == "y" || first == "size" || first == "radius" ||
                       first == "color" || first == "thumb" || first == "z") {
                firstProperty = 1;
            } else {
                joystick.name = valueFor(tokens[1], variables);
                firstProperty = 2;
            }
            if (joystick.name.empty()) {
                do { joystick.name = "joystick_" + std::to_string(uiAutoNameCounter++); }
                while (std::any_of(uiJoysticks.begin(), uiJoysticks.end(),
                    [&](const UiJoystick& item) { return item.name == joystick.name; }));
            }
            joystick.group = currentUiGroup;
            bool valid = true, hasX = false, hasY = false, hasSize = false;
            for (std::size_t part = firstProperty; part + 1 < tokens.size(); part += 2) {
                const std::string key = lower(tokens[part]);
                const std::string value = valueFor(tokens[part + 1], variables);
                double number = 0;
                if (key == "x" || key == "y" || key == "size" || key == "radius") {
                    const int axis = key == "x" ? 0 : key == "y" ? 1 : 2;
                    valid = parseUiMeasurement(value, axis, number);
                    if (valid && key == "x") { joystick.x = number; hasX = true; }
                    else if (valid && key == "y") { joystick.y = number; hasY = true; }
                    else if (valid && key == "size") { valid = number > 0 && number <= 80; joystick.radius = number * 0.5; hasSize = valid; }
                    else if (valid && key == "radius") { valid = number > 0 && number <= 40; joystick.radius = number; hasSize = valid; }
                } else if (key == "color" || key == "thumb") {
                    unsigned red = 0, green = 0, blue = 0;
                    valid = parseColor(value, red, green, blue);
                    if (valid && key == "color") joystick.color = value;
                    if (valid && key == "thumb") joystick.thumbColor = value;
                } else if (key == "z") {
                    valid = parseNumber(value, number) && std::floor(number) == number &&
                        number >= -100000 && number <= 100000;
                    if (valid) joystick.z = static_cast<int>(number);
                } else valid = false;
                if (!valid) break;
            }
            const bool exists = std::any_of(uiJoysticks.begin(), uiJoysticks.end(),
                [&](const UiJoystick& item) { return item.name == joystick.name; });
            if (!valid || !hasX || !hasY || !hasSize || exists) {
                reportError(i + 1, "joystick needs a unique name, x, y, and positive size", joystick.name);
                continue;
            }
#ifdef __ANDROID__
            { std::lock_guard<std::mutex> joystickLock(androidInputMutex); uiJoysticks.push_back(joystick); }
#else
            uiJoysticks.push_back(joystick);
#endif
            uiVariables[joystick.name + "_x"] = 0.0;
            uiVariables[joystick.name + "_y"] = 0.0;
            uiVariables[joystick.name + "_active"] = false;
            uiTypes[joystick.name + "_x"] = "num";
            uiTypes[joystick.name + "_y"] = "num";
            uiTypes[joystick.name + "_active"] = "toggle";
            continue;
        }

        if (cmd == "art") {
            if (!artEnabled || tokens.size() < 2) {
                reportError(i + 1, "use add (art) before art commands");
                continue;
            }
            const std::string artAction = lower(tokens[1]);
            if (artAction == "import" || artAction == "export") {
                if (tokens.size() != 3) {
                    reportError(i + 1, "use art import FILE.svg or art export FILE.svg");
                    continue;
                }
                std::filesystem::path artPath = std::filesystem::u8path(valueFor(tokens[2], variables));
                if (artPath.is_relative()) artPath = projectRoot / artPath;
                if (artAction == "import") {
                    std::ifstream artInput(artPath, std::ios::binary);
                    if (!artInput) {
                        reportError(i + 1, "could not open SVG file", artPath.u8string());
                        continue;
                    }
                    std::string svg((std::istreambuf_iterator<char>(artInput)), std::istreambuf_iterator<char>());
                    trg::art::Scene imported;
                    std::string importError;
                    if (!trg::art::fromSvg(svg, imported, &importError)) {
                        reportError(i + 1, "SVG import failed: " + importError, artPath.u8string());
                        continue;
                    }
                    trgArtScene = std::move(imported);
                    std::cout << "Imported SVG: " << artPath.u8string() << " (" << trgArtScene.items().size() << " vector objects)\n";
                } else {
                    std::ofstream artOutput(artPath, std::ios::binary | std::ios::trunc);
                    if (!artOutput) {
                        reportError(i + 1, "could not create SVG file", artPath.u8string());
                        continue;
                    }
                    artOutput << trg::art::toSvg(trgArtScene);
                    if (!artOutput) {
                        reportError(i + 1, "could not finish writing SVG file", artPath.u8string());
                        continue;
                    }
                    std::cout << "Exported SVG: " << artPath.u8string() << "\n";
                }
                continue;
            }
            if (artAction == "clear") {
                trgArtScene.clear();
                continue;
            }
            if (!uiMode || tokens.size() < 3) {
                reportError(i + 1, "use art NAME = create SHAPE [x X y Y w W h H color COLOR] inside add (ui)");
                continue;
            }
            UiBlock item;
            item.group = currentUiGroup;
            item.color = "#FFFFFFFF";
            item.width = 10;
            item.height = 10;
            item.z = 100;
            item.name = valueFor(tokens[1], variables);
            if (!validName(item.name)) {
                reportError(i + 1, "art needs a valid object name", item.name);
                continue;
            }
            std::size_t propertyStart = 2;
            if (tokens.size() >= 5 && tokens[2] == "=" && lower(tokens[3]) == "create") {
                item.shape = lower(valueFor(tokens[4], variables));
                propertyStart = 5;
            } else if (tokens.size() >= 4 && lower(tokens[2]) == "shape") {
                item.shape = lower(valueFor(tokens[3], variables));
                propertyStart = 4;
            } else {
                item.shape = lower(valueFor(tokens[2], variables));
                propertyStart = 3;
            }
            if (item.shape == "rect") item.shape = "square";
            const std::unordered_set<std::string> shapes = {
                "square", "circle", "triangle", "pentagon", "hexagon", "star", "rocket", "line"
            };
            bool valid = shapes.count(item.shape) != 0;
            for (std::size_t part = propertyStart; valid && part + 1 < tokens.size(); part += 2) {
                const std::string key = lower(tokens[part]);
                const std::string value = valueFor(tokens[part + 1], variables);
                double number = 0;
                if (key == "x" || key == "y" || key == "w" || key == "h") {
                    const int axis = (key == "x" || key == "w") ? 0 : 1;
                    valid = parseUiMeasurement(value, axis, number);
                    if (valid && key == "x") item.x = number;
                    else if (valid && key == "y") item.y = number;
                    else if (valid && key == "w") { valid = number > 0; if (valid) item.width = number; }
                    else if (valid && key == "h") { valid = number > 0; if (valid) item.height = number; }
                } else if (key == "color" || key == "background") {
                    unsigned red = 0, green = 0, blue = 0;
                    valid = parseColor(value, red, green, blue);
                    if (valid) item.color = value;
                } else if (key == "opacity") {
                    valid = parseNumber(value, number) && number >= 0 && number <= 1;
                    if (valid) item.opacity = number;
                } else if (key == "rotation" || key == "rotate") {
                    valid = parseNumber(value, number);
                    if (valid) item.angle = number;
                } else if (key == "grid") {
                    valid = parseUiMeasurement(value, 2, number) && number > 0 && number <= 50;
                    if (valid) item.gridSize = number;
                } else if (key == "grid_color") {
                    unsigned red = 0, green = 0, blue = 0;
                    valid = parseColor(value, red, green, blue);
                    if (valid) item.gridColor = value;
                } else if (key == "gradient") {
                    unsigned red = 0, green = 0, blue = 0;
                    valid = parseColor(value, red, green, blue);
                    if (valid) item.gradientColor = value;
                } else if (key == "gradient_angle") {
                    valid = parseNumber(value, number);
                    if (valid) item.gradientAngle = number;
                } else if (key == "shadow") {
                    unsigned red = 0, green = 0, blue = 0;
                    valid = parseColor(value, red, green, blue);
                    if (valid) item.shadowColor = value;
                } else if (key == "shadow_blur") {
                    valid = parseNumber(value, number) && number >= 0 && number <= 100;
                    if (valid) item.shadowBlur = number;
                } else if (key == "shadow_x") {
                    valid = parseNumber(value, number) && std::abs(number) <= 100;
                    if (valid) item.shadowX = number;
                } else if (key == "shadow_y") {
                    valid = parseNumber(value, number) && std::abs(number) <= 100;
                    if (valid) item.shadowY = number;
                } else if (key == "radius") {
                    valid = parseNumber(value, number) && number >= 0;
                    if (valid) item.cornerRadius = number;
                } else if (key == "z") {
                    valid = parseNumber(value, number) && std::floor(number) == number &&
                        number >= -100000 && number <= 100000;
                    if (valid) item.z = static_cast<int>(number);
                } else if (key == "glow") {
                    unsigned red = 0, green = 0, blue = 0;
                    valid = parseColor(value, red, green, blue);
                    if (valid) {
                        item.glowColor = value;
                        if (part + 2 < tokens.size()) {
                            double intensity = 0;
                            if (parseNumber(valueFor(tokens[part + 2], variables), intensity)) {
                                item.glowIntensity = std::clamp(intensity, 0.0, 1.0);
                                ++part;
                            } else item.glowIntensity = 0.5;
                        } else item.glowIntensity = 0.5;
                    }
                } else valid = false;
            }
            const bool exists = std::any_of(uiBlocks.begin(), uiBlocks.end(),
                [&](const UiBlock& other) { return other.name == item.name; }) ||
                std::any_of(uiButtons.begin(), uiButtons.end(),
                [&](const UiButton& other) { return other.name == item.name; }) ||
                std::any_of(uiTexts.begin(), uiTexts.end(),
                [&](const UiText& other) { return other.name == item.name; });
            if (!valid || exists) {
                reportError(i + 1, "invalid art shape, properties, or duplicate art name", item.name);
                continue;
            }
            trg::art::Art nativeArt;
            nativeArt.name = item.name;
            nativeArt.kind = item.shape == "rocket" ? trg::art::Kind::Rocket :
                item.shape == "circle" ? trg::art::Kind::Circle :
                item.shape == "star" ? trg::art::Kind::Star :
                item.shape == "line" ? trg::art::Kind::Line : trg::art::Kind::Rectangle;
            nativeArt.strokeWidth = item.lineWidth;
            nativeArt.color = item.color;
            nativeArt.x = item.x;
            nativeArt.y = item.y;
            nativeArt.width = item.width;
            nativeArt.height = item.height;
            nativeArt.rotation = item.angle;
            nativeArt.opacity = item.opacity;
            nativeArt.radius = item.cornerRadius;
            nativeArt.visible = item.visible;
            if (!trgArtScene.put(std::move(nativeArt))) {
                reportError(i + 1, "could not register art object in native scene", item.name);
                continue;
            }
            uiBlocks.push_back(item);
            variables[item.name] = item.name;
            types[item.name] = "art";
            continue;
        }

        if (cmd == "aim") {
            if (!uiMode) { reportError(i + 1, "aim needs add (ui)"); continue; }
            if (tokens.size() != 9 || lower(tokens[2]) != "from" ||
                lower(tokens[3]) != "x" || lower(tokens[5]) != "y" ||
                lower(tokens[7]) != "to" || lower(tokens[8]) != "pointer") {
                reportError(i + 1, "use aim NAME from x X y Y to pointer");
                continue;
            }
            double anchorX = 0, anchorY = 0, pointerX = 0, pointerY = 0;
            if (!parseUiMeasurement(valueFor(tokens[4], variables), 0, anchorX) ||
                !parseUiMeasurement(valueFor(tokens[6], variables), 1, anchorY) ||
                !evaluateExpression("pointer_x", variables, pointerX) ||
                !evaluateExpression("pointer_y", variables, pointerY) ||
                !std::isfinite(pointerX) || !std::isfinite(pointerY)) {
                reportError(i + 1, "aim requires valid anchor coordinates and pointer input");
                continue;
            }
            auto target = std::find_if(uiBlocks.begin(), uiBlocks.end(),
                [&](const UiBlock& item) { return item.name == tokens[1]; });
            trg::art::Art* artTarget = trgArtScene.find(tokens[1]);
            if (target == uiBlocks.end() || !artTarget) {
                reportError(i + 1, "aim target must be a named art object created with art", tokens[1]);
                continue;
            }
            const double dx = pointerX - anchorX;
            const double dy = pointerY - anchorY;
            const double distance = std::hypot(dx, dy);
            const double angle = std::atan2(-dy, dx) * (180.0 / std::acos(-1.0));
            artTarget->x = (anchorX + pointerX) * 0.5;
            artTarget->y = (anchorY + pointerY) * 0.5;
            artTarget->rotation = angle;
            if (artTarget->kind == trg::art::Kind::Line) {
                artTarget->fromX = anchorX;
                artTarget->fromY = anchorY;
                artTarget->toX = pointerX;
                artTarget->toY = pointerY;
                artTarget->width = distance;
                artTarget->height = 0;
            } else {
                const double baseWidth = std::max(0.01, target->width);
                artTarget->scaleX = distance / baseWidth;
                artTarget->scaleY = 1.0;
            }
            target->x = artTarget->x - target->width * 0.5;
            target->y = artTarget->y - target->height * 0.5;
            target->angle = angle;
            continue;
        }

        if (cmd == "curve") {
            if (!uiMode) { reportError(i + 1, "curve needs add (ui)"); continue; }
            if (tokens.size() < 13 || lower(tokens[1]) != "from" || lower(tokens[2]) != "x" ||
                lower(tokens[4]) != "y" || lower(tokens[6]) != "to" || lower(tokens[7]) != "x" ||
                lower(tokens[9]) != "y" || lower(tokens[11]) != "bend") {
                reportError(i + 1, "use curve from x X y Y to x X y Y bend AMOUNT [color COLOR] [z Z] [width WIDTH]");
                continue;
            }
            UiBlock item; item.group=currentUiGroup; item.shape="curve"; item.noClip=true;
            item.color="#FFFFFFFF";
            if (!parseUiMeasurement(valueFor(tokens[3],variables),0,item.curveStartX) ||
                !parseUiMeasurement(valueFor(tokens[5],variables),1,item.curveStartY) ||
                !parseUiMeasurement(valueFor(tokens[8],variables),0,item.curveEndX) ||
                !parseUiMeasurement(valueFor(tokens[10],variables),1,item.curveEndY) ||
                !parseNumber(valueFor(tokens[12],variables),item.curveBend)) {
                reportError(i+1,"curve coordinates and bend must be valid numbers"); continue;
            }
            item.x=std::min(item.curveStartX,item.curveEndX);
            item.y=std::min(item.curveStartY,item.curveEndY);
            item.width=std::abs(item.curveEndX-item.curveStartX);
            item.height=std::abs(item.curveEndY-item.curveStartY);
            item.name="curve_"+std::to_string(uiAutoNameCounter++);
            bool validCurve=true;
            if ((tokens.size()-13)%2!=0) { reportError(i+1,"curve properties need key/value pairs"); continue; }
            for(std::size_t a=13;a+1<tokens.size();a+=2) {
                const std::string key=lower(tokens[a]), value=valueFor(tokens[a+1],variables);
                double number=0;
                if(key=="color") item.color=value;
                else if(key=="z") {
                    if(!parseNumber(value,number)||number < -50000||number > 50000) {
                        reportError(i+1,"curve z must be between -50000 and 50000",value); validCurve=false; break;
                    }
                    item.z=static_cast<int>(number);
                } else if(key=="w") {
                    if(!parseNumber(value,item.lineWidth)||item.lineWidth<=0||item.lineWidth>20) {
                        reportError(i+1,"curve w must be greater than 0 and at most 20",value); validCurve=false; break;
                    }
                } else { reportError(i+1,"curve supports color, z, and w properties",key); validCurve=false; break; }
            }
            if(!validCurve) continue;
            unsigned cr=0,cg=0,cb=0;
            if(!parseColor(item.color,cr,cg,cb)) { reportError(i+1,"curve color must be a valid color",item.color); continue; }
            uiBlocks.push_back(std::move(item));
            continue;
        }

        if (cmd == "block" || cmd == "background") {
            if (!uiMode) { reportError(i + 1, cmd + " needs add (ui)"); continue; }
            const bool isBackground = cmd == "background";
            UiBlock block;
            block.group = currentUiGroup;
            if (isBackground) {
                block.z = -100;
                block.x = 0;
                block.y = 0;
                block.width = 100;
                block.height = 100;
                block.color = "#FFFFFFFF";
            }
            bool validBlock = true;
            for (std::size_t a = 1; a + 1 < tokens.size(); a += 2) {
                const std::string key = lower(tokens[a]);
                const std::string value = valueFor(tokens[a + 1], variables);
                double number = 0;
                if (key == "name") block.name = value;
                else if (key == "label") block.label = value;
                else if (key == "noclip" || key == "no_clip") {
                    const std::string flag = lower(value);
                    if (flag != "true" && flag != "false" && flag != "1" && flag != "0") {
                        reportError(i + 1, "noclip must be true or false", value); validBlock = false; break;
                    }
                    block.noClip = flag == "true" || flag == "1";
                }
                else if (key == "parent") block.parent = value;
                else if (key == "color") block.color = value;
                else if (key == "opacity") {
                    if (!parseNumber(value, number) || number < 0 || number > 1) { reportError(i + 1, "block opacity must be between 0 and 1", value); validBlock = false; break; }
                    block.opacity = number;
                }
                else if (key == "edges" || key == "shape") {
                    const std::string edge = lower(value);
                    if (key == "shape") {
                        if (edge == "square" || edge == "rect") block.shape = "square";
                        else if (edge == "circle" || edge == "round") block.shape = "circle";
                        else if (edge == "triangle") block.shape = "triangle";
                        else if (edge == "pentagon") block.shape = "pentagon";
                        else if (edge == "hexagon") block.shape = "hexagon";
                        else if (edge == "star") block.shape = "star";
                        else { reportError(i + 1, "block shape must be square, circle, triangle, pentagon, hexagon, or star", value); validBlock = false; break; }
                        block.cornerRadius = 0;
                    } else {
                        if (edge == "round" || edge == "rounded") block.cornerRadius = 10;
                        else if (edge == "square") block.cornerRadius = 0;
                        else { reportError(i + 1, "block edges must be round or square", value); validBlock = false; break; }
                    }
                } else if (key == "glow") {
                    // glow COLOR INTENSITY
                    block.glowColor = value;
                    if (a + 3 < tokens.size()) {
                        if (!parseNumber(tokens[a + 3], number)) { reportError(i + 1, "glow needs intensity number", tokens[a + 3]); validBlock = false; break; }
                        block.glowIntensity = number;
                        a += 2; // skip intensity value
                    } else {
                        block.glowIntensity = 0.5;
                    }
                } else if (key == "grid") {
                    if (!parseUiMeasurement(value, 2, number) || number <= 0 || number > 50) { reportError(i + 1, "block grid spacing must be positive and no greater than 50 screen units", value); validBlock = false; break; }
                    block.gridSize = number;
                } else if (key == "grid_color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "block grid_color needs a valid color", value); validBlock = false; break; }
                    block.gridColor = value;
                } else if (key == "gradient") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "block gradient needs a valid color", value); validBlock = false; break; }
                    block.gradientColor = value;
                } else if (key == "gradient_angle") {
                    if (!parseNumber(value, number)) { reportError(i + 1, "gradient angle must be numeric", value); validBlock = false; break; }
                    block.gradientAngle = number;
                } else if (key == "shadow") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "block shadow needs a valid color", value); validBlock = false; break; }
                    block.shadowColor = value;
                } else if (key == "shadow_blur") {
                    if (!parseNumber(value, number) || number < 0 || number > 100) { reportError(i + 1, "shadow blur must be from 0 to 100", value); validBlock = false; break; }
                    block.shadowBlur = number;
                } else if (key == "shadow_x") {
                    if (!parseNumber(value, number) || std::abs(number) > 100) { reportError(i + 1, "shadow x offset must be from -100 to 100", value); validBlock = false; break; }
                    block.shadowX = number;
                } else if (key == "shadow_y") {
                    if (!parseNumber(value, number) || std::abs(number) > 100) { reportError(i + 1, "shadow y offset must be from -100 to 100", value); validBlock = false; break; }
                    block.shadowY = number;
                } else if (key == "radius") {
                    if (!parseNumber(value, number) || number < 0) { reportError(i + 1, "block radius must be zero or more", value); validBlock = false; break; }
                    block.cornerRadius = number;
                } else if (key == "z" || key == "x" || key == "y" ||
                           key == "h" || key == "w") {
                    if (lower(value) == "auto" && key != "z") continue;
                    if (!(key == "z" ? parseNumber(value, number) :
                          parseUiMeasurement(value, key == "x" || key == "w" ? 0 : 1, number))) {
                        reportError(i + 1, "invalid block coordinate or measurement", value); validBlock = false; break;
                    }
                    if (key == "z") block.z = static_cast<int>(number);
                    else if (key == "x") block.x = number;
                    else if (key == "y") block.y = number;
                    else if (key == "h") block.height = number;
                    else block.width = number;
                } else { reportError(i + 1, "unknown block property", key); validBlock = false; break; }
            }
            if (!validBlock) continue;
            // A name is optional for simple visual blocks. Generate a stable unique
            // runtime name so unnamed blocks render and can still be targeted later.
            if (block.name.empty()) {
                do {
                    block.name = std::string(isBackground ? "background_" : "block_") +
                                 std::to_string(uiAutoNameCounter++);
                } while (std::any_of(uiBlocks.begin(), uiBlocks.end(),
                    [&](const UiBlock& item) { return item.name == block.name; }));
            }
            unsigned red = 0, green = 0, blue = 0;
            if (!parseColor(block.color, red, green, blue)) {
                reportError(i + 1, "block color must be a color variable or #RRGGBB value", block.color);
                continue;
            }
            const auto existing = std::find_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == block.name; });
            if (existing != uiBlocks.end()) { reportError(i + 1, "duplicate block name", block.name); continue; }
            uiBlocks.push_back(block);
            continue;
        }
        if (cmd == "image" || cmd == "sprite") {
            if (!uiMode || tokens.size() < 2) {
                reportError(i + 1, "use image [NAME] FILE [parent PANEL] [x X] [y Y] [w WIDTH|auto] [h HEIGHT|auto] [opacity 0..1] inside add (ui)");
                continue;
            }
            const bool explicitSpriteName = lower(tokens[1]) == "name" && tokens.size() >= 4;
            const bool namedSprite = !explicitSpriteName && tokens.size() >= 3 && validName(tokens[1]) &&
                lower(tokens[2]) != "x" && lower(tokens[2]) != "y" &&
                lower(tokens[2]) != "w" && lower(tokens[2]) != "h" &&
                lower(tokens[2]) != "parent" && lower(tokens[2]) != "opacity";
            const std::size_t spritePathIndex = explicitSpriteName ? 3 : namedSprite ? 2 : 1;
            const std::size_t spriteProperties = spritePathIndex + 1;
            if (tokens.size() < spriteProperties || (tokens.size() - spriteProperties) % 2 != 0) {
                reportError(i + 1, "image properties need key/value pairs");
                continue;
            }
            UiSprite sprite;
            sprite.name = explicitSpriteName ? valueFor(tokens[2], variables) :
                namedSprite ? valueFor(tokens[1], variables) :
                "image_" + std::to_string(uiAutoNameCounter++);
            sprite.group = currentUiGroup;
            sprite.path = valueFor(tokens[spritePathIndex], variables);
            bool valid = true;
            for (std::size_t a = spriteProperties; a + 1 < tokens.size(); a += 2) {
                const std::string key = lower(tokens[a]);
                const std::string property = valueFor(tokens[a + 1], variables);
                const std::string setting = lower(property);
                double number = 0;
                if (key == "parent") sprite.parent = property;
                else if (key == "x" || key == "y") {
                    if (setting == "auto") number = 0;
                    else if (!parseUiMeasurement(property, key == "x" ? 0 : 1, number)) valid = false;
                    if (key == "x") sprite.x = number;
                    else sprite.y = number;
                } else if (key == "w") {
                    if (setting == "auto") sprite.widthAuto = true;
                    else if (!parseUiMeasurement(property, 0, number) || number <= 0) valid = false;
                    else { sprite.width = number; sprite.widthAuto = false; }
                } else if (key == "h") {
                    if (setting == "auto") sprite.heightAuto = true;
                    else if (!parseUiMeasurement(property, 1, number) || number <= 0) valid = false;
                    else { sprite.height = number; sprite.heightAuto = false; }
                } else if (key == "opacity") {
                    if (!parseNumber(property, number) || number < 0 || number > 1) valid = false;
                    else sprite.opacity = number;
                } else if (key == "noclip" || key == "no_clip") {
                    if (setting != "true" && setting != "false" && setting != "1" && setting != "0") valid = false;
                    else sprite.noClip = setting == "true" || setting == "1";
                } else if (key == "z") {
                    if (!parseNumber(property, number) || std::floor(number) != number ||
                        number < -100000 || number > 100000) valid = false;
                    else sprite.z = static_cast<int>(number);
                } else {
                    valid = false;
                }
                if (!valid) break;
            }
            bool pathValid = false;
            const auto imagePath = projectFilePath(sprite.path, pathValid);
            if (!valid || !pathValid || !std::filesystem::is_regular_file(imagePath)) {
                reportError(i + 1, "image needs a project file and valid optional x/y/w/h/opacity properties", sprite.path);
                continue;
            }
            sprite.path = imagePath.u8string();
            uiSprites.push_back(std::move(sprite));
            continue;
        }
        if (cmd == "gif") {
            if (!uiMode || tokens.size() != 12) {
                reportError(i + 1, "use gif \"https://example.com/animation.gif\" x X y Y h H w W z Z inside add (ui)");
                continue;
            }
            UiSprite sprite;
            sprite.group = currentUiGroup;
            sprite.path = valueFor(tokens[1], variables);
            bool valid = sprite.path.size() <= 2048 &&
                sprite.path.rfind("https://", 0) == 0;
            bool hasX = false, hasY = false, hasH = false, hasW = false, hasZ = false;
            for (std::size_t a = 2; a + 1 < tokens.size(); a += 2) {
                const std::string key = lower(tokens[a]);
                const std::string property = valueFor(tokens[a + 1], variables);
                double number = 0;
                if (key == "x") { valid = parseUiMeasurement(property, 0, number); if (valid) { sprite.x = number; hasX = true; } }
                else if (key == "y") { valid = parseUiMeasurement(property, 1, number); if (valid) { sprite.y = number; hasY = true; } }
                else if (key == "h") {
                    valid = parseUiMeasurement(property, 1, number) && number > 0;
                    if (valid) { sprite.height = number; sprite.heightAuto = false; hasH = true; }
                } else if (key == "w") {
                    valid = parseUiMeasurement(property, 0, number) && number > 0;
                    if (valid) { sprite.width = number; sprite.widthAuto = false; hasW = true; }
                } else if (key == "z") {
                    if (std::floor(number) != number || number < -100000 || number > 100000) valid = false;
                    else { sprite.z = static_cast<int>(number); hasZ = true; }
                } else { valid = false; }
                if (!valid) break;
            }
            if (!valid || !hasX || !hasY || !hasH || !hasW || !hasZ) {
                reportError(i + 1, "gif requires an HTTPS URL and valid x/y/h/w/z measurements", sprite.path);
                continue;
            }
            do {
                sprite.name = "gif_" + std::to_string(uiAutoNameCounter++);
            } while (std::any_of(uiSprites.begin(), uiSprites.end(),
                         [&](const UiSprite& item) { return item.name == sprite.name; }) ||
                     std::any_of(uiBlocks.begin(), uiBlocks.end(),
                         [&](const UiBlock& item) { return item.name == sprite.name; }) ||
                     std::any_of(uiButtons.begin(), uiButtons.end(),
                         [&](const UiButton& item) { return item.name == sprite.name; }));
            uiSprites.push_back(std::move(sprite));
            continue;
        }
        if (cmd == "animate") {
            if (!uiMode || (tokens.size() != 6 && tokens.size() != 10)) {
                reportError(i + 1, "use animate NAME x DX y DY [fps RATE time SECONDS]");
                continue;
            }
            const std::string targetName = valueFor(tokens[1], variables);
            double startX = 0, startY = 0;
            bool targetFound = false;
            auto block = std::find_if(uiBlocks.begin(), uiBlocks.end(), [&](const UiBlock& item) { return item.name == targetName; });
            if (block != uiBlocks.end()) { startX = block->x; startY = block->y; targetFound = true; }
            if (!targetFound) {
                auto sprite = std::find_if(uiSprites.begin(), uiSprites.end(), [&](const UiSprite& item) { return item.name == targetName; });
                if (sprite != uiSprites.end()) { startX = sprite->x; startY = sprite->y; targetFound = true; }
            }
            if (!targetFound) {
                auto button = std::find_if(uiButtons.begin(), uiButtons.end(), [&](const UiButton& item) { return item.name == targetName; });
                if (button != uiButtons.end()) { startX = button->x; startY = button->y; targetFound = true; }
            }
            if (!targetFound) {
                auto text = std::find_if(uiTexts.begin(), uiTexts.end(), [&](const UiText& item) { return item.name == targetName; });
                if (text != uiTexts.end()) { startX = text->x; startY = text->y; targetFound = true; }
            }
            if (!targetFound) {
                auto group = std::find_if(uiGroups.begin(), uiGroups.end(), [&](const UiGroup& item) { return item.name == targetName; });
                if (group != uiGroups.end()) { startX = 0; startY = 0; targetFound = true; }
            }
            if (!targetFound) { reportError(i + 1, "unknown UI object or group to animate", targetName); continue; }
            double dx = 0, dy = 0, fps = 60, duration = 1;
            if (lower(tokens[2]) != "x" || lower(tokens[4]) != "y" ||
                !parseNumber(valueFor(tokens[3], variables), dx) ||
                !parseNumber(valueFor(tokens[5], variables), dy)) {
                reportError(i + 1, "animation needs numeric X and Y offsets");
                continue;
            }
            if (tokens.size() == 10) {
                if (lower(tokens[6]) != "fps" || lower(tokens[8]) != "time" ||
                    !parseNumber(valueFor(tokens[7], variables), fps)) {
                    reportError(i + 1, "use fps RATE time SECONDS after the X/Y offsets");
                    continue;
                }
                std::string durationText = lower(valueFor(tokens[9], variables));
                double durationScale = 1.0;
                if (durationText.size() >= 2 && durationText.compare(durationText.size() - 2, 2, "ms") == 0) {
                    durationText.resize(durationText.size() - 2);
                    durationScale = 0.001;
                } else if (!durationText.empty() && durationText.back() == 's') {
                    durationText.pop_back();
                } else if (!durationText.empty() && durationText.back() == 'm') {
                    durationText.pop_back();
                    durationScale = 60.0;
                }
                if (!parseNumber(durationText, duration) || !std::isfinite(duration)) {
                    reportError(i + 1, "animation time must be a number in seconds, milliseconds (ms), or minutes (m)");
                    continue;
                }
                duration *= durationScale;
            }
            if (duration <= 0 || fps <= 0) {
                reportError(i + 1, "animation time and fps must be positive");
                continue;
            }
            UiAnimation animation;
            animation.name = targetName;
            animation.startTime = std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count();
            animation.startX = startX;
            animation.startY = startY;
            for (const UiAnimation& previous : uiAnimations) {
                if (previous.name == targetName) {
                    animation.startTime = std::max(animation.startTime, previous.startTime + previous.duration);
                    animation.startX = previous.startX + previous.dx;
                    animation.startY = previous.startY + previous.dy;
                }
            }
            animation.dx = dx;
            animation.dy = dy;
            animation.duration = duration;
            animation.fps = static_cast<int>(std::min(fps, 1000.0));
            uiAnimations.push_back(animation);
            continue;
        }

        
        const std::size_t eqPos = line.find('=');
        if (eqPos != std::string::npos) {
            // Multiple assignment evaluates every right-hand expression before
            // writing any destination, so swaps such as x, y = y, x are safe.
            const std::string assignmentLeft = trim(line.substr(0, eqPos));
            if (assignmentLeft.find(',') != std::string::npos) {
                auto splitAssignmentParts = [](const std::string& source) {
                    std::vector<std::string> parts;
                    std::string current;
                    char quote = '\0';
                    bool escaped = false;
                    int depth = 0;
                    for (char ch : source) {
                        if (quote) {
                            current += ch;
                            if (escaped) escaped = false;
                            else if (ch == '\\') escaped = true;
                            else if (ch == quote) quote = '\0';
                        } else if (ch == '"' || ch == 39) {
                            quote = ch;
                            current += ch;
                        } else if (ch == '(' || ch == '[') {
                            ++depth;
                            current += ch;
                        } else if (ch == ')' || ch == ']') {
                            --depth;
                            current += ch;
                        } else if (ch == ',' && depth == 0) {
                            parts.push_back(trim(current));
                            current.clear();
                        } else {
                            current += ch;
                        }
                    }
                    parts.push_back(trim(current));
                    return parts;
                };
                const auto targets = splitAssignmentParts(assignmentLeft);
                const auto expressions = splitAssignmentParts(line.substr(eqPos + 1));
                if (targets.size() != expressions.size() || targets.empty()) {
                    reportError(i + 1, "multiple assignment needs the same number of variables and values");
                    continue;
                }
                std::vector<VariableValue> evaluatedValues;
                evaluatedValues.reserve(targets.size());
                bool validAssignment = true;
                std::string assignmentError;
                for (std::size_t part = 0; part < targets.size(); ++part) {
                    const std::string& target = targets[part];
                    const std::string& expression = expressions[part];
                    if (!validVariablePath(target) || !variables.count(target)) {
                        validAssignment = false;
                        assignmentError = "multiple assignment target must be an existing variable: " + target;
                        break;
                    }
                    const std::string type = types.count(target) ? types[target] : "word";
                    const std::string value = valueFor(expression, variables);
                    if (type == "num") {
                        double numeric = 0;
                        if (!evaluateExpression(expression, variables, numeric)) {
                            validAssignment = false;
                            assignmentError = "invalid number in multiple assignment: " + expression;
                            break;
                        }
                        evaluatedValues.emplace_back(numeric);
                    } else if (type == "toggle") {
                        const std::string flag = lower(value);
                        if (flag != "true" && flag != "false") {
                            validAssignment = false;
                            assignmentError = "toggle assignment must be true or false";
                            break;
                        }
                        evaluatedValues.emplace_back(flag == "true");
                    } else if (type == "color") {
                        unsigned red = 0, green = 0, blue = 0;
                        if (!parseColor(value, red, green, blue)) {
                            validAssignment = false;
                            assignmentError = "invalid color in multiple assignment";
                            break;
                        }
                        evaluatedValues.emplace_back(value);
                    } else if (variables.count(expression)) {
                        // Preserve the complete runtime value for word, code,
                        // list, dictionary, queue, stack, and other variable types.
                        evaluatedValues.push_back(variables.at(expression));
                    } else {
                        const bool quotedLiteral = expression.size() >= 2 &&
                            ((expression.front() == '"' && expression.back() == '"') ||
                             (expression.front() == 39 && expression.back() == 39));
                        if (quotedLiteral) evaluatedValues.emplace_back(value);
                        else if (variables.count(expression)) evaluatedValues.push_back(variables.at(expression));
                        else evaluatedValues.emplace_back(value);
                    }
                }
                if (!validAssignment) {
                    reportError(i + 1, assignmentError);
                    continue;
                }
                for (std::size_t part = 0; part < targets.size(); ++part)
                    variables[targets[part]] = evaluatedValues[part];
                continue;
            }
        }
        if (eqPos != std::string::npos) {
            std::string name = trim(line.substr(0, eqPos));
            std::string rawValue = trim(line.substr(eqPos + 1));

            const std::size_t artDot = name.find('.');
            if (artDot != std::string::npos) {
                const std::string artVariable = name.substr(0, artDot);
                const std::string property = lower(name.substr(artDot + 1));
                if (types.count(artVariable) && types[artVariable] == "art" && variables.count(artVariable)) {
                    const std::string objectName = valueFor(artVariable, variables);
                    auto artObject = std::find_if(uiBlocks.begin(), uiBlocks.end(),
                        [&](const UiBlock& item) { return item.name == objectName; });
                    if (artObject == uiBlocks.end()) {
                        reportError(i + 1, "art object no longer exists", objectName);
                        continue;
                    }
                    const std::string value = valueFor(rawValue, variables);
                    double number = 0;
                    bool valid = true;
                    if (property == "x" || property == "y" ||
                        property == "w" || property == "h") {
                        const int axis = (property == "x" || property == "w") ? 0 : 1;
                        valid = parseUiMeasurement(value, axis, number);
                        if (valid && property == "x") artObject->x = number;
                        else if (valid && property == "y") artObject->y = number;
                        else if (valid && property == "w") { valid = number > 0; if (valid) artObject->width = number; }
                        else if (valid && property == "h") { valid = number > 0; if (valid) artObject->height = number; }
                    } else if (property == "color" || property == "background") {
                        unsigned red = 0, green = 0, blue = 0;
                        valid = parseColor(value, red, green, blue);
                        if (valid) artObject->color = value;
                    } else if (property == "rotation" || property == "angle") {
                        valid = parseNumber(value, number);
                        if (valid) artObject->angle = number;
                    } else if (property == "opacity") {
                        valid = parseNumber(value, number) && number >= 0 && number <= 1;
                        if (valid) artObject->opacity = number;
                    } else if (property == "radius") {
                        valid = parseNumber(value, number) && number >= 0;
                        if (valid) artObject->cornerRadius = number;
                    } else if (property == "visible") {
                        const std::string flag = lower(value);
                        valid = flag == "true" || flag == "false";
                        if (valid) artObject->visible = flag == "true";
                    } else {
                        reportError(i + 1, "unknown art property", property);
                        continue;
                    }
                    if (!valid) reportError(i + 1, "invalid value for art property", property);
                    else if (trg::art::Art* nativeArt = trgArtScene.find(objectName)) {
                        nativeArt->x = artObject->x;
                        nativeArt->y = artObject->y;
                        nativeArt->width = artObject->width;
                        nativeArt->height = artObject->height;
                        nativeArt->color = artObject->color;
                        nativeArt->rotation = artObject->angle;
                        nativeArt->opacity = artObject->opacity;
                        nativeArt->radius = artObject->cornerRadius;
                        nativeArt->visible = artObject->visible;
                    }
                    continue;
                }
            }

            if (validVariablePath(name) && variables.count(name)) {
                const std::string type = types.count(name) ? types[name] : "word";
                const std::string value = valueFor(rawValue, variables);
                if (type == "num") {
                    double numeric = 0;
                    bool evaluated = false;
                    const std::vector<std::string> valueTokens = tokenize(rawValue);
                    if (valueTokens.size() == 1) {
                        const auto expression = variables.find(valueTokens.front());
                        if (expression != variables.end() && types.count(valueTokens.front()) &&
                            types[valueTokens.front()] == "code") {
                            evaluated = evaluateExpression(static_cast<std::string>(expression->second), variables, numeric);
                        }
                    }
                    if (!evaluated) evaluated = evaluateExpression(rawValue, variables, numeric);
                    if (!evaluated) { reportError(i + 1, "invalid number", rawValue); continue; }
                    variables[name] = numeric;
                } else if (type == "toggle") {
                    if (lower(value) != "true" && lower(value) != "false") { reportError(i + 1, "toggle must be true or false", value); continue; }
                    variables[name] = lower(value) == "true";
                } else if (type == "color") {
                    unsigned red = 0, green = 0, blue = 0;
                    if (!parseColor(value, red, green, blue)) { reportError(i + 1, "invalid color", value); continue; }
                    variables[name] = value;
                } else {
                    const std::vector<std::string> valueTokens = tokenize(rawValue);
                    const bool quotedLiteral = rawValue.size() >= 2 &&
                        ((rawValue.front() == '"' && rawValue.back() == '"') ||
                         (rawValue.front() == 39 && rawValue.back() == 39));
                    if (valueTokens.empty()) {
                        variables[name].clear();
                    } else if (quotedLiteral) {
                        // Quoted text must remain literal even when it matches a
                        // variable name (for example "subtract" beside code subtract).
                        variables[name] = valueTokens.front();
                    } else if (rawValue.find(',') != std::string::npos ||
                               rawValue.find('.') != std::string::npos) {
                        std::string joined;
                        std::string item;
                        bool quoted = false;
                        char quote = '\0';
                        bool escaped = false;
                        auto flushAssignmentItem = [&]() {
                            if (item.empty()) return;
                            joined += valueFor(item, variables);
                            item.clear();
                        };
                        for (char ch : rawValue) {
                            if (quoted) {
                                if (escaped) { item += ch; escaped = false; }
                                else if (ch == '\\') escaped = true;
                                else if (ch == quote) quoted = false;
                                else item += ch;
                            } else if (ch == '"' || ch == 39) {
                                quoted = true;
                                quote = ch;
                            } else if (ch == ',') {
                                flushAssignmentItem();
                                joined += ' ';
                            } else if (ch == '.') {
                                flushAssignmentItem();
                                joined += '\n';
                            } else if (std::isspace(static_cast<unsigned char>(ch))) {
                                flushAssignmentItem();
                            } else {
                                item += ch;
                            }
                        }
                        if (escaped) item += '\\';
                        flushAssignmentItem();
                        variables[name] = joined;
                    } else if (rawValue.find('/') != std::string::npos) {
                        double numeric = 0;
                        if (evaluateExpression(rawValue, variables, numeric))
                            variables[name] = numberString(numeric);
                        else
                            variables[name] = rawValue;
                    } else if (valueTokens.size() == 1) {
                        variables[name] = valueFor(valueTokens[0], variables);
                    } else {
                        variables[name] = rawValue;
                    }
                }
                continue;
            }
        }

        
        reportError(i + 1, "unknown command", cmd);
    }
}

void applyUiGroupAnimationOffset(const std::string& name, double& x, double& y) {
    const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count();
    std::string groupName;
    for (const UiBlock& item : uiBlocks) if (item.name == name) { groupName = item.group; break; }
    if (groupName.empty()) for (const UiSprite& item : uiSprites) if (item.name == name) { groupName = item.group; break; }
    if (groupName.empty()) for (const UiButton& item : uiButtons) if (item.name == name) { groupName = item.group; break; }
    if (groupName.empty()) for (const UiText& item : uiTexts) if (item.name == name) { groupName = item.group; break; }

    std::unordered_set<std::string> visited;
    while (!groupName.empty() && groupName != "default" && visited.insert(groupName).second) {
        for (const UiAnimation& animation : uiAnimations) {
            if (animation.name != groupName || animation.duration <= 0 || elapsed < animation.startTime) continue;
            const double progress = std::clamp((elapsed - animation.startTime) / animation.duration, 0.0, 1.0);
            x += animation.dx * progress;
            y += animation.dy * progress;
        }
        const auto group = std::find_if(uiGroups.begin(), uiGroups.end(),
            [&](const UiGroup& item) { return item.name == groupName; });
        if (group == uiGroups.end()) break;
        groupName = group->parent;
    }
}

void applyUiAnimationPosition(const std::string& name, double& x, double& y) {
    const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count();
    for (const UiAnimation& animation : uiAnimations) {
        if (animation.name != name || animation.duration <= 0 || elapsed < animation.startTime) continue;
        const double progress = std::clamp((elapsed - animation.startTime) / animation.duration, 0.0, 1.0);
        x = animation.startX + animation.dx * progress;
        y = animation.startY + animation.dy * progress;
    }
    // Children inherit every animated ancestor group transform.
    applyUiGroupAnimationOffset(name, x, y);
}

bool uiEntityBounds(const std::string& name, double& x, double& y, double& width, double& height) {
    for (const UiBlock& block : uiBlocks) {
        if (block.name != name || !block.visible || !uiGroupIsVisible(block.group)) continue;
        x = block.x; y = block.y; width = block.width; height = block.height;
        applyUiAnimationPosition(name, x, y);
        return true;
    }
    for (const UiSprite& sprite : uiSprites) {
        if (sprite.name == name && sprite.visible && uiGroupIsVisible(sprite.group)) {
            x = sprite.x; y = sprite.y; width = sprite.width; height = sprite.height;
            applyUiAnimationPosition(name, x, y); return true;
        }
    }
    for (const UiButton& button : uiButtons) {
        if (button.name == name && button.visible && uiGroupIsVisible(button.group)) {
            x = button.x; y = button.y; width = button.width; height = button.height;
            applyUiAnimationPosition(name, x, y); return true;
        }
    }
    for (const UiText& text : uiTexts) {
        if (text.name == name && text.visible && uiGroupIsVisible(text.group)) {
            x = text.x; y = text.y; width = text.size; height = text.size;
            applyUiAnimationPosition(name, x, y); return true;
        }
    }
    return false;
}

void refreshCollisionWatches(Vars& variables, Types& currentTypes) {
    for (const CollisionWatch& watch : collisionWatches) {
        double ax = 0, ay = 0, aw = 0, ah = 0, bx = 0, by = 0, bw = 0, bh = 0;
        const bool hasA = uiEntityBounds(watch.first, ax, ay, aw, ah);
        const bool hasB = uiEntityBounds(watch.second, bx, by, bw, bh);
        const bool overlap = hasA && hasB && ax < bx + bw && ax + aw > bx &&
            ay < by + bh && ay + ah > by;
        variables[watch.result] = overlap;
        if (!currentTypes.count(watch.result)) currentTypes[watch.result] = "toggle";
    }
}

bool setUiEntityPosition(const std::string& name, double x, double y) {
    for (UiBlock& item : uiBlocks) if (item.name == name) { item.x = x; item.y = y; return true; }
    for (UiSprite& item : uiSprites) if (item.name == name) { item.x = x; item.y = y; return true; }
    for (UiButton& item : uiButtons) if (item.name == name) { item.x = x; item.y = y; return true; }
    return false;
}

void physicsStep(double seconds, Vars& variables, Types& currentTypes) {
#ifdef __ANDROID__
    {
        std::lock_guard<std::mutex> lock(androidInputMutex);
        // Physics drag-launch must work even when the optional controls library
        // is not enabled. Keep the primary pointer state available to physics.
        for (const char* name : {"pointer_x", "pointer_y", "pointer_down"}) {
            auto input = androidMobileInputs.find(name);
            if (input != androidMobileInputs.end()) variables[name] = input->second;
        }
        // The rest of the keyboard, touch-gesture and controller variables
        // remain opt-in through add (controls).
        if (controlsEnabled) {
            for (const auto& control : androidMobileInputs) {
                if (control.first != "pointer_x" && control.first != "pointer_y" &&
                    control.first != "pointer_down") variables[control.first] = control.second;
            }
        }
    }
#endif
    const double dt = std::clamp(seconds, 0.0, 0.1);
    if (dt <= 0) return;

    struct CachedCollider {
        const std::string* name = nullptr;
        PhysicsBody* body = nullptr;
        double x = 0, y = 0, width = 0, height = 0;
    };
    static thread_local std::vector<std::string> dynamicNames;
    static thread_local std::vector<CachedCollider> colliders;
    dynamicNames.clear();
    colliders.clear();
    if (dynamicNames.capacity() < physicsBodies.size()) dynamicNames.reserve(physicsBodies.size());
    if (colliders.capacity() < physicsBodies.size()) colliders.reserve(physicsBodies.size());

    double maxColliderWidth = 0.0;
    for (auto& entry : physicsBodies) {
        PhysicsBody& candidate = entry.second;
        if (candidate.dynamic) dynamicNames.push_back(entry.first);
        if (!candidate.solid || candidate.trigger) continue;
        double x = 0, y = 0, width = 0, height = 0;
        if (!uiEntityBounds(entry.first, x, y, width, height)) continue;
        colliders.push_back({&entry.first, &candidate, x, y, width, height});
        maxColliderWidth = std::max(maxColliderWidth, width);
    }
    const auto sortColliders = [&]() {
        std::sort(colliders.begin(), colliders.end(),
            [](const CachedCollider& a, const CachedCollider& b) { return a.x < b.x; });
    };
    sortColliders();
    const auto updateCollider = [&](const std::string& name, double x, double y, bool resort) {
        for (CachedCollider& collider : colliders) {
            if (collider.name && *collider.name == name) {
                collider.x = x;
                collider.y = y;
                break;
            }
        }
        if (resort) sortColliders();
    };

    std::unordered_set<std::string> contactPairs;
    contactPairs.reserve(dynamicNames.size());
    for (const std::string& name : dynamicNames) {
        auto found = physicsBodies.find(name);
        if (found == physicsBodies.end()) continue;
        PhysicsBody& body = found->second;
        double x = 0, y = 0, width = 0, height = 0;
        if (!uiEntityBounds(name, x, y, width, height)) continue;

        if (body.squishy) {
            const double omega = std::clamp(body.squishSpeed, 0.1, 40.0);
            const double damping = 2.0 * omega;
            body.squishVelocityX += ((1.0 - body.squishScaleX) * omega * omega - damping * body.squishVelocityX) * dt;
            body.squishVelocityY += ((1.0 - body.squishScaleY) * omega * omega - damping * body.squishVelocityY) * dt;
            body.squishScaleX = std::clamp(body.squishScaleX + body.squishVelocityX * dt, 0.55, 1.45);
            body.squishScaleY = std::clamp(body.squishScaleY + body.squishVelocityY * dt, 0.55, 1.45);
            auto visual = std::find_if(uiBlocks.begin(), uiBlocks.end(),
                [&](const UiBlock& item) { return item.name == name; });
            if (visual != uiBlocks.end()) {
                visual->visualScaleX = body.squishScaleX;
                visual->visualScaleY = body.squishScaleY;
            }
        }

        if (body.dragLaunch && (!body.launched || body.midAirLaunch)) {
            double pointerX = 0, pointerY = 0;
            const std::string pointerDown = valueFor("pointer_down", variables);
            const bool isDown = lower(pointerDown) == "press" || lower(pointerDown) == "true";
            if (isDown && !body.dragLaunching &&
                evaluateExpression("pointer_x", variables, pointerX) &&
                evaluateExpression("pointer_y", variables, pointerY) &&
                pointerX >= x && pointerX <= x + width && pointerY >= y && pointerY <= y + height) {
                body.dragLaunching = true;
                body.dragStartX = pointerX;
                body.dragStartY = pointerY;
            } else if (!isDown && body.dragLaunching) {
                if (evaluateExpression("pointer_x", variables, pointerX) &&
                    evaluateExpression("pointer_y", variables, pointerY)) {
                    double launchX = pointerX - body.dragStartX;
                    double launchY = pointerY - body.dragStartY;
                    const double magnitude = std::hypot(launchX, launchY);
                    if (magnitude > 0.5) {
                        const double speed = std::min(body.launchSpeedLimit, magnitude * 4.0);
                        body.vx = launchX / magnitude * speed;
                        body.vy = launchY / magnitude * speed;
                        body.launched = true;
                    }
                }
                body.dragLaunching = false;
            }
        }
        if (body.frozen || (body.dragLaunch && !body.launched)) continue;

        if (body.gravityDirection == "top") body.vy += body.gravity * dt;
        else if (body.gravityDirection == "bottom") body.vy -= body.gravity * dt;
        else if (body.gravityDirection == "left") body.vx -= body.gravity * dt;
        else if (body.gravityDirection == "right") body.vx += body.gravity * dt;
        if (body.drag > 0) {
            const double damping = std::exp(-body.drag * dt);
            body.vx *= damping;
            body.vy *= damping;
        }

        const auto overlapsSolid = [&](double testX, double testY, std::string& hitName) {
            const double leftLimit = testX - maxColliderWidth;
            auto candidate = std::lower_bound(colliders.begin(), colliders.end(), leftLimit,
                [](const CachedCollider& item, double value) { return item.x < value; });
            for (; candidate != colliders.end() && candidate->x < testX + width; ++candidate) {
                if (!candidate->name || *candidate->name == name) continue;
                if (!(testX < candidate->x + candidate->width &&
                    testY < candidate->y + candidate->height &&
                    testY + height > candidate->y)) continue;

                // Narrow-phase collision follows the rendered UI shape rather
                // than treating every circle or regular polygon as a box.
                const auto visualVertices = [&](const std::string& objectName,
                                                double px, double py, double pw, double ph,
                                                const PhysicsBody* physicsBody) {
                    std::string shape = physicsBody && physicsBody->isCircle ? "circle" : "square";
                    double rotation = 0.0;
                    for (const UiBlock& visual : uiBlocks) {
                        if (visual.name == objectName) {
                            shape = visual.shape;
                            rotation = visual.angle;
                            break;
                        }
                    }
                    std::vector<std::pair<double,double>> points;
                    const double cx = px + pw * 0.5, cy = py + ph * 0.5;
                    if (shape == "circle") {
                        constexpr int segments = 32;
                        points.reserve(segments);
                        for (int n = 0; n < segments; ++n) {
                            const double angle = (6.2831853071795864769 * n) / segments;
                            points.emplace_back(cx + std::cos(angle) * pw * 0.5,
                                                cy + std::sin(angle) * ph * 0.5);
                        }
                    } else if (shape == "triangle") {
                        points = {{cx,py},{px+pw,py+ph},{px,py+ph}};
                    } else if (shape == "pentagon" || shape == "hexagon" || shape == "star") {
                        const int count = shape == "pentagon" ? 5 : (shape == "hexagon" ? 6 : 10);
                        points.reserve(static_cast<std::size_t>(count));
                        for (int n = 0; n < count; ++n) {
                            const double angle = -1.5707963267948966192 +
                                (6.2831853071795864769 * n) / count;
                            const double radius = shape == "star" && (n % 2) ? 0.23 : 0.5;
                            points.emplace_back(cx + std::cos(angle) * pw * radius,
                                                cy + std::sin(angle) * ph * radius);
                        }
                    } else {
                        points = {{px,py},{px+pw,py},{px+pw,py+ph},{px,py+ph}};
                    }
                    if (rotation != 0.0) {
                        const double radians = rotation * 0.01745329251994329577;
                        const double cosine = std::cos(radians), sine = std::sin(radians);
                        for (auto& point : points) {
                            const double dx = point.first-cx, dy = point.second-cy;
                            point.first = cx + dx*cosine - dy*sine;
                            point.second = cy + dx*sine + dy*cosine;
                        }
                    }
                    return points;
                };
                const auto polygonsOverlap = [](const std::vector<std::pair<double,double>>& a,
                                                const std::vector<std::pair<double,double>>& b) {
                    const auto cross = [](const auto& p, const auto& q, const auto& r) {
                        return (q.first-p.first)*(r.second-p.second) -
                               (q.second-p.second)*(r.first-p.first);
                    };
                    const auto segmentsCross = [&](const auto& a1, const auto& a2,
                                                   const auto& b1, const auto& b2) {
                        const double c1=cross(a1,a2,b1), c2=cross(a1,a2,b2);
                        const double c3=cross(b1,b2,a1), c4=cross(b1,b2,a2);
                        const auto onSegment = [](const auto& p, const auto& q, const auto& r) {
                            constexpr double epsilon = 1e-9;
                            return q.first >= std::min(p.first,r.first)-epsilon &&
                                   q.first <= std::max(p.first,r.first)+epsilon &&
                                   q.second >= std::min(p.second,r.second)-epsilon &&
                                   q.second <= std::max(p.second,r.second)+epsilon;
                        };
                        if (((c1 < 0 && c2 > 0) || (c1 > 0 && c2 < 0)) &&
                            ((c3 < 0 && c4 > 0) || (c3 > 0 && c4 < 0))) return true;
                        constexpr double epsilon = 1e-9;
                        return (std::abs(c1)<=epsilon && onSegment(a1,b1,a2)) ||
                               (std::abs(c2)<=epsilon && onSegment(a1,b2,a2)) ||
                               (std::abs(c3)<=epsilon && onSegment(b1,a1,b2)) ||
                               (std::abs(c4)<=epsilon && onSegment(b1,a2,b2));
                    };
                    const auto contains = [](const auto& polygon, const auto& point) {
                        bool inside = false;
                        for (std::size_t i=0,j=polygon.size()-1;i<polygon.size();j=i++) {
                            const auto& a=polygon[i]; const auto& b=polygon[j];
                            if (((a.second>point.second)!=(b.second>point.second)) &&
                                point.first < (b.first-a.first)*(point.second-a.second)/
                                    ((b.second-a.second)==0 ? 1e-12 : (b.second-a.second))+a.first)
                                inside = !inside;
                        }
                        return inside;
                    };
                    for (std::size_t i=0;i<a.size();++i)
                        for (std::size_t j=0;j<b.size();++j)
                            if (segmentsCross(a[i],a[(i+1)%a.size()],b[j],b[(j+1)%b.size()]))
                                return true;
                    return contains(a,b.front()) || contains(b,a.front());
                };
                const auto movingShape = visualVertices(name,testX,testY,width,height,&body);
                const auto fixedShape = visualVertices(*candidate->name,candidate->x,
                    candidate->y,candidate->width,candidate->height,candidate->body);
                if (polygonsOverlap(movingShape,fixedShape)) {
                    hitName = *candidate->name;
                    return true;
                }
            }
            return false;
        };
        const auto applySquishImpact = [&](bool horizontal, double impactSpeed) {
            if (!body.squishy) return;
            const double compression = std::clamp(impactSpeed * 0.012 * body.squishStrength, 0.025, 0.38);
            const double expansion = compression * body.squishBounce;
            if (horizontal) {
                body.squishScaleX = std::max(0.55, body.squishScaleX - compression);
                body.squishScaleY = std::min(1.45, body.squishScaleY + expansion);
                body.squishVelocityX = std::min(body.squishVelocityX, -compression * body.squishSpeed);
                body.squishVelocityY = std::max(body.squishVelocityY, expansion * body.squishSpeed);
            } else {
                body.squishScaleY = std::max(0.55, body.squishScaleY - compression);
                body.squishScaleX = std::min(1.45, body.squishScaleX + expansion);
                body.squishVelocityY = std::min(body.squishVelocityY, -compression * body.squishSpeed);
                body.squishVelocityX = std::max(body.squishVelocityX, expansion * body.squishSpeed);
            }
            auto visual = std::find_if(uiBlocks.begin(), uiBlocks.end(),
                [&](const UiBlock& item) { return item.name == name; });
            if (visual != uiBlocks.end()) {
                visual->visualScaleX = body.squishScaleX;
                visual->visualScaleY = body.squishScaleY;
            }
        };

        const double nextX = x + body.vx * body.speedMultiplier * dt;
        std::string hitX;
        if (setUiEntityPosition(name, nextX, y)) {
            if (overlapsSolid(nextX, y, hitX)) {
                contactPairs.insert(name + "\n" + hitX);
                setUiEntityPosition(name, x, y);
                updateCollider(name, x, y, true);
                applySquishImpact(true, std::abs(body.vx * body.speedMultiplier));
                body.vx = -body.vx * body.restitution;
            } else {
                updateCollider(name, nextX, y, true);
            }
        }

        double currentX = 0, currentY = 0, currentW = 0, currentH = 0;
        if (!uiEntityBounds(name, currentX, currentY, currentW, currentH)) continue;
        const double nextY = currentY + body.vy * body.speedMultiplier * dt;
        std::string hitY;
        if (setUiEntityPosition(name, currentX, nextY)) {
            if (overlapsSolid(currentX, nextY, hitY)) {
                contactPairs.insert(name + "\n" + hitY);
                setUiEntityPosition(name, currentX, currentY);
                updateCollider(name, currentX, currentY, false);
                applySquishImpact(false, std::abs(body.vy * body.speedMultiplier));
                body.vy = -body.vy * body.restitution;
            } else {
                updateCollider(name, currentX, nextY, false);
            }
        }
    }

    // Connected-body constraints are resolved after free-body integration.
    // Joints and ropes correct positions; springs apply a damped Hooke force.
    for (auto& entry : physicsConstraints) {
        PhysicsConstraint& constraint = entry.second;
        auto first = physicsBodies.find(constraint.first);
        auto second = physicsBodies.find(constraint.second);
        if (first == physicsBodies.end() || second == physicsBodies.end()) continue;
        double ax=0, ay=0, aw=0, ah=0, bx=0, by=0, bw=0, bh=0;
        if (!uiEntityBounds(constraint.first, ax, ay, aw, ah) ||
            !uiEntityBounds(constraint.second, bx, by, bw, bh)) continue;
        const double acx=ax+aw*0.5, acy=ay+ah*0.5;
        const double bcx=bx+bw*0.5, bcy=by+bh*0.5;
        const double dx=bcx-acx, dy=bcy-acy, distance=std::hypot(dx,dy);
        if (distance < 1e-9) continue;
        const double nx=dx/distance, ny=dy/distance;
        const bool moveA=first->second.dynamic && !first->second.frozen;
        const bool moveB=second->second.dynamic && !second->second.frozen;
        const double invA=moveA?1.0:0.0, invB=moveB?1.0:0.0;
        const double invTotal=invA+invB;
        if (constraint.kind == PhysicsConstraintKind::Spring) {
            if (invTotal <= 0) continue;
            const double relative=(second->second.vx-first->second.vx)*nx+
                                  (second->second.vy-first->second.vy)*ny;
            const double force=std::clamp(
                constraint.stiffness*(distance-constraint.restLength)+constraint.damping*relative,
                -20000.0,20000.0);
            if (moveA) { first->second.vx += nx*force*dt; first->second.vy += ny*force*dt; }
            if (moveB) { second->second.vx -= nx*force*dt; second->second.vy -= ny*force*dt; }
            continue;
        }
        const double error=distance-constraint.restLength;
        if ((constraint.kind == PhysicsConstraintKind::Rope && error <= 0) ||
            invTotal <= 0) continue;
        const double correction=std::clamp(error, -distance, distance);
        if (moveA) setUiEntityPosition(constraint.first,
            ax+nx*correction*invA/invTotal, ay+ny*correction*invA/invTotal);
        if (moveB) setUiEntityPosition(constraint.second,
            bx-nx*correction*invB/invTotal, by-ny*correction*invB/invTotal);
    }
    refreshCollisionWatches(variables, currentTypes);
    for (const CollisionWatch& watch : collisionWatches) {
        if (contactPairs.count(watch.first + "\n" + watch.second) ||
            contactPairs.count(watch.second + "\n" + watch.first)) {
            variables[watch.result] = true;
            if (!currentTypes.count(watch.result)) currentTypes[watch.result] = "toggle";
        }
    }
}

#ifdef _WIN32
std::pair<double, double> animatedPosition(const UiBlock& block, double elapsed) {
    double x = block.x;
    double y = block.y;
    (void)elapsed;
    applyUiAnimationPosition(block.name, x, y);
    return {x, y};
}

struct DesktopLayout {
    LONG width;
    LONG height;
    LONG headerHeight;
    LONG panelTop;
    LONG canvasHeight;
    LONG margin;
    LONG outputTop;
    LONG outputBottom;
};

DesktopLayout desktopLayout(HWND window, const RECT& client) {
    const LONG width = std::max<LONG>(0, client.right - client.left);
    const LONG height = std::max<LONG>(0, client.bottom - client.top);
    const LONG margin = scaleForDpi(window, 20);
    if (standaloneAppMode) {
        return {width, height, 0, height, std::max<LONG>(1, height), 0, height, height};
    }
    if (previewMode) {
        const LONG outputHeight = outputBuffer.empty() ? 0 : std::min<LONG>(
            std::max<LONG>(scaleForDpi(window, 132), height / 5),
            std::max<LONG>(scaleForDpi(window, 110), height / 3));
        const LONG panelTop = outputBuffer.empty() ? height :
            std::max<LONG>(scaleForDpi(window, 220), height - outputHeight);
        const LONG studioHeader = desktop3DEngineActive ? scaleForDpi(window, 82) : 0;
        return {width, height, studioHeader, panelTop,
            std::max<LONG>(1, panelTop - studioHeader),
            margin, panelTop, std::max<LONG>(panelTop, height - margin)};
    }
    const LONG headerHeight = scaleForDpi(window, 118);
    const LONG outputMinimum = outputBuffer.empty() ? 0 : scaleForDpi(window, 112);
    const LONG canvasMinimum = scaleForDpi(window, 100);
    const LONG panelMinimum = std::min(height, headerHeight + canvasMinimum);
    const LONG panelMaximum = std::max(panelMinimum, height - outputMinimum);
    const LONG panelTop = outputBuffer.empty() ? height :
        std::clamp<LONG>(height * 65 / 100, panelMinimum, panelMaximum);
    return {width, height, headerHeight, panelTop,
        std::max<LONG>(1, panelTop - headerHeight), margin, panelTop,
        std::max<LONG>(panelTop, height - margin)};
}


void setDesktop3DLabel(const std::string& name, const std::string& value) {
    for (UiText& label : uiTexts) if (label.name == name) label.value = value;
}

void syncDesktop3DEditorState() {
    if (!desktop3DEngineActive) return;
    VariableList names;
    names.reserve(ui3DObjects.size());
    for (const Ui3DObject& model : ui3DObjects)
        names.push_back(std::make_shared<VariableValue>(model.name));
    uiVariables["objects"] = std::move(names);
    uiTypes["objects"] = "list";
    uiVariables["objectCount"] = static_cast<double>(ui3DObjects.size());
    uiTypes["objectCount"] = "num";
    auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
        [](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
    if (selected == ui3DObjects.end() && !ui3DObjects.empty()) {
        selected = ui3DObjects.begin();
        desktop3DSelectedName = selected->name;
    }
    desktop3DHierarchyScroll = std::clamp(desktop3DHierarchyScroll, 0,
        std::max(0, static_cast<int>(ui3DObjects.size()) - 11));
    const std::size_t index = selected == ui3DObjects.end() ? 0 :
        static_cast<std::size_t>(std::distance(ui3DObjects.begin(), selected));
    uiVariables["selectedIndex"] = static_cast<double>(index);
    uiTypes["selectedIndex"] = "num";
    uiVariables["selectedName"] = selected == ui3DObjects.end() ? std::string() : selected->name;
    uiTypes["selectedName"] = "word";
    setDesktop3DLabel("object_count", std::to_string(ui3DObjects.size()) + " OBJECTS");
    setDesktop3DLabel("hierarchy_selected",
        selected == ui3DObjects.end() ? "No objects in scene" : selected->name);
    setDesktop3DLabel("model_label",
        selected == ui3DObjects.end() ? "Nothing selected" : selected->name);
    setDesktop3DLabel("viewport_status",
        selected == ui3DObjects.end() ? "Empty scene — drag an asset into the viewport" : selected->name);
    if (selected != ui3DObjects.end()) {
        setDesktop3DLabel("current_color_label", "Material: " + selected->color);
        setDesktop3DLabel("texture_label", "Texture: " + selected->texture);
    } else {
        setDesktop3DLabel("current_color_label", "Material: —");
        setDesktop3DLabel("texture_label", "Texture: —");
    }
    if (mainWindow) InvalidateRect(mainWindow, nullptr, FALSE);
}

std::string desktop3DUniqueName(const std::string& base) {
    std::string candidate;
    unsigned index = 1;
    do {
        candidate = base + "_" + std::to_string(index++);
    } while (std::any_of(ui3DObjects.begin(), ui3DObjects.end(),
        [&](const Ui3DObject& model) { return model.name == candidate; }));
    return candidate;
}

void createDesktop3DAsset(int kind, double x, double y, double z) {
    Ui3DObject model;
    model.group = "default";
    model.x = x;
    model.y = y;
    model.z = z;
    switch (kind) {
        case 1:
            model.name = desktop3DUniqueName("Sphere");
            model.shape = "sphere";
            model.width = model.height = model.depth = 1.6;
            model.color = "#4F9CFB";
            break;
        case 2:
            model.name = desktop3DUniqueName("Camera");
            model.shape = "camera";
            model.width = 1.1; model.height = 0.8; model.depth = 1.4;
            model.color = "#B79BEA";
            break;
        case 3:
            model.name = desktop3DUniqueName("Spawn");
            model.shape = "spawn";
            model.width = model.height = model.depth = 1.0;
            model.color = "#E7A85C";
            break;
        case 4:
            model.name = desktop3DUniqueName("Plane");
            model.shape = "plane";
            model.width = model.depth = 6.0;
            model.height = 0.15;
            model.y = -1.0;
            model.color = "#70B68A";
            break;
        default:
            model.name = desktop3DUniqueName("Box");
            model.shape = "box";
            model.width = model.height = model.depth = 2.0;
            model.color = "#8B5CF6";
            break;
    }
    ui3DObjects.push_back(std::move(model));
    desktop3DSelectedName = ui3DObjects.back().name;

    syncDesktop3DEditorState();
}

void updateDesktop3DLayout(HWND window, const DesktopLayout& layout) {
    const LONG width = std::max<LONG>(1, layout.width);
    const LONG canvasBottom = layout.panelTop;
    const LONG margin = scaleForDpi(window, 10);
    const LONG gap = scaleForDpi(window, 7);
    const LONG toolbarHeight = scaleForDpi(window, 42);
    const LONG shelfHeight = std::clamp<LONG>(layout.canvasHeight / 5,
        scaleForDpi(window, 96), scaleForDpi(window, 128));
    const LONG toolbarTop = layout.headerHeight + margin;
    const LONG sideTop = layout.headerHeight + toolbarHeight + gap * 2;
    const LONG shelfTop = std::max<LONG>(sideTop + scaleForDpi(window, 90),
        canvasBottom - shelfHeight);
    const LONG hierarchyWidth = std::clamp<LONG>(width / 5,
        scaleForDpi(window, 168), scaleForDpi(window, 224));
    const LONG inspectorWidth = std::clamp<LONG>(width / 4,
        scaleForDpi(window, 194), scaleForDpi(window, 258));
    desktop3DToolbarRect = {margin, toolbarTop,
        std::max<LONG>(margin + scaleForDpi(window, 520),
            width - margin - scaleForDpi(window, 86)), toolbarTop + toolbarHeight};
    desktop3DHierarchyRect = {margin, sideTop, margin + hierarchyWidth, shelfTop - gap};
    desktop3DInspectorRect = {width - margin - inspectorWidth, sideTop,
        width - margin, shelfTop - gap};
    desktop3DViewportRect = {desktop3DHierarchyRect.right + gap, sideTop,
        desktop3DInspectorRect.left - gap, shelfTop - gap};
    desktop3DAssetShelfRect = {margin, shelfTop, width - margin,
        std::max<LONG>(shelfTop + scaleForDpi(window, 72), canvasBottom - margin)};

    const LONG toolGap = scaleForDpi(window, 5);
    const LONG toolPadding = scaleForDpi(window, 7);
    const LONG toolCount = static_cast<LONG>(desktop3DToolRects.size());
    const LONG toolWidth = std::max<LONG>(scaleForDpi(window, 36),
        (desktop3DToolbarRect.right - desktop3DToolbarRect.left -
            toolPadding * 2 - toolGap * (toolCount - 1)) / toolCount);
    LONG toolX = desktop3DToolbarRect.left + toolPadding;
    for (std::size_t index = 0; index < desktop3DToolRects.size(); ++index) {
        desktop3DToolRects[index] = {toolX, desktop3DToolbarRect.top + scaleForDpi(window, 5),
            std::min<LONG>(desktop3DToolbarRect.right - toolPadding, toolX + toolWidth),
            desktop3DToolbarRect.bottom - scaleForDpi(window, 5)};
        toolX += toolWidth + toolGap;
    }

    const LONG shelfLabelHeight = scaleForDpi(window, 24);
    const LONG cardTop = desktop3DAssetShelfRect.top + shelfLabelHeight + scaleForDpi(window, 4);
    const LONG cardBottom = desktop3DAssetShelfRect.bottom - scaleForDpi(window, 7);
    const LONG assetStart = desktop3DAssetShelfRect.left + scaleForDpi(window, 82);
    const LONG textureWidth = std::clamp<LONG>((width - scaleForDpi(window, 40)) / 14,
        scaleForDpi(window, 48), scaleForDpi(window, 70));
    const LONG textureGap = scaleForDpi(window, 5);
    const LONG textureStart = desktop3DAssetShelfRect.right -
        (textureWidth * 5 + textureGap * 4);
    const LONG assetEnd = textureStart - scaleForDpi(window, 18);
    const LONG assetGap = scaleForDpi(window, 5);
    const LONG assetWidth = std::max<LONG>(scaleForDpi(window, 48),
        (assetEnd - assetStart - assetGap * 4) / 5);
    for (std::size_t index = 0; index < desktop3DAssetRects.size(); ++index) {
        const LONG left = assetStart + static_cast<LONG>(index) * (assetWidth + assetGap);
        desktop3DAssetRects[index] = {left, cardTop,
            std::min<LONG>(assetEnd, left + assetWidth), cardBottom};
        const LONG textureLeft = textureStart +
            static_cast<LONG>(index) * (textureWidth + textureGap);
        desktop3DTextureRects[index] = {textureLeft, cardTop,
            textureLeft + textureWidth, cardBottom};
    }
    desktop3DWorldScale = std::max<double>(8.0,
        std::min<LONG>(desktop3DViewportRect.right - desktop3DViewportRect.left,
                       desktop3DViewportRect.bottom - desktop3DViewportRect.top) *
            0.19 * desktop3DZoom);
}

bool projectDesktop3DPoint(double x, double y, double z, POINT& result) {
    const double dx = x - desktop3DCameraX;
    const double dy = y - desktop3DCameraY;
    const double dz = z - desktop3DCameraZ;
    const double cosYaw = std::cos(desktop3DCameraYaw);
    const double sinYaw = std::sin(desktop3DCameraYaw);
    const double viewX = dx * cosYaw - dz * sinYaw;
    const double forwardZ = dx * sinYaw + dz * cosYaw;
    const double cosPitch = std::cos(desktop3DCameraPitch);
    const double sinPitch = std::sin(desktop3DCameraPitch);
    const double viewY = dy * cosPitch - forwardZ * sinPitch;
    const double depth = forwardZ * cosPitch + dy * sinPitch;
    if (depth <= 0.25) return false;
    const double perspective = 12.0 / depth;
    const double centerX = (desktop3DViewportRect.left + desktop3DViewportRect.right) * 0.5;
    const double centerY = (desktop3DViewportRect.top + desktop3DViewportRect.bottom) * 0.5;
    result.x = static_cast<LONG>(centerX + viewX * desktop3DWorldScale * perspective);
    result.y = static_cast<LONG>(centerY - viewY * desktop3DWorldScale * perspective);
    return true;
}

void drawDesktop3DGrid(HDC dc) {
    if (!desktop3DGridVisible) return;
    HPEN gridPen = CreatePen(PS_SOLID, 1, RGB(43, 37, 57));
    HGDIOBJ oldPen = SelectObject(dc, gridPen);
    for (int x = -24; x <= 24; ++x) {
        POINT first{}, last{};
        if (projectDesktop3DPoint(x, -1.35, -7, first) &&
            projectDesktop3DPoint(x, -1.35, 34, last)) {
            MoveToEx(dc, first.x, first.y, nullptr);
            LineTo(dc, last.x, last.y);
        }
    }
    for (int z = -7; z <= 34; ++z) {
        POINT first{}, last{};
        if (projectDesktop3DPoint(-24, -1.35, z, first) &&
            projectDesktop3DPoint(24, -1.35, z, last)) {
            MoveToEx(dc, first.x, first.y, nullptr);
            LineTo(dc, last.x, last.y);
        }
    }
    HPEN axisX = CreatePen(PS_SOLID, 2, RGB(173, 77, 93));
    SelectObject(dc, axisX);
    POINT x1{}, x2{};
    if (projectDesktop3DPoint(-24, -1.34, 0, x1) &&
        projectDesktop3DPoint(24, -1.34, 0, x2)) {
        MoveToEx(dc, x1.x, x1.y, nullptr);
        LineTo(dc, x2.x, x2.y);
    }
    HPEN axisZ = CreatePen(PS_SOLID, 2, RGB(82, 128, 194));
    SelectObject(dc, axisZ);
    POINT z1{}, z2{};
    if (projectDesktop3DPoint(0, -1.34, -7, z1) &&
        projectDesktop3DPoint(0, -1.34, 34, z2)) {
        MoveToEx(dc, z1.x, z1.y, nullptr);
        LineTo(dc, z2.x, z2.y);
    }
    SelectObject(dc, oldPen);
    DeleteObject(gridPen);
    DeleteObject(axisX);
    DeleteObject(axisZ);
}

void runDesktop3DCommand(const std::string& command) {
    const std::vector<std::string> lines = {command};
    Flow commandFlow;
    executeBlock(lines, 0, lines.size(), uiVariables, uiTypes, uiDefaults,
        commandFlow, false, true);
    syncDesktop3DEditorState();
}

void drawDesktop3DWorkspaceChrome(HDC dc, HWND window, const DesktopLayout& layout) {
    auto fillPanel = [&](const RECT& rect, COLORREF fill, COLORREF border, int radius = 8) {
        HBRUSH brush = CreateSolidBrush(fill);
        HPEN pen = CreatePen(PS_SOLID, 1, border);
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom,
            scaleForDpi(window, radius), scaleForDpi(window, radius));
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(brush);
        DeleteObject(pen);
    };
    auto drawLabel = [&](const std::wstring& value, RECT rect, COLORREF color,
                         int size, bool bold = false, UINT format = DT_LEFT | DT_VCENTER | DT_SINGLELINE) {
        HFONT font = CreateFontW(-scaleForDpi(window, size), 0, 0, 0,
            bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        HGDIOBJ oldFont = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, color);
        DrawTextW(dc, value.c_str(), -1, &rect, format);
        SelectObject(dc, oldFont);
        DeleteObject(font);
    };
    auto drawButton = [&](const RECT& rect, const wchar_t* label, bool active) {
        fillPanel(rect, active ? RGB(91, 61, 145) : RGB(39, 31, 54),
            active ? RGB(165, 127, 236) : RGB(73, 61, 91), 6);
        drawLabel(label, rect, RGB(242, 235, 255), 10, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    };

    fillPanel(desktop3DToolbarRect, RGB(29, 22, 42), RGB(65, 51, 88), 8);
    const wchar_t* toolbarLabels[] = {
        L"SELECT", L"MOVE", L"ROTATE", L"SCALE", L"PART", L"SPHERE", L"CAMERA",
        L"SPAWN", L"PLANE", L"PLAY", L"STOP", L"SAVE", L"LOAD"
    };
    for (std::size_t index = 0; index < desktop3DToolRects.size(); ++index)
        drawButton(desktop3DToolRects[index], toolbarLabels[index],
            (index < 4 && desktop3DToolMode == static_cast<int>(index)) ||
            (index == 9 && desktop3DPlayMode));

    fillPanel(desktop3DHierarchyRect, RGB(24, 19, 35), RGB(76, 56, 108), 8);
    fillPanel(desktop3DInspectorRect, RGB(24, 19, 35), RGB(76, 56, 108), 8);
    fillPanel(desktop3DAssetShelfRect, RGB(24, 19, 35), RGB(76, 56, 108), 8);
    HPEN viewportBorder = CreatePen(PS_SOLID, 1, RGB(91, 61, 135));
    HGDIOBJ oldViewportPen = SelectObject(dc, viewportBorder);
    HGDIOBJ oldViewportBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
    RoundRect(dc, desktop3DViewportRect.left, desktop3DViewportRect.top,
        desktop3DViewportRect.right, desktop3DViewportRect.bottom,
        scaleForDpi(window, 7), scaleForDpi(window, 7));
    SelectObject(dc, oldViewportBrush);
    SelectObject(dc, oldViewportPen);
    DeleteObject(viewportBorder);
    const LONG gizmoX = desktop3DViewportRect.right - scaleForDpi(window, 42);
    const LONG gizmoY = desktop3DViewportRect.top + scaleForDpi(window, 64);
    auto drawAxis = [&](int dx, int dy, COLORREF color, const wchar_t* label) {
        HPEN axisPen = CreatePen(PS_SOLID, 2, color);
        HGDIOBJ previousPen = SelectObject(dc, axisPen);
        MoveToEx(dc, gizmoX, gizmoY, nullptr);
        LineTo(dc, gizmoX + scaleForDpi(window, dx), gizmoY + scaleForDpi(window, dy));
        SelectObject(dc, previousPen);
        DeleteObject(axisPen);
        RECT textRect = {gizmoX + scaleForDpi(window, dx) - scaleForDpi(window, 8),
            gizmoY + scaleForDpi(window, dy) - scaleForDpi(window, 10),
            gizmoX + scaleForDpi(window, dx) + scaleForDpi(window, 12),
            gizmoY + scaleForDpi(window, dy) + scaleForDpi(window, 10)};
        drawLabel(label, textRect, color, 9, true, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    };
    drawAxis(0, -25, RGB(91, 220, 128), L"Y");
    drawAxis(28, 9, RGB(240, 82, 105), L"X");
    drawAxis(-25, 16, RGB(84, 137, 255), L"Z");
    RECT hierarchyTitle = {desktop3DHierarchyRect.left + scaleForDpi(window, 12),
        desktop3DHierarchyRect.top + scaleForDpi(window, 8),
        desktop3DHierarchyRect.right - scaleForDpi(window, 8),
        desktop3DHierarchyRect.top + scaleForDpi(window, 32)};
    drawLabel(L"WORLD  /  HIERARCHY", hierarchyTitle, RGB(207, 184, 246), 11, true);
    RECT sceneTitle = hierarchyTitle;
    sceneTitle.top += scaleForDpi(window, 27);
    sceneTitle.bottom += scaleForDpi(window, 27);
    drawLabel(L"Scene", sceneTitle, RGB(143, 130, 166), 10, true);

    const LONG rowTop = desktop3DHierarchyRect.top + scaleForDpi(window, 60);
    const LONG rowHeight = scaleForDpi(window, 25);
    const LONG maxVisible = std::max<LONG>(0,
        (desktop3DHierarchyRect.bottom - rowTop - scaleForDpi(window, 8)) / rowHeight);
    if (ui3DObjects.empty()) {
        RECT empty = {desktop3DHierarchyRect.left + scaleForDpi(window, 15), rowTop,
            desktop3DHierarchyRect.right - scaleForDpi(window, 8), rowTop + rowHeight};
        drawLabel(L"No objects in scene", empty, RGB(133, 121, 151), 10);
    }
    for (LONG visible = 0; visible < maxVisible; ++visible) {
        const std::size_t index = static_cast<std::size_t>(desktop3DHierarchyScroll + visible);
        if (index >= ui3DObjects.size()) break;
        const Ui3DObject& model = ui3DObjects[index];
        RECT row = {desktop3DHierarchyRect.left + scaleForDpi(window, 6),
            rowTop + visible * rowHeight,
            desktop3DHierarchyRect.right - scaleForDpi(window, 6),
            rowTop + (visible + 1) * rowHeight};
        if (model.name == desktop3DSelectedName) {
            HBRUSH selectedBrush = CreateSolidBrush(RGB(55, 42, 78));
            FillRect(dc, &row, selectedBrush);
            DeleteObject(selectedBrush);
            RECT accent = {row.left, row.top, row.left + scaleForDpi(window, 3), row.bottom};
            HBRUSH accentBrush = CreateSolidBrush(RGB(171, 129, 255));
            FillRect(dc, &accent, accentBrush);
            DeleteObject(accentBrush);
        }
        RECT label = row;
        InflateRect(&label, -scaleForDpi(window, 10), 0);
        drawLabel(wideFromUtf8(model.name), label,
            model.name == desktop3DSelectedName ? RGB(248, 242, 255) : RGB(190, 181, 207),
            10, model.name == desktop3DSelectedName);
    }
    RECT hierarchyFoot = {desktop3DHierarchyRect.left + scaleForDpi(window, 12),
        desktop3DHierarchyRect.bottom - scaleForDpi(window, 27),
        desktop3DHierarchyRect.right - scaleForDpi(window, 8),
        desktop3DHierarchyRect.bottom - scaleForDpi(window, 7)};
    drawLabel(L"Scroll to browse objects", hierarchyFoot, RGB(119, 108, 137), 9);

    RECT inspectorTitle = {desktop3DInspectorRect.left + scaleForDpi(window, 12),
        desktop3DInspectorRect.top + scaleForDpi(window, 8),
        desktop3DInspectorRect.right - scaleForDpi(window, 8),
        desktop3DInspectorRect.top + scaleForDpi(window, 32)};
    drawLabel(L"INSPECTOR", inspectorTitle, RGB(207, 184, 246), 11, true);
    auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
        [](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
    LONG inspectorY = desktop3DInspectorRect.top + scaleForDpi(window, 48);
    if (selected == ui3DObjects.end()) {
        RECT hint = {desktop3DInspectorRect.left + scaleForDpi(window, 12), inspectorY,
            desktop3DInspectorRect.right - scaleForDpi(window, 8), inspectorY + scaleForDpi(window, 68)};
        drawLabel(L"Select an object to edit its properties.", hint,
            RGB(145, 132, 166), 10, false, DT_LEFT | DT_TOP | DT_WORDBREAK);
    } else {
        const Ui3DObject& model = *selected;
        auto field = [&](const wchar_t* name, const std::string& value) {
            RECT label = {desktop3DInspectorRect.left + scaleForDpi(window, 12), inspectorY,
                desktop3DInspectorRect.right - scaleForDpi(window, 8), inspectorY + scaleForDpi(window, 14)};
            drawLabel(name, label, RGB(157, 137, 188), 8, true);
            RECT valueCard = {desktop3DInspectorRect.left + scaleForDpi(window, 9),
                inspectorY + scaleForDpi(window, 15),
                desktop3DInspectorRect.right - scaleForDpi(window, 9),
                inspectorY + scaleForDpi(window, 33)};
            fillPanel(valueCard, RGB(35, 27, 50), RGB(66, 51, 91), 5);
            RECT valueLabel = valueCard;
            InflateRect(&valueLabel, -scaleForDpi(window, 7), 0);
            drawLabel(wideFromUtf8(value), valueLabel, RGB(235, 226, 250), 9);
            inspectorY += scaleForDpi(window, 36);
        };
        field(L"NAME", model.name + "  [" + model.shape + "]");
        field(L"POSITION  X / Y / Z",
            std::to_string(model.x) + "  /  " + std::to_string(model.y) + "  /  " + std::to_string(model.z));
        field(L"ROTATION  X / Y / Z",
            std::to_string(model.rotateX) + "  /  " + std::to_string(model.rotateY) + "  /  " + std::to_string(model.rotateZ));
        field(L"SIZE  W / H / D",
            std::to_string(model.width) + "  /  " + std::to_string(model.height) + "  /  " + std::to_string(model.depth));
        field(L"MATERIAL / COLOR", model.color);
        field(L"TEXTURE", model.texture);
        field(L"VISIBILITY", model.visible ? "Visible" : "Hidden");
    }

    RECT assetHeader = {desktop3DAssetShelfRect.left + scaleForDpi(window, 12),
        desktop3DAssetShelfRect.top + scaleForDpi(window, 4),
        desktop3DAssetShelfRect.right - scaleForDpi(window, 12),
        desktop3DAssetShelfRect.top + scaleForDpi(window, 25)};
    drawLabel(L"CONTENT BROWSER   /   ASSETS", assetHeader, RGB(207, 184, 246), 10, true);
    const wchar_t* assetNames[] = {L"BOX", L"SPHERE", L"CAMERA", L"SPAWN", L"PLANE"};
    const COLORREF assetColors[] = {
        RGB(139, 92, 246), RGB(78, 153, 232), RGB(183, 155, 234),
        RGB(229, 168, 89), RGB(102, 171, 133)
    };
    for (std::size_t index = 0; index < desktop3DAssetRects.size(); ++index) {
        const RECT& card = desktop3DAssetRects[index];
        fillPanel(card, RGB(36, 29, 51), RGB(72, 59, 93), 6);
        const LONG cx = (card.left + card.right) / 2;
        const LONG cy = card.top + scaleForDpi(window, 15);
        const LONG unit = scaleForDpi(window, 8);
        HBRUSH objectBrush = CreateSolidBrush(assetColors[index]);
        HPEN objectPen = CreatePen(PS_SOLID, 1, assetColors[index]);
        HGDIOBJ oldBrush = SelectObject(dc, objectBrush);
        HGDIOBJ oldPen = SelectObject(dc, objectPen);
        if (index == 1 || index == 3) {
            if (index == 3) SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
            Ellipse(dc, cx - unit, cy - unit, cx + unit, cy + unit);
        } else if (index == 2) {
            SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
            Rectangle(dc, cx - unit - 2, cy - unit / 2, cx + unit - 2, cy + unit / 2);
            MoveToEx(dc, cx + unit - 2, cy - unit / 2, nullptr);
            LineTo(dc, cx + unit + 6, cy - unit);
            LineTo(dc, cx + unit + 6, cy + unit);
            LineTo(dc, cx + unit - 2, cy + unit / 2);
        } else if (index == 4) {
            Rectangle(dc, cx - unit - 4, cy - unit / 2, cx + unit + 4, cy + unit / 2);
        } else {
            Rectangle(dc, cx - unit, cy - unit, cx + unit, cy + unit);
        }
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(objectBrush);
        DeleteObject(objectPen);
        RECT nameRect = {card.left + scaleForDpi(window, 2),
            card.bottom - scaleForDpi(window, 19),
            card.right - scaleForDpi(window, 2), card.bottom - scaleForDpi(window, 2)};
        drawLabel(assetNames[index], nameRect, RGB(225, 215, 241), 9, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    const wchar_t* textureNames[] = {L"SMOOTH", L"GRID", L"METAL", L"WOOD", L"STONE"};
    const COLORREF textureColors[] = {
        RGB(130, 100, 177), RGB(70, 100, 137), RGB(130, 139, 153),
        RGB(137, 90, 57), RGB(100, 104, 117)
    };
    for (std::size_t index = 0; index < desktop3DTextureRects.size(); ++index) {
        const RECT& card = desktop3DTextureRects[index];
        fillPanel(card, RGB(35, 29, 49), RGB(70, 59, 87), 5);
        RECT swatch = {card.left + scaleForDpi(window, 5), card.top + scaleForDpi(window, 5),
            card.right - scaleForDpi(window, 5), card.top + scaleForDpi(window, 24)};
        HBRUSH swatchBrush = CreateSolidBrush(textureColors[index]);
        FillRect(dc, &swatch, swatchBrush);
        DeleteObject(swatchBrush);
        if (index > 0) {
            HBRUSH hatch = CreateHatchBrush(index == 1 ? HS_CROSS :
                index == 2 ? HS_DIAGCROSS : index == 3 ? HS_FDIAGONAL : HS_BDIAGONAL,
                RGB(225, 217, 238));
            HGDIOBJ old = SelectObject(dc, hatch);
            const int oldMode = SetBkMode(dc, TRANSPARENT);
            Rectangle(dc, swatch.left, swatch.top, swatch.right, swatch.bottom);
            SetBkMode(dc, oldMode);
            SelectObject(dc, old);
            DeleteObject(hatch);
        }
        RECT label = {card.left + scaleForDpi(window, 1),
            card.bottom - scaleForDpi(window, 19), card.right - scaleForDpi(window, 1),
            card.bottom - scaleForDpi(window, 2)};
        drawLabel(textureNames[index], label, RGB(225, 215, 241), 8, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    if (desktop3DEngineActive && desktop3DAssetDragging && desktop3DAssetCandidate >= 0) {
        const wchar_t* ghostNames[] = {L"BOX", L"SPHERE", L"CAMERA", L"SPAWN", L"PLANE"};
        HPEN ghostPen = CreatePen(PS_DASH, 2, RGB(190, 150, 255));
        HGDIOBJ oldPen = SelectObject(dc, ghostPen);
        HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
        Ellipse(dc, desktop3DMouseCurrent.x - scaleForDpi(window, 19),
            desktop3DMouseCurrent.y - scaleForDpi(window, 19),
            desktop3DMouseCurrent.x + scaleForDpi(window, 19),
            desktop3DMouseCurrent.y + scaleForDpi(window, 19));
        RECT ghost = {desktop3DMouseCurrent.x - scaleForDpi(window, 46),
            desktop3DMouseCurrent.y + scaleForDpi(window, 22),
            desktop3DMouseCurrent.x + scaleForDpi(window, 46),
            desktop3DMouseCurrent.y + scaleForDpi(window, 42)};
        drawLabel(ghostNames[std::clamp(desktop3DAssetCandidate, 0, 4)], ghost,
            RGB(225, 212, 255), 9, true, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(ghostPen);
    }

    if (desktop3DContextOpen) {
        const RECT popup = desktop3DContextRect;
        fillPanel(popup, RGB(30, 24, 43), RGB(119, 89, 163), 8);
        RECT title = {popup.left + scaleForDpi(window, 12),
            popup.top + scaleForDpi(window, 7),
            popup.right - scaleForDpi(window, 8),
            popup.top + scaleForDpi(window, 38)};
        drawLabel(wideFromUtf8(desktop3DSelectedName), title,
            RGB(239, 228, 255), 11, true, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        const wchar_t* actions[] = {
            L"Rename object", L"Duplicate object", L"Delete object",
            L"Change texture", L"Focus selected object", L"Edit position..."
        };
        for (int row = 0; row < 6; ++row) {
            RECT item = {popup.left + scaleForDpi(window, 7),
                popup.top + scaleForDpi(window, 43 + row * 29),
                popup.right - scaleForDpi(window, 7),
                popup.top + scaleForDpi(window, 43 + (row + 1) * 29)};
            if (row == 2) {
                HBRUSH danger = CreateSolidBrush(RGB(74, 37, 55));
                FillRect(dc, &item, danger);
                DeleteObject(danger);
            }
            drawLabel(actions[row], item, row == 2 ? RGB(255, 163, 190) : RGB(222, 211, 239),
                10, row == 0, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }
    }
}

bool buildStandaloneTrgExecutable(const std::filesystem::path& sourcePath,
                                  std::filesystem::path& outputPath,
                                  std::string& errorMessage) {
    std::ifstream source(sourcePath, std::ios::binary);
    if (!source) {
        errorMessage = "Could not open source file: " + sourcePath.u8string();
        return false;
    }
#ifdef _WIN32
    wchar_t executableBuffer[32768] = {};
    const DWORD executableLength = GetModuleFileNameW(nullptr, executableBuffer, 32768);
    if (executableLength == 0 || executableLength >= 32768) {
        errorMessage = "Could not locate the TRG runtime executable.";
        return false;
    }
    const std::filesystem::path executablePath(std::wstring(executableBuffer, executableLength));
#else
    errorMessage = "Standalone .exe export is only available on Windows.";
    return false;
#endif
    std::error_code fileError;
    const std::uint64_t payloadSize = std::filesystem::file_size(sourcePath, fileError);
    if (fileError) {
        errorMessage = "Could not determine source size: " + fileError.message();
        return false;
    }
    outputPath = sourcePath;
    outputPath.replace_extension(".exe");
    std::error_code copyError;
    std::filesystem::copy_file(executablePath, outputPath,
        std::filesystem::copy_options::overwrite_existing, copyError);
    if (copyError) {
        errorMessage = "Could not create " + outputPath.u8string() + ": " + copyError.message();
        return false;
    }
    std::ofstream output(outputPath, std::ios::binary | std::ios::app);
    if (!output) {
        errorMessage = "Could not append the TRG program to " + outputPath.u8string();
        return false;
    }
    output << source.rdbuf();
    for (unsigned byte = 0; byte < 8; ++byte)
        output.put(static_cast<char>((payloadSize >> (byte * 8)) & 0xff));
    output.write("TRGPKG01", 8);
    output.close();
    if (!output) {
        errorMessage = "Failed while finalizing " + outputPath.u8string();
        return false;
    }
    return true;
}

LRESULT CALLBACK mainWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        mainWindow = window;
        openButton = CreateWindowExW(0, L"BUTTON", L"Open",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(openButtonId), GetModuleHandleW(nullptr), nullptr);
        saveButton = CreateWindowExW(0, L"BUTTON", L"Save",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(saveButtonId), GetModuleHandleW(nullptr), nullptr);
        runButton = CreateWindowExW(0, L"BUTTON", L"Run",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(runButtonId), GetModuleHandleW(nullptr), nullptr);
        previewButton = CreateWindowExW(0, L"BUTTON", L"Preview",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(previewButtonId), GetModuleHandleW(nullptr), nullptr);
        newButton = CreateWindowExW(0, L"BUTTON", L"New",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(newButtonId), GetModuleHandleW(nullptr), nullptr);
        buildButton = CreateWindowExW(0, L"BUTTON", L"Build EXE",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(buildButtonId), GetModuleHandleW(nullptr), nullptr);
        dictionaryButton = CreateWindowExW(0, L"BUTTON", L"Dictionary",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(dictionaryButtonId), GetModuleHandleW(nullptr), nullptr);
        editor2DButton = CreateWindowExW(0, L"BUTTON", L"2D Editor",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(editor2DButtonId), GetModuleHandleW(nullptr), nullptr);
        editor3DButton = CreateWindowExW(0, L"BUTTON", L"3D Engine",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(editor3DButtonId), GetModuleHandleW(nullptr), nullptr);
        exportButton = CreateWindowExW(0, L"BUTTON", L"Export TRG",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 100, 32, window,
            reinterpret_cast<HMENU>(exportButtonId), GetModuleHandleW(nullptr), nullptr);
        themeButton=CreateWindowExW(0,L"BUTTON",L"Theme: Dark",WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,0,0,100,32,window,(HMENU)themeButtonId,GetModuleHandleW(nullptr),nullptr);
        autocompletePopup=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"LISTBOX",L"",WS_POPUP|WS_BORDER|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,0,0,230,150,window,(HMENU)autocompleteListId,GetModuleHandleW(nullptr),nullptr);
        richEditModule = LoadLibraryW(L"Msftedit.dll");
        const wchar_t* editorClass = richEditModule ? MSFTEDIT_CLASS : L"EDIT";
        codeEditor = CreateWindowExW(WS_EX_CLIENTEDGE, editorClass, L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | WS_HSCROLL |
                ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_WANTRETURN | ES_NOHIDESEL,
            0, 0, 100, 100, window, reinterpret_cast<HMENU>(codeEditorId),
            GetModuleHandleW(nullptr), nullptr);
        SendMessageW(codeEditor, EM_SETLIMITTEXT, 8 * 1024 * 1024, 0);
        previousCodeEditorProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(
            codeEditor, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(codeEditorWindowProc)));
        outputControl = CreateWindowExW(WS_EX_CLIENTEDGE, editorClass, L"",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE |
                ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_READONLY | ES_NOHIDESEL,
            0, 0, 100, 100, window, reinterpret_cast<HMENU>(outputControlId),
            GetModuleHandleW(nullptr), nullptr);
        if (outputControl) previousOutputProc = reinterpret_cast<WNDPROC>(
            SetWindowLongPtrW(outputControl, GWLP_WNDPROC,
                reinterpret_cast<LONG_PTR>(outputWindowProc)));
        terminalInputControl = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            0, 0, 100, 28, window, reinterpret_cast<HMENU>(terminalInputControlId),
            GetModuleHandleW(nullptr), nullptr);
        terminalSendButton = CreateWindowExW(0, L"BUTTON", L"Send",
            WS_CHILD | BS_OWNERDRAW | WS_TABSTOP, 0, 0, 72, 28, window,
            reinterpret_cast<HMENU>(terminalSendButtonId), GetModuleHandleW(nullptr), nullptr);
        if (terminalInputControl) previousTerminalInputProc = reinterpret_cast<WNDPROC>(
            SetWindowLongPtrW(terminalInputControl, GWLP_WNDPROC,
                reinterpret_cast<LONG_PTR>(terminalInputWindowProc)));
        setOpenButtonFont(window);
        if (outputControl && richEditModule) {
            SendMessageW(outputControl, EM_SETBKGNDCOLOR, 0, RGB(8, 7, 12));
            CHARFORMAT2W outputFormat = {};
            outputFormat.cbSize = sizeof(outputFormat);
            outputFormat.dwMask = CFM_COLOR | CFM_FACE | CFM_SIZE;
            outputFormat.crTextColor = RGB(255, 255, 255);
            outputFormat.yHeight = 180;
            std::wcsncpy(outputFormat.szFaceName, L"Consolas", LF_FACESIZE - 1);
            outputFormat.szFaceName[LF_FACESIZE - 1] = L'\0';
            SendMessageW(outputControl, EM_SETCHARFORMAT, SCF_ALL, reinterpret_cast<LPARAM>(&outputFormat));
        }
        if (terminalInputControl && codeEditorFont)
            SendMessageW(terminalInputControl, WM_SETFONT, reinterpret_cast<WPARAM>(codeEditorFont), TRUE);
        if (outputControl && codeEditorFont)
            SendMessageW(outputControl, WM_SETFONT, reinterpret_cast<WPARAM>(codeEditorFont), TRUE);
        if (terminalSendButton && openButtonFont)
            SendMessageW(terminalSendButton, WM_SETFONT, reinterpret_cast<WPARAM>(openButtonFont), TRUE);
        terminalInputBrush = CreateSolidBrush(RGB(12, 9, 19));
        outputControlBrush = CreateSolidBrush(RGB(8, 7, 12));
        if (restoreDesktopStateOnCreate) restoreDesktopAutosave();
        if (codeEditor && richEditModule) {
            SendMessageW(codeEditor, EM_SETBKGNDCOLOR, 0, RGB(19, 13, 31));
            CHARFORMAT2W baseFormat = {};
            baseFormat.cbSize = sizeof(baseFormat);
            baseFormat.dwMask = CFM_COLOR | CFM_FACE | CFM_SIZE | CFM_BOLD;
            baseFormat.crTextColor = RGB(239, 232, 250);
            baseFormat.yHeight = 195;
            baseFormat.dwEffects = 0;
            std::wcsncpy(baseFormat.szFaceName, L"Consolas", LF_FACESIZE - 1);
            baseFormat.szFaceName[LF_FACESIZE - 1] = L'\0';
            SendMessageW(codeEditor, EM_SETCHARFORMAT, SCF_ALL, reinterpret_cast<LPARAM>(&baseFormat));
        }
        layoutOutputControls(window);
        updateEditorWindowTitle();
        return 0;
    }
    if (message == WM_DRAWITEM) {
        auto* item = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        if (item && item->CtlType == ODT_BUTTON) {
            COLORREF fill = RGB(43, 31, 63);
            COLORREF textColor = RGB(244, 238, 252);
            switch (item->CtlID) {
                case runButtonId: fill = RGB(103, 69, 168); break;
                case previewButtonId: fill = RGB(76, 49, 123); break;
                case buildButtonId: fill = RGB(64, 45, 94); break;
                case newButtonId: fill = RGB(53, 39, 75); break;
                case dictionaryButtonId: fill = RGB(48, 35, 68); break;
                case editor2DButtonId:
                case editor3DButtonId: fill = RGB(82, 55, 133); break;
                case exportButtonId: fill = RGB(73, 55, 104); break;
                case themeButtonId: fill = RGB(91, 67, 132); break;
                default: break;
            }
            if (item->itemState & ODS_SELECTED) {
                fill = RGB(GetRValue(fill) * 3 / 4, GetGValue(fill) * 3 / 4,
                    GetBValue(fill) * 3 / 4);
            }
            RECT area = item->rcItem;
            HBRUSH brush = CreateSolidBrush(fill);
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(104, 76, 151));
            HGDIOBJ oldBrush = SelectObject(item->hDC, brush);
            HGDIOBJ oldPen = SelectObject(item->hDC, pen);
            RoundRect(item->hDC, area.left + 1, area.top + 1, area.right - 1,
                area.bottom - 1, scaleForDpi(window, 10), scaleForDpi(window, 10));
            SelectObject(item->hDC, oldBrush);
            SelectObject(item->hDC, oldPen);
            DeleteObject(brush);
            DeleteObject(pen);
            SetBkMode(item->hDC, TRANSPARENT);
            SetTextColor(item->hDC, textColor);
            HFONT font = CreateFontW(-scaleForDpi(window, 11), 0, 0, 0, FW_BOLD,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS,
                L"Segoe UI");
            HGDIOBJ oldFont = SelectObject(item->hDC, font);
            wchar_t label[128] = {};
            GetWindowTextW(item->hwndItem, label, 127);
            InflateRect(&area, -scaleForDpi(window, 3), 0);
            DrawTextW(item->hDC, label, -1, &area,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(item->hDC, oldFont);
            DeleteObject(font);
            if (item->itemState & ODS_FOCUS) {
                InflateRect(&area, -scaleForDpi(window, 3), -scaleForDpi(window, 3));
                DrawFocusRect(item->hDC, &area);
            }
            return TRUE;
        }
    }
    if ((message == WM_CTLCOLOREDIT || message == WM_CTLCOLORSTATIC) &&
        reinterpret_cast<HWND>(lParam) == terminalInputControl) {
        HDC dc = reinterpret_cast<HDC>(wParam);
        SetTextColor(dc, RGB(241, 235, 250));
        SetBkColor(dc, RGB(12, 9, 19));
        return reinterpret_cast<LRESULT>(terminalInputBrush);
    }
    if ((message == WM_CTLCOLOREDIT || message == WM_CTLCOLORSTATIC) &&
        reinterpret_cast<HWND>(lParam) == outputControl) {
        HDC dc = reinterpret_cast<HDC>(wParam);
        SetTextColor(dc, RGB(255, 255, 255));
        SetBkColor(dc, RGB(8, 7, 12));
        return reinterpret_cast<LRESULT>(outputControlBrush);
    }
    if (message == WM_SIZE) {
        refreshDisplayVariables(uiVariables, uiTypes);
        layoutOutputControls(window);
        InvalidateRect(window, nullptr, TRUE);
        return 0;
    }
    if (message == WM_GETMINMAXINFO) {
        auto* limits = reinterpret_cast<MINMAXINFO*>(lParam);
        limits->ptMinTrackSize.x = scaleForDpi(window, 820);
        limits->ptMinTrackSize.y = scaleForDpi(window, 420);
        return 0;
    }
    if (message == WM_DPICHANGED) {
        const RECT* suggested = reinterpret_cast<const RECT*>(lParam);
        SetWindowPos(window, nullptr, suggested->left, suggested->top,
                     suggested->right - suggested->left, suggested->bottom - suggested->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        setOpenButtonFont(window);
        layoutOutputControls(window);
        InvalidateRect(window, nullptr, TRUE);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == codeEditorId && HIWORD(wParam) == EN_CHANGE) {
        if (!loadingEditorText && !highlightingEditor) {
            editorDirty = true;
            updateEditorWindowTitle();
            SetTimer(window, 2, 500, nullptr);
            applyEditorSyntaxHighlighting(); updateWindowsAutocomplete();
        }
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == openButtonId) {
        std::filesystem::path path;
        if (openSourceDialog(path, window) && confirmDiscardEditorChanges(window)) loadSourceFile(path);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == saveButtonId) {
        saveSourceFile();
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == runButtonId) { runEditorSource(); return 0; }
    if (message == WM_COMMAND && LOWORD(wParam) == themeButtonId) { editorThemeIndex=(editorThemeIndex+1)%3; const wchar_t* n[]={L"Theme: Dark",L"Theme: Light",L"Theme: Ocean"}; SetWindowTextW(themeButton,n[editorThemeIndex]); applyEditorSyntaxHighlighting(); InvalidateRect(window,nullptr,TRUE); return 0; }
    if (message == WM_COMMAND && LOWORD(wParam) == autocompleteListId && HIWORD(wParam) == LBN_DBLCLK) { applyWindowsAutocomplete(); return 0; }
    if(message==WM_APP+41){
        if(wParam==VK_F9){
            DWORD c=0,e=0;SendMessageW(codeEditor,EM_GETSEL,(WPARAM)&c,(LPARAM)&e);
            size_t line=(size_t)std::max<LRESULT>(0,SendMessageW(codeEditor,EM_LINEFROMCHAR,c,0))+1;
            if(trgStudioBreakpoints.erase(line)==0){trgStudioBreakpoints.insert(line);appendOutput("Breakpoint added at line "+std::to_string(line)+"\r\n");}
            else appendOutput("Breakpoint removed from line "+std::to_string(line)+"\\r\\n");
        }else if(wParam==VK_F5||wParam==VK_F10||wParam==VK_F11){
            if(trgStudioDebugPaused){
                {std::lock_guard<std::mutex> lk(trgStudioDebugMutex);trgStudioDebugStepMode=wParam==VK_F5?0:(wParam==VK_F10?1:(lParam?3:2));trgStudioDebugStepDepth=trgCallStack.size();trgStudioDebugPaused=false;}
                trgStudioDebugCondition.notify_all();
            }else if(wParam==VK_F5)runEditorSource();
        }
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == editor2DButtonId) {
        launchDesktopVisualEditor("2D Editor");
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == editor3DButtonId) {
        launchDesktopVisualEditor("3D Editor");
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == dictionaryButtonId) {
        showDesktopDictionary(window);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == exportButtonId) {
        std::filesystem::path destination = currentSourcePath.empty()
            ? std::filesystem::path(L"program.trg") : currentSourcePath.filename();
        if (saveSourceDialog(destination, window)) {
            if (lower(destination.extension().u8string()) != ".trg")
                destination.replace_extension(".trg");
            const int length = GetWindowTextLengthW(codeEditor);
            std::wstring wideSource(static_cast<std::size_t>(length) + 1, L'\0');
            GetWindowTextW(codeEditor, wideSource.data(), length + 1);
            wideSource.resize(static_cast<std::size_t>(length));
            const std::string source = utf8FromWide(wideSource);
            std::ofstream exported(destination, std::ios::binary | std::ios::trunc);
            if (!exported) appendOutput("ERROR Could not export TRG source.\r\n");
            else {
                exported.write(source.data(), static_cast<std::streamsize>(source.size()));
                if (exported) appendOutput("Exported TRG source: " + destination.u8string() + "\r\n");
                else appendOutput("ERROR Failed while exporting TRG source.\r\n");
            }
        }
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == terminalSendButtonId && terminalInputActive) {
        const int length = GetWindowTextLengthW(terminalInputControl);
        std::wstring answer(static_cast<std::size_t>(length) + 1, L'\0');
        GetWindowTextW(terminalInputControl, answer.data(), length + 1);
        answer.resize(static_cast<std::size_t>(length));
        inputResult = utf8FromWide(answer);
        inputAccepted = true;
        inputFinished = true;
        terminalInputActive = false;
        appendOutput("> " + inputResult + "\r\n");
        SetWindowTextW(terminalInputControl, L"");
        layoutOutputControls(window);
        SetFocus(window);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == buildButtonId) {
        if (!saveSourceFile()) return 0;
        appendOutput("Building standalone Windows EXE with the TRG program embedded...\r\n");
        std::filesystem::path outputPath;
        std::string errorMessage;
        if (!buildStandaloneTrgExecutable(currentSourcePath, outputPath, errorMessage)) {
            appendOutput("ERROR " + errorMessage + "\r\n");
        } else {
            appendOutput("Created " + outputPath.u8string() + " (standalone TRG app).\r\n");
        }
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == previewButtonId) {
        if (desktopVisualEditorActive && previewMode) {
            returnFromDesktopVisualEditor();
            return 0;
        }
        previewMode = !previewMode;
        SetWindowTextW(previewButton, previewMode ? L"Code" : L"Preview");
        layoutOutputControls(window);
        InvalidateRect(window, nullptr, TRUE);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == newButtonId) {
        if (confirmDiscardEditorChanges(window)) {
            currentSourcePath.clear();
            editorDirty = false;
            previewMode = false;
            loadingEditorText = true;
            SetWindowTextW(codeEditor, L"");
            loadingEditorText = false;
            saveDesktopAutosave();
            SetWindowTextW(previewButton, L"Preview");
            clearDesktopOutput();
            projectRoot = std::filesystem::current_path();
    batchWorkingDirectory = projectRoot;
            uiBlocks.clear(); ui3DObjects.clear(); uiSprites.clear(); uiAnimations.clear(); uiLayouts.clear();
            everyTasks.clear(); uiButtons.clear(); uiTexts.clear();
            collisionWatches.clear();
            updateEditorWindowTitle();
            layoutOutputControls(window);
            InvalidateRect(window, nullptr, TRUE);
        }
        return 0;
    }
    if (message == WM_KEYDOWN && previewMode && !terminalInputActive &&
        (wParam == VK_TAB || wParam == VK_RETURN || wParam == VK_SPACE)) {
        const trg::ui::WidgetTree sharedUi = buildSharedUiTree();
        const std::string currentFocus = valueFor("focused_widget", uiVariables);
        if (wParam == VK_TAB) {
            const bool backwards = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            const trg::ui::Widget* next = sharedUi.nextFocusable(currentFocus, backwards);
            if (next) {
                uiVariables["focused_widget"] = next->name;
                uiTypes["focused_widget"] = "word";
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }
        const trg::ui::Widget* focused = sharedUi.find(currentFocus);
        if (focused && focused->type == trg::ui::WidgetType::Button) {
            RECT client = {};
            GetClientRect(window, &client);
            const DesktopLayout layout = desktopLayout(window, client);
            const double canvasWidth = static_cast<double>(std::max<LONG>(1, layout.width));
            const double canvasHeight = static_cast<double>(std::max<LONG>(1, layout.canvasHeight));
            const LONG x = static_cast<LONG>((focused->x + focused->width * 0.5 - viewportX) * canvasWidth / 100.0);
            const LONG y = static_cast<LONG>(layout.headerHeight +
                (100.0 - (focused->y + focused->height * 0.5 - viewportY)) * canvasHeight / 100.0);
            SendMessageW(window, WM_LBUTTONUP, 0, MAKELPARAM(x, y));
            return 0;
        }
    }
    if (message == WM_KEYDOWN && desktop3DEngineActive && previewMode && !terminalInputActive) {
        const double step = (GetKeyState(VK_CONTROL) & 0x8000) ? 0.9 : 0.32;
        switch (wParam) {
            case 'W': case 'A': case 'S': case 'D':
                return 0; // WASD movement is updated continuously by the camera timer.
            case VK_SPACE: desktop3DCameraY += step; break;
            case VK_SHIFT: desktop3DCameraY -= step; break;
            case 'Q': desktop3DCameraY -= step; break;
            case 'E': desktop3DCameraY += step; break;
            case VK_LEFT: desktop3DCameraYaw -= 0.055; break;
            case VK_RIGHT: desktop3DCameraYaw += 0.055; break;
            case VK_UP: desktop3DCameraPitch = std::clamp(desktop3DCameraPitch + 0.045, -1.2, 1.2); break;
            case VK_DOWN: desktop3DCameraPitch = std::clamp(desktop3DCameraPitch - 0.045, -1.2, 1.2); break;
            default: return DefWindowProcW(window, message, wParam, lParam);
        }
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    }
    if (message == WM_TIMER && wParam == 3 && desktop3DEngineActive && previewMode) {
        if (terminalInputActive || GetFocus() != window) return 0;
        const double step = (GetAsyncKeyState(VK_CONTROL) & 0x8000) ? 0.23 : 0.075;
        const double yaw = desktop3DCameraYaw;
        bool moved = false;
        if (GetAsyncKeyState('W') & 0x8000) {
            desktop3DCameraX += std::sin(yaw) * step;
            desktop3DCameraZ += std::cos(yaw) * step;
            moved = true;
        }
        if (GetAsyncKeyState('S') & 0x8000) {
            desktop3DCameraX -= std::sin(yaw) * step;
            desktop3DCameraZ -= std::cos(yaw) * step;
            moved = true;
        }
        if (GetAsyncKeyState('A') & 0x8000) {
            desktop3DCameraX -= std::cos(yaw) * step;
            desktop3DCameraZ += std::sin(yaw) * step;
            moved = true;
        }
        if (GetAsyncKeyState('D') & 0x8000) {
            desktop3DCameraX += std::cos(yaw) * step;
            desktop3DCameraZ -= std::sin(yaw) * step;
            moved = true;
        }
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) { desktop3DCameraY += step; moved = true; }
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000) { desktop3DCameraY -= step; moved = true; }
        if (moved) InvalidateRect(window, nullptr, FALSE);
        return 0;
    }
    if (message == WM_MOUSEWHEEL && desktop3DEngineActive && previewMode) {
        POINT cursor = {};
        GetCursorPos(&cursor);
        ScreenToClient(window, &cursor);
        const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        if (PtInRect(&desktop3DHierarchyRect, cursor)) {
            const LONG rowTop = desktop3DHierarchyRect.top + scaleForDpi(window, 60);
            const LONG rowHeight = scaleForDpi(window, 25);
            const int visibleRows = std::max(1, static_cast<int>(
                (desktop3DHierarchyRect.bottom - rowTop - scaleForDpi(window, 8)) / rowHeight));
            const int maximum = std::max(0, static_cast<int>(ui3DObjects.size()) - visibleRows);
            desktop3DHierarchyScroll = std::clamp(desktop3DHierarchyScroll + (delta > 0 ? -3 : 3),
                0, maximum);
        } else if (PtInRect(&desktop3DViewportRect, cursor)) {
            const double factor = delta > 0 ? 1.12 : 0.89;
            desktop3DZoom = std::clamp(desktop3DZoom * factor, 0.35, 3.5);
        }
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    }
    if (message == WM_RBUTTONDOWN && desktop3DEngineActive && previewMode) {
        const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        desktop3DRightClickMoved = false;
        if (!PtInRect(&desktop3DViewportRect, point)) {
            desktop3DDraggingCamera = false;
            return 0;
        }
        SetFocus(window);
        desktop3DDraggingCamera = true;
        desktop3DMouseDown = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        desktop3DMouseCurrent = desktop3DMouseDown;
        desktop3DDragStartYaw = desktop3DCameraYaw;
        desktop3DDragStartPitch = desktop3DCameraPitch;
        SetCapture(window);
        return 0;
    }
    if (message == WM_MOUSEMOVE && desktop3DEngineActive && desktop3DDraggingCamera &&
        (GetKeyState(VK_RBUTTON) & 0x8000)) {
        const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        desktop3DMouseCurrent = point;
        const LONG dx = point.x - desktop3DMouseDown.x;
        const LONG dy = point.y - desktop3DMouseDown.y;
        if (std::abs(dx) + std::abs(dy) > 4) desktop3DRightClickMoved = true;
        if (desktop3DRightClickMoved) {
            desktop3DCameraYaw = desktop3DDragStartYaw + dx * 0.0065;
            desktop3DCameraPitch = std::clamp(desktop3DDragStartPitch + dy * 0.0065, -1.2, 1.2);
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;
    }
    if (message == WM_RBUTTONUP && desktop3DEngineActive && previewMode) {
        if (GetCapture() == window) ReleaseCapture();
        desktop3DDraggingCamera = false;
        const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        if (!desktop3DRightClickMoved) {
            bool selectedObject = false;
            for (auto hit = desktop3DProjectedHits.rbegin(); hit != desktop3DProjectedHits.rend(); ++hit) {
                if (!PtInRect(&hit->second, point)) continue;
                desktop3DSelectedName = hit->first;
                selectedObject = true;
                break;
            }
            if (!selectedObject && PtInRect(&desktop3DHierarchyRect, point)) {
                const LONG rowTop = desktop3DHierarchyRect.top + scaleForDpi(window, 60);
                const LONG rowHeight = scaleForDpi(window, 25);
                const int row = static_cast<int>((point.y - rowTop) / rowHeight) + desktop3DHierarchyScroll;
                if (row >= 0 && static_cast<std::size_t>(row) < ui3DObjects.size()) {
                    desktop3DSelectedName = ui3DObjects[static_cast<std::size_t>(row)].name;
                    selectedObject = true;
                }
            }
            if (selectedObject) {
                const LONG popupWidth = scaleForDpi(window, 224);
                const LONG popupHeight = scaleForDpi(window, 236);
                LONG minX = desktop3DViewportRect.left + 4;
                LONG maxX = desktop3DViewportRect.right - popupWidth - 4;
                LONG minY = desktop3DViewportRect.top + 4;
                RECT client = {};
                GetClientRect(window, &client);
                const DesktopLayout layout = desktopLayout(window, client);
                LONG maxY = layout.panelTop;
                if (PtInRect(&desktop3DHierarchyRect, point)) {
                    minX = desktop3DHierarchyRect.right + scaleForDpi(window, 6);
                    maxX = std::max<LONG>(minX, client.right - popupWidth - scaleForDpi(window, 10));
                }
                maxY = std::max<LONG>(minY, maxY - popupHeight - scaleForDpi(window, 4));
                const LONG x = std::clamp<LONG>(point.x, minX, maxX);
                const LONG y = std::clamp<LONG>(point.y, minY, maxY);
                desktop3DContextRect = {x, y, x + popupWidth, y + popupHeight};
                desktop3DContextPoint = point;
                desktop3DContextOpen = true;
                syncDesktop3DEditorState();
                InvalidateRect(window, nullptr, FALSE);
            }
        }
        return 0;
    }
    if (message == WM_LBUTTONDOWN && desktop3DEngineActive && previewMode) {
        const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        SetFocus(window);
        const LONG tabTop = scaleForDpi(window, 9);
        const LONG tabBottom = scaleForDpi(window, 43);
        const LONG tabStart = scaleForDpi(window, 250);
        const LONG tabStep = scaleForDpi(window, 94);
        if (point.y >= tabTop && point.y <= tabBottom &&
            point.x >= tabStart && point.x < tabStart + tabStep * 5) {
            const int tab = static_cast<int>((point.x - tabStart) / tabStep);
            desktop3DActiveTab = std::clamp(tab, 0, 4);
            if (desktop3DActiveTab == 2)
                appendOutput("Terrain tools selected. Use Plane in the ribbon or Toolbox to create terrain.\r\n");
            else if (desktop3DActiveTab == 3) {
                desktop3DGridVisible = !desktop3DGridVisible;
                appendOutput(desktop3DGridVisible ? "Viewport grid enabled.\r\n" : "Viewport grid hidden.\r\n");
            } else if (desktop3DActiveTab == 4)
                appendOutput("No desktop plugins are installed yet.\r\n");
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        desktop3DMouseDown = point;
        desktop3DMouseCurrent = point;
        desktop3DAssetCandidate = -1;
        desktop3DAssetDragging = false;

        if (desktop3DContextOpen) {
            if (PtInRect(&desktop3DContextRect, point)) {
                const int row = (point.y - desktop3DContextRect.top - scaleForDpi(window, 43)) /
                    scaleForDpi(window, 29);
                auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                    [](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
                if (selected != ui3DObjects.end() && row >= 0 && row < 6) {
                    if (row == 0) {
                        std::string newName;
                        if (askForInput("Rename object:", newName) && validName(newName)) {
                            const bool used = std::any_of(ui3DObjects.begin(), ui3DObjects.end(),
                                [&](const Ui3DObject& model) { return model.name == newName && model.name != selected->name; });
                            if (!used) {
                                selected->name = newName;
                                desktop3DSelectedName = newName;
                            } else appendOutput("ERROR That object name is already in use.\r\n");
                        }
                    } else if (row == 1) {
                        Ui3DObject copy = *selected;
                        copy.name = desktop3DUniqueName(copy.shape == "sphere" ? "Sphere" :
                            copy.shape == "camera" ? "Camera" : copy.shape == "spawn" ? "Spawn" : "Object");
                        copy.x += 1.0;
                        copy.z += 1.0;
                        ui3DObjects.push_back(copy);
                        desktop3DSelectedName = copy.name;
                    } else if (row == 2) {
                        ui3DObjects.erase(selected);
                        desktop3DSelectedName.clear();
                    } else if (row == 3) {
                        if (selected->texture == "smooth") selected->texture = "grid";
                        else if (selected->texture == "grid") selected->texture = "metal";
                        else if (selected->texture == "metal") selected->texture = "wood";
                        else if (selected->texture == "wood") selected->texture = "stone";
                        else selected->texture = "smooth";
                    } else if (row == 4) {
                        desktop3DCameraX = selected->x;
                        desktop3DCameraY = selected->y + 2.0;
                        desktop3DCameraZ = selected->z - 8.0;
                        desktop3DCameraYaw = 0.0;
                        desktop3DCameraPitch = 0.15;
                    } else if (row == 5) {
                        std::string value;
                        double number = 0;
                        if (askForInput("Set X position:", value) && parseNumber(value, number)) selected->x = number;
                        if (askForInput("Set Y position:", value) && parseNumber(value, number)) selected->y = number;
                        if (askForInput("Set Z position:", value) && parseNumber(value, number)) selected->z = number;
                    }
                }
                desktop3DContextOpen = false;
                syncDesktop3DEditorState();
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }
            desktop3DContextOpen = false;
        }

        for (std::size_t index = 0; index < desktop3DToolRects.size(); ++index) {
            if (!PtInRect(&desktop3DToolRects[index], point)) continue;
            if (index < 4) {
                desktop3DToolMode = static_cast<int>(index);
                desktop3DPlayMode = false;
            } else if (index < 9) {
                const double worldX = desktop3DCameraX + std::sin(desktop3DCameraYaw) * 12.0;
                const double worldZ = desktop3DCameraZ + std::cos(desktop3DCameraYaw) * 12.0;
                createDesktop3DAsset(static_cast<int>(index) - 4, worldX, 0.0, worldZ);
            } else if (index == 9) {
                if (!desktop3DPlayMode) {
                    desktop3DEditCameraX = desktop3DCameraX;
                    desktop3DEditCameraY = desktop3DCameraY;
                    desktop3DEditCameraZ = desktop3DCameraZ;
                    desktop3DEditCameraYaw = desktop3DCameraYaw;
                    desktop3DEditCameraPitch = desktop3DCameraPitch;
                    desktop3DPlayCameraSaved = true;
                    auto spawn = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                        [](const Ui3DObject& object) { return object.visible && object.shape == "spawn"; });
                    if (spawn == ui3DObjects.end())
                        spawn = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                            [](const Ui3DObject& object) { return object.visible; });
                    if (spawn != ui3DObjects.end()) {
                        desktop3DCameraX = spawn->x;
                        desktop3DCameraY = spawn->y + 2.0;
                        desktop3DCameraZ = spawn->z - 7.0;
                        desktop3DCameraYaw = 0.0;
                        desktop3DCameraPitch = 0.12;
                    }
                    desktop3DPlayMode = true;
                    appendOutput("Play test started at the scene spawn. WASD moves, Space rises, Shift descends.\r\n");
                }
            } else if (index == 10) {
                desktop3DPlayMode = false;
                if (desktop3DPlayCameraSaved) {
                    desktop3DCameraX = desktop3DEditCameraX;
                    desktop3DCameraY = desktop3DEditCameraY;
                    desktop3DCameraZ = desktop3DEditCameraZ;
                    desktop3DCameraYaw = desktop3DEditCameraYaw;
                    desktop3DCameraPitch = desktop3DEditCameraPitch;
                    desktop3DPlayCameraSaved = false;
                }
                appendOutput("Play test stopped. Editor camera restored.\r\n");
            } else if (index == 11) runDesktop3DCommand("3d save \"scene.trgscene\"");
            else if (index == 12) runDesktop3DCommand("3d load \"scene.trgscene\"");
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }

        for (std::size_t index = 0; index < desktop3DTextureRects.size(); ++index) {
            if (!PtInRect(&desktop3DTextureRects[index], point)) continue;
            auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                [](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
            if (selected != ui3DObjects.end()) {
                const char* textures[] = {"smooth", "grid", "metal", "wood", "stone"};
                selected->texture = textures[index];
                syncDesktop3DEditorState();
            } else {
                appendOutput("Select a model before applying a material.\r\n");
            }
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }

        for (std::size_t index = 0; index < desktop3DAssetRects.size(); ++index) {
            if (!PtInRect(&desktop3DAssetRects[index], point)) continue;
            desktop3DAssetCandidate = static_cast<int>(index);
            SetCapture(window);
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }

        if (PtInRect(&desktop3DHierarchyRect, point)) {
            const LONG rowTop = desktop3DHierarchyRect.top + scaleForDpi(window, 60);
            const LONG rowHeight = scaleForDpi(window, 25);
            const int row = static_cast<int>((point.y - rowTop) / rowHeight) + desktop3DHierarchyScroll;
            if (row >= 0 && static_cast<std::size_t>(row) < ui3DObjects.size()) {
                desktop3DSelectedName = ui3DObjects[static_cast<std::size_t>(row)].name;
                syncDesktop3DEditorState();
            }
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        if (PtInRect(&desktop3DInspectorRect, point)) {
            auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                [](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
            if (selected == ui3DObjects.end()) return 0;
            const LONG rowTop = desktop3DInspectorRect.top + scaleForDpi(window, 48);
            const LONG rowHeight = scaleForDpi(window, 36);
            const int row = static_cast<int>((point.y - rowTop) / rowHeight);
            std::string value;
            double number = 0.0;
            auto askNumber = [&](const char* prompt, double& target) {
                if (!askForInput(prompt, value)) return;
                if (parseNumber(value, number)) target = number;
                else appendOutput("ERROR Enter a valid number.\r\n");
            };
            auto askVector = [&](const char* title, double& x, double& y, double& z) {
                std::string prompt = std::string(title) + " X:";
                askNumber(prompt.c_str(), x);
                prompt = std::string(title) + " Y:";
                askNumber(prompt.c_str(), y);
                prompt = std::string(title) + " Z:";
                askNumber(prompt.c_str(), z);
            };
            if (row == 0) {
                if (askForInput("Rename object:", value) && validName(value)) {
                    const bool used = std::any_of(ui3DObjects.begin(), ui3DObjects.end(),
                        [&](const Ui3DObject& model) { return model.name == value && model.name != selected->name; });
                    if (!used) { selected->name = value; desktop3DSelectedName = value; }
                    else appendOutput("ERROR That object name is already in use.\r\n");
                }
            } else if (row == 1) askVector("Position", selected->x, selected->y, selected->z);
            else if (row == 2) askVector("Rotation", selected->rotateX, selected->rotateY, selected->rotateZ);
            else if (row == 3) {
                double width = selected->width, height = selected->height, depth = selected->depth;
                askVector("Size", width, height, depth);
                if (width > 0 && height > 0 && depth > 0) {
                    selected->width = width; selected->height = height; selected->depth = depth;
                } else appendOutput("ERROR Object dimensions must be positive.\r\n");
            } else if (row == 4) {
                if (askForInput("Material color (#RRGGBB):", value)) {
                    unsigned red = 0, green = 0, blue = 0;
                    if (parseColor(value, red, green, blue)) selected->color = value;
                    else appendOutput("ERROR Use a valid #RRGGBB color.\r\n");
                }
            } else if (row == 5) {
                if (askForInput("Texture (smooth, grid, metal, wood, stone):", value)) {
                    value = lower(value);
                    if (value == "smooth" || value == "grid" || value == "metal" ||
                        value == "wood" || value == "stone") selected->texture = value;
                    else appendOutput("ERROR Unsupported texture.\r\n");
                }
            } else if (row == 6) selected->visible = !selected->visible;
            syncDesktop3DEditorState();
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        if (PtInRect(&desktop3DAssetShelfRect, point) ||
            PtInRect(&desktop3DToolbarRect, point))
            return 0;

        if (PtInRect(&desktop3DViewportRect, point)) {
            bool hitObject = false;
            for (auto hit = desktop3DProjectedHits.rbegin(); hit != desktop3DProjectedHits.rend(); ++hit) {
                if (!PtInRect(&hit->second, point)) continue;
                desktop3DSelectedName = hit->first;
                auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                    [&](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
                if (selected != ui3DObjects.end() && desktop3DToolMode != 0) {
                    desktop3DDraggingObject = true;
                    desktop3DDragStartX = selected->x;
                    desktop3DDragStartY = selected->y;
                    desktop3DDragStartZ = selected->z;
                    desktop3DDragStartWidth = selected->width;
                    desktop3DDragStartHeight = selected->height;
                    desktop3DDragStartDepth = selected->depth;
                    desktop3DDragStartRotX = selected->rotateX;
                    desktop3DDragStartRotY = selected->rotateY;
                    SetCapture(window);
                }
                hitObject = true;
                break;
            }
            if (!hitObject) desktop3DSelectedName.clear();
            syncDesktop3DEditorState();
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        return 0;
    }
    if (message == WM_MOUSEMOVE && desktop3DEngineActive && previewMode &&
        (GetKeyState(VK_LBUTTON) & 0x8000)) {
        const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        desktop3DMouseCurrent = point;
        if (desktop3DAssetCandidate >= 0) {
            const LONG dx = point.x - desktop3DMouseDown.x;
            const LONG dy = point.y - desktop3DMouseDown.y;
            if (std::abs(dx) + std::abs(dy) > 7) desktop3DAssetDragging = true;
        }
        if (desktop3DDraggingObject) {
            auto selected = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
                [](const Ui3DObject& model) { return model.name == desktop3DSelectedName; });
            if (selected != ui3DObjects.end()) {
                const double scale = std::max(8.0, desktop3DWorldScale);
                const double dx = point.x - desktop3DMouseDown.x;
                const double dy = point.y - desktop3DMouseDown.y;
                if (desktop3DToolMode == 1) {
                    const double horizontal = dx / scale;
                    selected->x = desktop3DDragStartX + horizontal * std::cos(desktop3DCameraYaw);
                    selected->z = desktop3DDragStartZ - horizontal * std::sin(desktop3DCameraYaw);
                    selected->y = desktop3DDragStartY - dy / scale;
                } else if (desktop3DToolMode == 2) {
                    selected->rotateY = desktop3DDragStartRotY + dx * 0.65;
                    selected->rotateX = desktop3DDragStartRotX + dy * 0.65;
                } else if (desktop3DToolMode == 3) {
                    const double factor = std::clamp(std::exp((dx - dy) * 0.004), 0.08, 12.0);
                    selected->width = std::max(0.05, desktop3DDragStartWidth * factor);
                    selected->height = std::max(0.05, desktop3DDragStartHeight * factor);
                    selected->depth = std::max(0.05, desktop3DDragStartDepth * factor);
                }
                syncDesktop3DEditorState();
            }
        }
        InvalidateRect(window, nullptr, FALSE);
    }
    if (message == WM_LBUTTONUP && desktop3DEngineActive && previewMode) {
        if (desktop3DAssetCandidate >= 0) {
            const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            double worldX = desktop3DCameraX + std::sin(desktop3DCameraYaw) * 12.0;
            double worldZ = desktop3DCameraZ + std::cos(desktop3DCameraYaw) * 12.0;
            double worldY = 0.0;
            if (desktop3DAssetDragging && PtInRect(&desktop3DViewportRect, point)) {
                const double scale = std::max(8.0, desktop3DWorldScale);
                const double centerX = (desktop3DViewportRect.left + desktop3DViewportRect.right) * 0.5;
                const double centerY = (desktop3DViewportRect.top + desktop3DViewportRect.bottom) * 0.5;
                const double screenX = (point.x - centerX) / scale;
                const double screenY = (centerY - point.y) / scale;
                worldX += std::cos(desktop3DCameraYaw) * screenX;
                worldZ -= std::sin(desktop3DCameraYaw) * screenX;
                worldY = std::max(-1.0, desktop3DCameraY + screenY);
            }
            if (!desktop3DAssetDragging || PtInRect(&desktop3DViewportRect, point))
                createDesktop3DAsset(desktop3DAssetCandidate, worldX, worldY, worldZ);
            desktop3DAssetCandidate = -1;
            desktop3DAssetDragging = false;
            desktop3DDraggingObject = false;
            if (GetCapture() == window) ReleaseCapture();
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        if (desktop3DDraggingObject) {
            desktop3DDraggingObject = false;
            if (GetCapture() == window) ReleaseCapture();
            syncDesktop3DEditorState();
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        desktop3DAssetCandidate = -1;
        desktop3DAssetDragging = false;
    }
    if (message == WM_MOUSEMOVE || message == WM_LBUTTONDOWN || message == WM_LBUTTONUP) {
        RECT client = {};
        GetClientRect(window, &client);
        const DesktopLayout layout = desktopLayout(window, client);
        const double canvasWidth = static_cast<double>(std::max<LONG>(1, layout.width));
        const double canvasHeight = static_cast<double>(std::max<LONG>(1, layout.canvasHeight));
        const double mouseX = static_cast<double>(static_cast<short>(LOWORD(lParam)));
        const double mouseY = static_cast<double>(static_cast<short>(HIWORD(lParam)));
        const double previousPointerX = std::atof(valueFor("pointer_x", uiVariables).c_str());
        const double previousPointerY = std::atof(valueFor("pointer_y", uiVariables).c_str());
        const double nextPointerX = mouseX * 100.0 / canvasWidth + viewportX;
        const double nextPointerY = 100.0 - (mouseY - layout.headerHeight) * 100.0 / canvasHeight + viewportY;
        uiVariables["pointer_delta_x"] = nextPointerX - previousPointerX;
        uiVariables["pointer_delta_y"] = nextPointerY - previousPointerY;
        uiVariables["pointer_moved"] = (message == WM_MOUSEMOVE && (nextPointerX != previousPointerX || nextPointerY != previousPointerY)) ? "press" : "released";
        uiVariables["pointer_x"] = nextPointerX;
        uiVariables["pointer_y"] = nextPointerY;
        uiVariables["mouse_left"] = (GetKeyState(VK_LBUTTON) & 0x8000) ? "press" : "released";
        uiVariables["mouse_right"] = (GetKeyState(VK_RBUTTON) & 0x8000) ? "press" : "released";
        uiVariables["mouse_middle"] = (GetKeyState(VK_MBUTTON) & 0x8000) ? "press" : "released";
        uiVariables["pointer_down"] = (message == WM_LBUTTONDOWN ||
            (message == WM_MOUSEMOVE && (GetKeyState(VK_LBUTTON) & 0x8000))) ? "press" : "released";
        uiTypes["pointer_x"] = "num";
        uiTypes["pointer_y"] = "num";
        uiTypes["pointer_down"] = "word";
        if (message == WM_LBUTTONDOWN) SetCapture(window);
        if (message == WM_LBUTTONUP && GetCapture() == window) ReleaseCapture();
    }
    if (message == WM_LBUTTONUP && (!uiButtons.empty() || !uiTexts.empty())) {
        RECT client = {};
        GetClientRect(window, &client);
        const DesktopLayout layout = desktopLayout(window, client);
        const double canvasWidth = static_cast<double>(std::max<LONG>(1, layout.width));
        const double canvasHeight = static_cast<double>(layout.canvasHeight);
        const double mouseX = static_cast<double>(static_cast<short>(LOWORD(lParam)));
        const double mouseY = static_cast<double>(static_cast<short>(HIWORD(lParam)));
        const double logicalX = mouseX * 100.0 / canvasWidth + viewportX;
        const double logicalY = 100.0 - (mouseY - layout.headerHeight) * 100.0 / canvasHeight + viewportY;
        const trg::ui::WidgetTree sharedUi = buildSharedUiTree();
        const trg::ui::Widget* hit = sharedUi.hitTest(logicalX, logicalY);
        if (hit && hit->type == trg::ui::WidgetType::TextField) {
            auto input = std::find_if(uiTexts.begin(), uiTexts.end(),
                [&](const UiText& item) { return item.name == hit->name && item.isInput; });
            if (input != uiTexts.end()) {
                std::string answer;
                if (askForInput(input->label.empty() ? input->placeholder : input->label, answer)) {
                    const std::string previous = input->value;
                    input->value = answer;
                    uiVariables[input->name] = answer;
                    uiTypes[input->name] = "word";
                    uiVariables[input->name + "_value"] = answer;
                    uiTypes[input->name + "_value"] = "word";
                    dispatchSharedUiEvent(input->name, trg::ui::EventType::Change, answer);
                }
                InvalidateRect(window, nullptr, TRUE);
                return 0;
            }
        }
        if (hit && hit->type == trg::ui::WidgetType::Button) {
            auto button = std::find_if(uiButtons.begin(), uiButtons.end(),
                [&](const UiButton& item) { return item.name == hit->name; });
            if (button != uiButtons.end()) {
                uiVariables["focused_widget"] = button->name;
                uiTypes["focused_widget"] = "word";
                dispatchSharedUiEvent(button->name, trg::ui::EventType::Click);
                clearDesktopOutput();
                conditionIsTrue("false", uiVariables);
                Flow flow;
                executeBlock(button->body, 0, button->body.size(), uiVariables, uiTypes,
                             uiDefaults, flow, button->manualMode, true, button->blockIndex.get());
                if (desktop3DEngineActive) {
                    if (button->name == "reset_view") {
                        desktop3DCameraX = 0.0;
                        desktop3DCameraY = 0.0;
                        desktop3DCameraZ = -12.0;
                        desktop3DCameraYaw = 0.0;
                        desktop3DCameraPitch = 0.18;
                        desktop3DZoom = 1.0;
                    }
                    desktop3DSelectedName = static_cast<std::string>(uiVariables["selectedName"]);
                    syncDesktop3DEditorState();
                }
                refreshCollisionWatches(uiVariables, uiTypes);
                if (flow.stopped) everyTasks.clear();
                if (!uiAnimations.empty() || !everyTasks.empty()) SetTimer(window, 1, 16, nullptr);
                InvalidateRect(window, nullptr, TRUE);
                return 0;
            }
        }
    }
    if (message == WM_TIMER && wParam == 2) {
        KillTimer(window, 2);
        saveDesktopAutosave();
        return 0;
    }
    if (message == WM_TIMER) {
        const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count();
        const auto now = std::chrono::steady_clock::now();
        bool taskExecuted = false;
        for (std::size_t index = 0; index < everyTasks.size();) {
            if (now < everyTasks[index].nextRun) { ++index; continue; }
            const EveryTask task = everyTasks[index];
            everyTasks[index].nextRun = now + task.interval;
            refreshCollisionWatches(uiVariables, uiTypes);
            Flow taskFlow;
            executeBlock(task.body, 0, task.body.size(), uiVariables, uiTypes,
                         uiDefaults, taskFlow, task.manualMode, task.uiMode, task.blockIndex.get());
            taskExecuted = true;
            if (taskFlow.stopped) { everyTasks.clear(); break; }
            if (taskFlow.broke) everyTasks.erase(everyTasks.begin() + static_cast<std::ptrdiff_t>(index));
            else ++index;
        }
        const bool animationsFinished = std::all_of(uiAnimations.begin(), uiAnimations.end(),
            [&](const UiAnimation& animation) { return elapsed >= animation.startTime + animation.duration; });
        if (!animationsFinished || taskExecuted) InvalidateRect(window, nullptr, FALSE);
        if (animationsFinished && everyTasks.empty()) KillTimer(window, 1);
        return 0;
    }
    if (message == WM_PAINT) {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        RECT client;
        GetClientRect(window, &client);
        if (standaloneTerminalMode) {
            HBRUSH terminalBackground = CreateSolidBrush(RGB(12, 9, 20));
            FillRect(dc, &client, terminalBackground);
            DeleteObject(terminalBackground);
            RECT terminalHeader = {0, 0, client.right, scaleForDpi(window, 66)};
            HBRUSH terminalHeaderBrush = CreateSolidBrush(RGB(35, 22, 58));
            FillRect(dc, &terminalHeader, terminalHeaderBrush);
            DeleteObject(terminalHeaderBrush);
            RECT accent = {0, 0, client.right, scaleForDpi(window, 4)};
            HBRUSH accentBrush = CreateSolidBrush(RGB(169, 125, 255));
            FillRect(dc, &accent, accentBrush);
            DeleteObject(accentBrush);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            HFONT terminalTitleFont = CreateFontW(-scaleForDpi(window, 21), 0, 0, 0,
                FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS,
                L"Segoe UI");
            HGDIOBJ oldTerminalFont = SelectObject(dc, terminalTitleFont);
            RECT titleRect = {scaleForDpi(window, 18), scaleForDpi(window, 10),
                client.right - scaleForDpi(window, 18), scaleForDpi(window, 42)};
            DrawTextW(dc, L"TRG TERMINAL", -1, &titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dc, oldTerminalFont);
            DeleteObject(terminalTitleFont);
            SetTextColor(dc, RGB(198, 169, 242));
            HFONT subtitleFont = CreateFontW(-scaleForDpi(window, 10), 0, 0, 0,
                FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS,
                L"Segoe UI");
            HGDIOBJ oldSubtitleFont = SelectObject(dc, subtitleFont);
            RECT subtitleRect = {scaleForDpi(window, 20), scaleForDpi(window, 39),
                client.right - scaleForDpi(window, 18), scaleForDpi(window, 60)};
            DrawTextW(dc, L"LOCAL PROGRAM OUTPUT", -1, &subtitleRect,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dc, oldSubtitleFont);
            DeleteObject(subtitleFont);
            EndPaint(window, &paint);
            return 0;
        }
        if (previewMode && !desktop3DEngineActive) {
            const trg::ui::WidgetTree layoutSnapshot = buildSharedUiTree();
            (void)layoutSnapshot;
        }
        HBRUSH background = CreateSolidBrush(RGB(17, 12, 27));
        FillRect(dc, &client, background);
        DeleteObject(background);
        const DesktopLayout layout = desktopLayout(window, client);
        if (desktop3DEngineActive && previewMode) updateDesktop3DLayout(window, layout);
        RECT header = {0, 0, layout.width, layout.headerHeight};
        HBRUSH headerBrush = CreateSolidBrush(RGB(24, 17, 38));
        FillRect(dc, &header, headerBrush);
        DeleteObject(headerBrush);
        if (layout.headerHeight > 0) {
            RECT accentBar = {0, 0, layout.width, scaleForDpi(window, 4)};
            HBRUSH accentBrush = CreateSolidBrush(RGB(155, 105, 255));
            FillRect(dc, &accentBar, accentBrush);
            DeleteObject(accentBrush);
        }
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        HFONT titleFont = CreateFontW(-scaleForDpi(window, desktop3DEngineActive && previewMode ? 23 : 32), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        HGDIOBJ previousFont = SelectObject(dc, titleFont);
        RECT title = {
            scaleForDpi(window, 24), scaleForDpi(window, 7),
            scaleForDpi(window, 230), layout.headerHeight - scaleForDpi(window, 28)
        };
        DrawTextW(dc, desktop3DEngineActive && previewMode ? L"TRG ENGINE" : L"TRG",
            -1, &title, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dc, previousFont);
        DeleteObject(titleFont);
        if (desktop3DEngineActive && previewMode) {
            const wchar_t* tabs[] = {L"HOME", L"MODEL", L"TERRAIN", L"VIEW", L"PLUGINS"};
            LONG tabX = scaleForDpi(window, 250);
            for (int index = 0; index < 5; ++index) {
                RECT tab = {tabX, scaleForDpi(window, 9),
                    tabX + scaleForDpi(window, index == 0 ? 82 : 88),
                    scaleForDpi(window, 43)};
                if (index == desktop3DActiveTab) {
                    HBRUSH activeTab = CreateSolidBrush(RGB(75, 39, 121));
                    HPEN activePen = CreatePen(PS_SOLID, 1, RGB(142, 83, 224));
                    HGDIOBJ oldB = SelectObject(dc, activeTab);
                    HGDIOBJ oldP = SelectObject(dc, activePen);
                    RoundRect(dc, tab.left, tab.top, tab.right, tab.bottom,
                        scaleForDpi(window, 6), scaleForDpi(window, 6));
                    SelectObject(dc, oldB); SelectObject(dc, oldP);
                    DeleteObject(activeTab); DeleteObject(activePen);
                }
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, index == 0 ? RGB(255, 247, 255) : RGB(190, 166, 222));
                HFONT tabFont = CreateFontW(-scaleForDpi(window, 11), 0, 0, 0,
                    FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                    CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
                HGDIOBJ oldTabFont = SelectObject(dc, tabFont);
                DrawTextW(dc, tabs[index], -1, &tab, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                SelectObject(dc, oldTabFont);
                DeleteObject(tabFont);
                tabX += scaleForDpi(window, 94);
            }
            RECT subtitle = {scaleForDpi(window, 24), scaleForDpi(window, 47),
                scaleForDpi(window, 500), scaleForDpi(window, 72)};
            SetTextColor(dc, RGB(132, 111, 163));
            HFONT subtitleFont = CreateFontW(-scaleForDpi(window, 9), 0, 0, 0,
                FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            HGDIOBJ oldSubtitleFont = SelectObject(dc, subtitleFont);
            DrawTextW(dc, L"DESKTOP 3D STUDIO  /  PROJECT WORKSPACE", -1, &subtitle,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dc, oldSubtitleFont);
            DeleteObject(subtitleFont);
        }
        const LONG panelTop = layout.panelTop;
        RECT canvas = {0, layout.headerHeight, layout.width, panelTop};
        HBRUSH canvasBrush = CreateSolidBrush(RGB(15, 10, 25));
        FillRect(dc, &canvas, canvasBrush);
        DeleteObject(canvasBrush);
        HFONT bodyFont = CreateFontW(-scaleForDpi(window, 13), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        HGDIOBJ previousBodyFont = bodyFont ? SelectObject(dc, bodyFont) : nullptr;
        const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count();
       
        for (auto it = particles.begin(); it != particles.end();) {
            it->x += it->vx;
            it->y += it->vy;
            it->life -= 0.016;
            if (it->life <= 0) it = particles.erase(it);
            else ++it;
        }
        std::vector<const UiBlock*> ordered;
        for (const UiBlock& block : uiBlocks) ordered.push_back(&block);
        std::stable_sort(ordered.begin(), ordered.end(), [](const UiBlock* a, const UiBlock* b) { return a->z < b->z; });
        const double canvasWidth = static_cast<double>(std::max<LONG>(1, layout.width));
        const double canvasHeight = static_cast<double>(layout.canvasHeight);
        for (const UiBlock* block : ordered) {
            if (!block->visible || !uiGroupIsVisible(block->group)) continue;
            unsigned red = 0, green = 0, blue = 0;
            if (!parseColor(block->color, red, green, blue)) continue;
            const auto position = animatedPosition(*block, elapsed);
            
            double visualWidth = block->width * block->visualScaleX;
            double visualHeight = block->height * block->visualScaleY;
            double bx = position.first - viewportX - (visualWidth - block->width) * 0.5;
            double by = position.second - viewportY - (visualHeight - block->height) * 0.5;
            RECT area = {
                static_cast<LONG>(bx * canvasWidth / 100.0),
                static_cast<LONG>(layout.headerHeight + (100.0 - by - visualHeight) * canvasHeight / 100.0),
                static_cast<LONG>((bx + visualWidth) * canvasWidth / 100.0),
                static_cast<LONG>(layout.headerHeight + (100.0 - by) * canvasHeight / 100.0)
            };
            if (block->glowIntensity > 0 && !block->glowColor.empty()) {
                unsigned gr = 0, gg = 0, gb = 0;
                if (parseColor(block->glowColor, gr, gg, gb)) {
                    int glowPad = static_cast<int>(block->glowIntensity * 12.0);
                    RECT glowArea = { area.left - glowPad, area.top - glowPad, area.right + glowPad, area.bottom + glowPad };
                    HBRUSH glowBrush = CreateSolidBrush(RGB(gr, gg, gb));
                    HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(gr, gg, gb));
                    HGDIOBJ oldPen2 = SelectObject(dc, glowPen);
                    HGDIOBJ oldBrush2 = SelectObject(dc, glowBrush);
                    if (block->shape == "circle") {
                        const LONG diameter = std::min(glowArea.right - glowArea.left,
                                                        glowArea.bottom - glowArea.top);
                        const LONG cx = (glowArea.left + glowArea.right) / 2;
                        const LONG cy = (glowArea.top + glowArea.bottom) / 2;
                        Ellipse(dc, cx - diameter / 2, cy - diameter / 2,
                            cx + diameter / 2, cy + diameter / 2);
                    } else if (block->shape == "square" || block->shape == "rect") {
                        RoundRect(dc, glowArea.left, glowArea.top, glowArea.right, glowArea.bottom, glowPad * 2, glowPad * 2);
                    } else {
                        Rectangle(dc, glowArea.left, glowArea.top, glowArea.right, glowArea.bottom);
                    }
                    SelectObject(dc, oldBrush2); SelectObject(dc, oldPen2);
                    DeleteObject(glowPen); DeleteObject(glowBrush);
                }
            }
            HBRUSH brush = CreateSolidBrush(RGB(red, green, blue));
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(red, green, blue));
            HGDIOBJ oldPen = SelectObject(dc, pen);
            HGDIOBJ oldBrush = SelectObject(dc, brush);
            const int centerX = (area.left + area.right) / 2;
            const int centerY = (area.top + area.bottom) / 2;
            const int radius = std::max(1, static_cast<int>(std::min(block->width, block->height) * std::min(canvasWidth, canvasHeight) / 200.0));
            if (block->shape == "curve") {
                SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
                HPEN curvePen = CreatePen(PS_SOLID, std::max(1, static_cast<int>(block->lineWidth * std::min(canvasWidth, canvasHeight) / 100.0)), RGB(red, green, blue));
                HGDIOBJ oldCurvePen = SelectObject(dc, curvePen);
                const double sx = (block->curveStartX - viewportX) * canvasWidth / 100.0;
                const double sy = layout.headerHeight + (100.0 - (block->curveStartY - viewportY)) * canvasHeight / 100.0;
                const double ex = (block->curveEndX - viewportX) * canvasWidth / 100.0;
                const double ey = layout.headerHeight + (100.0 - (block->curveEndY - viewportY)) * canvasHeight / 100.0;
                POINT points[33];
                for (int k = 0; k <= 32; ++k) {
                    const double t=k/32.0,u=1.0-t;
                    points[k].x=static_cast<LONG>(u*u*sx+2*u*t*((sx+ex)/2.0)+t*t*ex);
                    points[k].y=static_cast<LONG>(u*u*sy+2*u*t*((sy+ey)/2.0-block->curveBend*canvasHeight/100.0)+t*t*ey);
                }
                Polyline(dc,points,33);
                SelectObject(dc,oldCurvePen); DeleteObject(curvePen);
            } else if (block->shape == "circle") {
                const LONG diameter = std::min(area.right - area.left, area.bottom - area.top);
                const LONG circleX = (area.left + area.right) / 2;
                const LONG circleY = (area.top + area.bottom) / 2;
                Ellipse(dc, circleX - diameter / 2, circleY - diameter / 2,
                    circleX + diameter / 2, circleY + diameter / 2);
            } else if (block->shape == "triangle") {
                POINT tri[3] = { {centerX, area.top}, {area.left, area.bottom}, {area.right, area.bottom} };
                Polygon(dc, tri, 3);
            } else if (block->shape == "pentagon") {
                POINT pent[5];
                for (int k = 0; k < 5; ++k) {
                    double angle = -90.0 + k * 72.0;
                    double rad = angle * 3.14159265358979 / 180.0;
                    pent[k].x = centerX + static_cast<LONG>(radius * cos(rad));
                    pent[k].y = centerY + static_cast<LONG>(radius * sin(rad));
                }
                Polygon(dc, pent, 5);
            } else if (block->shape == "hexagon") {
                POINT hex[6];
                for (int k = 0; k < 6; ++k) {
                    double angle = -90.0 + k * 60.0;
                    double rad = angle * 3.14159265358979 / 180.0;
                    hex[k].x = centerX + static_cast<LONG>(radius * cos(rad));
                    hex[k].y = centerY + static_cast<LONG>(radius * sin(rad));
                }
                Polygon(dc, hex, 6);
            } else if (block->shape == "star") {
                POINT star[10];
                for (int k = 0; k < 10; ++k) {
                    double angle = -90.0 + k * 36.0;
                    double rad = angle * 3.14159265358979 / 180.0;
                    double r = (k % 2 == 0) ? radius : radius * 0.4;
                    star[k].x = centerX + static_cast<LONG>(r * cos(rad));
                    star[k].y = centerY + static_cast<LONG>(r * sin(rad));
                }
                Polygon(dc, star, 10);
            } else {
                if (block->cornerRadius > 0) {
                    const int rad = std::max(1, static_cast<int>(block->cornerRadius * std::min(canvasWidth, canvasHeight) / 100.0));
                    RoundRect(dc, area.left, area.top, area.right, area.bottom, rad * 2, rad * 2);
                } else {
                    Rectangle(dc, area.left, area.top, area.right, area.bottom);
                }
            }
            SelectObject(dc, oldBrush); SelectObject(dc, oldPen);
            DeleteObject(pen); DeleteObject(brush);
            
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            if (block->shape != "curve") {
                const std::string& visibleLabel = block->label.empty() ? block->name : block->label;
                const std::wstring label = wideFromUtf8(visibleLabel);
                DrawTextW(dc, label.c_str(), -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
        }
        
        if (gdiplusToken != 0) {
            Gdiplus::Graphics graphics(dc);
            for (const Particle& p : particles) {
                unsigned pr = 0, pg = 0, pb = 0;
                if (!parseColor(p.color, pr, pg, pb)) continue;
                Gdiplus::Color gcolor(static_cast<BYTE>(255 * (p.life / p.maxLife)), pr, pg, pb);
                Gdiplus::SolidBrush brush(gcolor);
                double px = p.x - viewportX;
                double py = p.y - viewportY;
                Gdiplus::RectF rect(
                    static_cast<Gdiplus::REAL>(px * canvasWidth / 100.0),
                    static_cast<Gdiplus::REAL>(layout.headerHeight + (100.0 - py - p.size) * canvasHeight / 100.0),
                    static_cast<Gdiplus::REAL>(p.size * canvasWidth / 100.0),
                    static_cast<Gdiplus::REAL>(p.size * canvasHeight / 100.0));
                graphics.FillEllipse(&brush, rect);
            }
        }
        if (gdiplusToken != 0) {
            Gdiplus::Graphics graphics(dc);
            graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
            std::vector<const UiSprite*> orderedSprites;
            for (const UiSprite& sprite : uiSprites) orderedSprites.push_back(&sprite);
            std::stable_sort(orderedSprites.begin(), orderedSprites.end(),
                [](const UiSprite* a, const UiSprite* b) { return a->z < b->z; });
            for (const UiSprite* spritePointer : orderedSprites) {
                const UiSprite& sprite = *spritePointer;
                if (!sprite.visible || !uiGroupIsVisible(sprite.group) ||
                    sprite.path.rfind("https://", 0) == 0) continue;
                auto& image = desktopSpriteCache[sprite.path];
                if (!image) {
                    const std::wstring path = std::filesystem::u8path(sprite.path).wstring();
                    image = std::make_unique<Gdiplus::Image>(path.c_str());
                }
                if (image->GetLastStatus() != Gdiplus::Ok) continue;
                const double naturalWidth = std::max<UINT>(1, image->GetWidth());
                const double naturalHeight = std::max<UINT>(1, image->GetHeight());
                const double aspect = naturalWidth / naturalHeight;
                double drawWidth = sprite.widthAuto ? naturalWidth : sprite.width * canvasWidth / 100.0;
                double drawHeight = sprite.heightAuto ? naturalHeight : sprite.height * canvasHeight / 100.0;
                if (sprite.widthAuto && !sprite.heightAuto) {
                    drawWidth = drawHeight * aspect;
                } else if (!sprite.widthAuto && sprite.heightAuto) {
                    drawHeight = drawWidth / aspect;
                } else if (sprite.widthAuto && sprite.heightAuto) {
                    const double fit = std::min({1.0,
                        static_cast<double>(canvasWidth) / naturalWidth,
                        static_cast<double>(canvasHeight) / naturalHeight});
                    drawWidth *= fit;
                    drawHeight *= fit;
                }
                if (drawWidth <= 0 || drawHeight <= 0) continue;
                double spriteX = sprite.x, spriteY = sprite.y;
                applyUiAnimationPosition(sprite.name, spriteX, spriteY);
                const Gdiplus::RectF destination(
                    static_cast<Gdiplus::REAL>(spriteX * canvasWidth / 100.0),
                    static_cast<Gdiplus::REAL>(layout.headerHeight +
                        (100.0 - spriteY - drawHeight * 100.0 / canvasHeight) * canvasHeight / 100.0),
                    static_cast<Gdiplus::REAL>(drawWidth),
                    static_cast<Gdiplus::REAL>(drawHeight));
                graphics.DrawImage(image.get(), destination);
            }
        }
        const int sceneClipSave = SaveDC(dc);
        if (gdiplusToken != 0) {
            Gdiplus::Graphics graphics(dc);
            graphics.SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);
            for (UiPixelBuffer& pixelBuffer : uiPixelBuffers) {
                if (!pixelBuffer.visible || !uiGroupIsVisible(pixelBuffer.group) ||
                    pixelBuffer.width <= 0 || pixelBuffer.height <= 0 ||
                    pixelBuffer.pixels.size() != static_cast<std::size_t>(pixelBuffer.width) *
                                                   static_cast<std::size_t>(pixelBuffer.height)) continue;
                Gdiplus::Bitmap bitmap(pixelBuffer.width, pixelBuffer.height,
                    pixelBuffer.width * static_cast<INT>(sizeof(std::uint32_t)),
                    PixelFormat32bppARGB,
                    reinterpret_cast<BYTE*>(pixelBuffer.pixels.data()));
                if (bitmap.GetLastStatus() != Gdiplus::Ok) continue;
                const Gdiplus::RectF destination(
                    static_cast<Gdiplus::REAL>(pixelBuffer.x * canvasWidth / 100.0),
                    static_cast<Gdiplus::REAL>(layout.headerHeight +
                        (100.0 - pixelBuffer.y - pixelBuffer.displayHeight) * canvasHeight / 100.0),
                    static_cast<Gdiplus::REAL>(pixelBuffer.displayWidth * canvasWidth / 100.0),
                    static_cast<Gdiplus::REAL>(pixelBuffer.displayHeight * canvasHeight / 100.0));
                graphics.DrawImage(&bitmap, destination, 0, 0, pixelBuffer.width,
                    pixelBuffer.height, Gdiplus::UnitPixel);
            }
        }

        const LONG viewportLeft = desktop3DEngineActive && previewMode
            ? desktop3DViewportRect.left : static_cast<LONG>(canvasWidth * 0.19);
        const LONG viewportRight = desktop3DEngineActive && previewMode
            ? desktop3DViewportRect.right : static_cast<LONG>(canvasWidth * 0.80);
        const LONG viewportTop = desktop3DEngineActive && previewMode
            ? desktop3DViewportRect.top : layout.headerHeight + static_cast<LONG>(canvasHeight * 0.13);
        const LONG viewportBottom = desktop3DEngineActive && previewMode
            ? desktop3DViewportRect.bottom : layout.headerHeight + static_cast<LONG>(canvasHeight * 0.78);
        if (desktop3DEngineActive && previewMode) {
            desktop3DProjectedHits.clear();
            IntersectClipRect(dc, viewportLeft, viewportTop, viewportRight, viewportBottom);
            drawDesktop3DGrid(dc);
        }
        const std::array<std::array<int, 4>, 6> modelFaces = {{
            {{0, 1, 2, 3}}, {{4, 5, 6, 7}}, {{0, 3, 7, 4}},
            {{1, 2, 6, 5}}, {{0, 1, 5, 4}}, {{3, 2, 6, 7}}
        }};
        const std::array<double, 6> faceLight = {{0.58, 1.0, 0.68, 0.78, 0.52, 0.90}};
        std::vector<const Ui3DObject*> renderOrder;
        renderOrder.reserve(ui3DObjects.size());
        for (const Ui3DObject& object : ui3DObjects)
            if (object.visible && uiGroupIsVisible(object.group)) renderOrder.push_back(&object);
        auto objectDepth = [&](const Ui3DObject* object) {
            const double dx = object->x - desktop3DCameraX;
            const double dy = object->y - desktop3DCameraY;
            const double dz = object->z - desktop3DCameraZ;
            const double forward = dx * std::sin(desktop3DCameraYaw) + dz * std::cos(desktop3DCameraYaw);
            return forward * std::cos(desktop3DCameraPitch) + dy * std::sin(desktop3DCameraPitch);
        };
        std::stable_sort(renderOrder.begin(), renderOrder.end(), [&](const Ui3DObject* a, const Ui3DObject* b) {
            return objectDepth(a) > objectDepth(b);
        });
        for (const Ui3DObject* modelPointer : renderOrder) {
            const Ui3DObject& model = *modelPointer;
            unsigned red = 0, green = 0, blue = 0;
            if (!parseColor(model.color, red, green, blue)) continue;
            const double rx = model.rotateX * 3.141592653589793 / 180.0;
            const double ry = model.rotateY * 3.141592653589793 / 180.0;
            const double rz = model.rotateZ * 3.141592653589793 / 180.0;
            const double cosineX = std::cos(rx), sineX = std::sin(rx);
            const double cosineY = std::cos(ry), sineY = std::sin(ry);
            const double cosineZ = std::cos(rz), sineZ = std::sin(rz);
            const double halfW = model.width * 0.5, halfH = model.height * 0.5, halfD = model.depth * 0.5;
            const std::array<std::array<double, 3>, 8> local = {{
                {{-halfW,-halfH,-halfD}}, {{halfW,-halfH,-halfD}},
                {{halfW,halfH,-halfD}}, {{-halfW,halfH,-halfD}},
                {{-halfW,-halfH,halfD}}, {{halfW,-halfH,halfD}},
                {{halfW,halfH,halfD}}, {{-halfW,halfH,halfD}}
            }};
            std::array<std::array<double, 3>, 8> rotated{};
            std::array<POINT, 8> projected{};
            const double viewWidth = std::max<LONG>(1, viewportRight - viewportLeft);
            const double viewHeight = std::max<LONG>(1, viewportBottom - viewportTop);
            const double modelScale = std::min(viewWidth, viewHeight) * 0.19 * desktop3DZoom;
            desktop3DWorldScale = modelScale;
            const double centerX = (viewportLeft + viewportRight) * 0.5;
            const double centerY = (viewportTop + viewportBottom) * 0.5;
            for (std::size_t vertex = 0; vertex < local.size(); ++vertex) {
                const double x1 = local[vertex][0];
                const double y1 = local[vertex][1] * cosineX - local[vertex][2] * sineX;
                const double z1 = local[vertex][1] * sineX + local[vertex][2] * cosineX;
                const double x2 = x1 * cosineY + z1 * sineY;
                const double y2 = y1;
                const double z2 = -x1 * sineY + z1 * cosineY;
                const double x3 = x2 * cosineZ - y2 * sineZ + model.x;
                const double y3 = x2 * sineZ + y2 * cosineZ + model.y;
                const double z3 = z2 + model.z;
                rotated[vertex] = {{x3, y3, z3}};
                const double dx = x3 - desktop3DCameraX;
                const double dy = y3 - desktop3DCameraY;
                const double dz = z3 - desktop3DCameraZ;
                const double cosYaw = std::cos(desktop3DCameraYaw);
                const double sinYaw = std::sin(desktop3DCameraYaw);
                const double viewX = dx * cosYaw - dz * sinYaw;
                const double forwardZ = dx * sinYaw + dz * cosYaw;
                const double cosPitch = std::cos(desktop3DCameraPitch);
                const double sinPitch = std::sin(desktop3DCameraPitch);
                const double viewY = dy * cosPitch - forwardZ * sinPitch;
                const double depth = forwardZ * cosPitch + dy * sinPitch;
                const double perspective = depth > 0.25 ? 12.0 / depth : 0.0;
                projected[vertex].x = static_cast<LONG>(centerX + viewX * modelScale * perspective);
                projected[vertex].y = static_cast<LONG>(centerY - viewY * modelScale * perspective);
            }
            LONG minX = projected[0].x, maxX = projected[0].x;
            LONG minY = projected[0].y, maxY = projected[0].y;
            for (const POINT& point : projected) {
                minX = std::min(minX, point.x); maxX = std::max(maxX, point.x);
                minY = std::min(minY, point.y); maxY = std::max(maxY, point.y);
            }
            RECT objectHit = {minX - 8, minY - 8, maxX + 8, maxY + 8};
            RECT clippedHit = {};
            if (IntersectRect(&clippedHit, &objectHit, &desktop3DViewportRect))
                desktop3DProjectedHits.emplace_back(model.name, clippedHit);
            const LONG shapeCenterX = (minX + maxX) / 2;
            const LONG shapeCenterY = (minY + maxY) / 2;
            if (model.shape == "sphere" || model.shape == "spawn") {
                const LONG diameter = std::max<LONG>(10, std::min(maxX - minX, maxY - minY));
                RECT sphereArea = {shapeCenterX - diameter / 2, shapeCenterY - diameter / 2,
                    shapeCenterX + diameter / 2, shapeCenterY + diameter / 2};
                HBRUSH sphereBrush = CreateSolidBrush(RGB(red, green, blue));
                HPEN spherePen = CreatePen(PS_SOLID, 2, RGB(47, 34, 70));
                HGDIOBJ oldBrush = SelectObject(dc, sphereBrush), oldPen = SelectObject(dc, spherePen);
                if (model.shape == "spawn") {
                    SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
                    Ellipse(dc, sphereArea.left - 5, sphereArea.top - 5,
                        sphereArea.right + 5, sphereArea.bottom + 5);
                    MoveToEx(dc, shapeCenterX, sphereArea.top - 12, nullptr);
                    LineTo(dc, shapeCenterX, sphereArea.bottom + 12);
                    SelectObject(dc, sphereBrush);
                    Ellipse(dc, sphereArea.left, sphereArea.top, sphereArea.right, sphereArea.bottom);
                } else {
                    Ellipse(dc, sphereArea.left, sphereArea.top, sphereArea.right, sphereArea.bottom);
                    HPEN detailPen = CreatePen(PS_SOLID, 1, RGB(220, 206, 255));
                    HGDIOBJ previousDetailPen = SelectObject(dc, detailPen);
                    Arc(dc, sphereArea.left + diameter / 5, sphereArea.top + diameter / 5,
                        sphereArea.right - diameter / 5, sphereArea.bottom - diameter / 5,
                        sphereArea.left, shapeCenterY, sphereArea.right, shapeCenterY);
                    if (model.texture != "smooth") {
                        int sphereHatch = model.texture == "grid" ? HS_CROSS :
                            model.texture == "wood" ? HS_FDIAGONAL :
                            model.texture == "stone" ? HS_BDIAGONAL : HS_DIAGCROSS;
                        HBRUSH textureBrush = CreateHatchBrush(sphereHatch,
                            RGB(static_cast<BYTE>(std::min(255u, red + 34u)),
                                static_cast<BYTE>(std::min(255u, green + 34u)),
                                static_cast<BYTE>(std::min(255u, blue + 34u))));
                        HGDIOBJ previousTextureBrush = SelectObject(dc, textureBrush);
                        const int previousMode = SetBkMode(dc, TRANSPARENT);
                        Ellipse(dc, sphereArea.left, sphereArea.top, sphereArea.right, sphereArea.bottom);
                        SetBkMode(dc, previousMode);
                        SelectObject(dc, previousTextureBrush);
                        DeleteObject(textureBrush);
                    }
                    SelectObject(dc, previousDetailPen);
                    DeleteObject(detailPen);
                }
                if (desktop3DEngineActive && model.name == desktop3DSelectedName) {
                    HPEN selectedPen = CreatePen(PS_SOLID, 2, RGB(196, 164, 255));
                    HGDIOBJ oldSelectedPen = SelectObject(dc, selectedPen);
                    HGDIOBJ oldSelectedBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
                    Ellipse(dc, sphereArea.left - 5, sphereArea.top - 5,
                        sphereArea.right + 5, sphereArea.bottom + 5);
                    SelectObject(dc, oldSelectedBrush);
                    SelectObject(dc, oldSelectedPen);
                    DeleteObject(selectedPen);
                }
                SelectObject(dc, oldBrush); SelectObject(dc, oldPen);
                DeleteObject(sphereBrush); DeleteObject(spherePen);
                continue;
            }
            if (model.shape == "camera") {
                HPEN cameraPen = CreatePen(PS_SOLID, 2, RGB(red, green, blue));
                HGDIOBJ oldCameraPen = SelectObject(dc, cameraPen);
                SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
                Rectangle(dc, shapeCenterX - 14, shapeCenterY - 9, shapeCenterX + 12, shapeCenterY + 9);
                POINT lens[3] = {{shapeCenterX + 12, shapeCenterY - 5},
                    {shapeCenterX + 24, shapeCenterY - 12}, {shapeCenterX + 24, shapeCenterY + 12}};
                Polyline(dc, lens, 3);
                MoveToEx(dc, shapeCenterX + 24, shapeCenterY + 12, nullptr);
                LineTo(dc, shapeCenterX + 12, shapeCenterY + 5);
                if (desktop3DEngineActive && model.name == desktop3DSelectedName) {
                    HPEN selectionPen = CreatePen(PS_SOLID, 2, RGB(196, 164, 255));
                    HGDIOBJ oldSelectionPen = SelectObject(dc, selectionPen);
                    HGDIOBJ oldSelectionBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
                    Rectangle(dc, shapeCenterX - 19, shapeCenterY - 14,
                        shapeCenterX + 29, shapeCenterY + 14);
                    SelectObject(dc, oldSelectionBrush);
                    SelectObject(dc, oldSelectionPen);
                    DeleteObject(selectionPen);
                }
                SelectObject(dc, oldCameraPen);
                DeleteObject(cameraPen);
                continue;
            }
            std::array<int, 6> faceOrder = {{0, 1, 2, 3, 4, 5}};
            std::stable_sort(faceOrder.begin(), faceOrder.end(), [&](int first, int second) {
                auto faceDepth = [&](int face) {
                    double depth = 0.0;
                    for (int vertex : modelFaces[face]) {
                        const double dx = rotated[vertex][0] - desktop3DCameraX;
                        const double dy = rotated[vertex][1] - desktop3DCameraY;
                        const double dz = rotated[vertex][2] - desktop3DCameraZ;
                        const double forward = dx * std::sin(desktop3DCameraYaw) + dz * std::cos(desktop3DCameraYaw);
                        depth += forward * std::cos(desktop3DCameraPitch) + dy * std::sin(desktop3DCameraPitch);
                    }
                    return depth;
                };
                return faceDepth(first) > faceDepth(second);
            });
            for (int faceIndex : faceOrder) {
                POINT polygon[4];
                double signedArea = 0.0;
                for (int corner = 0; corner < 4; ++corner) {
                    polygon[corner] = projected[modelFaces[faceIndex][corner]];
                    const POINT& next = projected[modelFaces[faceIndex][(corner + 1) % 4]];
                    signedArea += static_cast<double>(polygon[corner].x) * next.y -
                        static_cast<double>(next.x) * polygon[corner].y;
                }
                // Back-face culling keeps the camera from drawing the far/internal
                // sides of a solid block over its visible front surfaces.
                if (signedArea >= 0.0) continue;
                const double shade = faceLight[faceIndex] * std::clamp(model.opacity, 0.0, 1.0);
                const COLORREF faceColor = RGB(static_cast<BYTE>(red * shade),
                    static_cast<BYTE>(green * shade), static_cast<BYTE>(blue * shade));
                HBRUSH faceBrush = CreateSolidBrush(faceColor);
                HPEN facePen = CreatePen(PS_SOLID, 1, RGB(38, 27, 57));
                HGDIOBJ oldBrush = SelectObject(dc, faceBrush), oldPen = SelectObject(dc, facePen);
                Polygon(dc, polygon, 4);
                if (model.texture != "smooth") {
                    int hatch = HS_DIAGCROSS;
                    if (model.texture == "grid") hatch = HS_CROSS;
                    else if (model.texture == "wood") hatch = HS_FDIAGONAL;
                    else if (model.texture == "stone") hatch = HS_BDIAGONAL;
                    HBRUSH textureBrush = CreateHatchBrush(hatch,
                        RGB(static_cast<BYTE>(std::min(255u, red + 28u)),
                            static_cast<BYTE>(std::min(255u, green + 28u)),
                            static_cast<BYTE>(std::min(255u, blue + 28u))));
                    HGDIOBJ oldTextureBrush = SelectObject(dc, textureBrush);
                    const int previousBackgroundMode = SetBkMode(dc, TRANSPARENT);
                    Polygon(dc, polygon, 4);
                    SetBkMode(dc, previousBackgroundMode);
                    SelectObject(dc, oldTextureBrush);
                    DeleteObject(textureBrush);
                }
                if (desktop3DEngineActive && model.name == desktop3DSelectedName) {
                    HPEN selectionPen = CreatePen(PS_SOLID, 2, RGB(196, 164, 255));
                    HGDIOBJ oldSelectionPen = SelectObject(dc, selectionPen);
                    HGDIOBJ oldHollowBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
                    Polygon(dc, polygon, 4);
                    SelectObject(dc, oldHollowBrush);
                    SelectObject(dc, oldSelectionPen);
                    DeleteObject(selectionPen);
                }
                SelectObject(dc, oldBrush); SelectObject(dc, oldPen); DeleteObject(faceBrush); DeleteObject(facePen);
            }
        }
        if (desktop3DEngineActive && desktop3DPlayMode) {
            RECT playBadge = {viewportLeft + scaleForDpi(window, 12),
                viewportTop + scaleForDpi(window, 12),
                viewportLeft + scaleForDpi(window, 330),
                viewportTop + scaleForDpi(window, 40)};
            HBRUSH playBrush = CreateSolidBrush(RGB(31, 91, 67));
            FillRect(dc, &playBadge, playBrush);
            DeleteObject(playBrush);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(225, 255, 236));
            RECT playText = playBadge;
            InflateRect(&playText, -scaleForDpi(window, 7), 0);
            DrawTextW(dc, L"PLAY TEST RUNNING  |  WASD MOVE  |  SPACE UP  |  SHIFT DOWN", -1,
                &playText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
        if (sceneClipSave) RestoreDC(dc, sceneClipSave);
        for (const UiButton& button : uiButtons) {
            if (!button.visible || !uiGroupIsVisible(button.group)) continue;
            double buttonX = button.x;
            double buttonY = button.y;
            applyUiAnimationPosition(button.name, buttonX, buttonY);
            buttonX -= viewportX;
            buttonY -= viewportY;
            RECT area = {
                static_cast<LONG>(buttonX * canvasWidth / 100.0),
                static_cast<LONG>(layout.headerHeight + (100.0 - buttonY - button.height) * canvasHeight / 100.0),
                static_cast<LONG>((buttonX + button.width) * canvasWidth / 100.0),
                static_cast<LONG>(layout.headerHeight +
                    (100.0 - buttonY) * canvasHeight / 100.0)
            };
            unsigned red = 0, green = 0, blue = 0;
            parseColor(button.color, red, green, blue);
            const double opacity = std::clamp(button.opacity, 0.0, 1.0);
            const COLORREF blended = RGB(
                static_cast<BYTE>(red * opacity + 38 * (1.0 - opacity)),
                static_cast<BYTE>(green * opacity + 36 * (1.0 - opacity)),
                static_cast<BYTE>(blue * opacity + 44 * (1.0 - opacity)));
            HBRUSH buttonBrush = CreateSolidBrush(blended);
            if (button.cornerRadius > 0) {
                HPEN pen = CreatePen(PS_SOLID, 1, blended);
                HGDIOBJ oldPen = SelectObject(dc, pen);
                HGDIOBJ oldBrush = SelectObject(dc, buttonBrush);
                const int radius = std::max(1, static_cast<int>(button.cornerRadius * systemDpi() / 96.0));
                RoundRect(dc, area.left, area.top, area.right, area.bottom, radius * 2, radius * 2);
                SelectObject(dc, oldBrush); SelectObject(dc, oldPen); DeleteObject(pen);
            } else FillRect(dc, &area, buttonBrush);
            DeleteObject(buttonBrush);
            if (button.cornerRadius <= 0) FrameRect(dc, &area, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            const std::wstring label = wideFromUtf8(button.label);
            DrawTextW(dc, label.c_str(), -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            if (valueFor("focused_widget", uiVariables) == button.name) {
                HBRUSH focusBrush = CreateSolidBrush(RGB(196, 181, 253));
                RECT focusArea = area;
                InflateRect(&focusArea, -2, -2);
                FrameRect(dc, &focusArea, focusBrush);
                DeleteObject(focusBrush);
            }
        }
        for (const UiText& text : uiTexts) {
            if (!text.visible || !uiGroupIsVisible(text.group)) continue;
            unsigned red = 0, green = 0, blue = 0;
            if (!parseColor(text.color, red, green, blue)) continue;
            const int fontHeight = std::max(1, static_cast<int>(
                text.size * canvasHeight / 100.0));
            HFONT font = CreateFontW(-fontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            HGDIOBJ previousFont = SelectObject(dc, font);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(red, green, blue));
            const std::wstring value = wideFromUtf8(text.value);
            double textX = text.x, textY = text.y;
            applyUiAnimationPosition(text.name, textX, textY);
            const LONG x = static_cast<LONG>(textX * canvasWidth / 100.0);
            const LONG baseline = static_cast<LONG>(
                layout.headerHeight + (100.0 - textY) * canvasHeight / 100.0);
            RECT area = {x, baseline - fontHeight, client.right, baseline + fontHeight / 4};
            if (text.isInput) {
                unsigned br = 255, bg = 255, bb = 255;
                parseColor(text.background, br, bg, bb);
                RECT inputArea = {
                    x, static_cast<LONG>(layout.headerHeight + (100.0 - textY - text.height) * canvasHeight / 100.0),
                    x + static_cast<LONG>(text.width * canvasWidth / 100.0),
                    static_cast<LONG>(layout.headerHeight + (100.0 - textY) * canvasHeight / 100.0)
                };
                HBRUSH inputBrush = CreateSolidBrush(RGB(br, bg, bb));
                FillRect(dc, &inputArea, inputBrush);
                DeleteObject(inputBrush);
                FrameRect(dc, &inputArea, static_cast<HBRUSH>(GetStockObject(GRAY_BRUSH)));
                area = inputArea;
                InflateRect(&area, -scaleForDpi(window, 7), 0);
                if (value.empty()) {
                    const std::wstring hint = wideFromUtf8(text.placeholder);
                    SetTextColor(dc, RGB(125, 125, 140));
                    DrawTextW(dc, hint.c_str(), -1, &area, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                } else DrawTextW(dc, value.c_str(), -1, &area, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            } else {
                DrawTextW(dc, value.c_str(), -1, &area, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
            }
            SelectObject(dc, previousFont);
            DeleteObject(font);
        }
        if (desktop3DEngineActive && previewMode)
            drawDesktop3DWorkspaceChrome(dc, window, layout);

        RECT outputHeader = {layout.margin, layout.panelTop,
            std::max<LONG>(layout.margin, layout.width - layout.margin),
            layout.panelTop + scaleForDpi(window, 25)};
        HBRUSH outputHeaderBrush = CreateSolidBrush(RGB(34, 25, 48));
        FillRect(dc, &outputHeader, outputHeaderBrush);
        DeleteObject(outputHeaderBrush);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(190, 160, 255));
        HFONT terminalHeaderFont = CreateFontW(-scaleForDpi(window, 11), 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        HGDIOBJ previousTerminalFont = SelectObject(dc, terminalHeaderFont);
        RECT terminalCaption = outputHeader;
        InflateRect(&terminalCaption, -scaleForDpi(window, 9), 0);
        DrawTextW(dc, L"OUTPUT  /  TERMINAL", -1, &terminalCaption,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dc, previousTerminalFont);
        DeleteObject(terminalHeaderFont);
        if (bodyFont) {
            SelectObject(dc, previousBodyFont);
            DeleteObject(bodyFont);
        }
        EndPaint(window, &paint);
        return 0;
    }
    if (message == WM_CLOSE) {
        KillTimer(window, 2);
        saveDesktopAutosave();
        DestroyWindow(window);
        return 0;
    }
    if (message == WM_DESTROY) {
        mainWindow = nullptr;
        codeEditor = nullptr;
        openButton = saveButton = runButton = previewButton = newButton = buildButton = dictionaryButton = nullptr;
        editor2DButton = editor3DButton = nullptr;
        exportButton = outputControl = terminalInputControl = terminalSendButton = nullptr;
        previousOutputProc = nullptr;
        dictionaryWindow = dictionaryEdit = nullptr;
        if (terminalInputBrush) DeleteObject(terminalInputBrush);
        if (outputControlBrush) DeleteObject(outputControlBrush);
        terminalInputBrush = nullptr;
        outputControlBrush = nullptr;
        desktopSpriteCache.clear();
        if (gdiplusToken != 0) {
            Gdiplus::GdiplusShutdown(gdiplusToken);
            gdiplusToken = 0;
        }
        if (openButtonFont) {
            DeleteObject(openButtonFont);
            openButtonFont = nullptr;
        }
        if (codeEditorFont) {
            DeleteObject(codeEditorFont);
            codeEditorFont = nullptr;
        }
        if (richEditModule) { FreeLibrary(richEditModule); richEditModule = nullptr; }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

LRESULT CALLBACK inputWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        const auto scale = [window](int value) { return scaleForDpi(window, value); };
        CreateWindowExW(0, L"STATIC", inputPrompt.c_str(), WS_CHILD | WS_VISIBLE,
            scale(16), scale(16), scale(400), scale(36),
            window, nullptr, GetModuleHandleW(nullptr), nullptr);
        inputControl = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
            scale(16), scale(58), scale(400), scale(28),
            window, reinterpret_cast<HMENU>(inputEditId),
            GetModuleHandleW(nullptr), nullptr);
        if (!inputControl) return -1;
        CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
            scale(330), scale(100), scale(86), scale(30),
            window, reinterpret_cast<HMENU>(inputButtonId),
            GetModuleHandleW(nullptr), nullptr);
        SetFocus(inputControl);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == inputButtonId) {
        if (!inputControl) {
            inputAccepted = false;
            inputFinished = true;
            DestroyWindow(window);
            return 0;
        }
        const int length = GetWindowTextLengthW(inputControl);
        std::wstring answer(static_cast<std::size_t>(length) + 1, L'\0');
        GetWindowTextW(inputControl, &answer[0], length + 1);
        answer.resize(static_cast<std::size_t>(length));
        inputResult = utf8FromWide(answer);
        inputAccepted = true;
        inputFinished = true;
        DestroyWindow(window);
        return 0;
    }
    if (message == WM_CLOSE) {
        inputAccepted = false;
        inputFinished = true;
        DestroyWindow(window);
        return 0;
    }
    if (message == WM_DESTROY) {
        if (!inputFinished) {
            inputAccepted = false;
            inputFinished = true;
        }
        inputControl = nullptr;
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool askForInput(const std::string& prompt, std::string& answer) {
#ifdef TRG_TEST_CONSOLE
    appendOutput(prompt + " ");
    return static_cast<bool>(std::getline(std::cin, answer));
#else
    if (!mainWindow || !IsWindow(mainWindow)) {
        appendOutput(prompt + "\r\n[Input unavailable: TRG window is not active.]\r\n");
        return false;
    }

    // UI apps temporarily expose the same inline terminal input used by
    // console programs. No separate popup/dialog is created for ask.
    const bool restoreAppMode = standaloneAppMode;
    const bool restoreTerminalMode = standaloneTerminalMode;
    if (standaloneAppMode) {
        standaloneAppMode = false;
        standaloneTerminalMode = true;
        terminalInputActive = false;
        layoutOutputControls(mainWindow);
        InvalidateRect(mainWindow, nullptr, TRUE);
    }

    if (!terminalInputControl || !terminalSendButton) {
        standaloneAppMode = restoreAppMode;
        standaloneTerminalMode = restoreTerminalMode;
        layoutOutputControls(mainWindow);
        appendOutput(prompt + "\r\n[Input unavailable: terminal input controls were not created.]\r\n");
        return false;
    }
    inputFinished = false;
    inputAccepted = false;
    inputResult.clear();
    terminalInputActive = true;
    appendOutput(prompt + "\r\n");
    SetWindowTextW(terminalInputControl, L"");
    layoutOutputControls(mainWindow);
    ShowWindow(terminalInputControl, SW_SHOW);
    ShowWindow(terminalSendButton, SW_SHOW);
    SetFocus(terminalInputControl);
    MSG message;
    while (!inputFinished) {
        const BOOL result = GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0) {
            inputFinished = true;
            inputAccepted = false;
            break;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    terminalInputActive = false;
    standaloneAppMode = restoreAppMode;
    standaloneTerminalMode = restoreTerminalMode;
    layoutOutputControls(mainWindow);
    InvalidateRect(mainWindow, nullptr, TRUE);
    if (mainWindow) SetFocus(mainWindow);
    if (inputAccepted) answer = inputResult;
    return inputAccepted;
#endif
}

bool runUi(bool showImmediately = true, bool restoreEditorState = true) {
    restoreDesktopStateOnCreate = restoreEditorState;
    enablePerMonitorDpiAwareness();
    Gdiplus::GdiplusStartupInput gdiplusInput;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr);
    const wchar_t* className = L"TRGMainWindow";
    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = mainWindowProc;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.lpszClassName = className;
    windowClass.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    windowClass.hIcon = LoadIconW(windowClass.hInstance, MAKEINTRESOURCEW(IDI_TRG));
    if (!RegisterClassW(&windowClass) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    const int dpi = systemDpi();
    const DWORD windowStyle = WS_OVERLAPPEDWINDOW |
        (showImmediately ? WS_VISIBLE : 0);
    mainWindow = CreateWindowExW(0, className, L"TRG", windowStyle,
        CW_USEDEFAULT, CW_USEDEFAULT, MulDiv(1000, dpi, 96), MulDiv(720, dpi, 96),
        nullptr, nullptr, windowClass.hInstance, nullptr);
    if (!mainWindow) return false;
    uiStart = std::chrono::steady_clock::now();
    int fps = 60;
    for (const UiAnimation& animation : uiAnimations) fps = std::max(fps, animation.fps);
    if (!uiAnimations.empty() || !everyTasks.empty()) SetTimer(mainWindow, 1, static_cast<UINT>(std::max(1, 1000 / fps)), nullptr);
    if (showImmediately) {
        ShowWindow(mainWindow, SW_SHOWNORMAL);
        SetWindowPos(mainWindow, HWND_TOP, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        BringWindowToTop(mainWindow);
        SetForegroundWindow(mainWindow);
        UpdateWindow(mainWindow);
        if (!standaloneTerminalMode)
            appendOutput("TRG is ready. Output and errors appear here.\r\n");
    } else {
        layoutOutputControls(mainWindow);
        refreshDisplayVariables(uiVariables, uiTypes);
    }
    return true;
}

void runMessageLoop() {
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}

#else
bool askForInput(const std::string& prompt, std::string& answer) {
#ifdef __ANDROID__
    bool accepted = false;
    answer = trgAskAndroid(prompt, accepted);
    return accepted;
#else
    appendOutput(prompt + " ");
    return static_cast<bool>(std::getline(std::cin, answer));
#endif
}
#endif

std::vector<std::string> readProgram(std::istream& source) {
    std::vector<std::string> rawLines;
    std::string line;
    bool firstLine = true;
    while (std::getline(source, line)) {
        if (firstLine && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF)
            line.erase(0, 3);
        firstLine = false;
        rawLines.push_back(stripComment(line));
    }

    // Preserve source exactly as written. TRG never rewrites command names.
    std::vector<std::string> program;
    program.reserve(rawLines.size());
    for (std::string& cleanLine : rawLines) program.push_back(std::move(cleanLine));
    return program;
}
void executeProgram(const std::vector<std::string>& program) {
    uiStart = std::chrono::steady_clock::now();
#ifdef __ANDROID__
    androidStopRequested.store(false);
#endif
    uiVariables.clear();
    uiTypes.clear();
    uiDefaults = standardDefaults();
    refreshDisplayVariables(uiVariables, uiTypes);
    keyboardControls.clear();
    controllerControls.clear();
    controlsEnabled = false;
    androidEnabled = false;
    adsEnabled = false;
    purchasesEnabled = false;
    filesEnabled = false;
    jsonEnabled = false;
    databaseEnabled = false;
    trgDatabaseTables.clear();
    trgDatabasePath.clear();
    webEnabled = false;
    audioEnabled = false;
    trgAudioProject.reset();
    trgSounds.clear();
    trgActiveSound.clear();
    trgSoundRecording = false;
    trgSoundModeUsed = false;
    trgAudioExplicitPlayback = false;
    gitEnabled = false;
    batchEnabled = false;
    batchWorkingDirectory = projectRoot;
    collisionEnabled = false;
    physicsEnabled = false;
    physicsBodies.clear();
    physicsConstraints.clear();
    collisionWatches.clear();
    webPageHtml.clear();
    Flow flow;
    errorCount = 0;
    trgTestRunner = {};
    trgTryDepth = 0;
    trgModuleFunctionExports.clear();
    activeModulePaths.clear();
    activeModuleExportState = nullptr;
    trgCallStack.clear();
    trgFunctionScopes.clear();
    uiBlocks.clear();
#ifdef __ANDROID__
    { std::lock_guard<std::mutex> joystickLock(androidInputMutex); uiJoysticks.clear(); }
#else
    uiJoysticks.clear();
#endif
    particles.clear();
    trgArtScene = trg::art::Scene{};
    uiLayouts.clear();
    uiPixelBuffers.clear();
    ui3DObjects.clear();
    uiAutoNameCounter = 1;
    threeDAutoNameCounter = 1;
    uiSprites.clear();
    uiGroups.clear();
    currentUiGroup = "default";
#ifdef _WIN32
    desktopSpriteCache.clear();
#endif
    uiAnimations.clear();
    everyTasks.clear();
    uiButtons.clear();
    uiTexts.clear();
    userStructs.clear();
    variableGroups.clear();
    groupStack.clear();
    groupSnapshots.clear();
    executedFileKeys.clear();
    if (!currentSourcePath.empty())
        executedFileKeys.insert(lower(canonicalProjectPath(currentSourcePath).u8string()));
    activeRunFiles.clear();

    
    
    
#ifdef TRG_TEST_CONSOLE
    // Regression tests must execute only their selected script. Project-wide
    // discovery would merge every neighbouring test file into each test run.
    uiProgram = program;
#else
    if (preparedLaunchProgramReady) {
        uiProgram = std::move(preparedLaunchProgram);
        preparedLaunchProgram.clear();
        preparedLaunchProgramReady = false;
    } else {
        // An untitled editor tab has no project directory of its own. Do not
        // crawl the process working directory for unrelated project globals.
        uiProgram = mergePrograms(program, currentSourcePath, !currentSourcePath.empty(), true);
    }
#endif
    LibraryState libraries;
    scanLibraries(uiProgram, libraries);
    filesEnabled = libraries.files;
    jsonEnabled = libraries.json;
    databaseEnabled = libraries.database;
    webEnabled = libraries.web;
    collisionEnabled = libraries.collision;
    physicsEnabled = libraries.physics;
    networkEnabled = libraries.network;
    aiEnabled = libraries.ai;
    audioEnabled = libraries.audio;
    dataEnabled = libraries.data;
    gitEnabled = libraries.git;
    batchEnabled = libraries.batch;
    mathEnabled = libraries.math;
    binaryEnabled = libraries.binary;
    regexEnabled = libraries.regex;
    compressionEnabled = libraries.compression;
    powershellEnabled = libraries.powershell;
    systemEnabled = libraries.system;
    windowsEnabled = libraries.windows;
    linuxEnabled = libraries.linuxPlatform;
    raspberryEnabled = libraries.raspberry;
    accessibilityEnabled = libraries.accessibility;
    timeEnabled = libraries.time;
    convertEnabled = libraries.convert;
    statsEnabled = libraries.stats;
    unitsEnabled = libraries.units;
    styleEnabled = libraries.style;
    artEnabled = libraries.art;
    uiStyles.clear();
    threeDEnabled = libraries.threeD;
    aiModels.clear();
    trgDataFrames.clear();
    if (libraries.controls) initializeControls(uiVariables, uiTypes);
    registerFunctions(uiProgram);
    try {
        executeBlock(uiProgram, 0, uiProgram.size(), uiVariables, uiTypes, uiDefaults, flow,
                     libraries.manual, libraries.ui);
    } catch (const std::exception& error) {
        ++errorCount;
        appendOutput("ERROR " + std::string(error.what()) + "\r\n");
    }
    if (!trgSoundModeUsed && !trgAudioExplicitPlayback && trgAudioProject.hasAudio()) {
        std::string audioError;
        if (!playTrgAudioProject(trgAudioProject, audioError)) {
            ++errorCount;
            appendOutput("AUDIO ERROR " + audioError + "\r\n");
        }
    }
    if (flow.stopped) everyTasks.clear();
    if (errorCount > 0) appendOutput("Program finished with " + std::to_string(errorCount) + " error(s).\r\n");
#ifdef _WIN32
    if (mainWindow) {
        if (!uiAnimations.empty() || !everyTasks.empty()) SetTimer(mainWindow, 1, 16, nullptr);
        InvalidateRect(mainWindow, nullptr, TRUE);
    }
#elif defined(__linux__) && !defined(__ANDROID__) && !defined(TRG_TEST_CONSOLE)
    if (!uiBlocks.empty() || !uiButtons.empty() || !uiTexts.empty() || !uiSprites.empty() || !uiPixelBuffers.empty() || !ui3DObjects.empty())
        runLinuxUi();
#elif !defined(__ANDROID__)
    if (!uiBlocks.empty()) appendOutput("TRG UI is not available in this build.\n");
#endif
}

#ifdef _WIN32

void applyEditorSyntaxHighlighting() {
    if (!codeEditor || !richEditModule || highlightingEditor) return;
    const int length = GetWindowTextLengthW(codeEditor);
    if (length <= 0) return;
    std::wstring source(static_cast<std::size_t>(length) + 1, L'\0');
    GetWindowTextW(codeEditor, source.data(), length + 1);
    source.resize(static_cast<std::size_t>(length));

    // RichEdit formatting for every token can freeze the editor on large files.
    // Large documents remain immediately readable with the normal editor colour.
    if (length > 48000) {
        CHARFORMAT2W plain = {};
        plain.cbSize = sizeof(plain);
        plain.dwMask = CFM_COLOR | CFM_BOLD;
        plain.crTextColor = RGB(239, 232, 250);
        plain.dwEffects = 0;
        SendMessageW(codeEditor, EM_SETSEL, 0, length);
        SendMessageW(codeEditor, EM_SETCHARFORMAT, SCF_SELECTION, reinterpret_cast<LPARAM>(&plain));
        SendMessageW(codeEditor, EM_SETSEL, 0, 0);
        return;
    }

    highlightingEditor = true;
    SendMessageW(codeEditor, WM_SETREDRAW, FALSE, 0);
    DWORD selectionStart = 0, selectionEnd = 0;
    SendMessageW(codeEditor, EM_GETSEL, reinterpret_cast<WPARAM>(&selectionStart),
                 reinterpret_cast<LPARAM>(&selectionEnd));
    CHARFORMAT2W base = {};
    base.cbSize = sizeof(base);
    base.dwMask = CFM_COLOR | CFM_BOLD;
    base.crTextColor = editorThemeIndex==1 ? RGB(45,37,57) : RGB(220,220,220);
    base.dwEffects = CFE_BOLD;
    SendMessageW(codeEditor, EM_SETBKGNDCOLOR, 0, editorThemeIndex==1?RGB(250,248,253):(editorThemeIndex==2?RGB(10,25,34):RGB(19,13,31)));
    SendMessageW(codeEditor, EM_SETSEL, 0, length);
    SendMessageW(codeEditor, EM_SETCHARFORMAT, SCF_SELECTION, reinterpret_cast<LPARAM>(&base));
    static const std::unordered_set<std::wstring> keywords = {
        L"num",L"word",L"toggle",L"color",L"list",L"record",L"struct",L"class",L"new",
        L"if",L"else",L"try",L"catch",L"throw",L"loop",L"while",L"repeat",L"every",L"hbl",L"neuro",L"llm",L"neuron",L"connect",L"stimulate",L"learn",L"activate",L"preset",L"dopamine",L"serotonin",L"norepinephrine",L"acetylcholine",L"gaba",L"glutamate",L"oxytocin",L"wait",L"break",L"stop",L"exit",L"continue",L"return",
        L"function",L"lambda",L"define",L"call",L"for",L"each",L"group",L"hide",L"show",
        L"type_of",L"exists",L"assert",L"assert_equal",L"test",L"import",L"export",
        L"format",L"format_number",L"sort",L"reverse",L"unique",L"map",L"filter",
        L"stack",L"queue",L"stack_push",L"stack_pop",L"stack_peek",
        L"queue_enqueue",L"queue_dequeue",L"queue_peek",
        L"set_create",L"set_add",L"set_has",L"set_remove",L"set_count",
        L"say",L"print",L"ask",L"random",L"add",L"create",L"run",L"json",L"database",L"table",
        L"query",L"sql",L"read_file",L"write_file",L"append_file",L"file_exists",L"delete_file",
        L"push",L"insert",L"get",L"set",L"remove",L"pop",L"join",L"split",L"upper",L"lower",
        L"trim",L"ttrim",L"length",L"contains",L"index_of",L"replace",L"substring",L"find",
        L"find_position",L"replace_text",L"count_text",L"starts_with",L"ends_with",
        L"dictionary",L"dict_set",L"dict_get",L"dict_has",L"dict_remove",L"dict_keys",L"dict_count",
        L"binary",L"bit",L"checksum",L"regex",L"compress",L"http_get",L"http_post",L"run_wasm",
        L"math",L"stats",L"units",L"convert",L"time",L"physics",L"collides",L"watch_collision",
        L"particle",L"scroll",L"set_text",L"set_color",L"ai",L"text",L"button",L"block",
        L"rectangle",L"circle",L"image",L"sprite",L"animate",L"ui",L"3d",L"box",L"sphere",
        L"camera",L"spawn",L"plane",L"texture",L"save",L"load",L"move",L"rotate",L"scale",L"linux",
        L"duplicate",L"rename",L"delete",L"true",L"false",L"none"
    };
    auto paint = [&](std::size_t start, std::size_t count, COLORREF color, bool bold = false) {
        if (!count) return;
        CHARFORMAT2W format = {};
        format.cbSize = sizeof(format);
        format.dwMask = CFM_COLOR | CFM_BOLD;
        format.crTextColor = color;
        format.dwEffects = bold ? CFE_BOLD : 0;
        SendMessageW(codeEditor, EM_SETSEL, static_cast<WPARAM>(start), static_cast<LPARAM>(start + count));
        SendMessageW(codeEditor, EM_SETCHARFORMAT, SCF_SELECTION, reinterpret_cast<LPARAM>(&format));
    };
    std::size_t i = 0;
    while (i < source.size()) {
        if (source[i] == L'/' && i + 1 < source.size() && source[i + 1] == L'/') {
            const std::size_t start = i;
            while (i < source.size() && source[i] != L'\n') ++i;
            paint(start, i - start, RGB(143, 124, 171));
        } else if (source[i] == L'"') {
            const std::size_t start = i++;
            bool escaped = false;
            while (i < source.size()) {
                const wchar_t ch = source[i++];
                if (ch == L'"' && !escaped) break;
                if (ch == L'\\' && !escaped) escaped = true;
                else escaped = false;
            }
            paint(start, i - start, RGB(206, 145, 120));
        } else if (std::iswdigit(source[i])) {
            const std::size_t start = i++;
            while (i < source.size() && (std::iswalnum(source[i]) || source[i] == L'.')) ++i;
            paint(start, i - start, RGB(190, 170, 220));
        } else if (std::iswalpha(source[i]) || source[i] == L'_') {
            const std::size_t start = i++;
            while (i < source.size() && (iswalnum(source[i]) || source[i] == L'_')) ++i;
            std::wstring word = source.substr(start, i - start);
            std::transform(word.begin(), word.end(), word.begin(), [](wchar_t ch) { return static_cast<wchar_t>(std::towlower(ch)); });
            if (keywords.count(word)) paint(start, i - start, RGB(168, 139, 255), true);
        } else if (source[i] == L'#') {
            const std::size_t start = i++;
            while (i < source.size() && std::iswxdigit(source[i])) ++i;
            if (i - start == 7 || i - start == 9) paint(start, i - start, RGB(197, 134, 192));
        } else ++i;
    }
    SendMessageW(codeEditor, EM_SETSEL, selectionStart, selectionEnd);
    highlightingEditor = false;
    SendMessageW(codeEditor, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(codeEditor, nullptr, FALSE);
}

bool loadSourceFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        appendOutput("ERROR Could not open \"" + path.u8string() + "\".\r\n");
        return false;
    }
    std::ostringstream contents;
    contents << file.rdbuf();
    std::string source = contents.str();
    if (source.size() >= 3 && static_cast<unsigned char>(source[0]) == 0xEF &&
        static_cast<unsigned char>(source[1]) == 0xBB && static_cast<unsigned char>(source[2]) == 0xBF)
        source.erase(0, 3);
    loadingEditorText = true;
    SetWindowTextW(codeEditor, wideFromUtf8(source).c_str());
    loadingEditorText = false;
    applyEditorSyntaxHighlighting();
    currentSourcePath = std::filesystem::absolute(path);
    projectRoot = currentSourcePath.parent_path();
    editorDirty = false;
    previewMode = false;
    saveDesktopAutosave();
    if (previewButton) SetWindowTextW(previewButton, L"Preview");
    updateEditorWindowTitle();
    layoutOutputControls(mainWindow);
    clearDesktopOutput();
    appendOutput("Opened: " + currentSourcePath.u8string() + "\r\n");
    InvalidateRect(mainWindow, nullptr, TRUE);
    return true;
}

std::filesystem::path desktopAutosavePath() {
    static const std::filesystem::path path = [] {
        const DWORD required = GetEnvironmentVariableW(L"LOCALAPPDATA", nullptr, 0);
        if (required > 1) {
            std::wstring root(static_cast<std::size_t>(required), L'\0');
            const DWORD copied = GetEnvironmentVariableW(L"LOCALAPPDATA", root.data(), required);
            if (copied > 0 && copied < required) {
                root.resize(copied);
                return std::filesystem::path(root) / L"TRG Studio" / L"desktop-autosave.trg";
            }
        }
        return std::filesystem::temp_directory_path() / L"TRG Studio" / L"desktop-autosave.trg";
    }();
    return path;
}

void saveDesktopAutosave() {
    if (!codeEditor) return;
    try {
        const std::filesystem::path path = desktopAutosavePath();
        std::filesystem::create_directories(path.parent_path());
        const int length = GetWindowTextLengthW(codeEditor);
        std::wstring wideSource(static_cast<std::size_t>(length) + 1, L'\0');
        GetWindowTextW(codeEditor, wideSource.data(), length + 1);
        wideSource.resize(static_cast<std::size_t>(length));
        const std::string source = utf8FromWide(wideSource);
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        if (!output) return;
        output.write(source.data(), static_cast<std::streamsize>(source.size()));
        if (!output) return;
        std::filesystem::path metadataPath = path;
        metadataPath += ".meta";
        std::ofstream metadata(metadataPath, std::ios::binary | std::ios::trunc);
        if (metadata) metadata << currentSourcePath.u8string() << "\n" << (editorDirty ? "1" : "0");
    } catch (...) {
        // Autosave is best-effort and must never interrupt editing.
    }
}

void restoreDesktopAutosave() {
    if (!codeEditor) return;
    try {
        const std::filesystem::path path = desktopAutosavePath();
        std::ifstream input(path, std::ios::binary);
        if (!input) return;
        std::ostringstream contents;
        contents << input.rdbuf();
        const std::string source = contents.str();
        std::string sourcePath;
        bool wasDirty = true;
        std::filesystem::path metadataPath = path;
        metadataPath += ".meta";
        std::ifstream metadata(metadataPath, std::ios::binary);
        if (metadata) {
            std::getline(metadata, sourcePath);
            std::string dirty;
            std::getline(metadata, dirty);
            wasDirty = dirty != "0";
        }
        loadingEditorText = true;
        SetWindowTextW(codeEditor, wideFromUtf8(source).c_str());
        loadingEditorText = false;
        applyEditorSyntaxHighlighting();
        if (!sourcePath.empty()) {
            currentSourcePath = std::filesystem::u8path(sourcePath);
            projectRoot = currentSourcePath.parent_path();
        }
        editorDirty = wasDirty;
        updateEditorWindowTitle();
    } catch (...) {
        loadingEditorText = false;
    }
}

bool saveSourceFile() {
    std::filesystem::path path = currentSourcePath;
    if (path.empty() && !saveSourceDialog(path, mainWindow)) return false;
    const int length = GetWindowTextLengthW(codeEditor);
    std::wstring wideSource(static_cast<std::size_t>(length) + 1, L'\0');
    GetWindowTextW(codeEditor, wideSource.data(), length + 1);
    wideSource.resize(static_cast<std::size_t>(length));
    const std::string source = utf8FromWide(wideSource);
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output) {
        appendOutput("ERROR Could not save \"" + path.u8string() + "\".\r\n");
        return false;
    }
    output.write(source.data(), static_cast<std::streamsize>(source.size()));
    if (!output) {
        appendOutput("ERROR Failed while writing \"" + path.u8string() + "\".\r\n");
        return false;
    }
    currentSourcePath = std::filesystem::absolute(path);
    projectRoot = currentSourcePath.parent_path();
    editorDirty = false;
    updateEditorWindowTitle();
    saveDesktopAutosave();
    appendOutput("Saved: " + currentSourcePath.u8string() + "\r\n");
    return true;
}

bool launchDesktopVisualEditor(const std::string& fileName) {
#ifdef TRG_INTERPRETER_ONLY
    (void)fileName;
    return false;
#else
    if (!codeEditor) return false;
    const char* embeddedSource = nullptr;
    if (fileName == "2DEditor.trg" || fileName == "2D Editor")
        embeddedSource = trg_builtin::editor2D;
    else if (fileName == "3DEditor.trg" || fileName == "3D Editor")
        embeddedSource = trg_builtin::desktopEditor3D;

    if (!embeddedSource) {
        appendOutput("ERROR Unknown built-in visual editor.\r\n");
        return false;
    }

    if (!desktopVisualEditorActive) {
        desktopPreviousPath = currentSourcePath;
        desktopPreviousDirty = editorDirty;
    }
    desktopVisualEditorActive = true;
    desktop3DEngineActive = fileName == "3D Editor";
    desktop3DContextOpen = false;
    desktop3DDraggingObject = false;
    desktop3DDraggingCamera = false;
    desktop3DAssetCandidate = -1;
    desktop3DAssetDragging = false;
    if (desktop3DEngineActive) {
        desktop3DSelectedName.clear();
        desktop3DPlayMode = false;
        desktop3DPlayCameraSaved = false;
        desktop3DCameraX = 0.0;
        desktop3DCameraY = 0.0;
        desktop3DCameraZ = -12.0;
        desktop3DCameraYaw = 0.0;
        desktop3DCameraPitch = 0.18;
        desktop3DZoom = 1.0;
        desktop3DToolMode = 1;
        desktop3DGridVisible = true;
        desktop3DHierarchyScroll = 0;
    }
    currentSourcePath.clear();
    projectRoot = std::filesystem::current_path();
    clearDesktopOutput();
    appendOutput("Opening built-in " + fileName + " workspace...\r\n\r\n");
    std::istringstream builtInStream(embeddedSource);
    const std::vector<std::string> builtInProgram = readProgram(builtInStream);
    executeProgram(builtInProgram);
    if (desktop3DEngineActive) syncDesktop3DEditorState();
    currentSourcePath = desktopPreviousPath;
    projectRoot = currentSourcePath.empty() ? std::filesystem::current_path() : currentSourcePath.parent_path();
    previewMode = true;
    if (desktop3DEngineActive && mainWindow) SetTimer(mainWindow, 3, 33, nullptr);
    if (previewButton) SetWindowTextW(previewButton, L"Code");
    layoutOutputControls(mainWindow);
    if (mainWindow) SetFocus(mainWindow);
    InvalidateRect(mainWindow, nullptr, TRUE);
    return true;
#endif
}

bool returnFromDesktopVisualEditor() {
    if (!desktopVisualEditorActive || !codeEditor) return false;
    currentSourcePath = desktopPreviousPath;
    projectRoot = currentSourcePath.empty() ? std::filesystem::current_path() : currentSourcePath.parent_path();
    editorDirty = desktopPreviousDirty;
    desktopVisualEditorActive = false;
    desktop3DEngineActive = false;
    KillTimer(mainWindow, 3);
    desktop3DContextOpen = false;
    desktop3DDraggingObject = false;
    desktop3DDraggingCamera = false;
    desktop3DAssetCandidate = -1;
    desktop3DAssetDragging = false;
    previewMode = false;
    SetWindowTextW(previewButton, L"Preview");
    updateEditorWindowTitle();
    layoutOutputControls(mainWindow);
    InvalidateRect(mainWindow, nullptr, TRUE);
    return true;
}

bool runEditorSource() {
    if (!codeEditor || !IsWindow(codeEditor)) return false;
    try {
        const int length = GetWindowTextLengthW(codeEditor);
        if (length < 0) {
            appendOutput("ERROR Could not read the code editor contents.\r\n");
            return false;
        }
        std::wstring wideSource(static_cast<std::size_t>(length) + 1, L'\0');
        if (length > 0) {
            const int copied = GetWindowTextW(codeEditor, wideSource.data(), length + 1);
            if (copied < 0) {
                appendOutput("ERROR Could not copy the code editor contents.\r\n");
                return false;
            }
            wideSource.resize(static_cast<std::size_t>(copied));
        } else {
            wideSource.clear();
        }
        const std::string source = utf8FromWide(wideSource);
        if (!currentSourcePath.empty()) projectRoot = currentSourcePath.parent_path();
        else projectRoot = std::filesystem::current_path();
        clearDesktopOutput();
        std::istringstream input(source);
        {std::lock_guard<std::mutex> lk(trgStudioDebugMutex);trgStudioDebugPaused=false;trgStudioDebugStepMode=0;}
        trgStudioLineHook = [](std::size_t line,const Vars& variables){
            std::unique_lock<std::mutex> lk(trgStudioDebugMutex);
            const size_t depth=trgCallStack.size();bool pause=trgStudioBreakpoints.count(line)!=0;
            if(trgStudioDebugStepMode==1)pause=pause||depth<=trgStudioDebugStepDepth;
            else if(trgStudioDebugStepMode==2)pause=true;
            else if(trgStudioDebugStepMode==3)pause=pause||depth<trgStudioDebugStepDepth;
            if(!pause)return;
            trgStudioDebugStepMode=0;trgStudioDebugCurrentLine=line;trgStudioDebugVariables.clear();
            for(const auto&v:variables)trgStudioDebugVariables[v.first]=static_cast<std::string>(v.second);
            trgStudioDebugPaused=true;lk.unlock();
            appendOutput("\r\n--- DEBUG PAUSED at line "+std::to_string(line)+" ---\r\n");
            std::vector<std::string> names;for(const auto&v:variables)names.push_back(v.first);std::sort(names.begin(),names.end());
            for(size_t n=0;n<names.size()&&n<60;++n)appendOutput("  "+names[n]+" = "+static_cast<std::string>(variables.at(names[n]))+"\r\n");
            appendOutput("F5 continue | F10 step over | F11 step into | Shift+F11 step out\r\n");
            while(true){
                {std::lock_guard<std::mutex> state(trgStudioDebugMutex);if(!trgStudioDebugPaused)break;}
                MSG msg={};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
                    if(msg.message==WM_QUIT){PostQuitMessage((int)msg.wParam);std::lock_guard<std::mutex> state(trgStudioDebugMutex);trgStudioDebugPaused=false;break;}
                    TranslateMessage(&msg);DispatchMessageW(&msg);
                } Sleep(8);
            }
        };
        executeProgram(readProgram(input));
        trgStudioLineHook = {};
        if (mainWindow && IsWindow(mainWindow)) InvalidateRect(mainWindow, nullptr, TRUE);
        return true;
    } catch (const std::exception& error) {
        trgStudioLineHook = {};
        ++errorCount;
        try { appendOutput("ERROR Run failed safely: " + std::string(error.what()) + "\r\n"); }
        catch (...) { MessageBoxW(mainWindow, L"TRG could not finish running this program.", L"TRG runtime error", MB_OK | MB_ICONERROR); }
    } catch (...) {
        trgStudioLineHook = {};
        ++errorCount;
        try { appendOutput("ERROR Run failed because the runtime raised an unknown native exception.\r\n"); }
        catch (...) { MessageBoxW(mainWindow, L"TRG encountered an unknown runtime error.", L"TRG runtime error", MB_OK | MB_ICONERROR); }
    }
    if (mainWindow && IsWindow(mainWindow)) InvalidateRect(mainWindow, nullptr, TRUE);
    return false;
}

bool runSourceFile(const std::filesystem::path& path) {
    return loadSourceFile(path) && runEditorSource();
}
#endif



#if defined(__linux__) && !defined(__ANDROID__) && !defined(TRG_TEST_CONSOLE)
#include "TRG-Linux-UI.inc"
#if !defined(TRG_INTERPRETER_ONLY)
#include "TRG-Linux-Studio.inc"
#endif
#endif

#ifndef TRG_ANDROID_BRIDGE
int runApplication(int argc, char** argv) {
#if defined(__linux__) && !defined(__ANDROID__) && !defined(TRG_TEST_CONSOLE)
    if (argc == 1 || (argc > 1 && lower(argv[1]) == "--studio"))
        return runLinuxStudio();
    if (argc > 1 && lower(argv[1]) == "edit") {
        if (argc != 3) {
            std::cerr << "Usage: trg-linux edit <file.trg>\n";
            return 2;
        }
        return runLinuxStudio(std::filesystem::u8path(argv[2]));
    }
#endif
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
    const bool editMode = argc > 2 && lower(argv[1]) == "edit";
    bool launchingProgram = argc > 1 && lower(argv[1]) != "compile" && !editMode;
    if (argc == 1) {
        wchar_t ownPath[32768] = {};
        const DWORD ownLength = GetModuleFileNameW(nullptr, ownPath, 32768);
        if (ownLength > 0 && ownLength < 32768) {
            std::ifstream ownExecutable(std::filesystem::path(std::wstring(ownPath, ownLength)), std::ios::binary);
            if (ownExecutable) {
                ownExecutable.seekg(0, std::ios::end);
                const std::streamoff ownSize = ownExecutable.tellg();
                if (ownSize >= 16) {
                    ownExecutable.seekg(ownSize - 8);
                    char marker[8] = {};
                    ownExecutable.read(marker, 8);
                    launchingProgram = ownExecutable && std::string(marker, 8) == "TRGPKG01";
                }
            }
        }
    }
    // Give standalone launches a visible top-level window immediately.
    // Start in terminal layout while libraries are scanned; the detected app
    // mode replaces this layout once the program has been loaded.
    if (launchingProgram) {
        standaloneAppMode = false;
        standaloneTerminalMode = true;
        previewMode = true;
    }
    // Keep program launches hidden until source/library inspection chooses
    // the final terminal or UI layout. This removes the initial wrong-menu flash.
    if (!runUi(!launchingProgram, !launchingProgram)) {
        MessageBoxW(nullptr, L"Could not create the TRG window.", L"TRG error", MB_OK | MB_ICONERROR);
        return 1;
    }
#endif

#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
    if (editMode) {
        if (argc != 3) {
            MessageBoxW(nullptr, L"Usage: TRG.exe edit <file.trg>", L"TRG Editor", MB_OK | MB_ICONERROR);
            return 2;
        }
        const std::filesystem::path editPath = std::filesystem::u8path(argv[2]);
        if (!loadSourceFile(editPath)) {
            MessageBoxW(nullptr, L"TRG could not open this file in the editor.", L"TRG Editor", MB_OK | MB_ICONERROR);
            return 1;
        }
        ShowWindow(mainWindow, SW_SHOW);
        UpdateWindow(mainWindow);
        SetFocus(codeEditor);
        runMessageLoop();
        return 0;
    }

#endif

    if (argc > 1 && lower(argv[1]) == "compile") {
        if (argc != 3) {
            appendOutput("ERROR Usage: TRG compile <file.trg>\r\n");
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
            runMessageLoop();
#endif
            return 2;
        }
        std::filesystem::path sourcePath = std::filesystem::u8path(argv[2]);
        if (!std::filesystem::exists(sourcePath) && sourcePath.extension().empty()) sourcePath += ".trg";
        std::ifstream source(sourcePath, std::ios::binary);
        if (!source) {
            appendOutput("ERROR Could not open \"" + sourcePath.u8string() + "\".\r\n");
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
            runMessageLoop();
#endif
            return 1;
        }
#ifdef _WIN32
        wchar_t executableBuffer[32768];
        const DWORD executableLength = GetModuleFileNameW(nullptr, executableBuffer, 32768);
        if (executableLength == 0 || executableLength >= 32768) {
            appendOutput("ERROR Could not locate the TRG executable.\r\n");
#if !defined(TRG_TEST_CONSOLE)
            runMessageLoop();
#endif
            return 1;
        }
        const std::filesystem::path executablePath(std::wstring(executableBuffer, executableLength));
#else
        const std::filesystem::path executablePath = std::filesystem::absolute(argv[0]);
#endif
        std::filesystem::path outputPath = sourcePath;
        outputPath.replace_extension(".exe");
        std::error_code error;
        const std::uint64_t payloadSize = std::filesystem::file_size(sourcePath, error);
        if (error) { appendOutput("ERROR Could not determine source size: " + error.message() + "\r\n"); return 1; }
        std::filesystem::copy_file(executablePath, outputPath, std::filesystem::copy_options::overwrite_existing, error);
        if (error) { appendOutput("ERROR Could not create " + outputPath.u8string() + ": " + error.message() + "\r\n"); return 1; }
        std::ofstream output(outputPath, std::ios::binary | std::ios::app);
        if (!output) { appendOutput("ERROR Could not write " + outputPath.u8string() + "\r\n"); return 1; }
        output << source.rdbuf();
        for (unsigned byte = 0; byte < 8; ++byte) output.put(static_cast<char>((payloadSize >> (byte * 8)) & 0xff));
        output.write("TRGPKG01", 8);
        output.close();
        if (!output) { appendOutput("ERROR Could not finish writing " + outputPath.u8string() + "\r\n"); return 1; }
        appendOutput("Created " + outputPath.u8string() + " (standalone TRG app).\r\n");
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
        runMessageLoop();
#endif
        return 0;
    }

    std::filesystem::path scriptPath;
    std::string embeddedSource;
    bool hasEmbeddedSource = false;
    if (argc > 1) {
        scriptPath = argv[1];
    } else {
#ifdef _WIN32
        wchar_t executableBuffer[32768];
        const DWORD executableLength = GetModuleFileNameW(nullptr, executableBuffer, 32768);
        if (executableLength > 0 && executableLength < 32768) scriptPath = std::filesystem::path(std::wstring(executableBuffer, executableLength));
#else
        scriptPath = std::filesystem::absolute(argv[0]);
#endif
        std::ifstream executable(scriptPath, std::ios::binary);
        if (executable) {
            executable.seekg(0, std::ios::end);
            const std::streamoff totalSize = executable.tellg();
            if (totalSize >= 16) {
                executable.seekg(totalSize - 8);
                char marker[8] = {};
                executable.read(marker, 8);
                if (executable && std::string(marker, 8) == "TRGPKG01") {
                    executable.seekg(totalSize - 16);
                    std::uint64_t payloadSize = 0;
                    for (unsigned byte = 0; byte < 8; ++byte) {
                        const int value = executable.get();
                        if (value == EOF) { payloadSize = 0; break; }
                        payloadSize |= static_cast<std::uint64_t>(static_cast<unsigned char>(value)) << (byte * 8);
                    }
                    if (payloadSize > static_cast<std::uint64_t>(totalSize - 16)) {
                        appendOutput("ERROR Invalid embedded TRG program.\r\n");
#if !defined(TRG_TEST_CONSOLE)
                        runMessageLoop();
#endif
                        return 1;
                    }
                    executable.seekg(totalSize - 16 - static_cast<std::streamoff>(payloadSize));
                    embeddedSource.resize(static_cast<std::size_t>(payloadSize));
                    if (payloadSize > 0) executable.read(&embeddedSource[0], static_cast<std::streamsize>(payloadSize));
                    if (!executable) {
                        appendOutput("ERROR Could not read embedded TRG program.\r\n");
#if !defined(TRG_TEST_CONSOLE)
                        runMessageLoop();
#endif
                        return 1;
                    }
                    hasEmbeddedSource = true;
                }
            }
        }
    }

    std::vector<std::string> program;
    if (hasEmbeddedSource) {
        std::istringstream input(embeddedSource);
        program = readProgram(input);
        if (!scriptPath.empty()) {
            currentSourcePath = std::filesystem::absolute(scriptPath);
            projectRoot = currentSourcePath.parent_path();
        }
    } else if (!scriptPath.empty() && argc > 1) {
        std::ifstream file(scriptPath);
        if (!file.is_open()) {
            appendOutput("ERROR Could not open \"" + scriptPath.u8string() + "\".\r\n");
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
            standaloneTerminalMode = true;
            previewMode = true;
            SetWindowTextW(mainWindow, L"TRG Terminal - Launch error");
            layoutOutputControls(mainWindow);
            ShowWindow(mainWindow, SW_SHOW);
            UpdateWindow(mainWindow);
            runMessageLoop();
#endif
            return 1;
        }
#ifdef _WIN32
        SetWindowTextW(mainWindow, (L"TRG - " + scriptPath.filename().wstring()).c_str());
#endif
        program = readProgram(file);
        currentSourcePath = std::filesystem::absolute(scriptPath);
        projectRoot = currentSourcePath.parent_path();
    } else if (argc == 1) {
#ifdef _WIN32
        if (mainWindow) runMessageLoop();
        return 0;
#else
        std::cout << "TRG Interpreter. Type 'exit' or 'stop' to quit.\n";
        std::string line;
        Vars variables;
        Types types;
        Defaults defaults = standardDefaults();
        Flow flow;
        while (std::getline(std::cin, line)) {
            line = stripComment(line);
            if (trim(line).empty()) continue;
            std::vector<std::string> interactiveProgram = {line};
            registerFunctions(interactiveProgram);
            executeBlock(interactiveProgram, 0, interactiveProgram.size(), variables, types, defaults, flow);
            if (flow.stopped) break;
        }
        return 0;
#endif
    }

#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
    LibraryState launchLibraries;
    const std::vector<std::string> launchProgram = mergePrograms(program, currentSourcePath, true, true);
    scanLibraries(launchProgram, launchLibraries);
    preparedLaunchProgram = launchProgram;
    preparedLaunchProgramReady = true;
#if defined(TRG_FORCE_UI_APP)
    standaloneAppMode = true;
    standaloneTerminalMode = false;
#elif defined(TRG_FORCE_CONSOLE_APP)
    standaloneAppMode = false;
    standaloneTerminalMode = true;
#else
    standaloneAppMode = launchLibraries.standaloneUi;
    standaloneTerminalMode = !launchLibraries.standaloneUi;
#endif
    previewMode = true;
    if (mainWindow) {
        const std::wstring appName = scriptPath.empty() ? L"Untitled" : scriptPath.filename().wstring();
        SetWindowTextW(mainWindow, ((standaloneAppMode ? L"TRG App - " : L"TRG Terminal - ") + appName).c_str());
        layoutOutputControls(mainWindow);
    }
    // Display the selected app window before executing user code. Programs that
    // wait for input or run continuously must not keep their window hidden.
    if (launchingProgram && mainWindow) {
        ShowWindow(mainWindow, SW_SHOWNORMAL);
        SetForegroundWindow(mainWindow);
        BringWindowToTop(mainWindow);
        UpdateWindow(mainWindow);
    }
#endif
    executeProgram(program);
#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
    runMessageLoop();
#endif
    return 0;
}


#if defined(_WIN32) && !defined(TRG_TEST_CONSOLE)
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    int argumentCount = 0;
    LPWSTR* wideArguments = CommandLineToArgvW(GetCommandLineW(), &argumentCount);
    if (!wideArguments) {
        MessageBoxW(nullptr, L"Could not read the TRG command line.", L"TRG error", MB_OK | MB_ICONERROR);
        return 1;
    }
    std::vector<std::string> arguments;
    std::vector<char*> narrowArguments;
    arguments.reserve(static_cast<std::size_t>(argumentCount));
    narrowArguments.reserve(static_cast<std::size_t>(argumentCount));
    for (int i = 0; i < argumentCount; ++i) arguments.push_back(utf8FromWide(wideArguments[i]));
    LocalFree(wideArguments);
    for (std::string& argument : arguments) narrowArguments.push_back(&argument[0]);
    return runApplication(argumentCount, narrowArguments.data());
}
#endif
#if !defined(_WIN32) || defined(TRG_TEST_CONSOLE)
#if defined(TRG_BUILD_SHARED)
int trg_embedded_main(int argc, char** argv) {
    return runApplication(argc, argv);
}
#else
int main(int argc, char** argv) {
    return runApplication(argc, argv);
}
#endif
#endif
#endif
