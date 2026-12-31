#pragma once

#include "imgui.h"

struct AppState {
    bool enabled = false;
    bool showSettings = false;
    bool showDiagnostics = false;

    int counter = 0;

    float volume = 0.5f;
    float brightness = 0.8f;

    ImVec4 clearColor = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);
};