#include "imgui.h"
#include <iostream>

namespace ImGui {
    bool CreateContext() { return true; }
    void DestroyContext() {}
    void NewFrame() {}
    void Render() {}
    void EndFrame() {}
    
    bool Begin(const char* name, bool* p_open, ImGuiWindowFlags flags) { return true; }
    void End() {}
    void Text(const char* fmt, ...) {}
    bool Button(const char* label, const ImVec2& size) { return false; }
    void Checkbox(const char* label, bool* v) {}
}
