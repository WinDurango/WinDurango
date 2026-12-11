#pragma once
#include "d3d11_x.g.h"

template <abi_t ABI> class DXGIOutput : public gfx::IDXGIOutput<ABI>
{
public:
    IDXGIOutput *m_pFunction{};
    DXGIOutput(IDXGIOutput *pOutput)
    {
        m_pFunction = pOutput;
        if (this->m_RefCount != 0)
            this->m_RefCount = 0;
        InterlockedIncrement(&this->m_RefCount);
    }

    //
    // IUnknown
    //
    HRESULT QueryInterface(REFIID riid, void **ppvObject);
    ULONG AddRef();
    ULONG Release();

    //
    // IDXGIObject
    //
    HRESULT SetPrivateData(GUID const &Name, uint32_t DataSize, void const *pData);
    HRESULT SetPrivateDataInterface(GUID const &Name, IUnknown const *pUnknown);
    HRESULT SetPrivateDataInterfaceGraphics(_GUID const &Name, xbox::IGraphicsUnknown<ABI> const *pData);
    HRESULT GetPrivateData(_GUID const &Name, UINT *pDataSize, void *pData);
    HRESULT GetParent(_GUID const &riid, void **ppParent);

    //
    // IDXGIOutput
    //
    HRESULT GetDesc(DXGI_OUTPUT_DESC *pDesc);
    HRESULT GetDisplayModeList(DXGI_FORMAT EnumFormat, UINT Flags, UINT *pNumModes, DXGI_MODE_DESC *pDesc);
    HRESULT FindClosestMatchingMode(DXGI_MODE_DESC const *pModeToMatch, DXGI_MODE_DESC *pClosestMatch, IUnknown *pConcernedDevice);
    HRESULT WaitForVBlank();
    HRESULT TakeOwnership(IUnknown *pDevice, bool Exclusive);
    void ReleaseOwnership();
    HRESULT GetGammaControlCapabilities(DXGI_GAMMA_CONTROL_CAPABILITIES *pGammaCaps);
    HRESULT SetGammaControl(DXGI_GAMMA_CONTROL const *pArray);
    HRESULT GetGammaControl(DXGI_GAMMA_CONTROL *pArray);
    HRESULT SetDisplaySurface(IDXGISurface *pScanoutSurface);
    HRESULT GetDisplaySurfaceData(IDXGISurface *pDestination);
    HRESULT GetFrameStatistics(DXGI_FRAME_STATISTICS *pStats);
};

#undef ABI_INTERFACE
#define ABI_INTERFACE(ABI) DXGIOutput<ABI>
D3D11_DECLARE_ABI_TEMPLATES(extern);