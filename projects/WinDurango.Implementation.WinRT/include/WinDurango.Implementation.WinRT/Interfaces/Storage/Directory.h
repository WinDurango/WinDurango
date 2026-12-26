#pragma once
#include "WinDurango.Common/interfaces/Storage/Directory.h"
#include "WinDurango.Implementation.WinRT/Interfaces/Storage/File.h"
#include "WinDurango.Implementation.WinRT/WinDurangoImplWinRT.h"
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.h>
#include <winrt/base.h>

using namespace winrt::Windows::Storage;
using namespace winrt;

/*
 * I wonder if this is too confusing?
 */
namespace wd::impl::winrt::interfaces::storage
{
    class WDIMPL_API WinRTDirectory : public wd::common::interfaces::storage::Directory
    {
      public:
        WinRTDirectory(std::filesystem::path dirpath) : m_path(dirpath), dir(nullptr)
        {
        }

        virtual bool open() override;
        virtual std::shared_ptr<wd::common::interfaces::storage::File> createFile(std::filesystem::path path) override;
        virtual std::shared_ptr<wd::common::interfaces::storage::Directory> createFolder(
            std::filesystem::path path) override;

        virtual std::shared_ptr<wd::common::interfaces::storage::File> openFile(std::filesystem::path path) override;
        virtual std::shared_ptr<wd::common::interfaces::storage::Directory> openFolder(std::filesystem::path path) override;

        virtual std::vector<std::shared_ptr<wd::common::interfaces::storage::File>> files() override;
        virtual std::vector<std::shared_ptr<wd::common::interfaces::storage::Directory>> folders() override;

        virtual std::filesystem::path path() override;

        virtual bool rename(std::string) override;
        virtual bool remove() override;
        virtual bool move(std::filesystem::path path) override;
        virtual bool copy(std::filesystem::path path) override;
        virtual bool dirExists(std::string) override;
        virtual bool fileExists(std::string) override;

        virtual std::string name() override;
        virtual std::shared_ptr<wd::common::interfaces::storage::Directory> parent() override;
        virtual bool exists() override;
        virtual bool isEmpty() override;
        virtual std::filesystem::file_time_type lastModified() override;

      private:
        std::filesystem::path m_path;
        StorageFolder dir;
    };
} // namespace wd::impl::winrt::interfaces::storage