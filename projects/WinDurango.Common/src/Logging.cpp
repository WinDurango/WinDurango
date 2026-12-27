#include "Logging.h"

/**
 * @note It took me way too long to realise that it would erase all the logs lol - CT5
 */
static std::shared_ptr<spdlog::sinks::basic_file_sink_mt> g_file_sink;

void wd::common::Logging::Initialize()
{
    if (!isConstructed)
    {
        std::cout << "[WinDurango::Common::Logging.Initialize] - Critical: Logging isn't Constructed\n";
        return;
    }
    try
    {
        pFile->open();
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        if (!g_file_sink)
        {
            g_file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(pFile->absolute_path().string(), true);
            g_file_sink->set_pattern("[%n] [%H:%M:%S] [thread %t] - %^%l%$: %v");
        }

        console_sink->set_pattern("[%n] [%H:%M:%S] [thread %t] - %^%l%$: %v");

        std::shared_ptr<spdlog::logger> logg =
            std::make_shared<spdlog::logger>("WinDurango", spdlog::sinks_init_list{console_sink, g_file_sink});

        log["WinDurango"] = logg;
        log["WinDurango"]->set_pattern("[%n] [%H:%M:%S] [thread %t] - %^%l%$: %v");
        log["WinDurango"]->info("Setting Log File: {}", pFile->absolute_path().string());
        log["WinDurango"]->flush_on(spdlog::level::trace);
        log["WinDurango"]->set_level(spdlog::level::trace);
        isInitialized = true;
    }
    catch (const spdlog::spdlog_ex &e)
    {
        std::cout << "[WinDurango::Common::Logging.spdlog] - Critical: " << e.what() << "\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "[WinDurango::Common::Logging.exception] - Critical: " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "[WinDurango::Common::Logging.(...))] - Critical: Unknown Error\n";
    }
}

void wd::common::Logging::AddLogger(std::string codespace)
{
    if (!isInitialized)
    {
        std::cout << "[WinDurango::Common::Logging.Initialize] - Critical: Logging isn't Initiailized\n";
        return;
    }
    try
    {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        if (!g_file_sink)
        {
            g_file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(pFile->absolute_path().string(), true);
            g_file_sink->set_pattern("[%n] [%H:%M:%S] [thread %t] - %^%l%$: %v");
        }

        console_sink->set_pattern("[%n] [%H:%M:%S] [thread %t] - %^%l%$: %v");

        std::shared_ptr<spdlog::logger> logg =
            std::make_shared<spdlog::logger>(codespace, spdlog::sinks_init_list{console_sink, g_file_sink});

        log[codespace] = logg;
        log[codespace]->set_pattern("[%n] [%H:%M:%S] [thread %t] - %^%l%$: %v");
        log[codespace]->flush_on(spdlog::level::trace);
        log[codespace]->set_level(spdlog::level::trace);
    }
    catch (const spdlog::spdlog_ex &e)
    {
        std::cout << "[WinDurango::Common::Logging.spdlog] - Critical: " << e.what() << "\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "[WinDurango::Common::Logging.exception] - Critical: " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "[WinDurango::Common::Logging.(...))] - Critical: Unknown Error\n";
    }
}
