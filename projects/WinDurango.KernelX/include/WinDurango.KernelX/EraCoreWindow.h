#pragma once
#include <windows.foundation.h>
#include <windows.system.h>
#include <windows.ui.core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <wrl.h>
#ifdef WINRT_CROSS_PLATFORM
#include "WDCoreWindow.h"
#endif
#include <windows.ui.input.h>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::UI::Core;
using namespace ABI::Windows::System;

MIDL_INTERFACE("79b9d5f2-879e-4b89-b798-79e47598030c")
ICoreWindowEra : public IInspectable
{
  public:
    virtual HRESULT _abi_get_Bounds(Rect * rect) = 0;
    virtual HRESULT _abi_get_Dispatcher(ICoreDispatcher * *dispatcher) = 0;
    virtual HRESULT _abi_get_IsInputEnabled(boolean * value) = 0;
    virtual HRESULT _abi_set_IsInputEnabled(boolean value) = 0;
    virtual HRESULT _abi_get_Visible(boolean * value) = 0;
    virtual HRESULT Activate() = 0;
    virtual HRESULT Close() = 0;
    virtual HRESULT GetAsyncKeyState(ABI::Windows::System::VirtualKey virtualKey,
                                     ABI::Windows::UI::Core::CoreVirtualKeyStates * KeyState) = 0;
    virtual HRESULT GetKeyState(ABI::Windows::System::VirtualKey virtualKey,
                                ABI::Windows::UI::Core::CoreVirtualKeyStates * KeyState) = 0;
    virtual HRESULT _abi_add_Activated(ITypedEventHandler<CoreWindow *, WindowActivatedEventArgs *> * handler,
                                       EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_Activated(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_CharacterReceived(ITypedEventHandler<CoreWindow *, CharacterReceivedEventArgs *> * handler,
                                               EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_CharacterReceived(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_Closed(ITypedEventHandler<CoreWindow *, CoreWindowEventArgs *> * handler,
                                    EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_Closed(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_InputEnabled(ITypedEventHandler<CoreWindow *, InputEnabledEventArgs *> * handler,
                                          EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_InputEnabled(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_KeyDown(ITypedEventHandler<CoreWindow *, KeyEventArgs *> * handler,
                                     EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_KeyDown(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_KeyUp(ITypedEventHandler<CoreWindow *, KeyEventArgs *> * handler,
                                   EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_KeyUp(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_PointerMoved(ITypedEventHandler<CoreWindow *, PointerEventArgs *> * handler,
                                          EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_PointerMoved(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_PointerEntered(ITypedEventHandler<CoreWindow *, PointerEventArgs *> * handler,
                                            EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_PointerEntered(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_PointerExited(ITypedEventHandler<CoreWindow *, PointerEventArgs *> * handler,
                                           EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_PointerExited(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_SizeChanged(ITypedEventHandler<CoreWindow *, WindowSizeChangedEventArgs *> * handler,
                                         EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_SizeChanged(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_VisibilityChanged(ITypedEventHandler<CoreWindow *, VisibilityChangedEventArgs *> * handler,
                                               EventRegistrationToken * token) = 0;
    virtual HRESULT _abi_remove_VisibilityChanged(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_PointerWheelChanged(ITypedEventHandler<CoreWindow *, PointerEventArgs*>* handler, EventRegistrationToken* token) = 0;
    virtual HRESULT _abi_remove_PointerWheelChanged(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_remove_PointerPressed(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_PointerPressed(ITypedEventHandler<CoreWindow *, PointerEventArgs*>* handler, EventRegistrationToken* token) = 0;
    virtual HRESULT _abi_remove_PointerReleased(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_PointerReleased(ITypedEventHandler<CoreWindow *, PointerEventArgs*>* handler, EventRegistrationToken* token) = 0;
    virtual HRESULT _abi_get_PointerCursor(ABI::Windows::UI::Core::ICoreCursor** PointerCursor) = 0;
    virtual HRESULT _abi_set_PointerCursor(ABI::Windows::UI::Core::ICoreCursor* PointerCursor) = 0;
    virtual HRESULT _abi_get_PointerPosition(ABI::Windows::Foundation::Point* PointerPosition) = 0;
};

class CoreWindowEra : public ICoreWindowEra
{
public:
    ICoreWindow *m_realWindow = nullptr;

    CoreWindowEra(CoreWindow *realWind)
    {
        m_realWindow = reinterpret_cast<ICoreWindow*>(realWind);
        InterlockedIncrement(&m_RefCount);
    }
    #ifdef WINRT_CROSS_PLATFORM
    CoreWindowEra()
    {
        m_realWindow = Make<WDCoreWindow>().Detach();
        InterlockedIncrement(&m_RefCount);
    }
    #endif

    HRESULT _abi_get_Bounds(Rect *rect) override;
    HRESULT _abi_get_Dispatcher(ICoreDispatcher **dispatcher) override;
    HRESULT _abi_get_IsInputEnabled(boolean *value) override;
    HRESULT _abi_set_IsInputEnabled(boolean value) override;
    HRESULT _abi_get_Visible(boolean *value) override;
    HRESULT Activate() override;
    HRESULT Close() override;
    HRESULT GetAsyncKeyState(ABI::Windows::System::VirtualKey virtualKey,
                             ABI::Windows::UI::Core::CoreVirtualKeyStates *KeyState) override;
    HRESULT GetKeyState(ABI::Windows::System::VirtualKey virtualKey,
                        ABI::Windows::UI::Core::CoreVirtualKeyStates *KeyState) override;
    HRESULT _abi_add_Activated(ITypedEventHandler<CoreWindow *, WindowActivatedEventArgs *> *handler,
                               EventRegistrationToken *token) override;
    HRESULT _abi_remove_Activated(EventRegistrationToken token) override;
    HRESULT _abi_add_CharacterReceived(ITypedEventHandler<CoreWindow *, CharacterReceivedEventArgs *> *handler,
                                       EventRegistrationToken *token) override;
    HRESULT _abi_remove_CharacterReceived(EventRegistrationToken token) override;
    HRESULT _abi_add_Closed(ITypedEventHandler<CoreWindow *, CoreWindowEventArgs *> *handler,
                            EventRegistrationToken *token) override;
    HRESULT _abi_remove_Closed(EventRegistrationToken token) override;
    HRESULT _abi_add_InputEnabled(ITypedEventHandler<CoreWindow *, InputEnabledEventArgs *> *handler,
                                  EventRegistrationToken *token) override;
    HRESULT _abi_remove_InputEnabled(EventRegistrationToken token) override;
    HRESULT _abi_add_KeyDown(ITypedEventHandler<CoreWindow *, KeyEventArgs *> *handler,
                             EventRegistrationToken *token) override;
    HRESULT _abi_remove_KeyDown(EventRegistrationToken token) override;
    HRESULT _abi_add_KeyUp(ITypedEventHandler<CoreWindow *, KeyEventArgs *> *handler,
                           EventRegistrationToken *token) override;
    HRESULT _abi_remove_KeyUp(EventRegistrationToken token) override;
    HRESULT _abi_add_PointerMoved(ITypedEventHandler<CoreWindow *, PointerEventArgs *> *handler,
                                  EventRegistrationToken *token) override;
    HRESULT _abi_remove_PointerMoved(EventRegistrationToken token) override;
    HRESULT _abi_add_PointerEntered(ITypedEventHandler<CoreWindow *, PointerEventArgs *> *handler,
                                    EventRegistrationToken *token) override;
    HRESULT _abi_remove_PointerEntered(EventRegistrationToken token) override;
    HRESULT _abi_add_PointerExited(ITypedEventHandler<CoreWindow *, PointerEventArgs *> *handler,
                                   EventRegistrationToken *token) override;
    HRESULT _abi_remove_PointerExited(EventRegistrationToken token) override;
    HRESULT _abi_add_SizeChanged(ITypedEventHandler<CoreWindow *, WindowSizeChangedEventArgs *> *handler,
                                 EventRegistrationToken *token) override;
    HRESULT _abi_remove_SizeChanged(EventRegistrationToken token) override;
    HRESULT _abi_add_VisibilityChanged(ITypedEventHandler<CoreWindow *, VisibilityChangedEventArgs *> *handler,
                                       EventRegistrationToken *token) override;
    HRESULT _abi_remove_VisibilityChanged(EventRegistrationToken token) override;
    HRESULT _abi_add_PointerWheelChanged(ITypedEventHandler<CoreWindow *, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT _abi_remove_PointerWheelChanged(EventRegistrationToken token) override;
    HRESULT _abi_remove_PointerPressed(EventRegistrationToken token) override;
    HRESULT _abi_add_PointerPressed(ITypedEventHandler<CoreWindow *, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT _abi_remove_PointerReleased(EventRegistrationToken token) override;
    HRESULT _abi_add_PointerReleased(ITypedEventHandler<CoreWindow *, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT _abi_get_PointerCursor(ABI::Windows::UI::Core::ICoreCursor** PointerCursor) override;
    HRESULT _abi_set_PointerCursor(ABI::Windows::UI::Core::ICoreCursor* PointerCursor) override;
    HRESULT _abi_get_PointerPosition(ABI::Windows::Foundation::Point* PointerPosition) override;

    // IInspectable + IUnknown
    HRESULT QueryInterface(const IID &riid, void **ppvObject) override;
    ULONG AddRef() override;
    ULONG Release() override;

    HRESULT GetIids(ULONG *iidCount, IID **iids) override;
    HRESULT GetRuntimeClassName(HSTRING *className) override;
    HRESULT GetTrustLevel(TrustLevel *trustLevel) override;


private:
    ULONG m_RefCount = 0;
};

MIDL_INTERFACE("88edf458-f2c8-49f4-be1f-c256b388bc11")
IMouseDeviceEra : public IInspectable
{
    virtual HRESULT _abi_add_MouseMoved(ITypedEventHandler<ABI::Windows::Devices::Input::MouseDevice*, ABI::Windows::Devices::Input::MouseEventArgs*>* handler, EventRegistrationToken* token) = 0;
    virtual HRESULT _abi_remove_MouseMoved(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_add_MouseWheelMoved(ITypedEventHandler<ABI::Windows::Devices::Input::MouseDevice*, ABI::Windows::Devices::Input::MouseEventArgs*>* handler, EventRegistrationToken* token) = 0;
    virtual HRESULT _abi_remove_MouseWheelMoved(EventRegistrationToken token) = 0;
    virtual HRESULT _abi_get_MousePositionDelta(ABI::Windows::Devices::Input::MouseDelta* mousePositionDelta) = 0;
    virtual HRESULT _abi_get_MouseWheelDelta(INT* mouseWheelDelta) = 0;
    virtual HRESULT _abi_get_HorizontalMouseWheelDelta(INT* horizontalMouseWheelDelta) = 0;
};

class MouseDeviceEra : public IMouseDeviceEra
{
public:
    ABI::Windows::Devices::Input::IMouseDevice *m_realDevice = nullptr;

    MouseDeviceEra(ABI::Windows::Devices::Input::IMouseDevice *realDev)
    {
        m_realDevice = realDev;
        InterlockedIncrement(&m_RefCount);
    }

    HRESULT _abi_add_MouseMoved(ITypedEventHandler<ABI::Windows::Devices::Input::MouseDevice*, ABI::Windows::Devices::Input::MouseEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realDevice->add_MouseMoved(handler, token);
    }

    HRESULT _abi_remove_MouseMoved(EventRegistrationToken token) override
    {
        return m_realDevice->remove_MouseMoved(token);
    }

    HRESULT _abi_add_MouseWheelMoved(ITypedEventHandler<ABI::Windows::Devices::Input::MouseDevice*, ABI::Windows::Devices::Input::MouseEventArgs*>* handler, EventRegistrationToken* token) override
    {
        *token = EventRegistrationToken();
        return S_OK;
    }

    HRESULT _abi_remove_MouseWheelMoved(EventRegistrationToken token) override
    {
        return S_OK;
    }

    HRESULT _abi_get_MousePositionDelta(ABI::Windows::Devices::Input::MouseDelta* mousePositionDelta) override
    {
        POINT Point{};
        GetCursorPos(&Point);
        mousePositionDelta->X = Point.x;
        mousePositionDelta->Y = Point.y;
        return S_OK;
    }

    HRESULT _abi_get_MouseWheelDelta(INT* mouseWheelDelta) override
    {
        *mouseWheelDelta = 0;
        return S_OK;
    }

    HRESULT _abi_get_HorizontalMouseWheelDelta(INT* horizontalMouseWheelDelta) override
    {
        *horizontalMouseWheelDelta = 0;
        return S_OK;
    }

    // IInspectable + IUnknown
    HRESULT QueryInterface(const IID& riid, void** ppvObject) override
    {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IInspectable) || riid == __uuidof(IMouseDeviceEra))
        {
            *ppvObject = this;
            AddRef();
            return S_OK;
        }

        char iidstr[sizeof("{AAAAAAAA-BBBB-CCCC-DDEE-FFGGHHIIJJKK}")];
        OLECHAR iidwstr[sizeof(iidstr)];
        StringFromGUID2(riid, iidwstr, ARRAYSIZE(iidwstr));
        WideCharToMultiByte(CP_UTF8, 0, iidwstr, -1, iidstr, sizeof(iidstr), nullptr, nullptr);
        MessageBoxA(nullptr, iidstr, typeid(*this).name(), MB_OK);
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG AddRef() override
    {
        m_realDevice->AddRef();
        return InterlockedIncrement(&m_RefCount);
    }

    ULONG Release() override
    {
        m_realDevice->Release();
        ULONG RefCount = InterlockedDecrement(&m_RefCount);
        if (!RefCount) delete this;
        return RefCount;
    }

    HRESULT GetIids(ULONG* iidCount, IID** iids) override
    {
        return m_realDevice->GetIids(iidCount, iids);
    }

    HRESULT GetRuntimeClassName(HSTRING* className) override
    {
        return m_realDevice->GetRuntimeClassName(className);
    }

    HRESULT GetTrustLevel(TrustLevel* trustLevel) override
    {
        return m_realDevice->GetTrustLevel(trustLevel);
    }

private:
    ULONG m_RefCount = 0;
};

MIDL_INTERFACE("B47A37BF-3D6B-4F88-83E8-6DCB4012FFB0")
IGestureRecognizerEra : public IInspectable
{
public:
    virtual HRESULT STDMETHODCALLTYPE _abi_get_GestureSettings(ABI::Windows::UI::Input::GestureSettings* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_GestureSettings(ABI::Windows::UI::Input::GestureSettings value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_IsInertial(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_IsActive(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_ShowGestureFeedback(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_ShowGestureFeedback(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_PivotCenter(ABI::Windows::Foundation::Point* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_PivotCenter(ABI::Windows::Foundation::Point value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_PivotRadius(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_PivotRadius(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_InertiaTranslationDeceleration(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_InertiaTranslationDeceleration(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_InertiaRotationDeceleration(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_InertiaRotationDeceleration(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_InertiaExpansionDeceleration(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_InertiaExpansionDeceleration(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_InertiaTranslationDisplacement(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_InertiaTranslationDisplacement(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_InertiaRotationAngle(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_InertiaRotationAngle(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_InertiaExpansion(FLOAT* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_InertiaExpansion(FLOAT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_ManipulationExact(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_ManipulationExact(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_CrossSlideThresholds(ABI::Windows::UI::Input::CrossSlideThresholds* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_CrossSlideThresholds(ABI::Windows::UI::Input::CrossSlideThresholds value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_CrossSlideHorizontally(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_CrossSlideHorizontally(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_CrossSlideExact(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_CrossSlideExact(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_AutoProcessInertia(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_AutoProcessInertia(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_MouseWheelParameters(ABI::Windows::UI::Input::IMouseWheelParameters** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_get_BoundingRect(ABI::Windows::Foundation::Rect* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_put_BoundingRect(ABI::Windows::Foundation::Rect value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_CanBeDoubleTap(ABI::Windows::UI::Input::IPointerPoint* value, boolean* canBeDoubleTap) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_ProcessDownEvent(ABI::Windows::UI::Input::IPointerPoint* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_ProcessMoveEvents(__FIVector_1_Windows__CUI__CInput__CPointerPoint* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_ProcessUpEvent(ABI::Windows::UI::Input::IPointerPoint* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_ProcessMouseWheelEvent(ABI::Windows::UI::Input::IPointerPoint* value, boolean isShiftKeyDown, boolean isControlKeyDown) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_ProcessInertia() = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_CompleteGesture() = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_Tapped(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CTappedEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_Tapped(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_RightTapped(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CRightTappedEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_RightTapped(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_Holding(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CHoldingEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_Holding(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_Dragging(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CDraggingEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_Dragging(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_ManipulationStarted(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CManipulationStartedEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_ManipulationStarted(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_ManipulationUpdated(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CManipulationUpdatedEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_ManipulationUpdated(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_ManipulationInertiaStarting(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CManipulationInertiaStartingEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_ManipulationInertiaStarting(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_ManipulationCompleted(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CManipulationCompletedEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_ManipulationCompleted(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_CrossSliding(__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CCrossSlidingEventArgs* handler, EventRegistrationToken* pCookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_CrossSliding(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_PressingStarted(void* handler, EventRegistrationToken* pCookie) = 0; //__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CPressingStartedEventArgs
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_PressingStarted(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_PressingUpdated(void* handler, EventRegistrationToken* pCookie) = 0; //__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CPressingUpdatedEventArgs
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_PressingUpdated(EventRegistrationToken cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE _abi_add_PressingCompleted(void* handler, EventRegistrationToken* pCookie) = 0; //__FITypedEventHandler_2_Windows__CUI__CInput__CGestureRecognizer_Windows__CUI__CInput__CPressingCompletedEventArgs
    virtual HRESULT STDMETHODCALLTYPE _abi_remove_PressingCompleted(EventRegistrationToken cookie) = 0;
};

class GestureRecognizerEra : public IGestureRecognizerEra
{
public:
    ABI::Windows::UI::Input::IGestureRecognizer *m_realGestureRecognizer = nullptr;

    GestureRecognizerEra(ABI::Windows::UI::Input::IGestureRecognizer *realGestureRecognizer)
    {
        m_realGestureRecognizer = realGestureRecognizer;
        InterlockedIncrement(&m_RefCount);
    }

    HRESULT _abi_get_GestureSettings(ABI::Windows::UI::Input::GestureSettings* value) override
    {
        return m_realGestureRecognizer->get_GestureSettings(value);
    }
    HRESULT _abi_put_GestureSettings(ABI::Windows::UI::Input::GestureSettings value) override
    {
        return m_realGestureRecognizer->put_GestureSettings(value);
    }
    HRESULT _abi_get_IsInertial(boolean* value) override
    {
        return m_realGestureRecognizer->get_IsInertial(value);
    }
    HRESULT _abi_get_IsActive(boolean* value) override
    {
        return m_realGestureRecognizer->get_IsActive(value);
    }
    HRESULT _abi_get_ShowGestureFeedback(boolean* value) override
    {
        return m_realGestureRecognizer->get_ShowGestureFeedback(value);
    }
    HRESULT _abi_put_ShowGestureFeedback(boolean value) override
    {
        return m_realGestureRecognizer->put_ShowGestureFeedback(value);
    }
    HRESULT _abi_get_PivotCenter(ABI::Windows::Foundation::Point* value) override
    {
        return m_realGestureRecognizer->get_PivotCenter(value);
    }
    HRESULT _abi_put_PivotCenter(ABI::Windows::Foundation::Point value) override
    {
        return m_realGestureRecognizer->put_PivotCenter(value);
    }
    HRESULT _abi_get_PivotRadius(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_PivotRadius(value);
    }
    HRESULT _abi_put_PivotRadius(FLOAT value) override
    {
        return m_realGestureRecognizer->put_PivotRadius(value);
    }
    HRESULT _abi_get_InertiaTranslationDeceleration(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_InertiaTranslationDeceleration(value);
    }
    HRESULT _abi_put_InertiaTranslationDeceleration(FLOAT value) override
    {
        return m_realGestureRecognizer->put_InertiaTranslationDeceleration(value);
    }
    HRESULT _abi_get_InertiaRotationDeceleration(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_InertiaRotationDeceleration(value);
    }
    HRESULT _abi_put_InertiaRotationDeceleration(FLOAT value) override
    {
        return m_realGestureRecognizer->put_InertiaRotationDeceleration(value);
    }
    HRESULT _abi_get_InertiaExpansionDeceleration(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_InertiaExpansionDeceleration(value);
    }
    HRESULT _abi_put_InertiaExpansionDeceleration(FLOAT value) override
    {
        return m_realGestureRecognizer->put_InertiaExpansionDeceleration(value);
    }
    HRESULT _abi_get_InertiaTranslationDisplacement(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_InertiaTranslationDisplacement(value);
    }
    HRESULT _abi_put_InertiaTranslationDisplacement(FLOAT value) override
    {
        return m_realGestureRecognizer->put_InertiaTranslationDisplacement(value);
    }
    HRESULT _abi_get_InertiaRotationAngle(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_InertiaRotationAngle(value);
    }
    HRESULT _abi_put_InertiaRotationAngle(FLOAT value) override
    {
        return m_realGestureRecognizer->put_InertiaRotationAngle(value);
    }
    HRESULT _abi_get_InertiaExpansion(FLOAT* value) override
    {
        return m_realGestureRecognizer->get_InertiaExpansion(value);
    }
    HRESULT _abi_put_InertiaExpansion(FLOAT value) override
    {
        return m_realGestureRecognizer->put_InertiaExpansion(value);
    }
    HRESULT _abi_get_ManipulationExact(boolean* value) override
    {
        return m_realGestureRecognizer->get_ManipulationExact(value);
    }
    HRESULT _abi_put_ManipulationExact(boolean value) override
    {
        return m_realGestureRecognizer->put_ManipulationExact(value);
    }
    HRESULT _abi_get_CrossSlideThresholds(ABI::Windows::UI::Input::CrossSlideThresholds* value) override
    {
        return m_realGestureRecognizer->get_CrossSlideThresholds(value);
    }
    HRESULT _abi_put_CrossSlideThresholds(ABI::Windows::UI::Input::CrossSlideThresholds value) override
    {
        return m_realGestureRecognizer->put_CrossSlideThresholds(value);
    }
    HRESULT _abi_get_CrossSlideHorizontally(boolean* value) override
    {
        return m_realGestureRecognizer->get_CrossSlideHorizontally(value);
    }
    HRESULT _abi_put_CrossSlideHorizontally(boolean value) override
    {
        return m_realGestureRecognizer->put_CrossSlideHorizontally(value);
    }
    HRESULT _abi_get_CrossSlideExact(boolean* value) override
    {
        return m_realGestureRecognizer->get_CrossSlideExact(value);
    }
    HRESULT _abi_put_CrossSlideExact(boolean value) override
    {
        return m_realGestureRecognizer->put_CrossSlideExact(value);
    }
    HRESULT _abi_get_AutoProcessInertia(boolean* value) override
    {
        return m_realGestureRecognizer->get_AutoProcessInertia(value);
    }
    HRESULT _abi_put_AutoProcessInertia(boolean value) override
    {
        return m_realGestureRecognizer->put_AutoProcessInertia(value);
    }
    HRESULT _abi_get_MouseWheelParameters(ABI::Windows::UI::Input::IMouseWheelParameters** value) override
    {
        return m_realGestureRecognizer->get_MouseWheelParameters(value);
    }
    HRESULT _abi_get_BoundingRect(ABI::Windows::Foundation::Rect* value) override
    {
        *value = m_BoundingRect;
        return S_OK;
    }
    HRESULT _abi_put_BoundingRect(ABI::Windows::Foundation::Rect value) override
    {
        m_BoundingRect = value;
        return S_OK;
    }
    HRESULT _abi_CanBeDoubleTap(ABI::Windows::UI::Input::IPointerPoint* value, boolean* canBeDoubleTap) override
    {
        return m_realGestureRecognizer->CanBeDoubleTap(value, canBeDoubleTap);
    }
    HRESULT _abi_ProcessDownEvent(ABI::Windows::UI::Input::IPointerPoint* value) override
    {
        return m_realGestureRecognizer->ProcessDownEvent(value);
    }
    HRESULT _abi_ProcessMoveEvents(__FIVector_1_Windows__CUI__CInput__CPointerPoint* value) override
    {
        return m_realGestureRecognizer->ProcessMoveEvents(value);
    }
    HRESULT _abi_ProcessUpEvent(ABI::Windows::UI::Input::IPointerPoint* value) override
    {
        return m_realGestureRecognizer->ProcessUpEvent(value);
    }
    HRESULT _abi_ProcessMouseWheelEvent(ABI::Windows::UI::Input::IPointerPoint* value, boolean isShiftKeyDown, boolean isControlKeyDown) override
    {
        return m_realGestureRecognizer->ProcessMouseWheelEvent(value, isShiftKeyDown, isControlKeyDown);
    }
    HRESULT _abi_ProcessInertia() override
    {
        return m_realGestureRecognizer->ProcessInertia();
    }
    HRESULT _abi_CompleteGesture() override
    {
        return m_realGestureRecognizer->CompleteGesture();
    }
    HRESULT _abi_add_Tapped(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::TappedEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_Tapped(handler, token);
    }
    HRESULT _abi_remove_Tapped(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_Tapped(token);
    }
    HRESULT _abi_add_RightTapped(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::RightTappedEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_RightTapped(handler, token);
    }
    HRESULT _abi_remove_RightTapped(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_RightTapped(token);
    }
    HRESULT _abi_add_Holding(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::HoldingEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_Holding(handler, token);
    }
    HRESULT _abi_remove_Holding(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_Holding(token);
    }
    HRESULT _abi_add_Dragging(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::DraggingEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_Dragging(handler, token);
    }
    HRESULT _abi_remove_Dragging(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_Dragging(token);
    }
    HRESULT _abi_add_ManipulationStarted(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::ManipulationStartedEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_ManipulationStarted(handler, token);
    }
    HRESULT _abi_remove_ManipulationStarted(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_ManipulationStarted(token);
    }
    HRESULT _abi_add_ManipulationUpdated(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::ManipulationUpdatedEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_ManipulationUpdated(handler, token);
    }
    HRESULT _abi_remove_ManipulationUpdated(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_ManipulationUpdated(token);
    }
    HRESULT _abi_add_ManipulationInertiaStarting(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::ManipulationInertiaStartingEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_ManipulationInertiaStarting(handler, token);
    }
    HRESULT _abi_remove_ManipulationInertiaStarting(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_ManipulationInertiaStarting(token);
    }
    HRESULT _abi_add_ManipulationCompleted(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::ManipulationCompletedEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_ManipulationCompleted(handler, token);
    }
    HRESULT _abi_remove_ManipulationCompleted(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_ManipulationCompleted(token);
    }
    HRESULT _abi_add_CrossSliding(ITypedEventHandler<ABI::Windows::UI::Input::GestureRecognizer*, ABI::Windows::UI::Input::CrossSlidingEventArgs*>* handler, EventRegistrationToken* token) override
    {
        return m_realGestureRecognizer->add_CrossSliding(handler, token);
    }
    HRESULT _abi_remove_CrossSliding(EventRegistrationToken token) override
    {
        return m_realGestureRecognizer->remove_CrossSliding(token);
    }
    HRESULT _abi_add_PressingStarted(void* handler, EventRegistrationToken* token) override
    {
        *token = EventRegistrationToken();
        return S_OK;
    }
    HRESULT _abi_remove_PressingStarted(EventRegistrationToken token) override
    {
        return S_OK;
    }
    HRESULT _abi_add_PressingUpdated(void* handler, EventRegistrationToken* token) override
    {
        *token = EventRegistrationToken();
        return S_OK;
    }
    HRESULT _abi_remove_PressingUpdated(EventRegistrationToken token) override
    {
        return S_OK;
    }
    HRESULT _abi_add_PressingCompleted(void* handler, EventRegistrationToken* token) override
    {
        *token = EventRegistrationToken();
        return S_OK;
    }
    HRESULT _abi_remove_PressingCompleted(EventRegistrationToken token) override
    {
        return S_OK;
    }
    // IInspectable + IUnknown
    HRESULT QueryInterface(const IID& riid, void** ppvObject) override
    {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IInspectable) || riid == __uuidof(IGestureRecognizerEra))
        {
            *ppvObject = this;
            AddRef();
            return S_OK;
        }
        char iidstr[sizeof("{AAAAAAAA-BBBB-CCCC-DDEE-FFGGHHIIJJKK}")];
        OLECHAR iidwstr[sizeof(iidstr)];
        StringFromGUID2(riid, iidwstr, ARRAYSIZE(iidwstr));
        WideCharToMultiByte(CP_UTF8, 0, iidwstr, -1, iidstr, sizeof(iidstr), nullptr, nullptr);
        MessageBoxA(nullptr, iidstr, typeid(*this).name(), MB_OK);
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }
    ULONG AddRef() override
    {
        m_realGestureRecognizer->AddRef();
        return InterlockedIncrement(&m_RefCount);
    }
    ULONG Release() override
    {
        m_realGestureRecognizer->Release();
        ULONG RefCount = InterlockedDecrement(&m_RefCount);
        if (!RefCount) delete this;
        return RefCount;
    }
    HRESULT GetIids(ULONG* iidCount, IID** iids) override
    {
        return m_realGestureRecognizer->GetIids(iidCount, iids);
    }
    HRESULT GetRuntimeClassName(HSTRING* className) override
    {
        return m_realGestureRecognizer->GetRuntimeClassName(className);
    }
    HRESULT GetTrustLevel(TrustLevel* trustLevel) override
    {
        return m_realGestureRecognizer->GetTrustLevel(trustLevel);
    }
private:
    ULONG m_RefCount = 0;
    ABI::Windows::Foundation::Rect m_BoundingRect = {};
};

