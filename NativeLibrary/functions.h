#pragma once
#include <iostream>
#include <string_view>
#include <TlHelp32.h>

#include "simpleini.h"
#include <shellapi.h>

namespace functions
{

    inline int FindProcessId(const std::string& processName)
    {
        int pid = -1;

        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        PROCESSENTRY32 process;
        ZeroMemory(&process, sizeof(process));
        process.dwSize = sizeof(process);

        if (Process32First(snapshot, &process))
        {
            do
            {
                if (std::string(process.szExeFile) == processName)
                {
                    pid = process.th32ProcessID;
                    break;
                }
            } while (Process32Next(snapshot, &process));
        }

        CloseHandle(snapshot);

        return pid;
    }

    void error(const char* error_title, const char* error_msg)
    {
        MessageBox(0, error_msg, error_title, 0);
        exit(-1);
    }

    inline bool file_exist(std::string file_name)
    {
        struct stat buff;
        return (stat(file_name.c_str(), &buff) == 0);
    }

    inline void OpenProcess(const char* path)
    {
        // Replace the above path with the actual path to your application

        // You can also specify command line arguments if needed
        LPCSTR arguments = NULL; // e.g., L"-argument1 value1 -argument2 value2";

        // Open the application
        HINSTANCE hInstance = ShellExecute(NULL, "open", path, arguments, NULL, SW_SHOWNORMAL);

        if ((int)hInstance <= 32)
        {
            std::cerr << "Failed to open application. Error code: " << (int)hInstance << std::endl;
        }

        std::cout << "Application opened successfully!" << std::endl;
    }
}
