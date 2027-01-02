#define NOMINMAX
#define MINIAUDIO_IMPLEMENTATION

#include "audio/player.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

Audio::Player::Player() {
    ma_result result = ma_engine_init(nullptr, &engine);

    if (result != MA_SUCCESS) {
        throw std::runtime_error("Failed to initialise audio engine");
    }
}

Audio::Player::~Player() {
    UnloadSound();
    ma_engine_uninit(&engine);
}

void Audio::Player::UnloadSound() {
    if (!soundLoaded) return;
    ma_sound_uninit(&sound);
    soundLoaded = false;
}

void Audio::Player::Play(const char* path) {
    if (!path) return;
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

void Audio::Player::Pause() {
    if (!soundLoaded) return;
    ma_sound_stop(&sound);
}

void Audio::Player::Resume() {
    if (!soundLoaded) return;
    if (ma_sound_at_end(&sound)) {
        ma_sound_seek_to_pcm_frame(&sound, 0);
    }
    ma_sound_start(&sound);
}

void Audio::Player::Stop() {
    if (!soundLoaded) return;
    ma_sound_stop(&sound);
    ma_sound_seek_to_pcm_frame(&sound, 0);
}

void Audio::Player::SetVolume(float volume) {
    volume = std::clamp(volume, 0.0f, 1.0f);
    ma_engine_set_volume(&engine, volume);
}

bool Audio::Player::IsPlaying() const {
    if (!soundLoaded) return false;
    return ma_sound_is_playing(&sound);
}

float Audio::Player::GetPosition() const {
    if (!soundLoaded) return 0.0f;
    float position = 0.0f;
    if (ma_sound_get_cursor_in_seconds(&sound, &position) != MA_SUCCESS) {
        return 0.0f;
    } 
    return position;
}

float Audio::Player::GetDuration() const {
    if (!soundLoaded) return 0.0f;
    float duration = 0.0f;
    if (ma_sound_get_length_in_seconds(&sound, &duration) != MA_SUCCESS) {
        return 0.0f;
    } 
    return duration;
}

void Audio::Player::Seek(float seconds) {
    if (!soundLoaded) return;
    const float duration = GetDuration();
    if (duration <= 0.0f) return;
    seconds = std::clamp(seconds, 0.0f, duration);
    ma_result result = ma_sound_seek_to_second(&sound, seconds);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to seek: " << ma_result_description(result) << "\n";
    }
}