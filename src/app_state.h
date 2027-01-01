#pragma once

#include "imgui.h"
#include <string>
#include <vector>

struct AppState {
    bool enabled = false;
    bool showSettings = false;
    bool showDiagnostics = false;
    bool showConvert = false;

    std::vector<std::string> inputFiles;
    std::string outputDirectory = "";
    std::vector<std::string> outputFiles;

    int counter = 0;

    float volume = 0.5f;
    float brightness = 0.8f;

    ImVec4 clearColor = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);
};