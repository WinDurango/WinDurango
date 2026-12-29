#include "Watchdog.h"

namespace WinDurango {
    Watchdog::Watchdog() {
        spdlog::set_pattern("[WD::Watchdog] - %^%l%$: %v");
    }

    std::jthread Watchdog::observe(const std::wstring& file_name) {
        std::wstring command = L"\"" + file_name + L"\"";

        STARTUPINFOW startup_info{};
        startup_info.cb = sizeof(startup_info);
        PROCESS_INFORMATION process_info{};

        if (!CreateProcessW(file_name.c_str(), command.data(), nullptr, nullptr, FALSE,
                            0, nullptr, nullptr, &startup_info, &process_info)) {
            spdlog::error("Failed to run process {}", GetLastError());
            return std::jthread();
        }

        CloseHandle(process_info.hThread);
        CloseHandle(process_info.hProcess);

        return observeProcess(static_cast<int>(process_info.dwProcessId));
    }

    std::jthread Watchdog::observeProcess(int pid) {
        if (m_observing_proc) {
            spdlog::error("Failed to observe process {}", pid);
            return std::jthread();
        }

        m_observing_proc = true;

        std::jthread thread([this, pid](std::stop_token stop) {
            bool d_proc = DebugActiveProcess(pid);

            DebugSetProcessKillOnExit(FALSE);

            DEBUG_EVENT event{};

            while (!stop.stop_requested()) {
                if (!WaitForDebugEvent(&event, 100)) {
                    if (GetLastError() == ERROR_SEM_TIMEOUT) {
                        continue;
                    }

                    break;
                }

                DWORD actionStatus = DBG_CONTINUE;

                switch (event.dwDebugEventCode) {
                    case OUTPUT_DEBUG_STRING_EVENT:
                        event_debugString(event, actionStatus);
                        break;
                    
                    case EXCEPTION_DEBUG_EVENT:
                        event_exception(event, actionStatus);
                        break;
                    
                    case LOAD_DLL_DEBUG_EVENT:
                        event_loadDll(event, actionStatus);
                        break;
                    
                    case UNLOAD_DLL_DEBUG_EVENT:
                        event_unloadDll(event, actionStatus);
                        break;
                    
                    case CREATE_PROCESS_DEBUG_EVENT:
                        event_createProcess(event, actionStatus);
                        break;
                    
                    case CREATE_THREAD_DEBUG_EVENT:
                        event_createThread(event, actionStatus);
                        break;
                    
                    case EXIT_THREAD_DEBUG_EVENT:
                        event_exitThread(event, actionStatus);
                        break;
                    
                    default:
                        break;
                }

                if (event.dwDebugEventCode == EXIT_PROCESS_DEBUG_EVENT) {
                    break;
                }

                ContinueDebugEvent(event.dwProcessId, event.dwThreadId, actionStatus);
            }
        });

        return thread;
    }

    std::string Watchdog::getExceptionType(DWORD e_code) {
        std::string e_type = "UNKNOWN";
        
        switch (e_code) {
            case EXCEPTION_ACCESS_VIOLATION:
                e_type = "Access Violation";
                break;
            case EXCEPTION_BREAKPOINT:
                e_type = "Breakpoint";
                break;
            case 0xE06D7363:
                e_type = "C++ Exception";
                break;
            default:
                e_type = "Unknown Exception";
                break;
        }

        return e_type;
    }
    
    std::string Watchdog::getDllPath(uint64_t addr) {
        std::string dll_name = "UNKNOWN";

        auto it = m_loaded_dlls.upper_bound(addr);
        if (it == m_loaded_dlls.begin()) {
            dll_name = "UNKNOWN";
        } else {
            --it;
            dll_name = it->second;
        }

        return std::filesystem::path(dll_name).filename().string();
    }

    void Watchdog::showCallstack(HANDLE proc, HANDLE thread) {
        CONTEXT ctx{};
        ctx.ContextFlags = CONTEXT_FULL;
        GetThreadContext(thread, &ctx);

        STACKFRAME64 frame{};
        frame.AddrPC.Offset = ctx.Rip;
        frame.AddrPC.Mode = AddrModeFlat;
        frame.AddrFrame.Offset = ctx.Rbp;
        frame.AddrFrame.Mode = AddrModeFlat;
        frame.AddrStack.Offset = ctx.Rsp;
        frame.AddrStack.Mode = AddrModeFlat;

        for (int i = 0; i < 32; i++) {
            bool stackwalk = StackWalk64(
                IMAGE_FILE_MACHINE_AMD64, proc, thread, &frame, 
                &ctx, nullptr, SymFunctionTableAccess64, 
                SymGetModuleBase64, nullptr);
            
            if (!stackwalk || frame.AddrPC.Offset == 0) {
                break;
            }

            char b_symbol[sizeof(SYMBOL_INFO) + MAX_SYM_NAME];
            SYMBOL_INFO* symbol = reinterpret_cast<SYMBOL_INFO*>(b_symbol);
            symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
            symbol->MaxNameLen = MAX_SYM_NAME;

            DWORD64 disp = 0;
            std::string sym_name = "unknown";
            if (SymFromAddr(proc, frame.AddrPC.Offset, &disp, symbol)) {
                sym_name = std::string(symbol->Name) + " + 0x" + std::to_string(disp);
            }

            std::string mod = getDllPath((uint64_t)frame.AddrPC.Offset);

            spdlog::warn(" - 0x{:x} {} [{}]", frame.AddrPC.Offset, sym_name, mod);
        }
    }
}