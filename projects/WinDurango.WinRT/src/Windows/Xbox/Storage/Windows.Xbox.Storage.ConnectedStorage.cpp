#include "Windows.Xbox.Storage.ConnectedStorage.h"
#include <winrt/Windows.Storage.FileProperties.h>

winrt::Windows::Foundation::IAsyncAction wd::WinRT::ConnectedStorage::CreateContainer(winrt::hstring name) const
{
    winrt::hstring l_path { (std::filesystem::path(m_storagePath.c_str()) / std::filesystem::path(name.c_str())).c_str() };
    #ifndef WINRT_CROSS_PLATFORM
    if (!co_await DoesFolderExist(l_path))
    {
        auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(m_storagePath);
        co_await folder.CreateFolderAsync(name);
    }
    #else
    if (m_storageDir) 
    {
        m_storageDir->createFolder(name.c_str());
    }
    #endif
    co_return;
}

winrt::Windows::Foundation::IAsyncAction wd::WinRT::ConnectedStorage::Read(winrt::hstring containerName, winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, winrt::Windows::Storage::Streams::IBuffer> data) const
{
    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring l_path { (std::filesystem::path(m_storagePath.c_str()) / std::filesystem::path(containerName.c_str())).c_str() };
    if (!co_await DoesFolderExist(l_path))
    {
        co_await CreateContainer(containerName);
    }

    auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(l_path);

    for (auto const &pair : data)
    {
        auto fileName = pair.Key();
        auto file = co_await folder.GetFileAsync(fileName);
        auto fileBuffer = co_await winrt::Windows::Storage::FileIO::ReadBufferAsync(file);
        auto bufferByteAccess = fileBuffer.as<Windows::Storage::Streams::IBufferByteAccess>();
        uint8_t *fileData = nullptr;
        bufferByteAccess->Buffer(&fileData);
        auto dataBuffer = pair.Value();
        auto dataBufferByteAccess = dataBuffer.as<Windows::Storage::Streams::IBufferByteAccess>();
        uint8_t *dataBufferData = nullptr;
        dataBufferByteAccess->Buffer(&dataBufferData);
        memcpy(dataBufferData, fileData, fileBuffer.Length());
    }
    #else
    if (!m_storageDir->dirExists(winrt::to_string(containerName)))
    {
        co_await CreateContainer(containerName);
    }

    auto folder = m_storageDir->openFolder(std::filesystem::path(containerName.c_str()));

    for (auto const &pair : data)
    {
        auto fileName = pair.Key();
        auto file = folder->openFile(winrt::to_string(fileName));
        if (!file) 
        {
            OutputDebugStringA("Read File Doesnt Exist");
            throw winrt::hresult_error(0x80830008);
        }
        auto fileBuffer = file->read();
        auto dataBuffer = pair.Value();
        if (fileBuffer.size() > dataBuffer.Capacity())
        {
            OutputDebugStringA("Read overcap");
            throw winrt::hresult_error(E_FAIL);
        }
        memcpy(dataBuffer.data(), fileBuffer.data(), fileBuffer.size());
        dataBuffer.Length(static_cast<uint32_t>(fileBuffer.size()));
    }
    #endif

    co_return;
}

winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, winrt::Windows::Storage::Streams::IBuffer>> wd::WinRT::ConnectedStorage::Get(winrt::hstring containerName, winrt::Windows::Foundation::Collections::IIterable<winrt::hstring> blobsToRead) const
{
    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring l_path { (std::filesystem::path(m_storagePath.c_str()) / containerName.c_str()).c_str() };
    if (!co_await DoesFolderExist(l_path)) throw winrt::hresult_error(0x80830008); //E_GS_BLOB_NOT_FOUND

    auto Folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(l_path);
    auto Data = winrt::single_threaded_map<winrt::hstring, winrt::Windows::Storage::Streams::IBuffer>();

    for (auto const& Name : blobsToRead)
    {
        auto Item = co_await Folder.TryGetItemAsync(Name);
        if (!Item) throw winrt::hresult_error(0x80830008); //E_GS_BLOB_NOT_FOUND

        auto File = Item.as<winrt::Windows::Storage::StorageFile>();
        Data.Insert(Name, co_await winrt::Windows::Storage::FileIO::ReadBufferAsync(File));
    }

    co_return Data.GetView();
    #else
    if (!m_storageDir->dirExists(winrt::to_string(containerName))) throw winrt::hresult_error(0x80830008); //E_GS_BLOB_NOT_FOUND

    auto Folder = m_storageDir->openFolder(containerName.c_str());
    auto Data = winrt::single_threaded_map<winrt::hstring, winrt::Windows::Storage::Streams::IBuffer>();

    for (auto const& Name : blobsToRead)
    {
        if (!Folder->fileExists(winrt::to_string(Name)))
        {
            throw winrt::hresult_error(0x80830008); //E_GS_BLOB_NOT_FOUND
        }

        auto File = Folder->openFile(Name.c_str());
        if (!File->open())
        {
            throw winrt::hresult_error(E_FAIL);
        }

        std::string bytes = File->read();
        File->close();

        uint32_t size = static_cast<uint32_t>(bytes.size());
        winrt::Windows::Storage::Streams::Buffer buffer(size);
        buffer.Length(size);
        memcpy(buffer.data(), bytes.data(), size);

        Data.Insert(Name, buffer);
    }

    co_return Data.GetView();
    #endif
}

