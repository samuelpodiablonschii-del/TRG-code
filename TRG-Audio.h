#pragma once

// TRG Audio: dependency-free PCM synthesis and beat sequencing.
// Real-time PCM synthesis shared by the interpreter's native audio backends.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace trg::audio {

enum class Waveform { Sine, Square, Triangle, Saw, Noise };

struct Voice {
    enum class Kind { Tone, Kick, Snare, Hat };
    Kind kind = Kind::Tone;
    double start = 0.0;
    double duration = 0.5;
    double frequency = 440.0;
    double volume = 0.7;
    Waveform waveform = Waveform::Sine;
};

class Project {
public:
    static constexpr int sampleRate = 44100;

    bool setTempo(double bpm) {
        if (!std::isfinite(bpm) || bpm < 30.0 || bpm > 300.0) return false;
        bpm_ = bpm;
        return true;
    }

    bool setVolume(double volume) {
        if (!std::isfinite(volume) || volume < 0.0 || volume > 1.0) return false;
        volume_ = volume;
        return true;
    }

    bool setWaveform(const std::string& name) {
        const std::string wave = lower(name);
        if (wave == "sine") waveform_ = Waveform::Sine;
        else if (wave == "square") waveform_ = Waveform::Square;
        else if (wave == "triangle") waveform_ = Waveform::Triangle;
        else if (wave == "saw" || wave == "sawtooth") waveform_ = Waveform::Saw;
        else if (wave == "noise") waveform_ = Waveform::Noise;
        else return false;
        return true;
    }

    double tempo() const { return bpm_; }
    double volume() const { return volume_; }
    double beatSeconds() const { return 60.0 / bpm_; }

    void clear() {
        voices_.clear();
        cursor_ = 0.0;
    }

    bool hasAudio() const { return !voices_.empty(); }
    const std::vector<Voice>& voices() const { return voices_; }
    double durationSeconds() const {
        double duration = cursor_;
        for (const Voice& voice : voices_) duration = std::max(duration, voice.start + voice.duration);
        return duration + 0.08;
    }

    void reset() {
        clear();
        bpm_ = 120.0;
        volume_ = 0.75;
        waveform_ = Waveform::Sine;
    }

    bool addTone(double frequency, double beats = 1.0, double volume = -1.0) {
        if (!std::isfinite(frequency) || frequency < 1.0 || frequency > 20000.0 ||
            !validBeats(beats) || (volume >= 0.0 && (!std::isfinite(volume) || volume > 1.0))) return false;
        Voice voice;
        voice.kind = Voice::Kind::Tone;
        voice.start = cursor_;
        voice.duration = beats * beatSeconds();
        voice.frequency = frequency;
        voice.volume = volume < 0.0 ? 1.0 : volume;
        voice.waveform = waveform_;
        voices_.push_back(voice);
        cursor_ += voice.duration;
        return true;
    }

    bool addNote(const std::string& note, double beats = 1.0, double volume = -1.0) {
        double frequency = 0.0;
        if (!noteFrequency(note, frequency)) return false;
        return addTone(frequency, beats, volume);
    }

    bool addChord(const std::string& notes, double beats = 1.0, double volume = -1.0) {
        if (!validBeats(beats) || (volume >= 0.0 && (!std::isfinite(volume) || volume > 1.0))) return false;
        std::vector<double> frequencies;
        std::string current;
        for (char c : notes) {
            if (c == ',' || c == '+') {
                double frequency = 0.0;
                if (!noteFrequency(current, frequency)) return false;
                frequencies.push_back(frequency);
                current.clear();
            } else if (c != ' ') current.push_back(c);
        }
        double frequency = 0.0;
        if (!noteFrequency(current, frequency) || frequencies.size() >= 16) return false;
        frequencies.push_back(frequency);
        const double start = cursor_;
        const double duration = beats * beatSeconds();
        for (double hz : frequencies) {
            Voice voice;
            voice.kind = Voice::Kind::Tone;
            voice.start = start;
            voice.duration = duration;
            voice.frequency = hz;
            voice.volume = volume < 0.0 ? 0.75 : volume;
            voice.waveform = waveform_;
            voices_.push_back(voice);
        }
        cursor_ += duration;
        return true;
    }

