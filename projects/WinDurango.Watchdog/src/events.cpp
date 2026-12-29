#include "Watchdog.h"

namespace WinDurango {
    void Watchdog::event_debugString(DEBUG_EVENT event, DWORD& action) {
        spdlog::info("{}", event.u.DebugString.nDebugStringLength);
        action = DBG_CONTINUE;
    }

    void Watchdog::event_exception(DEBUG_EVENT event, DWORD& action) {
        EXCEPTION_DEBUG_INFO info = event.u.Exception;
        EXCEPTION_RECORD e_info = event.u.Exception.ExceptionRecord;
        std::string e_type = getExceptionType(e_info.ExceptionCode);
        std::string dll_name = getDllPath((uint64_t)e_info.ExceptionAddress);

        if (!m_first_try && e_info.ExceptionCode == EXCEPTION_BREAKPOINT) {
            m_first_try = true;
            action = DBG_CONTINUE;
            return;
        }

        spdlog::warn("{} ({} - {}): {} - 0x{}", e_type, e_info.ExceptionCode, 
            (info.dwFirstChance ? "first" : "second"), dll_name, e_info.ExceptionAddress);

        showCallstack(m_proc, m_loaded_threads[(uint64_t)event.dwThreadId]);

        action = DBG_EXCEPTION_NOT_HANDLED;
    }
    
    void Watchdog::event_loadDll(DEBUG_EVENT event, DWORD& action) {
        LOAD_DLL_DEBUG_INFO e_info = event.u.LoadDll;
        HANDLE dll_name = e_info.hFile;
        uint64_t dll_addr = (uint64_t)e_info.lpBaseOfDll;

        char m_path[MAX_PATH] = "";
        if (dll_name) {
            GetFinalPathNameByHandleA(dll_name, m_path, MAX_PATH, 0);
            CloseHandle(dll_name);
        }

        m_loaded_dlls[dll_addr] = m_path;
        spdlog::info("Loaded: {} - 0x{}", std::filesystem::path(m_path).filename().string(), dll_addr);

        action = DBG_CONTINUE;
    }
    
    void Watchdog::event_unloadDll(DEBUG_EVENT event, DWORD& action) {
        UNLOAD_DLL_DEBUG_INFO e_info = event.u.UnloadDll;

        uint64_t dll_addr = (uint64_t)e_info.lpBaseOfDll;
        std::string dll_name = getDllPath(dll_addr);
        m_loaded_dlls.erase(dll_addr);

        spdlog::info("Unloaded: {} - 0x{}", dll_name, dll_addr);

        action = DBG_CONTINUE;
    }
    
    void Watchdog::event_createProcess(DEBUG_EVENT event, DWORD& action) {
        CREATE_PROCESS_DEBUG_INFO e_info = event.u.CreateProcessInfo;

        uint64_t p_thread_id = (uint64_t)event.dwThreadId;

        m_proc = e_info.hProcess;
        m_loaded_threads[p_thread_id] = e_info.hThread;

        SymInitialize(m_proc, nullptr, TRUE);
        spdlog::info("Process Created: {}", p_thread_id);

        action = DBG_CONTINUE;
    }
    
    void Watchdog::event_createThread(DEBUG_EVENT event, DWORD& action) {
        CREATE_THREAD_DEBUG_INFO e_info = event.u.CreateThread;

        uint64_t p_thread_id = (uint64_t)event.dwThreadId;

        m_loaded_threads[p_thread_id] = e_info.hThread;

        std::string thread_name = "Unknown";

        PWSTR data;
        HRESULT hr = GetThreadDescription(e_info.hThread, &data);
        if (SUCCEEDED(hr)) {
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
            thread_name = converter.to_bytes(data);
            LocalFree(data);
        }

        spdlog::info("Thread Created: {} - {}", p_thread_id, thread_name);

        action = DBG_CONTINUE;
    }
    
    void Watchdog::event_exitThread(DEBUG_EVENT event, DWORD& action) {
        uint64_t p_thread_id = (uint64_t)event.dwThreadId;

        std::string thread_name = "Unknown";

        PWSTR data;
        HRESULT hr = GetThreadDescription(m_loaded_threads[p_thread_id], &data);
        if (SUCCEEDED(hr)) {
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
            thread_name = converter.to_bytes(data);
            LocalFree(data);
        }

        m_loaded_threads.erase(p_thread_id);
        spdlog::info("Thread Exit: {} - {}", p_thread_id, thread_name);

        action = DBG_CONTINUE;
    }
}