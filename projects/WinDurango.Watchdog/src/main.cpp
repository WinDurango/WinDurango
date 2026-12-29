#include "Watchdog.h"

int main(int argc, wchar_t* argv[]) {
    std::filesystem::path exe_path(argv[0]);

    WinDurango::Watchdog wdproc;
    std::jthread l_jt = wdproc.observe(exe_path.filename().wstring());
    l_jt.join();
}