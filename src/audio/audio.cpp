#include "audio/audio.h"
#include "platform/paths.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <format>
#include <iostream>
#include <cstdlib>

static ma_engine engine;
static ma_sound sound;

bool Audio::Init() {
    ma_result result = ma_engine_init(nullptr, &engine);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to initialise audio engine";
        return false;
    }
    return true;
}

void Audio::Shutdown() {
    ma_engine_uninit(&engine);
}

void Audio::Play(const char* path) {
    ma_result result = ma_engine_play_sound(&engine, path, nullptr);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to play " << path;
        ma_engine_uninit(&engine);
    }
}

void Audio::Mp3ToWav(const char* source, const char* dest) {
    auto ffmpeg = Paths::ExecutableDirectory() / "ffmpeg.exe";
    std::string command = std::format(
        R"("{}" -y -i "{}" -acodec pcm_s16le -ac 1 -ar 11025 "{}")",
        ffmpeg.string(), source, dest
    );
    command = "\"" + command + "\"";
    system(command.c_str());
}