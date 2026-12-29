#pragma once
#include <string>
#include <locale>
#include <codecvt>
#include <map>
#include <thread>
#include <filesystem>
#include <spdlog/spdlog.h>

/*
 * TODO: Make a ver for other systems
*/
#include <Windows.h>
#include <DbgHelp.h>
#pragma comment(lib, "DbgHelp.lib")

namespace WinDurango {
    class Watchdog {
    public:
        Watchdog();

        std::jthread observe(const std::wstring& file_name);
        std::jthread observeProcess(int pid);
    private:
        std::string getExceptionType(DWORD e_code);
        std::string getDllPath(uint64_t addr);
        void showCallstack(HANDLE proc, HANDLE thread);

        void event_debugString(DWORD& action);
        void event_exception(DWORD& action);
        void event_loadDll(DWORD& action);
        void event_unloadDll(DWORD& action);
        void event_createProcess(DWORD& action);
        void event_createThread(DWORD& action);
        void event_exitThread(DWORD& action);

        std::map<uint64_t, std::string> m_loaded_dlls;
        std::map<uint64_t, HANDLE> m_loaded_threads;
        HANDLE m_proc = nullptr;
        bool m_observing_proc = false;
    };
}