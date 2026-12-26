#include <cstdlib>
#include <iomanip>
#include <fstream>
#include <iterator>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>

// The browser runtime compiles the current main-branch interpreter directly.
// Publish only after UI, terminal-input, and canonical add (easy) smoke tests pass.
#define TRG_TEST_CONSOLE 1
#define main trg_console_main
#include "../TRG.cpp"
#undef main

#include <emscripten.h>

EM_ASYNC_JS(char*, trg_web_prompt, (), {
    const answer = await new Promise(resolve => {
        if (typeof globalThis.trgCompilerRequestInput !== "function") {
            resolve(null);
            return;
        }
        globalThis.trgCompilerRequestInput(resolve);
    });
    if (answer === null || answer === undefined) return 0;
    const value = String(answer);
    const size = lengthBytesUTF8(value) + 1;
    const pointer = _malloc(size);
    if (!pointer) return 0;
    stringToUTF8(value, pointer, size);
    return pointer;
});

EM_JS(void, trg_web_emit_output, (const char* value), {
    const output = UTF8ToString(value);
    if (typeof globalThis.trgCompilerAppendOutput === "function") {
        globalThis.trgCompilerAppendOutput(output);
    }
});

static std::ostringstream* trgActiveCapturedOutput = nullptr;
static std::size_t trgEmittedOutputSize = 0;

static void trg_web_flush_captured_output() {
    if (!trgActiveCapturedOutput) return;
    const std::string output = trgActiveCapturedOutput->str();
    if (output.size() <= trgEmittedOutputSize) return;
    const std::string pending = output.substr(trgEmittedOutputSize);
    trgEmittedOutputSize = output.size();
    trg_web_emit_output(pending.c_str());
}

static void trg_web_remove_completion_message() {
    if (!trgActiveCapturedOutput) return;
    const std::string output = trgActiveCapturedOutput->str();
    if (output.empty()) return;

    // The interpreter may print platform notices after its completion banner.
    // Remove the banner wherever it appears, rather than assuming it is the last line.
    std::istringstream input(output);
    std::string line;
    std::string filtered;
    bool firstLine = true;
    while (std::getline(input, line)) {
        std::string comparable = line;
        if (!comparable.empty() && comparable.back() == '\r') comparable.pop_back();
        const bool normalCompletion = comparable == "Program finished.";
        const bool errorCompletion = comparable.rfind("Program finished with ", 0) == 0 &&
            comparable.find(" error(s).") != std::string::npos;
        if (normalCompletion || errorCompletion) continue;
        if (!firstLine) filtered += '\n';
        filtered += line;
        firstLine = false;
    }
    if (!output.empty() && output.back() == '\n' && !filtered.empty()) filtered += '\n';

    if (filtered != output) {
        trgActiveCapturedOutput->str(filtered);
        trgActiveCapturedOutput->clear();
        trgEmittedOutputSize = std::min(trgEmittedOutputSize, filtered.size());
    }
}

class TrgBrowserInputBuffer final : public std::streambuf {
public:
    int_type underflow() override {
        if (gptr() && gptr() < egptr()) {
            return traits_type::to_int_type(*gptr());
        }
        std::cout.flush();
        trg_web_flush_captured_output();
        char* answer = trg_web_prompt();
        if (!answer) return traits_type::eof();
        pending_.assign(answer);
        std::free(answer);
        pending_.push_back('\n');
        setg(pending_.data(), pending_.data(), pending_.data() + pending_.size());
        return traits_type::to_int_type(*gptr());
    }
private:
    std::string pending_;
};

static std::string trgJsonEscape(const std::string& value) {
    std::string result;
    result.reserve(value.size() + 8);
    for (unsigned char ch : value) {
        switch (ch) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default:
                if (ch < 0x20) {
                    const char hex[] = "0123456789abcdef";
                    result += "\\u00";
                    result += hex[(ch >> 4) & 0x0f];
                    result += hex[ch & 0x0f];
                } else result += static_cast<char>(ch);
        }
    }
    return result;
}

