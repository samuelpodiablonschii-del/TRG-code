#include "../TRG-Audio.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <string>

int main() {
    trg::audio::Project audio;
    assert(audio.setTempo(120.0));
    assert(audio.setWaveform("triangle"));
    assert(audio.setVolume(0.65));
    assert(audio.addDrum("kick"));
    assert(audio.addDrum("hat"));
    assert(audio.addChord("C4,E4,G4", 1.0));
    assert(audio.addDrum("snare"));
    assert(audio.addNote("A4", 0.5));
    assert(audio.rest(0.25));
    assert(audio.addTone(440.0, 1.0));

    std::vector<std::int16_t> realtimePcm;
    std::string realtimeError;
    assert(audio.renderPcm(realtimePcm, realtimeError));
    assert(realtimePcm.size() > 44100u);
    assert(realtimePcm.size() % 2u == 0u);
    assert(std::any_of(realtimePcm.begin(), realtimePcm.end(), [](std::int16_t sample) { return sample != 0; }));
    trg::audio::Project savedSound = audio;
    assert(savedSound.hasAudio());
    assert(savedSound.voices().size() == audio.voices().size());
    assert(savedSound.tempo() == audio.tempo());

    const auto output = std::filesystem::temp_directory_path() / "trg-audio-library-test.wav";
    std::string error;
    assert(audio.renderWav(output.string(), error));
    std::ifstream file(output, std::ios::binary);
    char signature[4] = {};
    file.read(signature, 4);
    assert(file.good());
    assert(std::string(signature, 4) == "RIFF");
    file.seekg(0, std::ios::end);
    assert(file.tellg() > 44);
    file.close();
    std::filesystem::remove(output);

    assert(!audio.setTempo(0.0));
    assert(!audio.addTone(0.0));
    assert(!audio.addNote("H4"));
    assert(!audio.setWaveform("ultra"));
    assert(!audio.addDrum("laser"));
    return 0;
}
