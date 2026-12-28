#pragma once
#include "WinDurango.Common/Interfaces/Storage/File.h"
#include "WinDurango.Implementation.Native/WinDurangoImplNative.h"
#include <filesystem>
#include <fstream>
#include <string>
#include <shlobj_core.h>
#include <iterator>
#include <system_error>

namespace wd::impl::native::interfaces::storage
{
    /**
     * @note If you want to create a file, you must use create() then open().
     */
    class WDIMPL_API NativeFile : public wd::common::interfaces::storage::File
    {
      public:
        NativeFile(std::filesystem::path filepath) : m_path(filepath), og_path(filepath)
        {
        }

        virtual bool open() override;
        virtual bool create() override;
        virtual std::string read() override;
        virtual void write(std::string data) override; // write
        virtual bool close() override;

        virtual std::filesystem::path path() override;
        virtual std::filesystem::path absolute_path() override;

        virtual bool rename(std::string) override;
        virtual bool remove() override;
        virtual bool move(std::filesystem::path path) override;
        virtual bool copy(std::filesystem::path path) override;

        virtual std::string name() override;
        virtual bool exists() override;
        virtual std::filesystem::file_time_type lastModified() override;

      private:
        std::filesystem::path m_path;
        std::filesystem::path og_path;
        bool m_init = false;
    };
}