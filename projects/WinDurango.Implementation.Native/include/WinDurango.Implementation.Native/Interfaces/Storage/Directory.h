#pragma once
#include "WinDurango.Common/interfaces/Storage/Directory.h"
#include "WinDurango.Implementation.Native/Interfaces/Storage/File.h"
#include "WinDurango.Implementation.Native/WinDurangoImplNative.h"
#include <iostream>
#include <fstream> 
#include <stdlib.h>
#include <stdio.h>
#include <system_error>
#include <shlobj_core.h>
#include <direct.h>
#undef CreateFile

/*
 * I wonder if this is too confusing?
 */
namespace wd::impl::native::interfaces::storage
{
    class WDIMPL_API NativeDirectory : public wd::common::interfaces::storage::Directory
    {
      public:
        NativeDirectory(std::filesystem::path dirpath) : m_path(dirpath)
        {
        }

        virtual bool open() override;
        virtual std::shared_ptr<wd::common::interfaces::storage::File> CreateFile(std::filesystem::path path) override;
        virtual std::shared_ptr<wd::common::interfaces::storage::Directory> CreateFolder(
            std::filesystem::path path) override;

        virtual std::filesystem::path dirpath() override;

        virtual bool rename(std::string) override;
        virtual bool remove() override;
        virtual bool move(std::filesystem::path path) override;
        virtual bool copy(std::filesystem::path path) override;
        virtual bool dirExists(std::string) override;
        virtual bool fileExists(std::string) override;

      private:
        std::filesystem::path m_path;
        bool m_init = false;
    };
}