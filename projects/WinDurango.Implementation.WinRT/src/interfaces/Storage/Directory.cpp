#include "Interfaces/Storage/Directory.h"

/*
 * This is a Dir Class and all the funcs inside
 * are specifically for managing this dir.
 */
bool wd::impl::winrt::interfaces::storage::WinRTDirectory::open()
{
    if (dir != nullptr)
    {
        return true;
    }
    try
    {
        StorageFolder sf = ApplicationData::Current().LocalFolder();

        for (const auto &part : m_path)
        {
            hstring partStr = hstring(part.wstring());
            sf = sf.GetFolderAsync(partStr).get();
        }

        if (sf)
        {
            dir = sf;
            return true;
        }
    }
    catch (const hresult_error &ex)
    {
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
std::shared_ptr<wd::common::interfaces::storage::File> wd::impl::winrt::interfaces::storage::WinRTDirectory::createFile(
    std::filesystem::path targetPath)
{
    if (dir == nullptr)
    {
        return nullptr;
    }
    try
    {
        auto file =
            dir.CreateFileAsync(hstring(targetPath.filename().wstring()), CreationCollisionOption::OpenIfExists).get();
        std::shared_ptr<wd::impl::winrt::interfaces::storage::WinRTFile> fileRT =
            std::make_shared<wd::impl::winrt::interfaces::storage::WinRTFile>(m_path / targetPath.filename());
        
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
    catch (const hresult_error &ex)
    {
        return nullptr;
    }
}

std::shared_ptr<wd::common::interfaces::storage::Directory> wd::impl::winrt::interfaces::storage::WinRTDirectory::
    createFolder(std::filesystem::path targetPath)
{
    if (dir == nullptr)
    {
        return nullptr;
    }
    try
    {
        auto file =
            dir.CreateFolderAsync(hstring(targetPath.filename().wstring()), CreationCollisionOption::OpenIfExists)
                .get();
        std::shared_ptr<wd::impl::winrt::interfaces::storage::WinRTDirectory> folderRT =
            std::make_shared<wd::impl::winrt::interfaces::storage::WinRTDirectory>(m_path / targetPath.filename());
        
        if (!folderRT->open())
        {
            return nullptr;
        }
        
        return folderRT;
    }
    catch (const hresult_error &ex)
    {
        return nullptr;
    }
}


std::shared_ptr<wd::common::interfaces::storage::File> wd::impl::winrt::interfaces::storage::WinRTDirectory::openFile(
    std::filesystem::path targetPath)
{
    if (dir == nullptr)
    {
        return nullptr;
    }
    try
    {
        std::shared_ptr<wd::impl::winrt::interfaces::storage::WinRTFile> fileRT =
            std::make_shared<wd::impl::winrt::interfaces::storage::WinRTFile>(m_path / targetPath.filename());
        
        if (!fileRT->open())
        {
            return nullptr;
        }

        return fileRT;
    }
    catch (const hresult_error &ex)
    {
        return nullptr;
    }
}

std::shared_ptr<wd::common::interfaces::storage::Directory> wd::impl::winrt::interfaces::storage::WinRTDirectory::
    openFolder(std::filesystem::path targetPath)
{
    if (dir == nullptr)
    {
        return nullptr;
    }
    try
    {
        std::shared_ptr<wd::impl::winrt::interfaces::storage::WinRTDirectory> folderRT =
            std::make_shared<wd::impl::winrt::interfaces::storage::WinRTDirectory>(m_path / targetPath.filename());
        
        if (!folderRT->open())
        {
            return nullptr;
        }
        
        return folderRT;
    }
    catch (const hresult_error &ex)
    {
        return nullptr;
    }
}

std::vector<std::shared_ptr<wd::common::interfaces::storage::File>> wd::impl::winrt::interfaces::storage::WinRTDirectory::files()
{
    std::vector<std::shared_ptr<wd::common::interfaces::storage::File>> result;

    if (dir == nullptr)
    {
        return result;
    }
    try
    {
        for (const auto& entry : dir.GetFilesAsync().get())
        {
            auto fileRT = std::make_shared<wd::impl::winrt::interfaces::storage::WinRTFile>(m_path / entry.Name().c_str());

            if (!fileRT->open())
            {
                continue;
            }

            result.push_back(fileRT);
        }
        
        return result;
    }
    catch (const hresult_error &ex)
    {
        result.clear();
        return result;
    }
    
    return result;
}

std::vector<std::shared_ptr<wd::common::interfaces::storage::Directory>> wd::impl::winrt::interfaces::storage::WinRTDirectory::folders()
{
    std::vector<std::shared_ptr<wd::common::interfaces::storage::Directory>> result;

    if (dir == nullptr)
    {
        return result;
    }
    try
    {
        for (const auto& file : dir.GetFoldersAsync().get())
        {
            auto folder = std::make_shared<wd::impl::winrt::interfaces::storage::WinRTDirectory>(m_path / file.Name().c_str());
        
            if (!folder->open())
            {
                continue;
            }
            
            result.push_back(folder);
        }
        
        return result;
    }
    catch (const hresult_error &ex)
    {
        result.clear();
        return result;
    }
    
    return result;
}

std::filesystem::path wd::impl::winrt::interfaces::storage::WinRTDirectory::path()
{
    return m_path;
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::rename(std::string newName)
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        dir.RenameAsync(to_hstring(newName)).get();
        m_path.replace_filename(newName);
        return true;
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
    return false;
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::remove()
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        dir.DeleteAsync().get();
        return true;
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
    return false;
}

bool MoveFolder(StorageFolder source, StorageFolder destinationContainer)
{
    try
    {
        StorageFolder destinationFolder =
            destinationContainer.CreateFolderAsync(source.Name(), CreationCollisionOption::OpenIfExists).get();

        for (auto file : source.GetFilesAsync().get())
        {
            file.MoveAsync(destinationFolder, file.Name(), NameCollisionOption::GenerateUniqueName).get();
        }

        for (auto folder : source.GetFoldersAsync().get())
        {
            MoveFolder(folder, destinationFolder);
        }
        return true;
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::move(std::filesystem::path targetPath)
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        StorageFolder target = ApplicationData::Current().LocalFolder();

        for (const auto &part : targetPath)
        {
            hstring partStr = hstring(part.wstring());
            target = target.GetFolderAsync(partStr).get();
        }

        if (MoveFolder(dir, target))
        {
            m_path = targetPath;
            return true;
        }
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
    return false;
}

bool CopyFolder(StorageFolder source, StorageFolder destinationContainer)
{
    try
    {
        StorageFolder destinationFolder =
            destinationContainer.CreateFolderAsync(source.Name(), CreationCollisionOption::OpenIfExists).get();

        for (auto file : source.GetFilesAsync().get())
        {
            file.CopyAsync(destinationFolder, file.Name(), NameCollisionOption::GenerateUniqueName).get();
        }

        for (auto folder : source.GetFoldersAsync().get())
        {
            CopyFolder(folder, destinationFolder);
        }
        return true;
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::copy(std::filesystem::path targetPath)
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        StorageFolder target = ApplicationData::Current().LocalFolder();

        for (const auto &part : targetPath)
        {
            hstring partStr = hstring(part.wstring());
            target = target.GetFolderAsync(partStr).get();
        }

        if (CopyFolder(dir, target))
        {
            m_path = targetPath;
            return true;
        }
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
    return false;
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::dirExists(std::string name)
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        auto item = dir.GetItemAsync(to_hstring(name)).get();
        return item && item.IsOfType(StorageItemTypes::Folder);
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
    return false;
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::fileExists(std::string name)
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        auto item = dir.GetItemAsync(to_hstring(name)).get();
        return item && item.IsOfType(StorageItemTypes::File);
    }
    catch (const hresult_error &ex)
    {
        return false;
    }
    return false;
}

std::string wd::impl::winrt::interfaces::storage::WinRTDirectory::name() 
{
    if (dir == nullptr)
    {
        return "";
    }
    return m_path.filename().string();
}

std::shared_ptr<wd::common::interfaces::storage::Directory> wd::impl::winrt::interfaces::storage::WinRTDirectory::parent() 
{
    if (dir == nullptr)
    {
        return nullptr;
    }
    if (m_path.empty())
    {
        return nullptr;
    }
    auto folder = std::make_shared<wd::impl::winrt::interfaces::storage::WinRTDirectory>(m_path.parent_path());
    if (!folder->open())
    {
        return nullptr;
    }
    return folder;
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::exists() 
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        std::error_code ec;
        return std::filesystem::is_directory(dir.Path().c_str(), ec);
    }
    catch (...)
    {
        return false;
    }
    return false;
}

bool wd::impl::winrt::interfaces::storage::WinRTDirectory::isEmpty() 
{
    if (dir == nullptr)
    {
        return false;
    }
    try
    {
        return dir.GetItemsAsync().get().Size() == 0;
    }
    catch (const ::winrt::hresult_error&)
    {
        return false;
    }
}

std::filesystem::file_time_type wd::impl::winrt::interfaces::storage::WinRTDirectory::lastModified() 
{
    if (dir == nullptr)
    {
        return std::filesystem::file_time_type::min();
    }
    try
    {
        return std::filesystem::last_write_time(dir.Path().c_str());
    }
    catch (...)
    {
        return std::filesystem::file_time_type::min();
    }
    return std::filesystem::file_time_type::min();
}
