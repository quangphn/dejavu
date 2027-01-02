#include "app_state.h"
#include "ui/ui.h"
#include "platform/gui.h"
#include "audio/player.h"

int main() {
    if (!GUI::Init()) return 1;

    AppState app;
    Audio::Player player;
    player.SetVolume(app.volume);

    while (GUI::PollEvents()) {
        if (!GUI::BeginFrame()) continue;
        DrawUI(app, player);
        GUI::EndFrame(app.clearColor);
    }
    
    GUI::Shutdown();
    return 0;
}