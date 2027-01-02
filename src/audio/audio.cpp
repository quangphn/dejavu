#include "audio/audio.h"
#include "platform/paths.h"

#define NOMINMAX
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <algorithm>
#include <format>
#include <iostream>
#include <cstdlib>

static ma_engine engine;
static ma_sound sound;

static bool engineInitialised = false;
static bool soundLoaded = false;

bool Audio::Init() {
    if (engineInitialised) return true;

    ma_result result = ma_engine_init(nullptr, &engine);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to initialise audio engine\n";
        return false;
    }
    engineInitialised = true;
    return true;
}

static void UnloadSound() {
    if (!soundLoaded) return;
    ma_sound_uninit(&sound);
    soundLoaded = false;
}

void Audio::Shutdown() {
    if (!engineInitialised) return;
    UnloadSound();
    ma_engine_uninit(&engine);
    engineInitialised = false;
}

void Audio::Play(const char* path) {
    if (!engineInitialised || !path) return;
    UnloadSound();
    ma_result result = ma_sound_init_from_file(&engine, path, MA_SOUND_FLAG_STREAM, nullptr, nullptr, &sound);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to load " << path << "\n";
        return;
    }
    soundLoaded = true;
    result = ma_sound_start(&sound);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to play " << path << "\n";
        UnloadSound();
    }
}

void Audio::Pause() {
    if (!soundLoaded) return;
    ma_sound_stop(&sound);
}

void Audio::Resume() {
    if (!soundLoaded) return;
    if (ma_sound_at_end(&sound)) {
        ma_sound_seek_to_pcm_frame(&sound, 0);
    }
    ma_sound_start(&sound);
}

void Audio::Stop() {
    if (!soundLoaded) return;
    ma_sound_stop(&sound);
    ma_sound_seek_to_pcm_frame(&sound, 0);
}

void Audio::SetVolume(float volume) {
    if (!engineInitialised) return;
    volume = std::clamp(volume, 0.0f, 1.0f);
    ma_engine_set_volume(&engine, volume);
}

bool Audio::IsPlaying() {
    if (!soundLoaded) return false;
    return ma_sound_is_playing(&sound);
}

float Audio::GetPosition() {
    if (!soundLoaded) return 0.0f;
    float position = 0.0f;
    if (ma_sound_get_cursor_in_seconds(&sound, &position) != MA_SUCCESS) {
        return 0.0f;
    } 
    return position;
}

float Audio::GetDuration() {
    if (!soundLoaded) return 0.0f;
    float duration = 0.0f;
    if (ma_sound_get_length_in_seconds(&sound, &duration) != MA_SUCCESS) {
        return 0.0f;
    } 
    return duration;
}

void Audio::Seek(float seconds) {
    if (!soundLoaded) return;
    const float duration = GetDuration();
    if (duration <= 0.0f) return;
    seconds = std::clamp(seconds, 0.0f, duration);
    ma_result result = ma_sound_seek_to_second(&sound, seconds);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to seek: " << ma_result_description(result) << "\n";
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