winrt::Windows::Foundation::IAsyncAction wd::WinRT::ConnectedStorage::Upload(winrt::hstring containerName, winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, winrt::Windows::Storage::Streams::IBuffer> blobsToWrite, winrt::Windows::Foundation::Collections::IIterable<winrt::hstring> blobsToDelete, winrt::hstring displayName) const
{
    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring l_path { (std::filesystem::path(m_storagePath.c_str()) / std::filesystem::path(containerName.c_str())).c_str() };
    if (!co_await DoesFolderExist(l_path))
    {
        co_await CreateContainer(containerName);
    }

    if (!displayName.empty())
    {
        auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(l_path);
        auto file = co_await folder.CreateFileAsync(L"DisplayName.txt", winrt::Windows::Storage::CreationCollisionOption::ReplaceExisting);
        co_await winrt::Windows::Storage::FileIO::WriteTextAsync(file, displayName);
    }

    auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(l_path);

    if (blobsToWrite != nullptr)
    {
        for (auto const &pair : blobsToWrite)
        {
            auto fileName = pair.Key();
            auto dataBuffer = pair.Value();
            auto file = co_await folder.CreateFileAsync(fileName, winrt::Windows::Storage::CreationCollisionOption::ReplaceExisting);
            co_await winrt::Windows::Storage::FileIO::WriteBufferAsync(file, dataBuffer);
        }
    }

    if (blobsToDelete != nullptr)
    {
        for (auto const& blobName : blobsToDelete)
        {
            if (auto item = co_await folder.TryGetItemAsync(blobName))
                co_await item.DeleteAsync();
        }
    }
    #else
    co_await CreateContainer(containerName);

    auto m_cont_folder = m_storageDir->openFolder(containerName.c_str());

    if (!m_cont_folder) 
    {
        co_return;
    }

    if (!displayName.empty())
    {
        /**
         * @todo tidy, couldnt be bothered to figure out the type
         */
        auto m_file = m_cont_folder->createFile("DisplayName.txt");
        
        if (!m_file) {
            OutputDebugStringA("Failed to create file");
            throw winrt::hresult_error(E_FAIL);
        }

        m_file->write(winrt::to_string(displayName));
        m_file->close();
    }

    if (blobsToWrite != nullptr)
    {
        for (auto const &pair : blobsToWrite)
        {
            auto m_file = m_cont_folder->createFile(pair.Key().c_str());
        
            if (!m_file) {
                OutputDebugStringA("Failed to create file");
                throw winrt::hresult_error(E_FAIL);
            }

            m_file->write(std::string(reinterpret_cast<char const *>(pair.Value().data()), pair.Value().Length()));
            m_file->close();
        }
    }

    if (blobsToDelete != nullptr)
    {
        for (auto const& blobName : blobsToDelete)
        {
            std::filesystem::remove(m_cont_folder->path() / blobName.c_str());
        }
    }
    #endif

    co_return;
}

winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Xbox::Storage::BlobInfo>> wd::WinRT::ConnectedStorage::GetBlobInfoAsync(winrt::hstring parentContainerName, winrt::hstring blobNamePrefix)
{
    winrt::Windows::Foundation::Collections::IVector<winrt::Windows::Xbox::Storage::BlobInfo> blobInfoVector = winrt::single_threaded_vector<winrt::Windows::Xbox::Storage::BlobInfo>();
    winrt::hstring s_prefix = blobNamePrefix;

    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring storagePath { (std::filesystem::path(m_storagePath.c_str()) / std::filesystem::path(parentContainerName.c_str())).c_str() };

    if (!co_await DoesFolderExist(storagePath)) 
    {
        co_return blobInfoVector.GetView();
    }

    auto storageFolder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(storagePath);
    auto files = co_await storageFolder.GetFilesAsync();

    for (auto file : files)
    {
        std::wstring_view str_view { file.Name() };
        if (!str_view._Starts_with(s_prefix))
        {
            continue;
        }

        winrt::Windows::Storage::FileProperties::BasicProperties folderProperties = co_await file.GetBasicPropertiesAsync();

        uint32_t size = folderProperties.Size();

        blobInfoVector.Append({file.Name(), size});
    }
    #else
    if (!m_storageDir->dirExists(winrt::to_string(parentContainerName)))
    {
        co_return blobInfoVector.GetView();
    }

    auto storageFolder = m_storageDir->openFolder(parentContainerName.c_str());

    for (const auto& file : storageFolder->files())
    {
        if (!file->path().filename().wstring().starts_with(std::wstring_view{ blobNamePrefix }))
        {
            continue;
        }

        std::error_code ec;
        std::uintmax_t file_size = std::filesystem::file_size(file->absolute_path(), ec);
        if (ec)
        {
            continue;
        }

        blobInfoVector.Append({winrt::hstring{ file->path().filename().wstring() }, static_cast<uint32_t>(file_size)});
    }
    #endif

    co_return blobInfoVector.GetView();
}

winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Xbox::Storage::ContainerInfo2>> wd::WinRT::ConnectedStorage::GetContainerInfo2Async()
{
    winrt::Windows::Foundation::Collections::IVector<winrt::Windows::Xbox::Storage::ContainerInfo2> containerInfoVector = winrt::single_threaded_vector<winrt::Windows::Xbox::Storage::ContainerInfo2>();

    OutputDebugStringA("GetContainerInfo2Async");

    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring storagePath = m_storagePath;
    auto storageFolder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(storagePath);
    auto folders = co_await storageFolder.GetFoldersAsync();

    for (auto folder : folders)
    {
        auto folderProperties = co_await folder.GetBasicPropertiesAsync();

        uint64_t size = folderProperties.Size();
        winrt::Windows::Foundation::DateTime date = folderProperties.DateModified();

        winrt::hstring displayName = {};
        if (co_await DoesFileExist(folder, L"DisplayName.txt"))
        {
            auto file = co_await folder.GetFileAsync(L"DisplayName.txt");
            displayName = co_await winrt::Windows::Storage::FileIO::ReadTextAsync(file);
        }

        if (displayName.empty())
        {
            displayName = folder.DisplayName();
        }

        containerInfoVector.Append({folder.Name(), size, displayName, date, false});
    }
    #else
    /**
     * @todo We should use a folder size func when we impl it
     */
    for (const auto& folder : m_storageDir->folders())
    {
        uint64_t size = 0;

        for (const auto& entry : std::filesystem::recursive_directory_iterator(folder->path()))
        {
            if (entry.is_regular_file())
            {
                size += entry.file_size();
            }
        }
        
        winrt::Windows::Foundation::DateTime date = std::chrono::clock_cast<winrt::clock>(folder->lastModified());

        winrt::hstring displayName = {};

        if (folder->fileExists("DisplayName.txt"))
        {
            auto file = folder->openFile("DisplayName.txt");
            if (file)
            {
                displayName = winrt::to_hstring(file->read());
            }
        }

        if (displayName.empty())
        {
            displayName = winrt::to_hstring(folder->name());
        }

        containerInfoVector.Append(
            {winrt::to_hstring(folder->name()), size, displayName, date, false});
    }
    #endif

    co_return containerInfoVector.GetView();
}

winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Xbox::Storage::ContainerInfo>> wd::WinRT::ConnectedStorage::GetContainerInfoAsync()
{
    winrt::Windows::Foundation::Collections::IVector<winrt::Windows::Xbox::Storage::ContainerInfo> containerInfoVector = winrt::single_threaded_vector<winrt::Windows::Xbox::Storage::ContainerInfo>();

    OutputDebugStringA("GetContainerInfoAsync");

    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring storagePath = m_storagePath;
    auto storageFolder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(storagePath);
    auto folders = co_await storageFolder.GetFoldersAsync();

    for (auto folder : folders)
    {
        auto folderProperties = co_await folder.GetBasicPropertiesAsync();

        uint64_t size = folderProperties.Size();
        winrt::Windows::Foundation::DateTime date = folderProperties.DateModified();

        winrt::hstring displayName = {};
        if (co_await DoesFileExist(folder, L"DisplayName.txt"))
        {
            auto file = co_await folder.GetFileAsync(L"DisplayName.txt");
            displayName = co_await winrt::Windows::Storage::FileIO::ReadTextAsync(file);
        }

        if (displayName.empty())
        {
            displayName = folder.DisplayName();
        }

        containerInfoVector.Append({folder.Name()});
    }
    #else
    /**
     * @todo We should use a folder size func when we impl it
     */
    for (const auto& folder : m_storageDir->folders())
    {
        containerInfoVector.Append({winrt::to_hstring(folder->name())});
    }
    #endif

    co_return containerInfoVector.GetView();
}

