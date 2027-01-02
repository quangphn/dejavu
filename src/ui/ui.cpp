#include "ui/ui.h"
#include "audio/audio.h"
#include "audio/player.h"
#include "app_state.h"
#include "imgui.h"
#include "portable-file-dialogs.h"
#include "IconsFontAwesome5.h"

#include <filesystem>
namespace fs = std::filesystem;

static void DrawSettings(AppState& app, Audio::Player& player) {
    if (!app.showSettings) return;

    ImGui::SetNextWindowSize(ImVec2(350, 200), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Settings", &app.showSettings)) {
        ImGui::Text("Audio");
        ImGui::Separator();
        if (ImGui::SliderFloat("Volume", &app.volume, 0.0f, 1.0f)) {
            player.SetVolume(app.volume);
        }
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
        if (ImGui::Button("Convert")) app.showConvert = true;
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

static void DrawConvertWindow(AppState& app, Audio::Player& player) {
    if (!app.showConvert) return;

    ImGui::SetNextWindowSize(ImVec2(1000, 450), ImGuiCond_Appearing);

    if (ImGui::Begin("Convert from MP3 to WAV", &app.showConvert)) {
        ImGui::SeparatorText("Input");

        if (ImGui::Button("Select MP3 Files")) {
            auto files = pfd::open_file("Select MP3 files", "", {"MP3 Files", "*.mp3"}, pfd::opt::multiselect).result();
            if (!files.empty()) app.inputFiles = files;
        }

        ImGui::SameLine();
        if (ImGui::Button("Clear"))
            app.inputFiles.clear();

        for (const auto& file : app.inputFiles) {
            ImGui::BulletText("%s", file.c_str());
        }

        ImGui::SeparatorText("Output");

        if (ImGui::Button("Select Output Directory")) {
            auto folder = pfd::select_folder("Select output directory").result();
            if (!folder.empty()) app.outputDirectory = folder;
        }

        if (app.outputDirectory.empty()) {
            ImGui::TextDisabled("No directory selected");
        } else {
            ImGui::TextWrapped("%s", app.outputDirectory.c_str());
        }

        ImGui::Separator();

        bool canProcess = !app.inputFiles.empty() && !app.outputDirectory.empty();

        ImGui::BeginDisabled(!canProcess);

        if (ImGui::Button("Process Files")) {
            fs::path outputDir = fs::u8path(app.outputDirectory);
            app.outputFiles.clear();
            for (const auto& file : app.inputFiles) {
                fs::path input = fs::u8path(file);
                fs::path output = outputDir / input.filename();
                output.replace_extension(".wav");
                Audio::Mp3ToWav(input.string().c_str(), output.string().c_str());
                app.outputFiles.push_back(output.string());
            }
        }

        ImGui::EndDisabled();

        for (const auto& file : app.outputFiles) {
            ImGui::PushID(file.c_str());
            const float size = ImGui::GetFrameHeight();
            if (ImGui::Button(ICON_FA_PLAY, ImVec2(size, size))) {
                player.Play(file.c_str());
            }
            ImGui::SameLine();
            ImGui::Text("%s", file.c_str());
            ImGui::PopID();
        }
    }

    ImGui::End();
}

void DrawUI(AppState& app, Audio::Player& player) {
    DrawControlPanel(app);
    DrawSettings(app, player);
    DrawDiagnostics(app);
    DrawConvertWindow(app, player);
}