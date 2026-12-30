#include "WinDurango.Implementation.Native/Interfaces/Storage/Directory.h"
#include <filesystem>

/**
 * @brief Determines the absolute folder path and opens the directory.
 * @note We dont need to save a dir class or anything here.
 */
bool wd::impl::native::interfaces::storage::NativeDirectory::open()
{
    if (m_init)
    {
        return true;
    }

    try
    {
        if (!m_path.is_absolute()) 
        {
            /**
            * @brief Find the appdata dir
            * @note From: https://gist.github.com/abel0b/0b740648d6370e3e77fd70a816a34523
            */
            PWSTR appdata = NULL;

            if (SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_CREATE, NULL, &appdata) != S_OK) 
            {
                std::cout << "Failed to init dir, failed SHGetKnownFolderPath\n";
                return false;
            }

            m_path = std::filesystem::path(appdata) / L"Packages" / L"WinDurango.WinDurangoGame" / m_path;
            
            CoTaskMemFree(appdata);
        }

        std::error_code ec;
        std::filesystem::create_directories(m_path, ec);
        if (!std::filesystem::is_directory(m_path, ec)) 
        {
            std::cout << "Failed to init dir, failed is_directory\n";
            return false;
        }   

        m_init = true;

        return true;
    }
    catch (...)
    {
        std::cout << "Failed to init dir, something crashed :(\n";
        return false;
    }
    return false;
}

/*
 * Todo:
 * Add logging
 *
 * TargetPath is the filename btw
 * any path will be ignored.
 */
std::shared_ptr<wd::common::interfaces::storage::File> wd::impl::native::interfaces::storage::NativeDirectory::createFile(
    std::filesystem::path targetPath)
{
    if (!m_init)
    {
        return nullptr;
    }
    try
    {
        std::shared_ptr<wd::impl::native::interfaces::storage::NativeFile> fileRT =
            std::make_shared<wd::impl::native::interfaces::storage::NativeFile>(m_path / targetPath);
        
        if (!fileRT->create()) 
        {
            return nullptr;
        }
        
        if (!fileRT->open()) 
        {
            return nullptr;
        }

        return fileRT;
    }
    catch (...)
    {
        return nullptr;
    }
}

std::shared_ptr<wd::common::interfaces::storage::Directory> wd::impl::native::interfaces::storage::NativeDirectory::
    createFolder(std::filesystem::path targetPath)
{
    if (!m_init)
    {
        return nullptr;
    }
    try
    {
        std::error_code ec;
        std::filesystem::create_directories(m_path / targetPath, ec);
        
        if (ec || !std::filesystem::is_directory(m_path / targetPath, ec))
        {
            return nullptr;
        }

        std::shared_ptr<wd::impl::native::interfaces::storage::NativeDirectory> folderRT =
            std::make_shared<wd::impl::native::interfaces::storage::NativeDirectory>(m_path / targetPath);
        
        if (!folderRT->open()) 
        {
            return nullptr;
        }

        return folderRT;
    }
    catch (...)
    {
        return nullptr;
    }
}

std::shared_ptr<wd::common::interfaces::storage::File> wd::impl::native::interfaces::storage::NativeDirectory::openFile(
    std::filesystem::path targetPath)
{
    if (!m_init)
    {
        return nullptr;
    }
    try
    {
        std::shared_ptr<wd::impl::native::interfaces::storage::NativeFile> fileRT =
            std::make_shared<wd::impl::native::interfaces::storage::NativeFile>(m_path / targetPath);
        
        if (!fileRT->open()) 
        {
            return nullptr;
        }

        return fileRT;
    }
    catch (...)
    {
        return nullptr;
    }
}

std::shared_ptr<wd::common::interfaces::storage::Directory> wd::impl::native::interfaces::storage::NativeDirectory::
    openFolder(std::filesystem::path targetPath)
{
    if (!m_init)
    {
        return nullptr;
    }
    try
    {
        std::shared_ptr<wd::impl::native::interfaces::storage::NativeDirectory> folderRT =
            std::make_shared<wd::impl::native::interfaces::storage::NativeDirectory>(m_path / targetPath);
        
        if (!folderRT->open()) 
        {
            return nullptr;
        }

        return folderRT;
    }
    catch (...)
    {
        return nullptr;
    }
}

