//
// Created by DexrnZacAttack on 1/23/26 using zPc-i2.
//
#include "WinDurango.Common/WinDurango.h"

void *g_pWindow = nullptr;

namespace wd::common
{
    std::shared_ptr<WinDurango> WinDurango::GetInstance()
    {
        static std::shared_ptr<WinDurango> Instance =
            std::make_shared<WinDurango>(); // if we don't declare it in src, it will make multiple instances per
                                            // header import in different libs afaik

        return Instance;
    }

    bool WinDurango::inited()
    {
        return _inited;
    }

    void WinDurango::Init(std::shared_ptr<interfaces::storage::Directory> root)
    {
        if (this->_inited)
        {
            return;
        }
        try
        {
            if (!root || !root->open())
            {
                std::cout << "[WinDurango::Common] Failed to open root Folder" << (root ? root->path().string() : "unk") << "\n";
                return;
            }
            rootDir = root;

            std::time_t timestamp = std::time(nullptr);
            std::tm datetm = *std::localtime(&timestamp);

            char buf[512];
            std::strftime(buf, sizeof(buf), "%d.%m.%Y", &datetm);

            std::string date(buf);
            WinDurangoRoot = rootDir->createFolder("WinDurango");
            if (!WinDurangoRoot || !WinDurangoRoot->open())
            {
                std::cout << "[WinDurango::Common] Failed to create Folder" << (WinDurangoRoot ? WinDurangoRoot->path().string() : "unk") << "\n";
                return;
            }
            WinDurangoRoot->open();

            std::shared_ptr<interfaces::storage::File> LogFile =
                WinDurangoRoot->createFile("windurango_log_" + date + ".log");
            if (!LogFile)
            {
                std::cout << "[WinDurango::Common] Failed to create logfile\n";
                return;
            }

            log = Logging(LogFile);
            log.Initialize();

            config = Config(WinDurangoRoot);
            config.parse();

            this->_inited = true;
        }
        catch (const std::exception &e)
        {
            std::cout << "[WinDurango::Common::WinDurango.exception] - Critical: " << e.what() << "\n";
        }
        catch (...)
        {
            std::cout << "[WinDurango::Common::WinDurango.(...))] - Critical: Unknown Error\n";
        }
    }
} // namespace wd::common
