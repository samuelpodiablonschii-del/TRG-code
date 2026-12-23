// Generate the TRG Studio launcher artwork with the native TRG Art scene model.
// Run from the repository root:
//   c++ -std=c++17 tools/generate-studio-icon.cpp -o generate-studio-icon
//   ./generate-studio-icon android-app/app/src/main/assets/trg-studio-icon.svg
#include "../TRG-Art.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

using trg::art::Art;
using trg::art::Kind;
using trg::art::PaintKind;
using trg::art::Scene;

static void addPath(Scene& scene, const char* name, const char* data,
                    const char* fill, const char* stroke = "#00000000",
                    double strokeWidth = 0.0) {
    Art item;
    item.name = name;
    item.kind = Kind::Path;
    item.pathData = data;
    item.color = fill;
    item.fill.kind = std::string(fill) == "none" ? PaintKind::None : PaintKind::Solid;
    item.fill.color = fill;
    item.strokeColor = stroke;
    item.stroke.kind = std::string(stroke) == "#00000000" ? PaintKind::None : PaintKind::Solid;
    item.stroke.color = stroke;
    item.strokeWidth = strokeWidth;
    item.lineCap = trg::art::LineCap::Round;
    item.lineJoin = trg::art::LineJoin::Round;
    if (!scene.put(std::move(item))) throw std::runtime_error("Invalid icon path");
}

int main(int argc, char** argv) {
    const char* output = argc > 1 ? argv[1] : "android-app/app/src/main/assets/trg-studio-icon.svg";
    Scene scene;
    scene.width = 512;
    scene.height = 512;
    scene.viewBox = {0, 0, 512, 512};
    scene.title = "TRG Studio";
    scene.description = "Minimal purple TRG mark on a near-black rounded square.";

    Art background;
    background.name = "background";
    background.kind = Kind::Rectangle;
    background.width = 512;
    background.height = 512;
    background.radius = 68;
    background.color = "#090611";
    background.fill.kind = PaintKind::Solid;
    background.fill.color = background.color;
    scene.put(std::move(background));

    addPath(scene, "corner_top_left",
        "M68 8 H220 L8 220 V68 C8 35 35 8 68 8 Z", "#300080");
    addPath(scene, "corner_bottom_right",
        "M504 340 V444 C504 477 477 504 444 504 H340 Z", "#26005F");
    addPath(scene, "trg_t",
        "M128 150 H390 L350 205 H275 L220 400 H155 L210 205 H95 Z", "#7D2DFF");
    addPath(scene, "code_left",
        "M330 282 L300 306 L330 330", "none", "#8B35FF", 12);
    addPath(scene, "code_slash",
        "M365 334 L389 278", "none", "#8B35FF", 12);
    addPath(scene, "code_right",
        "M420 282 L450 306 L420 330", "none", "#8B35FF", 12);
    addPath(scene, "outline",
        "M68 8 H444 C477 8 504 35 504 68 V444 C504 477 477 504 444 504 H68 C35 504 8 477 8 444 V68 C8 35 35 8 68 8 Z",
        "none", "#8B35FF", 5);

    std::ofstream file(output, std::ios::binary);
    if (!file) {
        std::cerr << "Cannot write " << output << '\n';
        return 1;
    }
    file << trg::art::toSvg(scene);
    if (!file) {
        std::cerr << "Failed writing " << output << '\n';
        return 1;
    }
    std::cout << "Generated " << output << " using TRG Art.\n";
    return 0;
}
