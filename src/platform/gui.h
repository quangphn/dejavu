#pragma once

struct ImVec4;

namespace GUI
{
    bool Init();
    bool PollEvents();
    bool BeginFrame();
    void EndFrame(const ImVec4& clearColor);
    void Shutdown();
}