    bool addDrum(const std::string& name, double volume = -1.0) {
        const std::string drum = lower(name);
        Voice voice;
        if (drum == "kick") voice.kind = Voice::Kind::Kick;
        else if (drum == "snare") voice.kind = Voice::Kind::Snare;
        else if (drum == "hat" || drum == "hihat" || drum == "hi-hat") voice.kind = Voice::Kind::Hat;
        else return false;
        if (volume >= 0.0 && (!std::isfinite(volume) || volume > 1.0)) return false;
        voice.start = cursor_;
        voice.duration = voice.kind == Voice::Kind::Hat ? 0.12 : 0.42;
        voice.volume = volume < 0.0 ? 0.8 : volume;
        voices_.push_back(voice);
        return true;
    }

    bool rest(double beats = 1.0) {
        if (!validBeats(beats)) return false;
        cursor_ += beats * beatSeconds();
        return true;
    }

    bool renderPcm(std::vector<std::int16_t>& pcm, std::string& error) const {
        error.clear();
        pcm.clear();
        if (voices_.empty()) { error = "there is no audio to play"; return false; }
        const double duration = durationSeconds();
        if (!std::isfinite(duration) || duration <= 0.0 || duration > 60.0) {
            error = "audio length must be between 0 and 60 seconds";
            return false;
        }
        const std::size_t frames = static_cast<std::size_t>(std::ceil(duration * sampleRate));
        if (frames > std::numeric_limits<std::size_t>::max() / 2u) {
            error = "audio output is too large";
            return false;
        }
        std::vector<float> mix(frames, 0.0f);
        std::mt19937 random(0x545247u);
        std::uniform_real_distribution<double> noise(-1.0, 1.0);
        for (const Voice& voice : voices_) {
            const std::size_t first = std::min(frames, static_cast<std::size_t>(voice.start * sampleRate));
            const std::size_t last = std::min(frames, static_cast<std::size_t>((voice.start + voice.duration) * sampleRate));
            double previousNoise = 0.0;
            for (std::size_t index = first; index < last; ++index) {
                const double t = static_cast<double>(index - first) / sampleRate;
                const double localDuration = std::max(0.001, voice.duration);
                const double phase = 2.0 * 3.14159265358979323846 * voice.frequency * t;
                const double rawNoise = noise(random);
                double sample = 0.0;
                if (voice.kind == Voice::Kind::Tone) {
                    const double sine = std::sin(phase);
                    switch (voice.waveform) {
                        case Waveform::Sine: sample = sine; break;
                        case Waveform::Square: sample = sine >= 0.0 ? 1.0 : -1.0; break;
                        case Waveform::Triangle: sample = 2.0 / 3.14159265358979323846 * std::asin(sine); break;
                        case Waveform::Saw: {
                            const double cycles = voice.frequency * t;
                            sample = 2.0 * (cycles - std::floor(cycles + 0.5));
                            break;
                        }
                        case Waveform::Noise: sample = rawNoise; break;
                    }
                } else if (voice.kind == Voice::Kind::Kick) {
                    const double frequency = 42.0 + 105.0 * std::exp(-t * 13.0);
                    sample = std::sin(2.0 * 3.14159265358979323846 * frequency * t) * std::exp(-t * 10.0);
                } else if (voice.kind == Voice::Kind::Snare) {
                    sample = (rawNoise * 0.82 + std::sin(2.0 * 3.14159265358979323846 * 185.0 * t) * 0.18) * std::exp(-t * 17.0);
                } else {
                    sample = (rawNoise - previousNoise * 0.72) * std::exp(-t * 42.0) * 0.7;
                }
                previousNoise = rawNoise;
                const double attack = std::min(1.0, t / 0.006);
                const double release = std::min(1.0, std::max(0.0, (localDuration - t) / 0.025));
                mix[index] += static_cast<float>(sample * std::min(attack, release) * voice.volume * volume_);
            }
        }
        pcm.resize(frames * 2u);
        for (std::size_t i = 0; i < frames; ++i) {
            const double scaled = std::clamp(static_cast<double>(mix[i]), -1.0, 1.0);
            const auto value = static_cast<std::int16_t>(scaled < 0.0 ? scaled * 32768.0 : scaled * 32767.0);
            pcm[i * 2u] = value;
            pcm[i * 2u + 1u] = value;
        }
        return true;
    }

