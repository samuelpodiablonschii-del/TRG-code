#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace fs = std::filesystem;
static std::mt19937 rng(static_cast<unsigned>(
    std::chrono::high_resolution_clock::now().time_since_epoch().count()));

int randomInt(int low, int high) {
    return std::uniform_int_distribution<int>(low, high)(rng);
}
void pauseMs(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

void enableAnsi() {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out != INVALID_HANDLE_VALUE && GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

const std::vector<std::string> themes = {
    "\033[96m", "\033[95m", "\033[92m", "\033[93m", "\033[94m", "\033[91m"
};
const std::string reset = "\033[0m";

int loadAndIncrementUseCount() {
    fs::path dir;
#ifdef _WIN32
    const char* local = std::getenv("LOCALAPPDATA");
    dir = local ? fs::path(local) / "TRG-Prank" : fs::temp_directory_path() / "TRG-Prank";
#else
    const char* home = std::getenv("HOME");
    dir = home ? fs::path(home) / ".trg-prank" : fs::temp_directory_path() / "trg-prank";
#endif
    std::error_code ec;
    fs::create_directories(dir, ec);
    fs::path counter = dir / "uses.dat";
    int uses = 0;
    std::ifstream in(counter);
    if (in) in >> uses;
    uses = std::clamp(uses + 1, 1, 1000000);
    std::ofstream out(counter, std::ios::trunc);
    if (out) out << uses;
    return uses;
}

std::string weirdName() {
    static const std::vector<std::string> names = {
        "main.trg", "main_final.trg", "main_final2.trg", "main_fixed_REAL.trg",
        "TRG-Core.trg", "TRG-Core_new.trg", "TRG-Core_NEW2.trg", "untitled_7.trg"
    };
    std::string result = names[randomInt(0, static_cast<int>(names.size()) - 1)];
    if (randomInt(0, 3) == 0)
        result.insert(result.find('.'), "_" + std::to_string(randomInt(1, 99)));
    return result;
}

void fakeLine(const std::string& color, int line, int intensity) {
    static const std::vector<std::string> snippets = {
        "say \"Hello\"", "num score 42", "add (ui)", "button label \"Run\"",
        "animate panel x +4 time 2s", "word title \"TRG\"", "while counter < 9",
        "background #6A42FF", "particle sparkle", "say result"
    };
    std::string code = snippets[randomInt(0, static_cast<int>(snippets.size()) - 1)];
    if (intensity > 2 && randomInt(0, 100) < intensity * 3) {
        const std::string alphabet = "xyzqv0123456789";
        code.insert(static_cast<size_t>(randomInt(0, static_cast<int>(code.size()))),
                    1, alphabet[randomInt(0, static_cast<int>(alphabet.size()) - 1)]);
    }
    std::cout << color << (line + randomInt(-intensity, intensity)) << "  "
              << code << reset << '\n';
}

void fakeError() {
    static const std::vector<std::string> errors = {
        "E1042: variable appears to have moved to another file",
        "W0091: suspiciously confident semicolon detected",
        "E2207: compiler cannot agree with line number",
        "W0815: UI colour changed while nobody was looking",
        "E0007: unexpected character was expected",
        "W1337: build succeeded in a dimension where it failed",
        "E4040: source file not found (it was here a moment ago)",
        "W0023: variable name has been subtly rearranged"
    };
    std::cout << "\033[91m[FAKE DIAGNOSTIC] "
              << errors[randomInt(0, static_cast<int>(errors.size()) - 1)]
              << " at line " << randomInt(3, 240) << reset << '\n';
}

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

int main() {
    enableAnsi();
    const int uses = loadAndIncrementUseCount();
    const int intensity = std::clamp(uses, 1, 12);
    const std::string color = themes[randomInt(0, static_cast<int>(themes.size()) - 1)];
    const std::string file = weirdName();

    clearScreen();
    std::cout << color << "============================================================\n"
              << "                  TRG DEVELOPMENT STUDIO\n"
              << "============================================================" << reset << "\n";
    std::cout << "Project: TRG Application     Session: " << randomInt(1000, 9999) << "\n";
    std::cout << "Active file: " << file << "\n";
    std::cout << "Theme: "
              << std::vector<std::string>{"Violet", "Mint", "Ocean", "Amber", "Midnight", "Error Red"}[randomInt(0, 5)]
              << "\n\nOpening editor...\n";
    pauseMs(450);

    const int rows = 8 + intensity / 2;
    for (int i = 0; i < rows; ++i) {
        fakeLine(color, i + 1, intensity);
        pauseMs(70 + randomInt(0, 110));
        if (randomInt(0, 100) < std::min(8 + intensity * 5, 75))
            std::cout << "\033[2m   [cursor blink: _]" << reset << '\n';
    }

    std::cout << "\n" << color << "[BUILD] Compiling " << file << "..." << reset << '\n';
    for (int p = 0; p <= 100; p += randomInt(7, 19)) {
        std::cout << "\r[";
        const int filled = std::min(20, p / 5);
        for (int i = 0; i < 20; ++i) std::cout << (i < filled ? '#' : '-');
        std::cout << "] " << std::min(p, 100) << "%  " << std::flush;
        if (randomInt(0, 100) < std::min(5 + intensity * 4, 65)) {
            pauseMs(350);
            std::cout << "\n";
            fakeError();
        }
        pauseMs(120 + randomInt(0, 220));
    }
    std::cout << "\n\n";

    if (randomInt(0, 100) < std::min(15 + intensity * 6, 90)) {
        fakeError();
        std::cout << "[BUILD] Retrying with a slightly different file name: " << weirdName() << "\n";
    }
    std::cout << color << "[BUILD] Build completed successfully.\n" << reset;
    std::cout << "[INFO] Simulated session count: " << uses
              << " | Chaos level: " << intensity << "/12\n";
    std::cout << "\nPress ENTER to reveal the prank and exit...";
    std::cin.get();
    clearScreen();
    std::cout << "TRG PRANK SIMULATOR\n\n"
              << "Got you. Everything above was simulated.\n"
              << "No TRG source files, projects, settings, or installed applications were changed.\n"
              << "The only saved data is this simulator's usage counter.\n\n"
              << "Press ENTER to close.";
    std::cin.get();
    return 0;
}
