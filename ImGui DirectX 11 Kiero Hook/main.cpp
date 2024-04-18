#include "includes.h"
#include "Rendering.hpp"
#include "Font.h"
#include "sdk.h"
#include "Menu.h"
#include "Functions.h"
#include "kiero/minhook/include/MinHook.h"
#include "il2cpp_resolver.hpp"
#include "Lists.hpp"
#include "Callback.hpp"
#include <Utils/VFunc.hpp>
#include <iostream>
#include <PaternScan.hpp>
#include <intrin.h>
#include <Request.h>
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);



Present oPresent;
HWND window = NULL;
WNDPROC oWndProc;
ID3D11Device* pDevice = NULL;
ID3D11DeviceContext* pContext = NULL;
ID3D11RenderTargetView* mainRenderTargetView;

void CreateConsole() {
	AllocConsole();
	freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
	freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
}

void initvars() {
	if (IL2CPP::Initialize(true)) {
		printf("[ DEBUG ] Il2Cpp initialized\n");
	}
	else {
		printf("[ DEBUG ] Il2Cpp initialize failed, quitting...");
		Sleep(300);
		exit(0);
	}
	sdk::Base = (uintptr_t)GetModuleHandleA(NULL);
	printf("[ DEBUG ] Base Address: 0x%llX\n", sdk::Base);
	sdk::GameAssembly = (uintptr_t)GetModuleHandleA("GameAssembly.dll");
	printf("[ DEBUG ] GameAssembly Base Address: 0x%llX\n", sdk::GameAssembly);
	sdk::UnityPlayer = (uintptr_t)GetModuleHandleA("UnityPlayer.dll");
	printf("[ DEBUG ] UnityPlayer Base Address: 0x%llX\n", sdk::UnityPlayer);
	printf("----------------------------------------------------------\n");
	printf("\n");
}

void Log(uintptr_t address, const char* name) {
	printf("[ LOG ] %s: 0x%llX\n", name, address);
}
#define DEBUG // undefine in release

bool find_sigs() {
	//Unity::il2cppClass* PlayerMovementClass = IL2CPP::Class::Find("CombatMaster.Battle.Gameplay.Player.PlayerMovement");
	//Offsets::SetTargetRecoil = (uintptr_t)IL2CPP::Class::Utils::GetMethodPointer(PlayerMovementClass, "SetTargetRecoil");

#ifdef DEBUG
	//Log(Offsets::SetTargetRecoil - sdk::GameAssembly, "SetTargetRecoil");
#endif 

	return true;
}

void EnableHooks() {

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::StartDetectionOffsetB), &Functions::StartDetectionAutomatically_h, (LPVOID*)&Functions::StartDetectionAutomatically_o) == MH_OK)
	{
		std::cout << "Hooked CodeStage.AntiCheat.Detectors.InjectionDetector$$StartDetectionAuto\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::StartDetectionOffsetB));
	}
	else {
		std::cout << "Failed Hook: CodeStage.AntiCheat.Detectors.InjectionDetector$$StartDetectionAuto\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::BEOffset), &Functions::BEUpdate_h, (LPVOID*)&Functions::BEUpdate_o) == MH_OK)
	{
		std::cout << "Hooked BattleyeManager$$Update\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::BEOffset));
	}
	else {
		std::cout << "Failed Hook: BattleyeManager$$Update\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::StartDetectionOffset), &Functions::StartDetection_h, (LPVOID*)&Functions::StartDetection_o) == MH_OK)
	{
		std::cout << "Hooked CodeStage.AntiCheat.Detectors.InjectionDetector$$StartDetection\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::StartDetectionOffset));
	}
	else {
		std::cout << "Failed Hook: CodeStage.AntiCheat.Detectors.InjectionDetector$$StartDetection\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::StartDetectionOffsetA), &Functions::StartDetectionA_h, (LPVOID*)&Functions::StartDetectionA_o) == MH_OK)
	{
		std::cout << "Hooked CodeStage.AntiCheat.Detectors.InjectionDetector$$StartDetectionA\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::StartDetectionOffsetA));
	}
	else {
		std::cout << "Failed Hook: CodeStage.AntiCheat.Detectors.InjectionDetector$$StartDetectionA\n";
	}


	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::AddUnitOffset), &Functions::AddUnit_h, (LPVOID*)&Functions::AddUnit_o) == MH_OK)
	{
		std::cout << "Hooked BattleObjectManager$$AddUnit\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::AddUnitOffset));
	}
	else {
		std::cout << "Failed Hook: BattleObjectManager$$AddUnit\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::RollCoinOffset), &Functions::RollCoin_h, (LPVOID*)&Functions::RollCoin_o) == MH_OK)
	{
		std::cout << "Hooked CoinModel$$Roll\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::RollCoinOffset));
	}
	else {
		std::cout << "Failed Hook: CoinModel::RollCoin\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::RollCoinActionOffset), &Functions::RollCoinAction_h, (LPVOID*)&Functions::RollCoinAction_o) == MH_OK)
	{
		std::cout << "Hooked CoinModel::RollCoinAction\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::RollCoinActionOffset));
	}
	else {
		std::cout << "Failed Hook: CoinModel::RollCoinAction\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::RollCoinParryOffset), &Functions::RollCoinParry_h, (LPVOID*)&Functions::RollCoinParry_o) == MH_OK)
	{
		std::cout << "Hooked CoinModel::RollCoinParry\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::RollCoinParryOffset));
	}
	else {
		std::cout << "Failed Hook: CoinModel::RollCoinParry\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::OnStageEndOffset), &Functions::OnStageEnd_h, (LPVOID*)&Functions::OnStageEnd_o) == MH_OK)
	{
		std::cout << "Hooked BattleObjectManager::OnStageEnd\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::OnStageEndOffset));
	}
	else {
		std::cout << "Failed Hook: BattleObjectManager::OnStageEnd\n";
	}

	if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::EgoUseQtyOffset), &Functions::GetNeedResourceCount_h, (LPVOID*)&Functions::GetNeedResourceCount_o) == MH_OK)
	{
		std::cout << "Hooked BattleEgoModel$$GetNeedResourceCount\n";
		MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::EgoUseQtyOffset));
	}
	else {
		std::cout << "Failed Hook: BattleEgoModel$$GetNeedResourceCount\n";
	}

	//if (MH_CreateHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::UserDataUpdateOffset), &Functions::UpdateData_h, (LPVOID*)&Functions::UpdateData_o) == MH_OK)
	//{
	//	std::cout << "Hooked UpdateData\n";
	//	MH_EnableHook(reinterpret_cast<LPVOID*>(sdk::GameAssembly + offsets::UserDataUpdateOffset));
	//}
	//else {
	//	std::cout << "Failed Hook: UpdateData\n";
	//}
}

