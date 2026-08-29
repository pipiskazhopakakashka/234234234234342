#pragma once
#include "../Imgui/imgui.h"

namespace menu {
    inline bool open = true;

    void render() {
        if (!open) return;

        ImGui::Begin("Setuping", &open);
        ImGui::End();
    }
}
