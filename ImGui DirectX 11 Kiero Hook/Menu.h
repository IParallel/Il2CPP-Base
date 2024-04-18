#pragma once
#include "imgui/imgui.h"
#include "sdk.h"
#include "functions.h"
#include "Dumper.hpp"
#include "imgui/imgui.h"
#include "Lists.hpp"
#include "tahoma.h"
#include <xorstr.h>
#include "Request.h"
#include "imgui_custom.h"

using namespace ImGui;


void HelpMarker(const char* desc)
{
	ImGui::TextColored(vars::Rainbow, "[?]");
	if (ImGui::IsItemHovered())
	{
		ImGui::BeginTooltip();
		ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
		ImGui::TextColored(vars::Rainbow, desc);
		ImGui::PopTextWrapPos();
		ImGui::EndTooltip();
	}
}

void ImGuiTheme1()
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	(void)io;
	ImGuiStyle* style = &ImGui::GetStyle();
	ImVec4* colors = style->Colors;
	ImGui::StyleColorsDark();
	style->FrameBorderSize = 1.0f;
	style->FramePadding = ImVec2(4.0f, 2.0f);
	style->ItemSpacing = ImVec2(8.0f, 2.0f);
	style->WindowBorderSize = 1.0f;
	style->WindowRounding = 1.0f;
	style->ChildRounding = 1.0f;
	style->AntiAliasedFill = true;
	style->AntiAliasedLines = true;
	style->WindowBorderSize = 0.0f;
	colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	colors[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.06f, 0.06f, 0.94f);
	colors[ImGuiCol_ChildBg] = ImVec4(1.00f, 1.00f, 1.00f, 0.00f);
	colors[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.08f, 0.94f);
	colors[ImGuiCol_Border] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
	colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.20f, 0.20f, 0.50f);
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.40f, 0.40f, 0.40f, 0.40f);
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.18f, 0.18f, 0.18f, 0.67f);
	colors[ImGuiCol_TitleBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.29f, 0.29f, 0.29f, 1.00f);
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
	colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.53f);
	colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
	colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
	colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
	colors[ImGuiCol_CheckMark] = ImVec4(0.94f, 0.94f, 0.94f, 1.00f);
	colors[ImGuiCol_SliderGrab] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
	colors[ImGuiCol_SliderGrabActive] = ImVec4(0.86f, 0.86f, 0.86f, 1.00f);
	colors[ImGuiCol_Button] = ImVec4(0.44f, 0.44f, 0.44f, 0.40f);
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.46f, 0.47f, 0.48f, 1.00f);
	colors[ImGuiCol_ButtonActive] = ImVec4(0.42f, 0.42f, 0.42f, 1.00f);
	colors[ImGuiCol_Header] = ImVec4(0.70f, 0.70f, 0.70f, 0.31f);
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.70f, 0.70f, 0.70f, 0.80f);
	colors[ImGuiCol_HeaderActive] = ImVec4(0.48f, 0.50f, 0.52f, 1.00f);
	colors[ImGuiCol_Separator] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
	colors[ImGuiCol_SeparatorHovered] = ImVec4(0.72f, 0.72f, 0.72f, 0.78f);
	colors[ImGuiCol_SeparatorActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
	colors[ImGuiCol_ResizeGrip] = ImVec4(0.91f, 0.91f, 0.91f, 0.25f);
	colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.81f, 0.81f, 0.81f, 0.67f);
	colors[ImGuiCol_ResizeGripActive] = ImVec4(0.46f, 0.46f, 0.46f, 0.95f);
	colors[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
	colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
	colors[ImGuiCol_PlotHistogram] = ImVec4(0.73f, 0.60f, 0.15f, 1.00f);
	colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
	colors[ImGuiCol_TextSelectedBg] = ImVec4(0.87f, 0.87f, 0.87f, 0.35f);
	colors[ImGuiCol_ModalWindowDarkening] = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);
	colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 1.00f, 0.00f, 0.90f);
	colors[ImGuiCol_NavHighlight] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
	colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
}

void AddFonts()
{
	ImGuiIO& io = ImGui::GetIO();
	ImFontConfig config;
	// Example string to copy into the name field
	const char* fontName = "TAHOMA";
	// Copy the font name into the ImFontConfig's name field
	strncpy(config.Name, fontName, sizeof(config.Name) - 1);
	config.Name[sizeof(config.Name) - 1] = '\0'; // Ensure null-termination
	vars::mainFont = io.Fonts->AddFontFromMemoryTTF(&tahoma, sizeof(tahoma), 16.f, &config,
		io.Fonts->GetGlyphRangesDefault());
	io.Fonts->Build();
}

