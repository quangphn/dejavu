#include "audio/audio.h"
#include "platform/paths.h"

#include <format>

void Audio::Mp3ToWav(const char* source, const char* dest) {
    auto ffmpeg = Paths::ExecutableDirectory() / "ffmpeg.exe";
    std::string command = std::format(
        R"("{}" -y -i "{}" -acodec pcm_s16le -ac 1 -ar 11025 "{}")",
        ffmpeg.string(), source, dest
    );
    command = "\"" + command + "\"";
    system(command.c_str());
}

void Audio::Play(const char* path) {
    auto ffplay = Paths::ExecutableDirectory() / "ffplay.exe";
    std::string command = std::format(
        R"("{}" "{}")",
        ffplay.string(), path
    );
    command = "\"" + command + "\"";
    system(command.c_str());
}