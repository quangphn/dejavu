#pragma once

#include "miniaudio.h"

namespace Audio {
    class Player {
    public:
        Player();
        ~Player();

        void Play(const char* path);
        void Pause();
        void Resume();
        void Stop();

        void SetVolume(float volume);
        void Seek(float seconds);

        bool IsPlaying() const;
        float GetPosition() const;
        float GetDuration() const;
    
    private:
        ma_engine engine{};
        ma_sound sound{};

        bool soundLoaded = false;

        void UnloadSound();
    };
}