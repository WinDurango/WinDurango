#include "IDXGIOutput.h"

//
// IUnknown
//
template <abi_t ABI> HRESULT DXGIOutput<ABI>::QueryInterface(REFIID riid, void **ppvObject)
{
    if (riid == xcom::guid_of<gfx::IDXGIOutput>())
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }

    IMPLEMENT_STUB();
    *ppvObject = nullptr;
    return E_NOTIMPL;
}

template <abi_t ABI> ULONG DXGIOutput<ABI>::AddRef()
{
    m_pFunction->AddRef();
    return InterlockedIncrement(&this->m_RefCount);
}

template <abi_t ABI> ULONG DXGIOutput<ABI>::Release()
{
    m_pFunction->Release();
    ULONG RefCount = InterlockedDecrement(&this->m_RefCount);
    if (!RefCount) delete this;
    return RefCount;
}

//
// IDXGIObject
//
template <abi_t ABI> HRESULT DXGIOutput<ABI>::SetPrivateData(GUID const &Name, uint32_t DataSize, void const *pData)
{
    IMPLEMENT_STUB();
    return E_NOTIMPL;
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::SetPrivateDataInterface(GUID const &Name, IUnknown const *pUnknown)
{
    IMPLEMENT_STUB();
    return E_NOTIMPL;
}

template <abi_t ABI>
HRESULT DXGIOutput<ABI>::SetPrivateDataInterfaceGraphics(_GUID const &Name, xbox::IGraphicsUnknown<ABI> const *pData)
{
    IMPLEMENT_STUB();
    return E_NOTIMPL;
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetPrivateData(_GUID const &Name, UINT *pDataSize, void *pData)
{
    return m_pFunction->GetPrivateData(Name, pDataSize, pData);
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetParent(_GUID const &riid, void **ppParent)
{
    IMPLEMENT_STUB();
    return E_NOTIMPL;
}

//
// IDXGIOutput
//
template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetDesc(DXGI_OUTPUT_DESC *pDesc)
{
    return m_pFunction->GetDesc(pDesc);
}

template <abi_t ABI>
HRESULT DXGIOutput<ABI>::GetDisplayModeList(DXGI_FORMAT EnumFormat, UINT Flags, UINT *pNumModes, DXGI_MODE_DESC *pDesc)
{
    return m_pFunction->GetDisplayModeList(EnumFormat, Flags, pNumModes, pDesc);
}

template <abi_t ABI>
HRESULT DXGIOutput<ABI>::FindClosestMatchingMode(DXGI_MODE_DESC const *pModeToMatch, DXGI_MODE_DESC *pClosestMatch,
                                                 IUnknown *pConcernedDevice)
{
    return m_pFunction->FindClosestMatchingMode(pModeToMatch, pClosestMatch, pConcernedDevice);
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::WaitForVBlank()
{
    return m_pFunction->WaitForVBlank();
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::TakeOwnership(IUnknown *pDevice, bool Exclusive)
{
    return m_pFunction->TakeOwnership(pDevice, Exclusive);
}

template <abi_t ABI> void DXGIOutput<ABI>::ReleaseOwnership()
{
    m_pFunction->ReleaseOwnership();
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetGammaControlCapabilities(DXGI_GAMMA_CONTROL_CAPABILITIES *pGammaCaps)
{
    return S_OK;
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::SetGammaControl(DXGI_GAMMA_CONTROL const *pArray)
{
    return S_OK;
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetGammaControl(DXGI_GAMMA_CONTROL *pArray)
{
    return S_OK;
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::SetDisplaySurface(IDXGISurface *pScanoutSurface)
{
    return m_pFunction->SetDisplaySurface(pScanoutSurface);
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetDisplaySurfaceData(IDXGISurface *pDestination)
{
    return m_pFunction->GetDisplaySurfaceData(pDestination);
}

template <abi_t ABI> HRESULT DXGIOutput<ABI>::GetFrameStatistics(DXGI_FRAME_STATISTICS *pStats)
{
    return m_pFunction->GetFrameStatistics(pStats);
}

#undef ABI_INTERFACE
#define ABI_INTERFACE(ABI) DXGIOutput<ABI>
D3D11_DECLARE_ABI_TEMPLATES();