static std::string trgBase64(const std::string& bytes) {
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string output;
    output.reserve(((bytes.size() + 2) / 3) * 4);
    for (std::size_t i = 0; i < bytes.size(); i += 3) {
        const unsigned a = static_cast<unsigned char>(bytes[i]);
        const unsigned b = i + 1 < bytes.size() ? static_cast<unsigned char>(bytes[i + 1]) : 0;
        const unsigned d = i + 2 < bytes.size() ? static_cast<unsigned char>(bytes[i + 2]) : 0;
        const unsigned value = (a << 16) | (b << 8) | d;
        output += alphabet[(value >> 18) & 63];
        output += alphabet[(value >> 12) & 63];
        output += i + 1 < bytes.size() ? alphabet[(value >> 6) & 63] : '=';
        output += i + 2 < bytes.size() ? alphabet[value & 63] : '=';
    }
    return output;
}

static std::string trgSpriteData(const UiSprite& sprite) {
    std::ifstream input(sprite.path, std::ios::binary);
    if (!input) return {};
    std::string bytes((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    if (bytes.empty() || bytes.size() > 2 * 1024 * 1024) return {};
    std::string extension = std::filesystem::path(sprite.path).extension().u8string();
    std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    std::string mime = extension == ".jpg" || extension == ".jpeg" ? "image/jpeg" :
                       extension == ".webp" ? "image/webp" :
                       extension == ".gif" ? "image/gif" :
                       extension == ".svg" ? "image/svg+xml" : "image/png";
    return "data:" + mime + ";base64," + trgBase64(bytes);
}

static std::string trgNumber(double value) {
    std::ostringstream stream;
    stream << std::setprecision(10) << value;
    return stream.str();
}

static std::string trgUiSnapshotJson;

static void trgEmitUiSnapshot() {
    std::ostringstream json;
    json << "{\"blocks\":[";
    bool first = true;
    for (const auto& item : uiBlocks) {
        if (!first) json << ',';
        first = false;
        json << "{\"name\":\"" << trgJsonEscape(item.name)
             << "\",\"group\":\"" << trgJsonEscape(item.group)
             << "\",\"x\":" << trgNumber(item.x)
             << ",\"y\":" << trgNumber(item.y)
             << ",\"width\":" << trgNumber(item.width)
             << ",\"height\":" << trgNumber(item.height)
             << ",\"curve_x1\":" << trgNumber(item.curveStartX)
             << ",\"curve_y1\":" << trgNumber(item.curveStartY)
             << ",\"curve_x2\":" << trgNumber(item.curveEndX)
             << ",\"curve_y2\":" << trgNumber(item.curveEndY)
             << ",\"bend\":" << trgNumber(item.curveBend)
             << ",\"line_width\":" << trgNumber(item.lineWidth)
             << ",\"color\":\"" << trgJsonEscape(item.color)
             << "\",\"shape\":\"" << trgJsonEscape(item.shape) << "\""
             << ",\"cornerRadius\":" << trgNumber(item.cornerRadius)
             << ",\"glowColor\":\"" << trgJsonEscape(item.glowColor) << "\""
             << ",\"glowIntensity\":" << trgNumber(item.glowIntensity)
             << ",\"opacity\":" << trgNumber(item.opacity)
             << ",\"angle\":" << trgNumber(item.angle)
             << ",\"visible\":" << (item.visible ? "true" : "false") << '}';
    }
    json << "],\"sprites\":[";
    first = true;
    for (const auto& item : uiSprites) {
        if (!first) json << ',';
        first = false;
        json << "{\"name\":\"" << trgJsonEscape(item.name)
             << "\",\"group\":\"" << trgJsonEscape(item.group)
             << "\",\"x\":" << trgNumber(item.x)
             << ",\"y\":" << trgNumber(item.y)
             << ",\"width\":" << trgNumber(item.width)
             << ",\"height\":" << trgNumber(item.height)
             << ",\"autoW\":" << (item.widthAuto ? "true" : "false")
             << ",\"autoH\":" << (item.heightAuto ? "true" : "false")
             << ",\"opacity\":" << trgNumber(item.opacity)
             << ",\"visible\":" << (item.visible ? "true" : "false")
             << ",\"data\":\"" << trgJsonEscape(trgSpriteData(item)) << "\"}";
    }
    json << "],\"texts\":[";
    first = true;
    for (const auto& item : uiTexts) {
        if (!first) json << ',';
        first = false;
        json << "{\"name\":\"" << trgJsonEscape(item.name)
             << "\",\"group\":\"" << trgJsonEscape(item.group)
             << "\",\"value\":\"" << trgJsonEscape(item.value)
             << "\",\"x\":" << trgNumber(item.x)
             << ",\"y\":" << trgNumber(item.y)
             << ",\"size\":" << trgNumber(item.size)
             << ",\"color\":\"" << trgJsonEscape(item.color)
             << "\",\"font\":\"" << trgJsonEscape(item.font)
             << "\",\"align\":\"" << trgJsonEscape(item.align)
             << "\",\"opacity\":" << trgNumber(item.opacity)
             << ",\"bold\":" << (item.bold ? "true" : "false")
             << ",\"visible\":" << (item.visible ? "true" : "false") << '}';
    }
    json << "],\"buttons\":[";
    first = true;
    for (const auto& item : uiButtons) {
        if (!first) json << ',';
        first = false;
        json << "{\"name\":\"" << trgJsonEscape(item.name)
             << "\",\"group\":\"" << trgJsonEscape(item.group)
             << "\",\"label\":\"" << trgJsonEscape(item.label)
             << "\",\"x\":" << trgNumber(item.x)
             << ",\"y\":" << trgNumber(item.y)
             << ",\"width\":" << trgNumber(item.width)
             << ",\"height\":" << trgNumber(item.height)
             << ",\"color\":\"" << trgJsonEscape(item.color)
             << "\",\"textColor\":\"" << trgJsonEscape(item.textColor)
             << "\",\"opacity\":" << trgNumber(item.opacity)
             << ",\"cornerRadius\":" << trgNumber(item.cornerRadius)
             << ",\"textSize\":" << trgNumber(item.textSize)
             << ",\"textBold\":" << (item.textBold ? "true" : "false")
             << ",\"visible\":" << (item.visible ? "true" : "false") << '}';
    }
    json << "]}";
    trgUiSnapshotJson = json.str();
}

extern "C" {
EMSCRIPTEN_KEEPALIVE const char* trg_web_get_ui_snapshot() {
    return trgUiSnapshotJson.c_str();
}

EMSCRIPTEN_KEEPALIVE void trg_web_run(const char* source) {
    std::ostringstream capturedOutput;
    TrgBrowserInputBuffer browserInput;
    trgActiveCapturedOutput = &capturedOutput;
    trgEmittedOutputSize = 0;
    std::streambuf* previousOutput = std::cout.rdbuf(capturedOutput.rdbuf());
    std::streambuf* previousInput = std::cin.rdbuf(&browserInput);
    std::cout.clear();
    std::cin.clear();

    try {
        projectRoot = std::filesystem::current_path();
        // Read the playground's real canvas dimensions. Node smoke tests use
        // a deterministic 16:9 fallback when no document exists.
        trgScreenWidth = std::max(1, emscripten_run_script_int(
            "(()=>{if(typeof document==='undefined')return 1280;const c=document.getElementById('compilerPreviewCanvas');return c?(c.clientWidth||c.width||1280):1280;})()"));
        trgScreenHeight = std::max(1, emscripten_run_script_int(
            "(()=>{if(typeof document==='undefined')return 720;const c=document.getElementById('compilerPreviewCanvas');return c?(c.clientHeight||c.height||720):720;})()"));
        std::istringstream input(source ? source : "");
        const std::vector<std::string> program = readProgram(input);
        executeProgram(program);
    } catch (const std::exception& error) {
        capturedOutput << "ERROR " << error.what() << "\n";
    } catch (...) {
        capturedOutput << "ERROR Unknown TRG runtime error.\n";
    }

    std::cout.flush();
    trg_web_remove_completion_message();
    trg_web_flush_captured_output();
    trgActiveCapturedOutput = nullptr;
    std::cin.clear();
    std::cin.rdbuf(previousInput);
    std::cout.clear();
    std::cout.rdbuf(previousOutput);

    trgEmitUiSnapshot();
}
}
