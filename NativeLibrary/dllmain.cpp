// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "functions.h"
#include "simpleini.h"

extern "C" __declspec(dllexport) void Inject()
{
	DWORD proc_id = NULL;
	char dll_path[MAX_PATH];

	std::string appdata = std::string(getenv("LOCALAPPDATA"));

	std::string dllName = (appdata + R"(\BELLO\LIMBONIA\Limbonia.dll)");

	//functions::error("FileName", dllName);

	const char* windowTitle = "LimbusCompany.exe";

	if (!functions::file_exist(dllName))
	{
		functions::error("Error", "File Doesn't Exist");
	}

	if (!GetFullPathName(dllName.c_str(), MAX_PATH, dll_path, nullptr))
	{
		functions::error("GetFullPathName", "CAN'T GET THE PATH OF THE DLL");
	}

	proc_id = functions::FindProcessId(windowTitle);

	if (proc_id == NULL)
	{
		functions::error("Proc", "Failed to get process");
	}

	HANDLE h_process = OpenProcess(PROCESS_ALL_ACCESS, NULL, proc_id);

	if (!h_process)
	{
		functions::error("OpenProcess", "Failed to open handle");
	}

	void* allocated_memory = VirtualAllocEx(h_process, nullptr, MAX_PATH, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

	if (!allocated_memory)
		functions::error("AllocatedMemory", "Failed to allocate memory");

	if (!WriteProcessMemory(h_process, allocated_memory, dll_path, MAX_PATH, nullptr))
	{
		functions::error("WriteProcessMemory", "Failed to write the memory");
	}

	HANDLE h_thread = CreateRemoteThread(h_process, nullptr, NULL, LPTHREAD_START_ROUTINE(LoadLibraryA), allocated_memory, NULL, nullptr);

	if (!h_thread)
	{
		functions::error("Thread", "Failed to create thread");
	}

	CloseHandle(h_process);
	VirtualFreeEx(h_process, allocated_memory, NULL, MEM_RELEASE);
}

int main()
{
	Inject();
}
