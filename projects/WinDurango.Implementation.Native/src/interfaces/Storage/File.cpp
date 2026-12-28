#include "WinDurango.Implementation.Native/Interfaces/Storage/File.h"
#include <filesystem>

namespace wd::impl::native::interfaces::storage
{
    bool NativeFile::open()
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
                    return false;
                }

                m_path = std::filesystem::path(appdata) / L"Packages" / L"WinDurango.WinDurangoGame" / m_path;
                
                CoTaskMemFree(appdata);
            }

            std::error_code ec;
            if (!std::filesystem::is_regular_file(m_path, ec)) 
            {
                return false;
            }

            m_init = true;

            return true;
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    bool NativeFile::create()
    {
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
                    return false;
                }

                m_path = std::filesystem::path(appdata) / L"Packages" / L"WinDurango.WinDurangoGame" / m_path;
                
                CoTaskMemFree(appdata);
            }

            std::error_code ec;
            std::filesystem::create_directories(m_path.parent_path(), ec);
            if (ec)
            {
                return false;
            }

            std::ofstream file(m_path, std::ios::binary | std::ios::app);
            return file.is_open();
        }
        catch (...)
        {
            return false;
        }
        return false;
    }
    
    std::string NativeFile::read()
    {
        if (!m_init)
        {
            return "Failed";
        }
        try
        {
            std::ifstream file(m_path, std::ios::binary);
            if (!file)
            {
                return "Failed";
            }

            return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
        }
        catch (...)
        {
            return "Failed";
        }
        return "Failed";
    }

    void NativeFile::write(std::string data)
    {
        if (!m_init)
        {
            return;
        }
        try
        {
            std::ofstream file(m_path, std::ios::binary | std::ios::trunc);
            if (!file)
            {
                return;
            }

            file.write(data.data(), data.size());
            file.close();
        }
        catch (...)
        {
            return;
        }
    }

    bool NativeFile::close()
    {
        m_init = false;
        return true;
    }

    std::filesystem::path NativeFile::path()
    {
        return og_path;
    }

    std::filesystem::path NativeFile::absolute_path()
    {
        return m_path;
    }

    bool NativeFile::rename(std::string name)
    {
        if (!m_init)
        {
            return false;
        }
        try
        {
            std::filesystem::path target = m_path.parent_path() / name;

            std::error_code ec;
            if (std::filesystem::exists(target, ec) || ec)
            {
                return false;
            }

            std::filesystem::rename(m_path, target, ec);
            if (ec)
            {
                return false;
            }

            m_path = target;
            og_path.replace_filename(name);

            return true;
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    bool NativeFile::remove()
    {
        if (!m_init)
        {
            return false;
        }
        try
        {
            m_init = false;

            std::error_code ec;
            return std::filesystem::remove(m_path, ec);
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    bool NativeFile::move(std::filesystem::path targetPath)
    {
        if (!m_init)
        {
            return false;
        }
        try
        {
            std::error_code ec;
            if (std::filesystem::exists(targetPath, ec) || ec)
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

    bool NativeFile::copy(std::filesystem::path targetPath)
    {
        if (!m_init)
        {
            return false;
        }
        try
        {
            std::error_code ec;
            return std::filesystem::copy_file(m_path, targetPath, ec);
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    std::string NativeFile::name()
    {
        if (!m_init)
        {
            return "";
        }
        return m_path.filename().string();
    }

    bool NativeFile::exists() 
    {
        if (!m_init)
        {
            return false;
        }
        try
        {
            std::error_code ec;
            return std::filesystem::is_regular_file(m_path, ec);
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    std::filesystem::file_time_type NativeFile::lastModified()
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
}