std::vector<std::shared_ptr<wd::common::interfaces::storage::File>> wd::impl::native::interfaces::storage::NativeDirectory::files() 
{
    if (!m_init)
    {
        return {};
    }
    try
    {
        std::vector<std::shared_ptr<wd::common::interfaces::storage::File>> files;

        for (const auto& entry : std::filesystem::directory_iterator(m_path))
        {
            if (entry.is_regular_file())
            {
                std::shared_ptr<wd::impl::native::interfaces::storage::NativeFile> fileRT =
                    std::make_shared<wd::impl::native::interfaces::storage::NativeFile>(m_path / entry);
                
                if (!fileRT->open())
                {
                    continue;
                }
                
                files.push_back(fileRT);
            }
        }

        return files;
    }
    catch (...)
    {
        return {};
    }
}

std::vector<std::shared_ptr<wd::common::interfaces::storage::Directory>> wd::impl::native::interfaces::storage::NativeDirectory::folders()
{
    if (!m_init)
    {
        return {};
    }
    try
    {
        std::vector<std::shared_ptr<wd::common::interfaces::storage::Directory>> folders;

        for (const auto& entry : std::filesystem::directory_iterator(m_path))
        {
            if (entry.is_directory())
            {
                std::shared_ptr<wd::impl::native::interfaces::storage::NativeDirectory> folderRT =
                    std::make_shared<wd::impl::native::interfaces::storage::NativeDirectory>(m_path / entry);
                
                if (!folderRT->open())
                {
                    continue;
                }
                
                folders.push_back(folderRT);
            }
        }

        return folders;
    }
    catch (...)
    {
        return {};
    }
}

std::filesystem::path wd::impl::native::interfaces::storage::NativeDirectory::path()
{
    return m_path;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::rename(std::string newName)
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::filesystem::path target = m_path.parent_path() / newName;

        std::error_code ec;
        if (std::filesystem::exists(target, ec))
        {
            return false;
        }

        std::filesystem::rename(m_path, target, ec);

        if (ec)
        {
            return false;
        }

        m_path = target;

        return true;
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::remove()
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        m_init = false;

        std::error_code ec;
        const std::uintmax_t count = std::filesystem::remove_all(m_path, ec);

        return !ec && count > 0;
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::move(std::filesystem::path targetPath)
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::error_code ec;
        if (std::filesystem::exists(targetPath, ec))
        {
            return false;
        }

        std::filesystem::rename(m_path, targetPath, ec);

        if (ec)
        {
            return false;
        }

        m_path = targetPath;

        return true;
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::copy(std::filesystem::path targetPath)
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::error_code ec;

        if (!std::filesystem::is_directory(m_path, ec))
        {
            return false;
        }

        if (std::filesystem::exists(targetPath, ec) || ec)
        {
            return false;
        }

        std::filesystem::path source = std::filesystem::weakly_canonical(m_path, ec);

        if (ec) 
        {
            return false;
        }

        std::filesystem::path target = std::filesystem::weakly_canonical(targetPath, ec);

        if (ec) 
        {
            return false;
        }

        std::filesystem::path relative = target.lexically_relative(source);

        if (!relative.empty() && *relative.begin() != "..")
        {
            return false;
        }

        std::filesystem::copy(m_path, targetPath, std::filesystem::copy_options::recursive, ec);

        return !ec;
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::dirExists(std::string name)
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::error_code ec;
        return std::filesystem::is_directory(m_path / name, ec);
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::fileExists(std::string name)
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::error_code ec;
        return std::filesystem::is_regular_file(m_path / name, ec);
    }
    catch (...)
    {
        return false;
    }
    return false;
}

std::string wd::impl::native::interfaces::storage::NativeDirectory::name() 
{
    if (!m_init)
    {
        return "";
    }
    return m_path.filename().string();
}

std::shared_ptr<wd::common::interfaces::storage::Directory> wd::impl::native::interfaces::storage::NativeDirectory::parent()
{
    if (!m_init)
    {
        return nullptr;
    }
    return openFolder(m_path.parent_path());
}

bool wd::impl::native::interfaces::storage::NativeDirectory::exists()
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::error_code ec;
        return std::filesystem::is_directory(m_path, ec);
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::native::interfaces::storage::NativeDirectory::isEmpty() 
{
    if (!m_init)
    {
        return false;
    }
    try
    {
        std::error_code ec;
        bool empty = std::filesystem::is_empty(m_path, ec);
        
        return !ec && empty;
    }
    catch (...)
    {
        return false;
    }
    return false;
}

std::filesystem::file_time_type wd::impl::native::interfaces::storage::NativeDirectory::lastModified() 
{
    if (!m_init)
    {
        return std::filesystem::file_time_type::min();
    }
    try
    {
        return std::filesystem::last_write_time(m_path);
    }
    catch (...)
    {
        return std::filesystem::file_time_type::min();
    }
    return std::filesystem::file_time_type::min();
}