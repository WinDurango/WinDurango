#include "Watchdog.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "WinDurango.Watchdog.exe [exe path]";
        return -1;
    }
    std::filesystem::path exe_path(argv[1]);

    WinDurango::Watchdog wdproc;
    std::jthread wd_thread = wdproc.observe(exe_path.wstring());

    if (!wd_thread.joinable()) {
        return -1;
    }

    wd_thread.join();

    return 0;
}