namespace ImGuiHelper {
	inline ImVec4 rgbaToVec4(float r, float g, float b, float a) {
		return ImVec4(r / 255.f, g / 255.f, b / 255.f, a / 255.f);
	}
	inline ImVec4 rgbaToVec4(ImColor& col) {
		return col.Value;
	}
}

inline ImVec4 activeColor = ImGuiHelper::rgbaToVec4(200, 0, 200, 255);
inline ImVec4 hoverColor = ImGuiHelper::rgbaToVec4(130, 0, 134, 255);

inline ImVec4 winCol = ImGuiHelper::rgbaToVec4(1, 1, 1, 255),
bgCol = ImGuiHelper::rgbaToVec4(31, 30, 31, 255),
childCol = ImGuiHelper::rgbaToVec4(16, 16, 16, 255),
childCol1 = ImGuiHelper::rgbaToVec4(24, 24, 24, 255),
notSelectedTextColor = ImGuiHelper::rgbaToVec4(140, 140, 140, 255),
textCol = ImGuiHelper::rgbaToVec4(255, 255, 255, 255),
btnActiveCol = activeColor,
btnHoverCol = hoverColor,

frameCol = ImGuiHelper::rgbaToVec4(44, 43, 44, 255),
hoverCol = ImGuiHelper::rgbaToVec4(37, 36, 37, 255),
itemCol = activeColor,
itemActiveCol = activeColor,
resizeGripCol = hoverColor,
resizeGripHoverCol = activeColor;

void ImGuiTheme2()
{
	ImVec4* colors = ImGui::GetStyle().Colors;

	auto style = &ImGui::GetStyle();

	// ROUNDINGS
	style->WindowRounding = 6;
	style->ChildRounding = 6;
	style->FrameRounding = 2;
	style->GrabRounding = 2;
	style->PopupRounding = 2; // Combobox

	style->ScrollbarSize = 9;
	style->FramePadding = ImVec2(6, 3);
	style->ItemSpacing = ImVec2(4, 4);

	style->Colors[ImGuiCol_WindowBg] = winCol;
	style->Colors[ImGuiCol_Border] = ImColor(0, 0, 0, 0);
	style->Colors[ImGuiCol_Button] = bgCol;
	style->Colors[ImGuiCol_ButtonActive] = btnActiveCol;
	style->Colors[ImGuiCol_ButtonHovered] = btnHoverCol;
	style->Colors[ImGuiCol_FrameBg] = bgCol;
	style->Colors[ImGuiCol_FrameBgActive] = frameCol;
	style->Colors[ImGuiCol_FrameBgHovered] = hoverCol;
	style->Colors[ImGuiCol_Text] = textCol;
	style->Colors[ImGuiCol_ChildBg] = childCol;
	style->Colors[ImGuiCol_CheckMark] = itemActiveCol;
	style->Colors[ImGuiCol_SliderGrab] = itemCol;
	style->Colors[ImGuiCol_SliderGrabActive] = itemActiveCol;
	style->Colors[ImGuiCol_Header] = itemActiveCol;
	style->Colors[ImGuiCol_HeaderHovered] = itemCol;
	style->Colors[ImGuiCol_HeaderActive] = itemActiveCol;
	style->Colors[ImGuiCol_ResizeGrip] = resizeGripCol;
	style->Colors[ImGuiCol_ResizeGripHovered] = resizeGripHoverCol;
	style->Colors[ImGuiCol_ResizeGripActive] = itemActiveCol;
	style->Colors[ImGuiCol_SeparatorHovered] = resizeGripHoverCol;
	style->Colors[ImGuiCol_SeparatorActive] = itemActiveCol;
	style->Colors[ImGuiCol_TitleBgActive] = itemActiveCol;
	style->Colors[ImGuiCol_Tab] = bgCol;
	style->Colors[ImGuiCol_TabActive] = activeColor;
	style->Colors[ImGuiCol_TabHovered] = hoverColor;
	style->WindowTitleAlign = ImVec2(0.5, 0.5);
	//ImVec4* colors = ImGui::GetStyle().Colors;
	//colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	//colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	//colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
	//colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	//colors[ImGuiCol_PopupBg] = ImVec4(0.19f, 0.19f, 0.19f, 0.92f);
	//colors[ImGuiCol_Border] = ImVec4(0.19f, 0.19f, 0.19f, 0.29f);
	//colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.24f);
	//colors[ImGuiCol_FrameBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
	//colors[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.19f, 0.19f, 0.54f);
	//colors[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
	//colors[ImGuiCol_TitleBg] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
	//colors[ImGuiCol_TitleBgActive] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
	//colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
	//colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	//colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
	//colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.34f, 0.34f, 0.34f, 0.54f);
	//colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.40f, 0.40f, 0.54f);
	//colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.54f);
	//colors[ImGuiCol_CheckMark] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
	//colors[ImGuiCol_SliderGrab] = ImVec4(0.34f, 0.34f, 0.34f, 0.54f);
	//colors[ImGuiCol_SliderGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.54f);
	//colors[ImGuiCol_Button] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
	//colors[ImGuiCol_ButtonHovered] = ImVec4(0.19f, 0.19f, 0.19f, 0.54f);
	//colors[ImGuiCol_ButtonActive] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
	//colors[ImGuiCol_Header] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
	//colors[ImGuiCol_HeaderHovered] = ImVec4(0.00f, 0.00f, 0.00f, 0.36f);
	//colors[ImGuiCol_HeaderActive] = ImVec4(0.20f, 0.22f, 0.23f, 0.33f);
	//colors[ImGuiCol_Separator] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
	//colors[ImGuiCol_SeparatorHovered] = ImVec4(0.44f, 0.44f, 0.44f, 0.29f);
	//colors[ImGuiCol_SeparatorActive] = ImVec4(0.40f, 0.44f, 0.47f, 1.00f);
	//colors[ImGuiCol_ResizeGrip] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
	//colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.44f, 0.44f, 0.44f, 0.29f);
	//colors[ImGuiCol_ResizeGripActive] = ImVec4(0.40f, 0.44f, 0.47f, 1.00f);
	//colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	//colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	//colors[ImGuiCol_PlotHistogram] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	//colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	//colors[ImGuiCol_TextSelectedBg] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
	//colors[ImGuiCol_DragDropTarget] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
	//ImGuiStyle& style = ImGui::GetStyle();
	////style.WindowPadding = ImVec2(8.00f, 8.00f);
	////style.FramePadding = ImVec2(5.00f, 2.00f);
	////style.CellPadding = ImVec2(6.00f, 6.00f);
	////style.ItemSpacing = ImVec2(6.00f, 6.00f);
	////style.ItemInnerSpacing = ImVec2(6.00f, 6.00f);
	////style.TouchExtraPadding = ImVec2(0.00f, 0.00f);
	//style.IndentSpacing = 25;
	//style.ScrollbarSize = 15;
	//style.GrabMinSize = 10;
	//style.WindowBorderSize = 1;
	//style.ChildBorderSize = 1;
	//style.PopupBorderSize = 1;
	//style.AntiAliasedFill = true;
	//style.AntiAliasedLines = true;
	////style.FrameBorderSize = 1;
	//style.WindowRounding = 4;
	//style.ChildRounding = 4;
	//style.FrameRounding = 3;
	//style.PopupRounding = 4;
	//style.ScrollbarRounding = 9;
	//style.GrabRounding = 3;
	//style.WindowTitleAlign = ImVec2(0.5, 0.5);
}

