#pragma once
#include <string>
#include <locale>
#include <codecvt>
#include <map>
#include <thread>
#include <filesystem>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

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
        std::jthread observeLoop(std::function<bool()> init);
        std::string getExceptionType(DWORD e_code);
        std::string getDllPath(uint64_t addr);
        void showCallstack(HANDLE proc, HANDLE thread);

        void event_debugString(DEBUG_EVENT event, DWORD& action);
        void event_exception(DEBUG_EVENT event, DWORD& action);
        void event_loadDll(DEBUG_EVENT event, DWORD& action);
        void event_unloadDll(DEBUG_EVENT event, DWORD& action);
        void event_createProcess(DEBUG_EVENT event, DWORD& action);
        void event_createThread(DEBUG_EVENT event, DWORD& action);
        void event_exitThread(DEBUG_EVENT event, DWORD& action);

        std::map<uint64_t, std::string> m_loaded_dlls;
        std::map<uint64_t, HANDLE> m_loaded_threads;
        HANDLE m_proc = nullptr;
        bool m_observing_proc = false;
        bool m_first_try = false;
    };
}