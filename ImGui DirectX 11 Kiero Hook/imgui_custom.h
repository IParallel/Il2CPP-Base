#pragma once
#include "imgui/imgui.h"
#include "input_util.h"
namespace ImGuiC {
	void Hotkey(const char* label, KeyBind& key) noexcept;
}