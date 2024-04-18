#include "imgui_custom.h"
#include "Config.h"
void ImGuiC::Hotkey(const char* label, KeyBind& key) noexcept
{
    static bool isActive = false;

    ImGui::TextUnformatted(label);
    ImGui::SameLine();
    if (ImGui::Button((isActive ? "..." : key.toString()), ImVec2{ 100, 0 })) {
        isActive = true;
    }

    if (isActive) {
        if (key.setToPressedKey()) {
            isActive = false;
            config.Save();
        }
    }
}