winrt::Windows::Foundation::IAsyncAction wd::WinRT::ConnectedStorage::DeleteContainer(winrt::hstring containerName)
{
    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring containerPath { (std::filesystem::path(m_storagePath.c_str()) / std::filesystem::path(containerName.c_str())).c_str() };
    if (co_await DoesFolderExist(containerPath))
    {
        auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(containerPath);
        co_await folder.DeleteAsync();
    }
    #else
    if (m_storageDir->dirExists(winrt::to_string(containerName)))
    {
        m_storageDir->openFolder(containerName.c_str())->remove();
    }
    #endif
    co_return;
}

winrt::Windows::Foundation::IAsyncAction wd::WinRT::ConnectedStorage::CreateDirectories(const wchar_t *storageType,
                                                                                        winrt::hstring &storagePath)
{
    co_await winrt::resume_background();

    #ifndef WINRT_CROSS_PLATFORM
    winrt::hstring packageName = ObtainPackageName();
    if (packageName.empty())
    {
        co_return;
    }

    winrt::hstring folderPath { (std::filesystem::path(winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path().c_str()) / std::filesystem::path("WinDurango")).c_str() };

    if (!co_await DoesFolderExist(folderPath))
    {
        auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path());
        co_await folder.CreateFolderAsync(L"WinDurango");
    }

    folderPath = winrt::hstring { (std::filesystem::path(folderPath.c_str()) / std::filesystem::path(storageType)).c_str() };

    if (!co_await DoesFolderExist(folderPath))
    {
        winrt::hstring l_path { (std::filesystem::path(winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path().c_str()) / std::filesystem::path("WinDurango")).c_str() };
        auto folder = co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(l_path);
        co_await folder.CreateFolderAsync(storageType);
    }

    storagePath = folderPath;
    #else
    winrt::hstring packageName = ObtainPackageName();
    if (packageName.empty())
    {
        co_return;
    }

    std::shared_ptr<wd::common::interfaces::storage::Directory> root = wd::common::WinDurango::GetInstance()->rootDir;
    if (!root) 
    {
        co_return;
    }

    if (!root->dirExists("WinDurango"))
    {
        root->createFolder("WinDurango");
    }

    std::shared_ptr<wd::common::interfaces::storage::Directory> wd_folder = root->openFolder("WinDurango");

    if (!wd_folder->dirExists(winrt::to_string(storageType)))
    {
        wd_folder->createFolder(winrt::to_string(storageType));
    }

    storagePath = wd_folder->createFolder(winrt::to_string(storageType))->path().native();
    #endif

    co_return;
}

winrt::Windows::Foundation::IAsyncOperation<bool> wd::WinRT::ConnectedStorage::DoesFolderExist(winrt::hstring path)
{
    OutputDebugStringA("DoesFolderExist");

    #ifndef WINRT_CROSS_PLATFORM
    try
    {
        std::wstring Path = std::filesystem::path(path.c_str()).make_preferred().native();
        if (!Path.empty() && Path.back() != L'\\')
        {
            Path += L'\\';
        }
        co_await winrt::Windows::Storage::StorageFolder::GetFolderFromPathAsync(Path);
    }
    catch (...)
    {
        co_return false;
    }

    co_return true;
    #else
    /**
     * @todo We should use our own lib, do this at some point
     */
    std::error_code ec;
    co_return std::filesystem::is_directory(std::filesystem::path(path.c_str()), ec);
    #endif
}

winrt::Windows::Foundation::IAsyncOperation<bool> wd::WinRT::ConnectedStorage::DoesFileExist(winrt::Windows::Storage::StorageFolder folder, winrt::hstring path)
{
    OutputDebugStringA("DoesFileExist Stubbed");

    #ifndef WINRT_CROSS_PLATFORM
    try
    {
        co_await folder.GetFileAsync(path);
    }
    catch (...)
    {
        co_return false;
    }

    co_return true;
    #else
    std::error_code ec;
    co_return std::filesystem::is_regular_file(std::filesystem::path(folder.Path().c_str()) / path.c_str(), ec);
    #endif
}

winrt::hstring wd::WinRT::ConnectedStorage::ObtainPackageName()
{
    #ifndef WINRT_CROSS_PLATFORM
    return winrt::Windows::ApplicationModel::Package::Current().Id().FamilyName();
    #else
    return L"WinDurango";
    #endif
}

winrt::Windows::Foundation::IAsyncAction wd::WinRT::ConnectedStorage::InitializeStorage(const wchar_t *name)
{
    co_await CreateDirectories(name, m_storagePath);

    #ifdef WINRT_CROSS_PLATFORM
    auto m_base_folder = wd::common::WinDurango::GetInstance()->rootDir;

    if (m_base_folder) 
    {
        m_storageDir = m_base_folder->createFolder("WinDurango")->createFolder(name);
    }
    #endif

    co_return;
}
