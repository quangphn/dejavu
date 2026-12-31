#include "app_state.h"
#include "ui/ui.h"
#include "platform/gui.h"

int main() {
    if (!GUI::Init()) return 1;
    AppState app;
    while (GUI::PollEvents()) {
        if (!GUI::BeginFrame()) continue;
        DrawUI(app);
        GUI::EndFrame(app.clearColor);
    }

    GUI::Shutdown();
    return 0;
}