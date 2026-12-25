#include "interfaces/Storage/File.h"

namespace wd::impl::winrt::interfaces::storage
{
    bool WinRTFile::open()
    {
        if (file != nullptr)
        {
            return true;
        }
        try
        {
            StorageFolder sf = ApplicationData::Current().LocalFolder();

            for (const auto &part : m_path.parent_path())
            {
                hstring partStr = hstring(part.wstring());
                sf = sf.GetFolderAsync(partStr).get();
            }
            if (!sf)
            {
                return false;
            }

            StorageFile npFile = sf.GetFileAsync(hstring(m_path.filename().wstring())).get();
            file = npFile;
            if (!npFile)
            {
                return false;
            }
            return true;
        }
        catch (const hresult_error &ex)
        {
            return false;
        }
        return false;
    }

    bool WinRTFile::create()
    {
        if (file != nullptr)
        {
            return false;
        }
        try
        {
            StorageFolder sf = ApplicationData::Current().LocalFolder();

            for (const auto &part : m_path.parent_path())
            {
                hstring partStr = hstring(part.wstring());
                sf = sf.GetFolderAsync(partStr).get();
            }
            if (!sf)
            {
                return false;
            }

            file = sf.CreateFileAsync(hstring(m_path.filename().wstring()), CreationCollisionOption::OpenIfExists).get();
            if (!file)
            {
                return false;
            }
            return true;
        }
        catch (const hresult_error &ex)
        {
            return false;
        }
        return false;
    }
    /*
     * btw these docs are pretty useful
     * https://learn.microsoft.com/en-us/windows/uwp/get-started/fileio-learning-track
     */
    std::string WinRTFile::read()
    {
        if (file == nullptr)
        {
            return "Failed";
        }
        try
        {
            return to_string(FileIO::ReadTextAsync(file).get());
        }
        catch (const hresult_error &ex)
        {
            return "Failed";
        }
        return "Failed";
    }

    void WinRTFile::write(std::string data)
    {
        if (file == nullptr)
        {
            return;
        }
        try
        {
            FileIO::WriteTextAsync(file, to_hstring(data)).get();
        }
        catch (const hresult_error &ex)
        {
            return;
        }
    }

    bool WinRTFile::close()
    {
        if (file == nullptr)
        {
            return false;
        }
        file = nullptr;
        return true;
    }

    std::filesystem::path WinRTFile::path()
    {
        return m_path;
    }

    std::filesystem::path WinRTFile::absolute_path()
    {
        StorageFolder sf = ApplicationData::Current().LocalFolder();
        std::filesystem::path rootPath{sf.Path().c_str()};

        return rootPath / m_path;
    }

    bool WinRTFile::rename(std::string name)
    {
        if (file == nullptr)
        {
            return false;
        }
        try
        {
            file.RenameAsync(to_hstring(name), NameCollisionOption::GenerateUniqueName).get();
            m_path.replace_filename(name);
            return true;
        }
        catch (const hresult_error &ex)
        {
            return false;
        }
        return false;
    }

    bool WinRTFile::remove()
    {
        if (file == nullptr)
        {
            return false;
        }
        try
        {
            file.DeleteAsync().get();
            return true;
        }
        catch (const hresult_error &ex)
        {
            return false;
        }
        return false;
    }

    bool WinRTFile::move(std::filesystem::path targetPath)
    {
        if (file == nullptr)
        {
            return false;
        }
        try
        {
            StorageFolder target = ApplicationData::Current().LocalFolder();

            for (const auto &part : targetPath.parent_path())
            {
                hstring partStr = hstring(part.wstring());
                target = target.GetFolderAsync(partStr).get();
            }
            if (!target)
            {
                return false;
            }

            file.MoveAsync(target).get();

            std::filesystem::path filename = m_path.filename();
            m_path = targetPath;
            m_path.replace_filename(filename);
            return true;
        }
        catch (const hresult_error &ex)
        {
            return false;
        }
        return false;
    }

    bool WinRTFile::copy(std::filesystem::path targetPath)
    {
        if (file == nullptr)
        {
            return false;
        }
        try
        {
            StorageFolder target = ApplicationData::Current().LocalFolder();

            for (const auto &part : targetPath.parent_path())
            {
                hstring partStr = hstring(part.wstring());
                target = target.GetFolderAsync(partStr).get();
            }
            if (!target)
            {
                return false;
            }

            file.CopyAsync(target).get();
            return true;
        }
        catch (const hresult_error &ex)
        {
            return false;
        }
        return false;
    }

    std::string WinRTFile::name() 
    {
        if (file == nullptr)
        {
            return "";
        }
        return m_path.filename().string();
    }

    bool WinRTFile::exists() 
    {
        if (file == nullptr)
        {
            return false;
        }
        try
        {
            std::error_code ec;
            return std::filesystem::is_regular_file(file.Path().c_str(), ec);
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    std::filesystem::file_time_type WinRTFile::lastModified()
    {
        if (file == nullptr)
        {
            return std::filesystem::file_time_type::min();
        }
        try
        {
            return std::filesystem::last_write_time(file.Path().c_str());
        }
        catch (...)
        {
            return std::filesystem::file_time_type::min();
        }
        return std::filesystem::file_time_type::min();
    }
} // namespace wd::impl::winrt::interfaces::storage