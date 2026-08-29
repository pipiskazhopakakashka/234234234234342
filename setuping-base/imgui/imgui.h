#pragma once
#include <stdint.h>
#include <stddef.h>

namespace ImGui {
    struct ImVec2 { float x, y; };
    struct ImVec4 { float x, y, z, w; };
    typedef int ImGuiWindowFlags;
    
    bool CreateContext();
    void DestroyContext();
    void NewFrame();
    void Render();
    void EndFrame();
    
    bool Begin(const char* name, bool* p_open = NULL, ImGuiWindowFlags flags = 0);
    void End();
    void Text(const char* fmt, ...);
    bool Button(const char* label, const ImVec2& size = {0,0});
    void Checkbox(const char* label, bool* v);
}
