#include "ui/ui.h"
#include "app_state.h"
#include "imgui.h"

static void DrawSettings(AppState& app) {
    if (!app.showSettings) return;

    ImGui::SetNextWindowSize(ImVec2(350, 200), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Settings", &app.showSettings)) {
        ImGui::Text("Audio");
        ImGui::Separator();
        ImGui::SliderFloat("Volume", &app.volume, 0.0f, 1.0f);
        ImGui::Spacing();
        ImGui::Text("Display");
        ImGui::Separator();
        ImGui::SliderFloat("Brightness", &app.brightness, 0.0f, 1.0f);
        ImGui::ColorEdit3("Background", &app.clearColor.x);
        if (ImGui::Button("Restore defaults")) {
            app = AppState{};
        }
    }

    ImGui::End();
}

static void DrawControlPanel(AppState& app) {
    ImGui::SetNextWindowSize(ImVec2(350, 250), ImGuiCond_FirstUseEver);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse;

    if (ImGui::Begin("Control Panel", nullptr, flags)) {
        ImGui::Checkbox("Enabled", &app.enabled);
        ImGui::Separator();
        ImGui::BeginDisabled(!app.enabled);
        if (ImGui::Button("Increment")) app.counter++;
        ImGui::SameLine();
        if (ImGui::Button("Reset")) app.counter = 0;
        ImGui::EndDisabled();
        ImGui::Text("Counter: %d", app.counter);
        ImGui::Spacing();
        ImGui::Text("Volume: %.0f%%", app.volume * 100);
        ImGui::Text("Brightness: %.0f%%", app.brightness * 100);
        ImGui::Separator();
        if (ImGui::Button("Settings")) app.showSettings = true;
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
        ImGui::Separator();
        ImGui::Checkbox("Diagnostics", &app.showDiagnostics);
    }

    ImGui::End();
}

static void DrawDiagnostics(AppState& app) {
    if (!app.showDiagnostics) return;

    ImGui::SetNextWindowSize(ImVec2(350, 250), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Diagnostics", &app.showDiagnostics)) {
        ImGuiIO &io = ImGui::GetIO();
        ImGui::Text("FPS: %.1f", io.Framerate);
        ImGui::Text("Avg frame time: %.1f ms", 1000.0f/io.Framerate);
        ImGui::Text("Counter: %d", app.counter);
        ImGui::Text("Mouse coordinates: (%d, %d)", (int)io.MousePos.x, (int)io.MousePos.y);
    }

    ImGui::End();
}

void DrawUI(AppState& app) {
    DrawControlPanel(app);
    DrawSettings(app);
    DrawDiagnostics(app);
}