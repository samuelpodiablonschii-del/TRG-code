#define TRG_ANDROID_BRIDGE
#include "../../../../../TRG-VM.h"
#include "../../../../../TRG.cpp"
#include "../../../../../EditorSources.h"

#include <atomic>
#include <cstring>
#include <iomanip>

JavaVM* trgJavaVm = nullptr;
jobject trgActivity = nullptr;
std::string androidOutput;
std::unordered_map<std::string, std::string> androidMobileInputs;
std::unordered_set<int> androidActivePointerIds;
std::atomic<bool> androidStopRequested{false};
std::mutex androidInputMutex;

namespace {
std::string fromJavaString(JNIEnv* env, jstring value) {
    if (!value) return {};
    const char* chars = env->GetStringUTFChars(value, nullptr);
    if (!chars) return {};
    std::string result(chars);
    env->ReleaseStringUTFChars(value, chars);
    return result;
}

jstring toJavaString(JNIEnv* env, const std::string& value) {
    return env->NewStringUTF(value.c_str());
}

std::string jsonString(const std::string& value) {
    std::ostringstream result;
    result << '"';
    for (unsigned char character : value) {
        switch (character) {
            case '"': result << "\\\""; break;
            case '\\': result << "\\\\"; break;
            case '\b': result << "\\b"; break;
            case '\f': result << "\\f"; break;
            case '\n': result << "\\n"; break;
            case '\r': result << "\\r"; break;
            case '\t': result << "\\t"; break;
            default:
                if (character < 0x20) {
                    result << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                           << static_cast<unsigned>(character) << std::dec;
                } else {
                    result << static_cast<char>(character);
                }
        }
    }
    result << '"';
    return result.str();
}

std::string serializeState() {
    std::lock_guard<std::mutex> joystickStateLock(androidInputMutex);
    std::ostringstream result;
    result << std::setprecision(15);
    result << "{\"output\":" << jsonString(androidOutput)
           << ",\"errors\":" << errorCount
           << ",\"elapsed\":"
           << std::chrono::duration<double>(std::chrono::steady_clock::now() - uiStart).count()
           << ",\"focused_widget\":" << jsonString(valueFor("focused_widget", uiVariables))
           << ",\"focus_order\":[";
    const trg::ui::WidgetTree sharedUi = buildSharedUiTree();
    const auto focusOrder = sharedUi.focusOrder();
    for (std::size_t index = 0; index < focusOrder.size(); ++index) {
        if (index) result << ',';
        result << jsonString(focusOrder[index]->name);
    }
    result << "],\"button_order\":[";
    const auto drawOrder = sharedUi.drawOrder();
    bool firstButton = true;
    for (const trg::ui::Widget* widget : drawOrder) {
        if (widget->type != trg::ui::WidgetType::Button) continue;
        if (!firstButton) result << ',';
        result << jsonString(widget->name);
        firstButton = false;
    }
    result << "],\"widgets\":[";
    const auto widgetOrder = sharedUi.drawOrder();
    for (std::size_t index = 0; index < widgetOrder.size(); ++index) {
        const trg::ui::Widget& widget = *widgetOrder[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(widget.name)
               << ",\"label\":" << jsonString(widget.label)
               << ",\"type\":" << static_cast<unsigned>(widget.type)
               << ",\"group\":" << jsonString(widget.group)
               << ",\"parent\":" << jsonString(widget.parent)
               << ",\"role\":" << jsonString(widget.role)
               << ",\"value\":" << jsonString(widget.value)
               << ",\"placeholder\":" << jsonString(widget.placeholder)
               << ",\"background\":" << jsonString(widget.background)
               << ",\"foreground\":" << jsonString(widget.foreground)
               << ",\"font\":" << jsonString(widget.font)
               << ",\"align\":" << jsonString(widget.align)
               << ",\"x\":" << widget.x << ",\"y\":" << widget.y
               << ",\"width\":" << widget.width << ",\"height\":" << widget.height
               << ",\"min_width\":" << widget.minWidth << ",\"min_height\":" << widget.minHeight
               << ",\"max_width\":" << widget.maxWidth << ",\"max_height\":" << widget.maxHeight
               << ",\"radius\":" << widget.radius << ",\"opacity\":" << widget.opacity
               << ",\"font_size\":" << widget.fontSize << ",\"padding\":" << widget.padding
               << ",\"minimum\":" << widget.minimum << ",\"maximum\":" << widget.maximum
               << ",\"step\":" << widget.step
               << ",\"joystick_x\":" << widget.joystickX
               << ",\"joystick_y\":" << widget.joystickY
               << ",\"joystick_radius\":" << widget.joystickRadius
               << ",\"joystick_active\":" << (widget.joystickActive ? "true" : "false")
               << ",\"bold\":" << (widget.bold ? "true" : "false")
               << ",\"z\":" << widget.zIndex << ",\"tab_index\":" << widget.tabIndex
               << ",\"visible\":" << (widget.visible ? "true" : "false")
               << ",\"enabled\":" << (widget.enabled ? "true" : "false")
               << ",\"focusable\":" << (widget.focusable ? "true" : "false")
               << ",\"focused\":" << (widget.focused ? "true" : "false")
               << ",\"noclip\":" << (widget.noClip ? "true" : "false")
               << ",\"accessible_label\":" << jsonString(widget.accessibleLabel)
               << ",\"options\":[";
        for (std::size_t option = 0; option < widget.options.size(); ++option) {
            if (option) result << ',';
            result << jsonString(widget.options[option]);
        }
        result << "]}";
    }
    result << "],\"blocks\":[";
    for (std::size_t index = 0; index < uiBlocks.size(); ++index) {
        const UiBlock& block = uiBlocks[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(block.name) << ",\"label\":" << jsonString(block.label)
               << ",\"group\":" << jsonString(block.group)
               << ",\"color\":" << jsonString(block.color)
               << ",\"shape\":" << jsonString(block.shape)
               << ",\"z\":" << block.z
               << ",\"x\":" << block.x << ",\"y\":" << block.y
               << ",\"w\":" << block.width << ",\"h\":" << block.height
               << ",\"scale_x\":" << block.visualScaleX << ",\"scale_y\":" << block.visualScaleY
               << ",\"curve_x1\":" << block.curveStartX << ",\"curve_y1\":" << block.curveStartY
               << ",\"curve_x2\":" << block.curveEndX << ",\"curve_y2\":" << block.curveEndY
               << ",\"bend\":" << block.curveBend << ",\"line_width\":" << block.lineWidth
               << ",\"radius\":" << block.cornerRadius
               << ",\"opacity\":" << block.opacity
               << ",\"angle\":" << block.angle
               << ",\"gradient\":" << jsonString(block.gradientColor)
               << ",\"gradient_angle\":" << block.gradientAngle
               << ",\"glow\":" << jsonString(block.glowColor)
               << ",\"glow_intensity\":" << block.glowIntensity
               << ",\"shadow\":" << jsonString(block.shadowColor)
               << ",\"shadow_blur\":" << block.shadowBlur
               << ",\"shadow_x\":" << block.shadowX
               << ",\"shadow_y\":" << block.shadowY
               << ",\"grid\":" << block.gridSize
               << ",\"grid_color\":" << jsonString(block.gridColor)
               << ",\"visible\":" << (block.visible && uiGroupIsVisible(block.group) ? "true" : "false")
               << ",\"noclip\":" << (block.noClip ? "true" : "false") << '}';
    }
    result << "],\"joysticks\":[";
    for (std::size_t index = 0; index < uiJoysticks.size(); ++index) {
        const UiJoystick& joystick = uiJoysticks[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(joystick.name)
               << ",\"group\":" << jsonString(joystick.group)
               << ",\"x\":" << joystick.x << ",\"y\":" << joystick.y
               << ",\"radius\":" << joystick.radius
               << ",\"value_x\":" << joystick.valueX << ",\"value_y\":" << joystick.valueY
               << ",\"color\":" << jsonString(joystick.color)
               << ",\"thumb_color\":" << jsonString(joystick.thumbColor)
               << ",\"z\":" << joystick.z
               << ",\"active\":" << (joystick.active ? "true" : "false")
               << ",\"visible\":" << (joystick.visible && uiGroupIsVisible(joystick.group) ? "true" : "false") << '}';
    }
    result << "],\"particles\":[";
    for (std::size_t index = 0; index < particles.size(); ++index) {
        const Particle& particle = particles[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(particle.name)
               << ",\"x\":" << particle.x << ",\"y\":" << particle.y
               << ",\"vx\":" << particle.vx << ",\"vy\":" << particle.vy
               << ",\"life\":" << particle.maxLife
               << ",\"start\":" << particle.startTime
               << ",\"size\":" << particle.size
               << ",\"color\":" << jsonString(particle.color) << '}';
    }
    result << "],\"sprites\":[";
    for (std::size_t index = 0; index < uiSprites.size(); ++index) {
        const UiSprite& sprite = uiSprites[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(sprite.name) << ",\"group\":" << jsonString(sprite.group)
               << ",\"path\":" << jsonString(sprite.path)
               << ",\"x\":" << sprite.x << ",\"y\":" << sprite.y
               << ",\"w\":" << sprite.width << ",\"h\":" << sprite.height
               << ",\"autoW\":" << (sprite.widthAuto ? "true" : "false")
               << ",\"autoH\":" << (sprite.heightAuto ? "true" : "false")
               << ",\"opacity\":" << sprite.opacity
               << ",\"z\":" << sprite.z
               << ",\"noclip\":" << (sprite.noClip ? "true" : "false")
               << ",\"visible\":" << (sprite.visible && uiGroupIsVisible(sprite.group) ? "true" : "false") << '}';
    }
    result << "],\"pixel_buffers\":[";
    for (std::size_t index = 0; index < uiPixelBuffers.size(); ++index) {
        UiPixelBuffer& buffer = uiPixelBuffers[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(buffer.name)
               << ",\"width\":" << buffer.width << ",\"height\":" << buffer.height
               << ",\"x\":" << buffer.x << ",\"y\":" << buffer.y
               << ",\"w\":" << buffer.displayWidth << ",\"h\":" << buffer.displayHeight
               << ",\"visible\":" << (buffer.visible && uiGroupIsVisible(buffer.group) ? "true" : "false");
        if (buffer.dirty) {
            const std::string bytes(reinterpret_cast<const char*>(buffer.pixels.data()),
                buffer.pixels.size() * sizeof(std::uint32_t));
            result << ",\"pixels\":" << jsonString(base64Encode(bytes));
            buffer.dirty = false;
        }
        result << '}';
    }
    result << "],\"models\":[";

    for (std::size_t index = 0; index < ui3DObjects.size(); ++index) {
        const Ui3DObject& model = ui3DObjects[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(model.name)
               << ",\"shape\":" << jsonString(model.shape)
               << ",\"color\":" << jsonString(model.color)
               << ",\"x\":" << model.x << ",\"y\":" << model.y << ",\"z\":" << model.z
               << ",\"w\":" << model.width << ",\"h\":" << model.height << ",\"d\":" << model.depth
               << ",\"rx\":" << model.rotateX << ",\"ry\":" << model.rotateY << ",\"rz\":" << model.rotateZ
               << ",\"opacity\":" << model.opacity
               << ",\"visible\":" << (model.visible && uiGroupIsVisible(model.group) ? "true" : "false") << '}';
    }
    result << "],\"groups\":[";
    for (std::size_t index = 0; index < uiGroups.size(); ++index) {
        const UiGroup& group = uiGroups[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(group.name)
               << ",\"parent\":" << jsonString(group.parent)
               << ",\"visible\":" << (uiGroupIsVisible(group.name) ? "true" : "false") << '}';
    }
    result << "],\"animations\":[";
    for (std::size_t index = 0; index < uiAnimations.size(); ++index) {
        const UiAnimation& animation = uiAnimations[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(animation.name)
               << ",\"x\":" << animation.startX << ",\"y\":" << animation.startY
               << ",\"dx\":" << animation.dx << ",\"dy\":" << animation.dy
               << ",\"start\":" << animation.startTime
               << ",\"duration\":" << animation.duration << '}';
    }
    result << "],\"buttons\":[";
    for (std::size_t index = 0; index < uiButtons.size(); ++index) {
        const UiButton& button = uiButtons[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(button.name) << ",\"group\":" << jsonString(button.group)
               << ",\"label\":" << jsonString(button.label)
               << ",\"index\":" << index
               << ",\"x\":" << button.x << ",\"y\":" << button.y
               << ",\"w\":" << button.width << ",\"h\":" << button.height
               << ",\"color\":" << jsonString(button.color)
               << ",\"opacity\":" << button.opacity
               << ",\"radius\":" << button.cornerRadius
               << ",\"gradient\":" << jsonString(button.gradientColor)
               << ",\"gradient_angle\":" << button.gradientAngle
               << ",\"shadow\":" << jsonString(button.shadowColor)
               << ",\"shadow_blur\":" << button.shadowBlur
               << ",\"shadow_x\":" << button.shadowX
               << ",\"shadow_y\":" << button.shadowY
               << ",\"font\":" << jsonString(button.font)
               << ",\"text_color\":" << jsonString(button.textColor)
               << ",\"text_size\":" << button.textSize
               << ",\"bold\":" << (button.textBold ? "true" : "false")
               << ",\"visible\":" << (button.visible && uiGroupIsVisible(button.group) ? "true" : "false")
               << ",\"noclip\":" << (button.noClip ? "true" : "false") << '}';
    }
    result << "],\"texts\":[";
    for (std::size_t index = 0; index < uiTexts.size(); ++index) {
        const UiText& text = uiTexts[index];
        if (index) result << ',';
        result << "{\"name\":" << jsonString(text.name) << ",\"group\":" << jsonString(text.group)
               << ",\"value\":" << jsonString(text.value)
               << ",\"label\":" << jsonString(text.label)
               << ",\"placeholder\":" << jsonString(text.placeholder)
               << ",\"background\":" << jsonString(text.background)
               << ",\"color\":" << jsonString(text.color)
               << ",\"x\":" << text.x << ",\"y\":" << text.y
               << ",\"size\":" << text.size << ",\"w\":" << text.width << ",\"h\":" << text.height
               << ",\"is_input\":" << (text.isInput ? "true" : "false")
               << ",\"noclip\":" << (text.noClip ? "true" : "false")
               << ",\"z\":" << text.z
               << ",\"font\":" << jsonString(text.font)
               << ",\"align\":" << jsonString(text.align)
               << ",\"opacity\":" << text.opacity
               << ",\"bold\":" << (text.bold ? "true" : "false")
               << ",\"visible\":" << (text.visible && uiGroupIsVisible(text.group) ? "true" : "false") << '}';
    }
    result << "],\"every\":[";
    for (std::size_t index = 0; index < everyTasks.size(); ++index) {
        if (index) result << ',';
        result << "{\"index\":" << index
               << ",\"ms\":" << everyTasks[index].interval.count() << '}';
    }
    result << "]}";
    return result.str();
}
}


std::string trgAndroidQuery(const std::string& query) {
    if (!trgJavaVm || !trgActivity) return {};
    JNIEnv* env = nullptr;
    if (trgJavaVm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK || !env) return {};
    jclass activityClass = env->GetObjectClass(trgActivity);
    if (!activityClass) return {};
    jmethodID method = env->GetMethodID(activityClass, "queryTrgAndroid", "(Ljava/lang/String;)Ljava/lang/String;");
    if (!method) { env->DeleteLocalRef(activityClass); if (env->ExceptionCheck()) env->ExceptionClear(); return {}; }
    jstring javaQuery = toJavaString(env, query);
    auto result = static_cast<jstring>(env->CallObjectMethod(trgActivity, method, javaQuery));
    env->DeleteLocalRef(javaQuery);
    env->DeleteLocalRef(activityClass);
    if (env->ExceptionCheck()) { env->ExceptionClear(); return {}; }
    if (!result) return {};
    std::string text = fromJavaString(env, result);
    env->DeleteLocalRef(result);
    return text;
}

void trgStudioActionAndroid(const std::string& action) {
    if (!trgJavaVm || !trgActivity) return;
    JNIEnv* env = nullptr;
    if (trgJavaVm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK || !env) return;
    jclass activityClass = env->GetObjectClass(trgActivity);
    if (!activityClass) return;
    jmethodID method = env->GetMethodID(activityClass, "onTrgStudioAction", "(Ljava/lang/String;)V");
    if (method) {
        jstring javaAction = toJavaString(env, action);
        env->CallVoidMethod(trgActivity, method, javaAction);
        env->DeleteLocalRef(javaAction);
    }
    env->DeleteLocalRef(activityClass);
    if (env->ExceptionCheck()) env->ExceptionClear();
}

bool trgStudioAudioAndroid(const std::vector<std::int16_t>& samples) {
    if ((samples.size() % 2u) != 0u || !trgJavaVm || !trgActivity) return false;
    JNIEnv* env = nullptr;
    if (trgJavaVm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK || !env) return false;
    jclass activityClass = env->GetObjectClass(trgActivity);
    if (!activityClass) return false;
    jmethodID method = env->GetMethodID(activityClass, "onTrgAudio", "([SZ)V");
    if (!method) {
        env->DeleteLocalRef(activityClass);
        if (env->ExceptionCheck()) env->ExceptionClear();
        return false;
    }
    constexpr std::size_t chunkSamples = 4096;
    for (std::size_t offset = 0; offset < samples.size(); offset += chunkSamples) {
        const std::size_t count = std::min(chunkSamples, samples.size() - offset);
        jshortArray chunk = env->NewShortArray(static_cast<jsize>(count));
        if (!chunk) { env->DeleteLocalRef(activityClass); return false; }
        env->SetShortArrayRegion(chunk, 0, static_cast<jsize>(count),
                                 reinterpret_cast<const jshort*>(samples.data() + offset));
        env->CallVoidMethod(trgActivity, method, chunk, JNI_FALSE);
        env->DeleteLocalRef(chunk);
        if (env->ExceptionCheck()) {
            env->ExceptionClear();
            env->DeleteLocalRef(activityClass);
            return false;
        }
    }
    jshortArray finish = env->NewShortArray(0);
    if (finish) {
        env->CallVoidMethod(trgActivity, method, finish, JNI_TRUE);
        env->DeleteLocalRef(finish);
    }
    const bool success = !env->ExceptionCheck();
    if (!success) env->ExceptionClear();
    env->DeleteLocalRef(activityClass);
    return success;
}

std::string trgAskAndroid(const std::string& prompt, bool& accepted) {
    accepted = false;
    if (!trgJavaVm || !trgActivity) return {};
    JNIEnv* env = nullptr;
    if (trgJavaVm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK || !env) return {};
    jclass activityClass = env->GetObjectClass(trgActivity);
    if (!activityClass) return {};
    jmethodID inputMethod = env->GetMethodID(activityClass, "requestTrgInput",
                                             "(Ljava/lang/String;)Ljava/lang/String;");
    if (!inputMethod) {
        env->DeleteLocalRef(activityClass);
        if (env->ExceptionCheck()) env->ExceptionClear();
        return {};
    }
    jstring javaPrompt = toJavaString(env, prompt);
    auto answer = static_cast<jstring>(env->CallObjectMethod(trgActivity, inputMethod, javaPrompt));
    env->DeleteLocalRef(javaPrompt);
    env->DeleteLocalRef(activityClass);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        return {};
    }
    if (!answer) return {};
    accepted = true;
    const std::string result = fromJavaString(env, answer);
    env->DeleteLocalRef(answer);
    return result;
}

static int trgvmAndroidInputCallback(const char* prompt, char* answer, std::size_t capacity, void*) {
    bool accepted = false;
    const std::string value = trgAskAndroid(prompt ? prompt : "", accepted);
    if (!accepted) return 1;
    if (!answer || capacity == 0 || value.size() >= capacity) return 2;
    std::memcpy(answer, value.data(), value.size());
    answer[value.size()] = '\0';
    return 0;
}

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
    trgJavaVm = vm;
    return JNI_VERSION_1_6;
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeInitialize(JNIEnv* env, jclass, jobject activity) {
    if (trgActivity) env->DeleteGlobalRef(trgActivity);
    trgActivity = env->NewGlobalRef(activity);
    jclass activityClass = env->GetObjectClass(activity);
    jmethodID getFilesDir = activityClass ? env->GetMethodID(activityClass, "getFilesDir", "()Ljava/io/File;") : nullptr;
    jobject directory = getFilesDir ? env->CallObjectMethod(activity, getFilesDir) : nullptr;
    jclass fileClass = directory ? env->GetObjectClass(directory) : nullptr;
    jmethodID getAbsolutePath = fileClass ? env->GetMethodID(fileClass, "getAbsolutePath", "()Ljava/lang/String;") : nullptr;
    auto absolutePath = getAbsolutePath ? static_cast<jstring>(env->CallObjectMethod(directory, getAbsolutePath)) : nullptr;
    if (absolutePath) {
        projectRoot = std::filesystem::u8path(fromJavaString(env, absolutePath)) /
            "projects" / "default";
        env->DeleteLocalRef(absolutePath);
    }
    if (fileClass) env->DeleteLocalRef(fileClass);
    if (directory) env->DeleteLocalRef(directory);
    if (activityClass) env->DeleteLocalRef(activityClass);
    if (env->ExceptionCheck()) env->ExceptionClear();
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeDebugConfigure(JNIEnv* env, jclass, jstring breakpoints) {
    std::lock_guard<std::mutex> lock(trgStudioDebugMutex);
    trgStudioBreakpoints.clear();
    std::stringstream input(fromJavaString(env, breakpoints));
    std::string item;
    while (std::getline(input, item, ',')) {
        try { const int line = std::stoi(item); if (line > 0) trgStudioBreakpoints.insert(static_cast<std::size_t>(line)); } catch (...) {}
    }
    trgStudioDebugStepMode = 0;
    trgStudioDebugPaused = false;
    trgStudioDebugEnabled = !trgStudioBreakpoints.empty();
}
extern "C" JNIEXPORT jboolean JNICALL
Java_com_trg_studio_MainActivity_nativeDebugPaused(JNIEnv*, jclass) {
    std::lock_guard<std::mutex> lock(trgStudioDebugMutex);
    return trgStudioDebugPaused ? JNI_TRUE : JNI_FALSE;
}
extern "C" JNIEXPORT jint JNICALL
Java_com_trg_studio_MainActivity_nativeDebugCurrentLine(JNIEnv*, jclass) {
    std::lock_guard<std::mutex> lock(trgStudioDebugMutex);
    return static_cast<jint>(trgStudioDebugCurrentLine);
}
extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeDebugSnapshot(JNIEnv* env, jclass) {
    std::lock_guard<std::mutex> lock(trgStudioDebugMutex);
    std::string result = "Execution paused at source line " + std::to_string(trgStudioDebugCurrentLine) + "\n\nVariables:\n";
    std::vector<std::string> names;
    for (const auto& entry : trgStudioDebugVariables) names.push_back(entry.first);
    std::sort(names.begin(), names.end());
    for (std::size_t i = 0; i < names.size() && i < 80; ++i)
        result += names[i] + " = " + trgStudioDebugVariables[names[i]] + "\n";
    if (names.empty()) result += "(No variables yet)";
    return toJavaString(env, result);
}
extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeDebugResume(JNIEnv*, jclass, jint mode) {
    {
        std::lock_guard<std::mutex> lock(trgStudioDebugMutex);
        trgStudioDebugStepMode = std::clamp(static_cast<int>(mode), 0, 3);
        trgStudioDebugPaused = false;
    }
    trgStudioDebugCondition.notify_all();
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeRun(JNIEnv* env, jclass, jstring source) {
    androidOutput.clear();
    // Error counts are per execution. A previous run (or Studio toolbar render)
    // must not make a clean run appear to have failed.
    errorCount = 0;
    androidStopRequested.store(false);

    // Built-in Studio screens are standalone UI documents. Do not merge the
    // currently open project/editor file into them: doing so can leave the
    // editor toolbar visible underneath or inside the workspace-menu preview.
    const std::string sourceText = fromJavaString(env, source);
    const bool isolatedStudioMenu =
        sourceText.find("TRG Studio — redesigned workspace menu") != std::string::npos;
    const std::filesystem::path previousSourcePath = currentSourcePath;
    if (isolatedStudioMenu) currentSourcePath.clear();

    try {
        if (trgStudioDebugEnabled) trgStudioLineHook = [](std::size_t line, const Vars& variables) {
            std::unique_lock<std::mutex> lock(trgStudioDebugMutex);
            const std::size_t depth = trgCallStack.size();
            bool pause = trgStudioBreakpoints.count(line) != 0;
            if (trgStudioDebugStepMode == 1) pause = pause || depth <= trgStudioDebugStepDepth;
            else if (trgStudioDebugStepMode == 2) pause = true;
            else if (trgStudioDebugStepMode == 3) pause = pause || depth < trgStudioDebugStepDepth;
            if (!pause) return;
            trgStudioDebugStepMode = 0;
            trgStudioDebugCurrentLine = line;
            trgStudioDebugVariables.clear();
            std::vector<std::string> names;
            for (const auto& entry : variables) names.push_back(entry.first);
            std::sort(names.begin(), names.end());
            for (const auto& name : names) {
                auto found = variables.find(name);
                if (found != variables.end()) trgStudioDebugVariables[name] = static_cast<std::string>(found->second);
            }
            trgStudioDebugStepDepth = depth;
            trgStudioDebugPaused = true;
            trgStudioDebugCondition.wait(lock, [] { return !trgStudioDebugPaused; });
        };
        else trgStudioLineHook = {};
        std::istringstream input(sourceText);
        executeProgram(readProgram(input));
        trgStudioLineHook = {};
        trgStudioDebugEnabled = false;
    } catch (const std::exception& error) {
        trgStudioLineHook = {};
        trgStudioDebugEnabled = false;
        appendOutput(std::string("ERROR: ") + error.what() + "\n");
    } catch (...) {
        trgStudioLineHook = {};
        trgStudioDebugEnabled = false;
        appendOutput("ERROR: Unknown native runtime exception\n");
    }

    if (isolatedStudioMenu) currentSourcePath = previousSourcePath;
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeRunEvery(JNIEnv* env, jclass, jint index) {
    androidOutput.clear();
    if (!androidStopRequested.load() && index >= 0 && static_cast<std::size_t>(index) < everyTasks.size()) {
        EveryTask& scheduled = everyTasks[static_cast<std::size_t>(index)];
        const auto now = std::chrono::steady_clock::now();
        if (now < scheduled.nextRun) return toJavaString(env, serializeState());
        scheduled.nextRun = now + scheduled.interval;
        const EveryTask task = scheduled;
        // Manual pixel-buffer games use pointer input without add (controls).
        // Publish the native touch state before each repeating script update.
        {
            std::lock_guard<std::mutex> lock(androidInputMutex);
            for (const char* name : {"pointer_x", "pointer_y", "pointer_down",
                                     "pointer_pressed", "pointer_released"}) {
                const auto input = androidMobileInputs.find(name);
                if (input != androidMobileInputs.end()) uiVariables[name] = input->second;
                uiTypes[name] = (std::string(name) == "pointer_x" ||
                                 std::string(name) == "pointer_y") ? "num" : "word";
            }
        }
        refreshCollisionWatches(uiVariables, uiTypes);
        Flow flow;
        try {
            executeBlock(task.body, 0, task.body.size(), uiVariables, uiTypes,
                         uiDefaults, flow, task.manualMode, task.uiMode);
        } catch (const std::exception& error) {
            appendOutput(std::string("ERROR: ") + error.what() + "\n");
        }
        if (flow.stopped) everyTasks.clear();
        else if (flow.broke && static_cast<std::size_t>(index) < everyTasks.size())
            everyTasks.erase(everyTasks.begin() + index);
    }
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeSetFocusedWidget(JNIEnv* env, jclass, jstring name) {
    const std::string requested = fromJavaString(env, name);
    const trg::ui::WidgetTree sharedUi = buildSharedUiTree();
    const auto order = sharedUi.focusOrder();
    const auto found = std::find_if(order.begin(), order.end(),
        [&](const trg::ui::Widget* widget) { return widget->name == requested; });
    const std::string accepted = found == order.end() ? std::string() : requested;
    uiVariables["focused_widget"] = accepted;
    uiTypes["focused_widget"] = "word";
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeSetInputValue(JNIEnv* env, jclass, jstring nameValue, jstring valueValue) {
    const std::string name = fromJavaString(env, nameValue);
    const std::string value = fromJavaString(env, valueValue);
    auto input = std::find_if(uiTexts.begin(), uiTexts.end(),
        [&](const UiText& item) { return item.name == name && item.isInput; });
    if (input != uiTexts.end()) {
        const std::string previous = input->value;
        input->value = value;
        dispatchSharedUiEvent(name, trg::ui::EventType::Change, value);
        uiVariables[name] = value;
        uiTypes[name] = "word";
        uiVariables[name + "_value"] = value;
        uiTypes[name + "_value"] = "word";
    }
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeClickButton(JNIEnv* env, jclass, jint index) {
    androidOutput.clear();
    if (index < 0 || static_cast<std::size_t>(index) >= uiButtons.size()) {
        appendOutput("ERROR: The selected UI button does not exist.\n");
        return toJavaString(env, serializeState());
    }
    const UiButton& button = uiButtons[static_cast<std::size_t>(index)];
    if (!button.visible || !uiGroupIsVisible(button.group)) return toJavaString(env, serializeState());
    uiVariables["focused_widget"] = button.name;
    uiTypes["focused_widget"] = "word";
    dispatchSharedUiEvent(button.name, trg::ui::EventType::Click);
    // Button execution should not create output unless its body explicitly outputs something.
    conditionIsTrue("false", uiVariables);
    Flow flow;
    try {
        executeBlock(button.body, 0, button.body.size(), uiVariables, uiTypes,
                     uiDefaults, flow, button.manualMode, true);
    } catch (const std::exception& error) {
        appendOutput(std::string("ERROR: ") + error.what() + "\n");
    }
    refreshCollisionWatches(uiVariables, uiTypes);
    if (flow.stopped) everyTasks.clear();
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeSetMobileInput(JNIEnv* env, jclass, jstring name,
                                                       jstring state) {
    const std::string control = fromJavaString(env, name);
    const std::string value = fromJavaString(env, state);
    std::lock_guard<std::mutex> lock(androidInputMutex);
    const auto existing = androidMobileInputs.find(control);
    if (existing != androidMobileInputs.end() &&
        (value == "released" || value == "press" || value == "unavailable")) {
        existing->second = value;
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeResetMobileControls(JNIEnv*, jclass) {
    std::lock_guard<std::mutex> lock(androidInputMutex);
    androidActivePointerIds.clear();
    for (auto& control : androidMobileInputs) {
        if (control.second == "press") control.second = "released";
        if (control.first.find("_stick_") != std::string::npos ||
            control.first.find("_trigger") != std::string::npos ||
            control.first == "mobile_touch_count") control.second = "0";
    }
    androidMobileInputs["pointer_down"] = "released";
    androidMobileInputs["pointer_pressed"] = "released";
    androidMobileInputs["pointer_released"] = "released";
    androidMobileInputs["mobile_touch_count"] = "0";
    for (UiJoystick& joystick : uiJoysticks) {
        joystick.pointerId = -1;
        joystick.valueX = joystick.valueY = 0;
        joystick.active = false;
        androidMobileInputs[joystick.name + "_x"] = "0";
        androidMobileInputs[joystick.name + "_y"] = "0";
        androidMobileInputs[joystick.name + "_active"] = "released";
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeSetMobileAxis(JNIEnv* env, jclass, jstring name, jfloat value) {
    const std::string control = fromJavaString(env, name);
    if (!std::isfinite(static_cast<double>(value))) return;
    std::lock_guard<std::mutex> lock(androidInputMutex);
    auto existing = androidMobileInputs.find(control);
    if (existing == androidMobileInputs.end()) return;
    const bool trigger = control.find("_trigger") != std::string::npos;
    existing->second = std::to_string(std::clamp(static_cast<double>(value), trigger ? 0.0 : -1.0, 1.0));
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeSetPointer(JNIEnv*, jclass, jint pointerId,
    jfloat x, jfloat y, jboolean down) {
    const double px = std::clamp(static_cast<double>(x), 0.0, 100.0);
    const double py = std::clamp(static_cast<double>(y), 0.0, 100.0);
    const bool pressed = down == JNI_TRUE;
    std::lock_guard<std::mutex> lock(androidInputMutex);
    const bool wasDown = !androidActivePointerIds.empty();
    const double previousX = std::strtod(androidMobileInputs["pointer_x"].c_str(), nullptr);
    const double previousY = std::strtod(androidMobileInputs["pointer_y"].c_str(), nullptr);
    androidMobileInputs["pointer_x"] = std::to_string(px);
    androidMobileInputs["pointer_y"] = std::to_string(py);
    androidMobileInputs["pointer_delta_x"] = std::to_string(px - previousX);
    androidMobileInputs["pointer_delta_y"] = std::to_string(py - previousY);
    androidMobileInputs["pointer_moved"] = (px != previousX || py != previousY) ? "press" : "released";
    if (pressed) androidActivePointerIds.insert(pointerId);
    else androidActivePointerIds.erase(pointerId);
    const bool isDown = !androidActivePointerIds.empty();
    androidMobileInputs["pointer_down"] = isDown ? "press" : "released";
    androidMobileInputs["pointer_pressed"] = (!wasDown && isDown) ? "press" : "released";
    androidMobileInputs["pointer_released"] = (wasDown && !isDown) ? "press" : "released";
    androidMobileInputs["mouse_left"] = isDown ? "press" : "released";
    androidMobileInputs["mobile_touch_count"] = std::to_string(androidActivePointerIds.size());

    for (UiJoystick& joystick : uiJoysticks) {
        if (!pressed) {
            if (joystick.pointerId == pointerId) {
                joystick.pointerId = -1;
                joystick.valueX = joystick.valueY = 0;
                joystick.active = false;
            }
        } else {
            if (joystick.pointerId < 0) {
                const double dx = (px - joystick.x) * std::max(1, trgScreenWidth) / 100.0;
                const double dy = (py - joystick.y) * std::max(1, trgScreenHeight) / 100.0;
                const double radiusPixels = joystick.radius *
                    std::min(std::max(1, trgScreenWidth), std::max(1, trgScreenHeight)) / 100.0;
                if (dx * dx + dy * dy <= radiusPixels * radiusPixels)
                    joystick.pointerId = pointerId;
            }
            if (joystick.pointerId == pointerId) {
                double dx = (px - joystick.x) * std::max(1, trgScreenWidth) / 100.0;
                double dy = (py - joystick.y) * std::max(1, trgScreenHeight) / 100.0;
                const double radiusPixels = joystick.radius *
                    std::min(std::max(1, trgScreenWidth), std::max(1, trgScreenHeight)) / 100.0;
                const double length = std::sqrt(dx * dx + dy * dy);
                if (length > radiusPixels && length > 0) {
                    dx *= radiusPixels / length;
                    dy *= radiusPixels / length;
                }
                joystick.valueX = radiusPixels > 0 ? dx / radiusPixels : 0;
                joystick.valueY = radiusPixels > 0 ? dy / radiusPixels : 0;
                joystick.active = true;
            }
        }
        androidMobileInputs[joystick.name + "_x"] = std::to_string(joystick.valueX);
        androidMobileInputs[joystick.name + "_y"] = std::to_string(joystick.valueY);
        androidMobileInputs[joystick.name + "_active"] = joystick.active ? "press" : "released";
    }
}
extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeSetScreenSize(JNIEnv*, jclass, jint width, jint height) {
    trgScreenWidth = std::max(1, static_cast<int>(width));
    trgScreenHeight = std::max(1, static_cast<int>(height));
    refreshDisplayVariables(uiVariables, uiTypes);
}

static std::string formatEditorNumber(double value) {
    std::ostringstream formatted;
    formatted << std::fixed << std::setprecision(2) << value;
    return formatted.str();
}

static void syncMobile3DInspector(const std::string& name) {
    auto found = std::find_if(ui3DObjects.begin(), ui3DObjects.end(),
        [&](const Ui3DObject& item) { return item.name == name; });
    if (found == ui3DObjects.end()) return;

    uiVariables["selectedName"] = found->name;
    uiTypes["selectedName"] = "word";
    uiVariables["currentColor"] = found->color;
    uiTypes["currentColor"] = "word";
    uiVariables["posX"] = found->x;
    uiVariables["posY"] = found->y;
    uiVariables["posZ"] = found->z;
    uiVariables["scaleX"] = found->width / 2.0;
    uiVariables["scaleY"] = found->height / 2.0;
    uiVariables["scaleZ"] = found->depth / 2.0;
    for (const char* key : {"posX", "posY", "posZ", "scaleX", "scaleY", "scaleZ"})
        uiTypes[key] = "num";

    const std::string selectedLabel = found->name + " (Selected)";
    for (UiText& item : uiTexts) {
        if (item.name == "model_label") item.value = selectedLabel;
        else if (item.name == "rename_value") item.value = found->name;
        else if (item.name == "pos_x_value") item.value = formatEditorNumber(found->x);
        else if (item.name == "pos_y_value") item.value = formatEditorNumber(found->y);
        else if (item.name == "pos_z_value") item.value = formatEditorNumber(found->z);
        else if (item.name == "scale_x_value") item.value = formatEditorNumber(found->width / 2.0);
        else if (item.name == "scale_y_value") item.value = formatEditorNumber(found->height / 2.0);
        else if (item.name == "scale_z_value") item.value = formatEditorNumber(found->depth / 2.0);
        else if (item.name == "material_value") {
            const std::string colour = found->color;
            item.value = "●  " + (colour == "#8B42F5" ? std::string("Purple") :
                colour == "#438FF5" ? std::string("Blue") :
                colour == "#E2A34D" ? std::string("Gold") :
                colour == "#58B985" ? std::string("Green") : colour);
        }
    }

    auto list = uiVariables.find("objects");
    if (list != uiVariables.end()) {
        if (auto* items = std::get_if<std::vector<std::string>>(&list->second.value)) {
            for (std::size_t index = 0; index < items->size(); ++index) {
                if ((*items)[index] == name) {
                    uiVariables["selectedIndex"] = static_cast<double>(index);
                    uiTypes["selectedIndex"] = "num";
                    break;
                }
            }
        } else if (auto* items = std::get_if<VariableList>(&list->second.value)) {
            for (std::size_t index = 0; index < items->size(); ++index) {
                if ((*items)[index] && static_cast<std::string>(*(*items)[index]) == name) {
                    uiVariables["selectedIndex"] = static_cast<double>(index);
                    uiTypes["selectedIndex"] = "num";
                    break;
                }
            }
        }
    }
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeSetEditorSelection(JNIEnv* env, jclass, jstring nameValue) {
    const std::string name = fromJavaString(env, nameValue);
    if (!name.empty()) {
        syncMobile3DInspector(name);
        refreshCollisionWatches(uiVariables, uiTypes);
    }
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeTransformEditorObject(JNIEnv* env, jclass, jstring kindValue,
                                                              jstring nameValue, jfloat dx, jfloat dy, jfloat dz) {
    const std::string kind = fromJavaString(env, kindValue);
    const std::string name = fromJavaString(env, nameValue);
    bool changed = false;
    if (kind == "3d") {
        for (Ui3DObject& item : ui3DObjects) if (item.name == name) {
            item.x += dx; item.y += dy; item.z += dz; changed = true; break;
        }
    } else {
        for (UiBlock& item : uiBlocks) if (item.name == name) {
            item.x += dx; item.y += dy; changed = true; break;
        }
        if (!changed) for (UiSprite& item : uiSprites) if (item.name == name) {
            item.x += dx; item.y += dy; changed = true; break;
        }
        if (!changed) for (UiButton& item : uiButtons) if (item.name == name) {
            item.x += dx; item.y += dy; changed = true; break;
        }
        if (!changed) for (UiText& item : uiTexts) if (item.name == name) {
            item.x += dx; item.y += dy; changed = true; break;
        }
    }
    if (changed) {
        if (kind == "3d") syncMobile3DInspector(name);
        refreshCollisionWatches(uiVariables, uiTypes);
    }
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeScaleEditorObject(JNIEnv* env, jclass, jstring kindValue,
                                                          jstring nameValue, jfloat factor) {
    const std::string kind = fromJavaString(env, kindValue);
    const std::string name = fromJavaString(env, nameValue);
    const double scale = std::clamp(static_cast<double>(factor), 0.1, 10.0);
    if (kind == "3d") {
        for (Ui3DObject& item : ui3DObjects) if (item.name == name) {
            item.width = std::max(0.1, item.width * scale);
            item.height = std::max(0.1, item.height * scale);
            item.depth = std::max(0.1, item.depth * scale);
            break;
        }
    } else {
        for (UiBlock& item : uiBlocks) if (item.name == name) {
            item.width = std::max(0.5, item.width * scale);
            item.height = std::max(0.5, item.height * scale);
            break;
        }
        for (UiSprite& item : uiSprites) if (item.name == name) {
            item.width = std::max(0.5, item.width * scale);
            item.height = std::max(0.5, item.height * scale);
            break;
        }
        for (UiButton& item : uiButtons) if (item.name == name) {
            item.width = std::max(0.5, item.width * scale);
            item.height = std::max(0.5, item.height * scale);
            break;
        }
        for (UiText& item : uiTexts) if (item.name == name) item.size = std::max(0.5, item.size * scale);
    }
    return toJavaString(env, serializeState());
}

extern "C" JNIEXPORT void JNICALL
Java_com_trg_studio_MainActivity_nativeStop(JNIEnv*, jclass) {
    androidStopRequested.store(true);
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeCompileBytecode(JNIEnv* env, jclass, jstring sourcePathValue,
                                                        jstring bytecodePathValue) {
    const std::string sourcePath = fromJavaString(env, sourcePathValue);
    const std::string bytecodePath = fromJavaString(env, bytecodePathValue);
    char error[2048] = {};
    const int result = trgvm_compile_file(sourcePath.c_str(), bytecodePath.c_str(), error, sizeof(error));
    return toJavaString(env, result == 0
        ? "Compiled TRG bytecode: " + bytecodePath
        : "TRGVM compile error: " + std::string(error));
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_trg_studio_MainActivity_nativeRunBytecode(JNIEnv* env, jclass, jstring bytecodePathValue) {
    const std::string bytecodePath = fromJavaString(env, bytecodePathValue);
    std::string output(65536, '\0');
    char error[2048] = {};
    trgvm_set_input_callback(trgvmAndroidInputCallback, nullptr);
    const int result = trgvm_run_file(bytecodePath.c_str(), output.data(), output.size(), error, sizeof(error));
    trgvm_set_input_callback(nullptr, nullptr);
    output.resize(std::char_traits<char>::length(output.c_str()));
    if (result != 0) output += (output.empty() ? "" : "\\n") + std::string("TRGVM error: ") + error;
    return toJavaString(env, output);
}
