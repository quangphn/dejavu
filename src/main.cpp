#include "app_state.h"
#include "ui/ui.h"
#include "platform/gui.h"
#include "audio/audio.h"

int main() {
    if (!GUI::Init()) return 1;
    if (!Audio::Init()) {
        GUI::Shutdown();
        return 1;
    }
    AppState app;
    while (GUI::PollEvents()) {
        if (!GUI::BeginFrame()) continue;
        DrawUI(app);
        GUI::EndFrame(app.clearColor);
    }

    Audio::Shutdown();
    GUI::Shutdown();
    return 0;
}