void InitImGui()
{
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;
	io.IniFilename = nullptr;
	ImGui_ImplWin32_Init(window);
	ImGui_ImplDX11_Init(pDevice, pContext);
}

LRESULT __stdcall WndProc(const HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {

	if (true && ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
		return true;
	if (vars::show_menu)
		return true;

	return CallWindowProcA(oWndProc, hWnd, uMsg, wParam, lParam);
}

bool init = false;

void Player_Cache()
{
	while (true)
	{
		if (!vars::initil2cpp)
			continue;
		void* m_pThisThread = IL2CPP::Thread::Attach(IL2CPP::Domain::Get());
		LocalPlayer = NULL;
		PlayerList.clear();
		auto list = Unity::Object::FindObjectsOfType<Unity::CComponent>("UnityEngine.CharacterController");
		for (int i = 0; i < list->m_uMaxLength; i++)
		{
			if (!list->operator[](i)) {
				continue;
			}

			PlayerList.push_back(list->operator[](i)->GetGameObject());
		}

		IL2CPP::Thread::Detach(m_pThisThread);
		Sleep(1000);
	}
}

static DWORD lastShotTime = 0;
static DWORD lasttick = 0;

auto RectFilled(float x0, float y0, float x1, float y1, ImColor color, float rounding, int rounding_corners_flags) -> VOID
{
	auto vList = ImGui::GetBackgroundDrawList();
	vList->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), color, rounding, rounding_corners_flags);
}

auto HealthBar(float x, float y, float w, float h, int phealth, ImColor col) -> VOID
{
	auto vList = ImGui::GetBackgroundDrawList();

	int healthValue = max(0, min(phealth, 100));

	int barColor = ImColor
	(min(510 * (100 - healthValue) / 100, 255), min(510 * healthValue / 100, 255), 25, 255);
	vList->AddRect(ImVec2(x - 1, y - 1), ImVec2(x + w + 1, y + h + 1), col);
	RectFilled(x, y, x + w, y + (((float)h / 100.0f) * (float)phealth), barColor, 0.0f, 0);
}

void renderloop()
{
	DWORD currentTime = GetTickCount64(); // Get current time in milliseconds

	if (!vars::initil2cpp)
		return;

	if (currentTime - lasttick > 5) //  5 ms Timer For Whatever you want to do
	{
		lasttick = currentTime;
	}
}

HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
	void* m_pThisThread = IL2CPP::Thread::Attach(IL2CPP::Domain::Get());

	if (!init)
	{
		if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pDevice)))
		{
			pDevice->GetImmediateContext(&pContext);
			DXGI_SWAP_CHAIN_DESC sd;
			pSwapChain->GetDesc(&sd);
			window = sd.OutputWindow;
			ID3D11Texture2D* pBackBuffer;
			pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
			pDevice->CreateRenderTargetView(pBackBuffer, NULL, &mainRenderTargetView);
			pBackBuffer->Release();
			oWndProc = (WNDPROC)SetWindowLongPtr(window, GWLP_WNDPROC, (LONG_PTR)WndProc);
			InitImGui();
			ImGui::GetIO().Fonts->AddFontDefault();
			ImFontConfig font_cfg;
			font_cfg.GlyphExtraSpacing.x = 1.2;
			gameFont = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(TTSquaresCondensedBold, 14, 14, &font_cfg);
			ImGui::GetIO().Fonts->AddFontDefault();
			// Grab A shader Here If You want
			init = true;
		}

		else
			return oPresent(pSwapChain, SyncInterval, Flags);
	}

	pContext->RSGetViewports(&vars::vps, &vars::viewport);
	vars::screen_size = { vars::viewport.Width, vars::viewport.Height };
	vars::screen_center = { vars::viewport.Width / 2.0f, vars::viewport.Height / 2.0f };

	auto begin_scene = [&]() {
		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		};

	static bool fonts;

	if (!fonts)
	{
		fonts = true;
		AddFonts();
	}

	auto end_scene = [&]() {
		ImGui::Render();
		};

	begin_scene();

	auto isFrames = ImGui::GetFrameCount();
	if (isFrames % 3 == 0)
	{
		static float rainbow;
		rainbow += 0.005f;
		if (rainbow > 1.f) rainbow = 0.f;
		vars::Rainbow = ImColor::HSV(rainbow, 1.f, 1.f);
	}

	if (vars::watermark)
	{
		render::DrawOutlinedText(gameFont, ImVec2(vars::screen_center.x, vars::screen_size.y - 20), 13.0f, ImColor(vars::Rainbow.x, vars::Rainbow.y, vars::Rainbow.z), true, "[ BELLODEV ]");
		render::DrawOutlinedText(gameFont, ImVec2(20, vars::screen_size.y - 20), 13.0f, ImColor(vars::Rainbow.x, vars::Rainbow.y, vars::Rainbow.z), false, "FREE, IF YOU BOUGHT THIS YOU GOT SCAMMED");
		render::DrawOutlinedText(gameFont, ImVec2(vars::screen_center.x, 5), 13.0f, ImColor(vars::Rainbow.x, vars::Rainbow.y, vars::Rainbow.z), true, "[ discord.gg/Kpu5cZXsZh ]", ImGui::GetIO().Framerate);
	}

	// POINT mousePos;
	// GetCursorPos(&mousePos);
	// ScreenToClient(window, &mousePos);
	// X Mouse Cursor
	//render::DrawOutlinedTextForeground(gameFont, ImVec2(mousePos.x, mousePos.y), 13.0f, ImColor(vars::Rainbow.x, vars::Rainbow.y, vars::Rainbow.z), false, "X");

	DrawMenu();

	// Render
	try
	{
		renderloop();
	}
	catch (...) {}

	end_scene();

	if (GetAsyncKeyState(config.menu_key.toInt()) & 1)
	{
		vars::show_menu = !vars::show_menu;
		ImGui::GetIO().MouseDrawCursor = vars::show_menu;
	}

	if (GetKeyState(VK_END) & 1)
	{
		MH_DisableHook(MH_ALL_HOOKS);
		MH_Uninitialize();
		vars::show_menu = false;
		exit(0);
	}

	pContext->OMSetRenderTargets(1, &mainRenderTargetView, NULL);
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	IL2CPP::Thread::Detach(m_pThisThread);

	return oPresent(pSwapChain, SyncInterval, Flags);
}

void initchair()
{
	initvars();
	find_sigs();
	IL2CPP::Callback::Initialize();
	EnableHooks();
	config.Load();
	kiero::bind(8, (void**)&oPresent, hkPresent);
	//CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)Player_Cache, NULL, NULL, NULL);
}

void Run(HMODULE* phModule)
{
	try
	{
		bool init_hook = false;
		//CreateConsole();
		while (GetModuleHandle("GameAssembly.dll") == nullptr)
		{
			std::cout << "GameAssembly.dll isn't initialized, waiting for 5 sec.\n";
			Sleep(200);
		}
		Sleep(200);
		do
		{
			if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success)
			{
				initchair();
				init_hook = true;
				vars::initil2cpp = true;
			}
		} while (!init_hook);
	}
	catch (std::exception e) {
		std::cout << e.what() << "\n";
	}

}

void MainThread(HMODULE* phModule)
{
	Run(phModule);
}

BOOL WINAPI DllMain(HMODULE mod, DWORD reason, LPVOID lpReserved)
{
	switch (reason)
	{
	case DLL_PROCESS_ATTACH:
		CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)MainThread, new HMODULE(mod), 0, NULL);
		break;
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		break;
	}
	return TRUE;
}