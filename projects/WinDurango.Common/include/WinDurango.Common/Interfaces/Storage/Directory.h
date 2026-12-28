//
// Created by DexrnZacAttack on 1/23/26 using zPc-i2.
//
#pragma once
#include "File.h"
#include <filesystem>
#include <memory>

namespace wd::common::interfaces::storage
{
    // TODO should we have separate project for interfaces?

    /*
     * Interface for storage management, to be impl'd for uwp and crossplat
     *
     * We don't need any args for the constructor
     * nor any vars bc this is an abstraction.
     */
    class Directory
    {
      public:
        Directory()
        {
        }

        virtual bool open() = 0;
        virtual std::shared_ptr<File> createFile(std::filesystem::path path) = 0;
        virtual std::shared_ptr<Directory> createFolder(std::filesystem::path path) = 0;

        virtual std::shared_ptr<File> openFile(std::filesystem::path path) = 0;
        virtual std::shared_ptr<Directory> openFolder(std::filesystem::path path) = 0;

        virtual std::vector<std::shared_ptr<File>> files() = 0;
        virtual std::vector<std::shared_ptr<Directory>> folders() = 0;

        virtual std::filesystem::path path() = 0;

        virtual bool rename(std::string) = 0;
        virtual bool remove() = 0;
        virtual bool move(std::filesystem::path path) = 0;
        virtual bool copy(std::filesystem::path path) = 0;
        virtual bool dirExists(std::string) = 0;
        virtual bool fileExists(std::string) = 0;

        virtual std::string name() = 0;
        virtual std::shared_ptr<Directory> parent() = 0;
        virtual bool exists() = 0;
        virtual bool isEmpty() = 0;
        virtual std::filesystem::file_time_type lastModified() = 0;
    };
} // namespace wd::common::interfaces::storage