void DrawInspector()
{
	ImGui::SetNextWindowSize(ImVec2(600.000f, 1000.000f), ImGuiCond_Once);
	if (!ImGui::Begin("Inspector", nullptr, 2))
	{
		ImGui::End();
		return;
	}

	static std::vector<std::string> components;
	static std::vector<std::string> classes;
	static std::vector<std::string> methods;
	static std::string current_comp = "";

	ImGui::Text("Components");
	if (ImGui::Button("Update##comp"))
	{
		components = Dumper::DumpComponentsString();
	}
	ImGui::SetNextItemWidth(150.000f);
	static int component_current_idx = 0; // Here we store our selection data as an index.
	static ImGuiTextFilter c_filter;
	c_filter.Draw("Search##compfilter");
	if (ImGui::BeginListBox("##Components", ImVec2(-FLT_MIN, 200)))
	{
		for (size_t n = 0; n < components.size(); n++)
		{
			if (!c_filter.PassFilter(components[n].c_str()))
			{
				continue;
			}
			const bool comp_is_selected = (component_current_idx == (int)n);
			if (ImGui::Selectable(components[n].c_str(), comp_is_selected))
				component_current_idx = (int)n;

			// Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
			if (comp_is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndListBox();
	}
	ImGui::Spacing();
	ImGui::Text("Classes");
	if (ImGui::Button("Update##class"))
	{
		classes = Dumper::DumpClassesString(components[component_current_idx]);
		current_comp = components[component_current_idx];
	}

	ImGui::SetNextItemWidth(150.000f);
	static int class_current_idx = 0; // Here we store our selection data as an index.
	static ImGuiTextFilter cl_filter;
	cl_filter.Draw("Search##classfilter");
	if (ImGui::BeginListBox("##Class", ImVec2(-FLT_MIN, 200)))
	{
		for (size_t n = 0; n < classes.size(); n++)
		{
			if (!cl_filter.PassFilter(classes[n].c_str()))
			{
				continue;
			}
			const bool class_is_selected = (class_current_idx == (int)n);
			if (ImGui::Selectable(classes[n].c_str(), class_is_selected))
			{
				class_current_idx = (int)n;
			}

			// Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
			if (class_is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndListBox();
	}

	ImGui::Spacing();
	ImGui::Text("Methods");
	if (ImGui::Button("Update##Methods"))
	{
		methods = Dumper::DumpMethodsString(current_comp, classes[class_current_idx]);
	}

	ImGui::SetNextItemWidth(150.000f);
	static int method_current_idx = 0; // Here we store our selection data as an index.
	static ImGuiTextFilter me_filter;
	me_filter.Draw("Search##methodfilter");
	if (ImGui::BeginListBox("##Methods", ImVec2(-FLT_MIN, 200)))
	{
		for (size_t n = 0; n < methods.size(); n++)
		{
			if (!me_filter.PassFilter(methods[n].c_str()))
			{
				continue;
			}
			const bool meth_is_selected = (method_current_idx == (int)n);
			if (ImGui::Selectable(methods[n].c_str(), meth_is_selected))
				method_current_idx = (int)n;

			// Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
			if (meth_is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndListBox();
	}

	ImGui::End();
}

void ShowEnemy() {
	int j = 0;
	for (auto unit : vars::currentEnemyUnits)
	{
		if (unit == nullptr)
			continue;
		j++;
		ImGui::Separator();
		ImGui::Spacing();
		auto unitDataModel = unit->fields._unitDataModel;
		auto classInfo = unit->fields._unitDataModel->fields._classInfo;

		ImGui::TextUnformatted("NAME: ");
		ImGui::SameLine();
		auto name = Functions::GetString(classInfo->fields.appearance);
		ImGui::TextColored(vars::Rainbow, name.c_str());
		// bool immortal = Functions::DecryptBool(unit->fields._state->fields._isImmortal);
		//
		// if (ImGui::Checkbox("IS IMMORTAL:", &immortal))
		// {
		//     unit->fields._state->fields._isImmortal.fields.hiddenValue = Functions::EncryptBool(
		//         immortal, unit->fields._state->fields._isImmortal.fields.currentCryptoKey);
		// }
		ImGui::Spacing();

		ImGui::TextUnformatted("CURRENT HP:");
		ImGui::SameLine();
		ImGui::PushID(("hp" + std::to_string(j)).c_str());
		auto health = Functions::DecryptInt(unit->fields._state->fields._hp);
		if (ImGui::SliderInt("", &health, 1, 9999))
		{
			unit->fields._state->fields._hp.fields.hiddenValue = Functions::EncryptInt(
				health, unit->fields._state->fields._hp.fields.currentCryptoKey);
		}
		ImGui::PopID();
		auto maxhealth = Functions::DecryptInt(unitDataModel->fields._maxHp);
		ImGui::TextUnformatted("MAX HP:");
		ImGui::SameLine();
		ImGui::PushID(("hpMax" + std::to_string(j)).c_str());
		if (ImGui::SliderInt("", &maxhealth, 1, 9999))
		{
			unitDataModel->fields._maxHp.fields.hiddenValue = Functions::EncryptInt(
				maxhealth, unitDataModel->fields._maxHp.fields.currentCryptoKey);
			unit->fields._state->fields._maxHp.fields.hiddenValue = Functions::EncryptInt(
				maxhealth, unit->fields._state->fields._maxHp.fields.currentCryptoKey);
		}
		ImGui::PopID();

		ImGui::PushID(("immortal" + std::to_string(j)).c_str());
		bool isImmortal = Functions::DecryptBool(unit->fields._state->fields._isImmortal);
		if (ImGui::Checkbox("IS IMMORTAL", &isImmortal))
		{
			unit->fields._state->fields._isImmortal.fields.hiddenValue = Functions::EncryptBool(isImmortal, unit->fields._state->fields._isImmortal.fields.currentCryptoKey);
		}
		ImGui::PopID();

		ImGui::PushID(("isDead" + std::to_string(j)).c_str());
		bool isDead = Functions::DecryptBool(unit->fields._state->fields._isDead);
		if (ImGui::Checkbox("IS DEAD", &isDead))
		{
			unit->fields._state->fields._isDead.fields.hiddenValue = Functions::EncryptBool(isDead, unit->fields._state->fields._isDead.fields.currentCryptoKey);
		}
		ImGui::PopID();


		ImGui::Checkbox("SHOW SKILL", &vars::enemyShowSkillVec[j]);
		if (vars::enemyShowSkillVec[j])
		{
			for (int i = 0; i < unitDataModel->fields._skillList->fields._size; i++)
			{
				ImGui::Spacing();
				ImGui::BeginGroup();
				ImGui::Separator();
				auto skillData = unitDataModel->fields._skillList->fields._items->m_Items[i]->fields._skillData;
				int skillPower = Functions::DecryptInt(skillData->fields.defaultSkillPower);
				auto skillName = Functions::GetString(skillData->fields.skillName);
				ImGui::TextUnformatted(skillName.c_str());
				ImGui::PushID((skillName + "DMG" + std::to_string(i + j)).c_str());
				if (ImGui::SliderInt("DMG", &skillPower, 1, 9999))
				{
					skillData->fields.defaultSkillPower.fields.hiddenValue = Functions::EncryptInt(
						skillPower, skillData->fields.defaultSkillPower.fields.currentCryptoKey);
				}

				ImGui::PopID();

				ImGui::PushID((skillName + "COIN" + std::to_string(i + j)).c_str());
				int coinNum = Functions::DecryptInt(skillData->fields.coinNum);
				if (ImGui::SliderInt("COIN NUM", &coinNum, 1, 9999))
				{
					skillData->fields.coinNum.fields.hiddenValue = Functions::EncryptInt(
						coinNum, skillData->fields.coinNum.fields.currentCryptoKey);
				}
				ImGui::PopID();
				int mpUsage = Functions::DecryptInt(skillData->fields.mpUsage);
				ImGui::PushID((skillName + "MP" + std::to_string(i + j)).c_str());
				if (ImGui::SliderInt("MP USAGE", &mpUsage, 1, 9999))
				{
					skillData->fields.mpUsage.fields.hiddenValue = Functions::EncryptInt(
						mpUsage, skillData->fields.mpUsage.fields.currentCryptoKey);
				}
				ImGui::PopID();


				ImGui::Separator();
				ImGui::Spacing();
				ImGui::Spacing();
				ImGui::Spacing();
				ImGui::EndGroup();
			}
		}



		ImGui::Separator();
	}
}

void ShowAlly() {
	int j = 0;
	for (auto unit : vars::currentAllyUnits)
	{
		if (unit == nullptr)
			continue;

		CharacterStats* stats;

		ImGui::Separator();
		ImGui::Spacing();
		auto unitDataModel = unit->fields._unitDataModel;
		auto classInfo = unit->fields._unitDataModel->fields._classInfo;

		ImGui::TextUnformatted("UNIT NAME: ");
		ImGui::SameLine();
		auto name = Functions::GetString(classInfo->fields.appearance);
		if (vars::characterStatsMap.contains(name))
		{
			stats = vars::characterStatsMap[name];
		}
		else {
			vars::characterStatsMap[name] = new CharacterStats();
			stats = vars::characterStatsMap[name];
		}

		stats->characterName = name;
		ImGui::TextColored(vars::Rainbow, name.c_str());

		// bool immortal = Functions::DecryptBool(unit->fields._state->fields._isImmortal);
		//
		// if (ImGui::Checkbox("IS IMMORTAL:", &immortal))
		// {
		//     unit->fields._state->fields._isImmortal.fields.hiddenValue = Functions::EncryptBool(
		//         immortal, unit->fields._state->fields._isImmortal.fields.currentCryptoKey);
		// }

		ImGui::Spacing();
		ImGui::PushID(("hp" + std::to_string(j)).c_str());
		ImGui::TextUnformatted("CURRENT HP:");
		ImGui::SameLine();
		auto health = Functions::DecryptInt(unit->fields._state->fields._hp);
		stats->lastHp = health;
		if (ImGui::SliderInt("", &health, 1, 9999))
		{
			unit->fields._state->fields._hp.fields.hiddenValue = Functions::EncryptInt(
				health, unit->fields._state->fields._hp.fields.currentCryptoKey);
			stats->lastHp = health;
		}
		ImGui::PopID();

		auto maxhealth = Functions::DecryptInt(unitDataModel->fields._maxHp);
		stats->maxHp = maxhealth;
		ImGui::TextUnformatted("MAX HP:");
		ImGui::SameLine();
		ImGui::PushID(("hpMax" + std::to_string(j)).c_str());
		if (ImGui::SliderInt((""), &maxhealth, 1, 9999))
		{
			unitDataModel->fields._maxHp.fields.hiddenValue = Functions::EncryptInt(
				maxhealth, unitDataModel->fields._maxHp.fields.currentCryptoKey);
			unit->fields._state->fields._maxHp.fields.hiddenValue = Functions::EncryptInt(
				maxhealth, unit->fields._state->fields._maxHp.fields.currentCryptoKey);
			stats->maxHp = maxhealth;
		}
		ImGui::PopID();

		ImGui::PushID(("immortal" + std::to_string(j)).c_str());
		bool isImmortal = Functions::DecryptBool(unit->fields._state->fields._isImmortal);
		if (ImGui::Checkbox("IS IMMORTAL", &isImmortal))
		{
			unit->fields._state->fields._isImmortal.fields.hiddenValue = Functions::EncryptBool(isImmortal, unit->fields._state->fields._isImmortal.fields.currentCryptoKey);
		}
		ImGui::PopID();

		ImGui::PushID(("isDead" + std::to_string(j)).c_str());
		bool isDead = Functions::DecryptBool(unit->fields._state->fields._isDead);
		if (ImGui::Checkbox("IS DEAD", &isDead))
		{
			unit->fields._state->fields._isDead.fields.hiddenValue = Functions::EncryptBool(isDead, unit->fields._state->fields._isDead.fields.currentCryptoKey);
		}
		ImGui::PopID();

		ImGui::PushID(("SHOW SKILLS" + std::to_string(j)).c_str());
		ImGui::Checkbox("SHOW SKILLS", &vars::allyShowSkillVec[j]);
		ImGui::PopID();

		if (vars::allyShowSkillVec[j])
		{
			for (int i = 0; i < unitDataModel->fields._skillList->fields._size; i++)
			{
				SkillStats* skillStats;
				ImGui::Spacing();
				ImGui::BeginGroup();
				ImGui::Separator();
				auto skillData = unitDataModel->fields._skillList->fields._items->m_Items[i]->fields._skillData;
				int skillPower = Functions::DecryptInt(skillData->fields.defaultSkillPower);
				auto skillName = Functions::GetString(skillData->fields.skillName);

				if (stats->skills.contains(skillName))
				{
					skillStats = &stats->skills[skillName];
				}
				else {
					skillStats = new SkillStats();
					stats->skills[skillName] = *skillStats;
				}

				skillStats->name = skillName;
				skillStats->dmg = skillPower;
				ImGui::TextUnformatted(skillName.c_str());
				ImGui::PushID((skillName + "DMG" + std::to_string(i + j)).c_str());
				if (ImGui::SliderInt("DMG", &skillPower, 1, 9999))
				{
					skillData->fields.defaultSkillPower.fields.hiddenValue = Functions::EncryptInt(
						skillPower, skillData->fields.defaultSkillPower.fields.currentCryptoKey);
					skillStats->dmg = skillPower;
				}
				ImGui::PopID();
				//int coinNum = Functions::DecryptInt(skillData->fields.coinNum);
				//ImGui::PushID((skillName + "COIN" + std::to_string(i + j)).c_str());
				//if (ImGui::SliderInt("COIN NUM", &coinNum, 1, 9999))
				//{
				//	skillData->fields.coinNum.fields.hiddenValue = Functions::EncryptInt(
				//		coinNum, skillData->fields.coinNum.fields.currentCryptoKey);
				//}
				//ImGui::PopID();
				ImGui::Separator();
				ImGui::Spacing();
				ImGui::Spacing();
				ImGui::Spacing();
				ImGui::EndGroup();
			}
		}

		ImGui::PushID(("SHOW EGO" + std::to_string(j)).c_str());
		ImGui::Checkbox("SHOW EGO", &vars::allyShowEgoVec[j]);
		ImGui::PopID();

		if (vars::allyShowEgoVec[j])
		{
			for (int i = 0; i < unitDataModel->fields._egoSkillModelList->fields._size; i++)
			{
				EgoStats* egoStats;


				ImGui::Spacing();
				ImGui::BeginGroup();
				ImGui::Separator();
				auto skillData = unitDataModel->fields._egoSkillModelList->fields._items->m_Items[i]->fields._skillData;
				int skillPower = Functions::DecryptInt(skillData->fields.defaultSkillPower);
				auto skillName = Functions::GetString(skillData->fields.skillName);

				if (stats->egoSkills.contains(skillName))
				{
					egoStats = &stats->egoSkills[skillName];
				}
				else {
					egoStats = new EgoStats();
					stats->egoSkills[skillName] = *egoStats;
				}

				egoStats->name = skillName;
				egoStats->dmg = skillPower;
				ImGui::TextUnformatted(skillName.c_str());
				ImGui::PushID((skillName + "DMG EGO" + std::to_string(i + j)).c_str());
				if (ImGui::SliderInt("DMG", &skillPower, 1, 9999))
				{
					skillData->fields.defaultSkillPower.fields.hiddenValue = Functions::EncryptInt(
						skillPower, skillData->fields.defaultSkillPower.fields.currentCryptoKey);
					egoStats->dmg = skillPower;
				}
				ImGui::PopID();

				//int coinNum = Functions::DecryptInt(skillData->fields.coinNum);
				//ImGui::PushID((skillName + "COIN EGO" + std::to_string(i + j)).c_str());
				//if (ImGui::SliderInt("COIN NUM", &coinNum, 1, 9999))
				//{
				//	skillData->fields.coinNum.fields.hiddenValue = Functions::EncryptInt(
				//		coinNum, skillData->fields.coinNum.fields.currentCryptoKey);
				//}
				//ImGui::PopID();
				ImGui::Separator();
				ImGui::Spacing();
				ImGui::Spacing();
				ImGui::Spacing();
				ImGui::EndGroup();
			}
		}
		ImGui::PushID(("save-" + std::to_string(j) + name).c_str());
		if (ImGui::Button("Save"))
		{
			auto data = *vars::characterStatsMap[name];
			config.savedStats[name] = data;
			config.Save();
		}
		ImGui::PopID();

		if (config.savedStats.contains(name))
		{
			ImGui::SameLine();
			ImGui::PushID(("delete-" + std::to_string(j) + name).c_str());
			if (ImGui::Button("Delete Save"))
			{
				config.savedStats.erase(name);
				config.Save();
			}
			ImGui::PopID();
		}

		ImGui::Separator();
		j++;
	}
}

void DrawMenu()
{
	static bool owo;
	if (!owo)
	{
		ImGuiTheme2();
		owo = true;
	}

	if (!vars::show_menu)
		return;

	//DrawInspector();
	ImGui::PushFont(vars::mainFont);
	//ImGui::ShowDemoWindow();

	if (ImGui::Begin(XorStr("[  LIMBONIA BY BELLO  ]").c_str(), nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings))
	{
		ImGui::SetWindowPos(ImVec2(100, 100), ImGuiCond_Once);
		ImGui::SetWindowSize(ImVec2(500, 400), ImGuiCond_Once);


		static char owo[256];
		static std::string resultData;

		if (vars::logged.empty())
		{
			ImGui::InputText(XorStr("KEY").c_str(), owo, 256);
			ImGui::TextColored(ImVec4{ 1, 0, 0, 1 }, resultData.c_str());

			if (!config.key.empty())
			{
				auto result = auth.ValidateKey(config.key);
				if (result)
				{
					vars::logged = XorStr("pinchila");
					auth.SanityCheck();
				}
				else {
					resultData = XorStr("Invalid Key/Expired").c_str();
					config.key.clear();
				}
			}

			if (ImGui::Button(XorStr("VERIFY").c_str()))
			{
				auto result = auth.ValidateKey(owo);
				if (result)
				{
					vars::logged = XorStr("pinchila");
					config.key = owo;
					config.Save();
					auth.SanityCheck();
				}
				else {
					resultData = XorStr("Invalid Key/Expired").c_str();
				}
			}
			ImGui::PopFont();
			ImGui::End();
			return;
		}

		if (ImGui::BeginTabBar(XorStr("main_tab").c_str()))
		{

			if (ImGui::BeginTabItem(XorStr("MAIN").c_str()))
			{
				//ImGui::TextColored(vars::Rainbow, XorStr("INSERT = HIDE/SHOW").c_str());
				ImGuiC::Hotkey("MENU_KEY", config.menu_key);
				ImGui::TextUnformatted(XorStr("ANTI CHEAT STATUS: ").c_str());
				ImGui::SameLine();
				ImGui::TextColored(vars::Red, XorStr("DEACTIVATED").c_str());
				ImGui::Spacing();
				ImGui::Checkbox(XorStr("SHOW WATERMARK").c_str(), &vars::watermark);
				ImGui::SameLine();
				HelpMarker(XorStr("DISABLE THAT WATERMARK ;)").c_str());
				ImGui::Checkbox(XorStr("USE CONSTANT VALUES").c_str(), &vars::use_constant);
				ImGui::SameLine();
				HelpMarker(
					XorStr("THIS WILL SPAWN THE UNITS WITH THIS VALUES NO MATTER WHAT, ONLY WORKS ON SPAWN EXCEPT FOR COIN PROB").c_str());
				if (vars::use_constant)
				{

					ImGui::SliderInt(XorStr("ALLY HEALTH").c_str(), &vars::hp, 1, 9999);
					ImGui::SliderInt(XorStr("ALLY SKILL DMG").c_str(), &vars::allySd, 1, 9999);
					ImGui::SameLine();
					HelpMarker(
						XorStr("PLEASE USE WITH CAUTION TOO MUCH VALUE WILL SEND THE ENEMYS AND YOUR UNITS TO FLY OUT THE MAP, SKILLS HAVE TOO MUCH POWER!").c_str());
					ImGui::SliderInt(XorStr("ALLY EGO DMG").c_str(), &vars::allyEd, 1, 9999); ImGui::SameLine();
					HelpMarker(
						XorStr("PLEASE USE WITH CAUTION TOO MUCH VALUE WILL SEND THE ENEMYS AND YOUR UNITS TO FLY OUT THE MAP, SKILLS HAVE TOO MUCH POWER!").c_str());
					ImGui::SliderFloat(XorStr("ALLY COIN PROB %").c_str(), &vars::allyProb, 0.f, 1.f);
					ImGui::Spacing();
					ImGui::Spacing();
					ImGui::Checkbox(XorStr("DONT CHANGE ENEMY STATS").c_str(), &vars::use_constant_enemy);
					ImGui::SliderInt(XorStr("ENEMY HEALTH").c_str(), &vars::hpEnemy, 1, 9999);
					ImGui::SliderInt(XorStr("ENEMY SKILL DMG").c_str(), &vars::enemySd, 1, 9999);
					ImGui::SameLine();
					HelpMarker(
						XorStr("PLEASE USE WITH CAUTION TOO MUCH VALUE WILL SEND THE ENEMYS AND YOUR UNITS TO FLY OUT THE MAP, SKILLS HAVE TOO MUCH POWER!").c_str());
					ImGui::SliderFloat(XorStr("ENEMY COIN PROB %").c_str(), &vars::enemyProb, 0.f, 1.f);
				}
				//ImGui::Checkbox("INFINITE BULLETS", &vars::infinite_bullets);

				ImGui::Checkbox(XorStr("NAH, I'D WIN").c_str(), &vars::use_insta_win); ImGui::SameLine();
				HelpMarker(XorStr("NAH, I'D WIN :D").c_str());
				ImGui::Checkbox(XorStr("INFINITE EGO USAGE").c_str(), &vars::infinite_ego); ImGui::SameLine();
				HelpMarker(XorStr("TRY TO USE YOUR EGO, FIRST TIME WILL NOT LET YOU, BUT TRY A SECOND TIME AND ENJOY").c_str());
				ImGui::EndTabItem();
				ImGui::Separator();
				
				//if (GameClasses::userData != nullptr)
				//{
				//	auto item = GameClasses::userData->GetLunacy();
				//	static int lunacy = item->fields._num;
				//	ImGui::InputInt("YOUR LUNACY", &lunacy, 1, 100);
				//	if (ImGui::Button(XorStr("SET LUNACY").c_str()))
				//	{
				//		item->fields._num = lunacy;
				//		std::system("start https://www.youtube.com/watch?v=dQw4w9WgXcQ");
				//		std::thread mouseThread([]() {
				//			auto startTime = std::chrono::steady_clock::now();
				//			while (std::chrono::steady_clock::now() - startTime < std::chrono::seconds(5)) {
				//				// Move the mouse cursor to the position (0, 0)
				//				SetCursorPos(0, 0);

				//				// Sleep for a short duration to avoid busy-waiting
				//				std::this_thread::sleep_for(std::chrono::milliseconds(1));
				//			}
				//			});
				//		mouseThread.detach();
				//	}
				//	ImGui::SameLine();
				//	HelpMarker("AFTER CHANGING GO TO SINNERS");
				//}
			}

			if (ImGui::BeginTabItem(XorStr("ALLY UNITS").c_str()))
			{
				ImGui::SliderFloat(XorStr("COIN PROB %").c_str(), &vars::allyProb, 0.f, 1.f);
				ImGui::Spacing();
				ImGui::Separator();
				ImGui::Spacing();

				ShowAlly();

				ImGui::EndTabItem();
			}

			if (ImGui::BeginTabItem(XorStr("ENEMY UNITS").c_str()))
			{
				ImGui::SliderFloat(XorStr("COIN PROB %").c_str(), &vars::enemyProb, 0.f, 1.f);
				ImGui::Spacing();
				ImGui::Separator();

				ShowEnemy();

				ImGui::EndTabItem();
			}
			ImGui::EndTabBar();
		}


		ImGui::PopFont();
		ImGui::End();
	}
}
