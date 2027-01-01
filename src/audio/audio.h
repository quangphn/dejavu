#pragma once

namespace Audio {
    bool Init();
    void Shutdown(); 

    void Play(const char* path);
    // void Pause();
    // void Resume();
    // void Stop();

    // void SetVolume(float volume);
    // void Seek(float seconds);

    // bool IsPlaying();
    // float GetPosition();
    // float GetDuration();

    void Mp3ToWav(const char* source, const char* dest);
}