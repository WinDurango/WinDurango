#include "Watchdog.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "WinDurango.Watchdog.exe --file <exe path> | --pid <process id>";
        return -1;
    }

    WinDurango::Watchdog wdproc;
    std::jthread wd_thread;

    if (std::string(argv[1]) == "--file") {
        std::filesystem::path exe_path(argv[2]);

        wd_thread = wdproc.observe(exe_path.wstring());
    } else if (std::string(argv[1]) == "--pid") {
        try {
            wd_thread = wdproc.observeProcess(std::stoi(argv[2]));
        } catch (...) {
            return -2;
        }
    } else {
        return -3;
    }

    if (!wd_thread.joinable()) {
        return -4;
    }

    wd_thread.join();

    return 0;
}