    bool renderWav(const std::string& path, std::string& error) const {
        error.clear();
        if (path.empty()) { error = "output path is empty"; return false; }
        std::vector<std::int16_t> pcm;
        if (!renderPcm(pcm, error)) return false;
        if (pcm.size() > std::numeric_limits<std::uint32_t>::max() / 2u) {
            error = "WAV output is too large";
            return false;
        }
        const std::uint32_t dataBytes = static_cast<std::uint32_t>(pcm.size() * 2u);
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        if (!output) { error = "could not create WAV file"; return false; }
        output.write("RIFF", 4);
        write32(output, 36u + dataBytes);
        output.write("WAVEfmt ", 8);
        write32(output, 16u);
        write16(output, 1u);
        write16(output, 2u);
        write32(output, sampleRate);
        write32(output, sampleRate * 4u);
        write16(output, 4u);
        write16(output, 16u);
        output.write("data", 4);
        write32(output, dataBytes);
        for (std::int16_t sample : pcm) {
            const std::uint16_t bits = static_cast<std::uint16_t>(sample);
            output.put(static_cast<char>(bits & 0xffu));
            output.put(static_cast<char>((bits >> 8u) & 0xffu));
        }
        if (!output) { error = "failed while writing WAV data"; return false; }
        return true;
    }

private:
    double bpm_ = 120.0;
    double volume_ = 0.75;
    double cursor_ = 0.0;
    Waveform waveform_ = Waveform::Sine;
    std::vector<Voice> voices_;

    static std::string lower(std::string value) {
        for (char& c : value) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        return value;
    }

    static bool validBeats(double beats) {
        return std::isfinite(beats) && beats > 0.0 && beats <= 64.0;
    }

    static void write16(std::ofstream& out, std::uint16_t value) {
        out.put(static_cast<char>(value & 0xffu));
        out.put(static_cast<char>((value >> 8u) & 0xffu));
    }

    static void write32(std::ofstream& out, std::uint32_t value) {
        write16(out, static_cast<std::uint16_t>(value & 0xffffu));
        write16(out, static_cast<std::uint16_t>((value >> 16u) & 0xffffu));
    }

    static bool noteFrequency(const std::string& raw, double& frequency) {
        const std::string note = lower(raw);
        if (note.size() < 2 || note.size() > 3) return false;
        static const int semitones[7] = {0, 2, 4, 5, 7, 9, 11};
        const std::string letters = "cdefgab";
        const std::size_t position = letters.find(note[0]);
        if (position == std::string::npos) return false;
        int semitone = semitones[position];
        std::size_t octaveAt = 1;
        if (note[1] == '#' || note[1] == 'b') {
            semitone += note[1] == '#' ? 1 : -1;
            octaveAt = 2;
        }
        if (octaveAt >= note.size()) return false;
        int octave = 0;
        try {
            std::size_t used = 0;
            octave = std::stoi(note.substr(octaveAt), &used);
            if (used != note.size() - octaveAt || octave < 0 || octave > 8) return false;
        } catch (...) { return false; }
        const int midi = (octave + 1) * 12 + semitone;
        frequency = 440.0 * std::pow(2.0, (midi - 69) / 12.0);
        return std::isfinite(frequency) && frequency >= 1.0 && frequency <= 20000.0;
    }
};

} // namespace trg::audio
