#pragma once
#include <windows.foundation.h>
#include <windows.system.h>
#include <windows.ui.core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <windows.h>
#include <wrl.h>
#include <CoreWindow.h>
#include <format>
#include <string>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::UI::Core;
using namespace ABI::Windows::System;

#ifdef WINRT_CROSS_PLATFORM
class WDWindowActivatedEventArgs : public RuntimeClass<RuntimeClassFlags<WinRt>, IWindowActivatedEventArgs, ICoreWindowEventArgs>
{
public:
    HRESULT STDMETHODCALLTYPE get_WindowActivationState(CoreWindowActivationState* value) override;
    HRESULT STDMETHODCALLTYPE get_Handled(boolean* value) override;
    HRESULT STDMETHODCALLTYPE put_Handled(boolean value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    boolean handled = false;
};

class WDVisibilityChangedEventArgs : public RuntimeClass<RuntimeClassFlags<WinRt>, IVisibilityChangedEventArgs, ICoreWindowEventArgs>
{
public:
    HRESULT STDMETHODCALLTYPE get_Visible(boolean* value) override;
    HRESULT STDMETHODCALLTYPE get_Handled(boolean* value) override;
    HRESULT STDMETHODCALLTYPE put_Handled(boolean value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    boolean handled = false;
};

class WDCoreDispatcher : public RuntimeClass<ICoreDispatcher>
{
public:
    HRESULT STDMETHODCALLTYPE get_HasThreadAccess(boolean* value) override;
    HRESULT STDMETHODCALLTYPE ProcessEvents(CoreProcessEventsOption options) override;
    HRESULT STDMETHODCALLTYPE RunAsync(CoreDispatcherPriority priority, IDispatchedHandler* agileCallback, IAsyncAction** value) override;
    HRESULT STDMETHODCALLTYPE RunIdleAsync(IIdleDispatchedHandler* agileCallback, IAsyncAction** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};

/**
 * @note I couldnt find ICoreWindowInterop, so I just had to use these docs
 * https://learn.microsoft.com/en-us/windows/win32/api/corewindow/nn-corewindow-icorewindowinterop
 */
class WDCoreWindow : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>, ICoreWindow, ICoreWindowInterop>
{
public:
    WDCoreWindow();

    HRESULT STDMETHODCALLTYPE get_AutomationHostProvider(IInspectable** value) override;
    HRESULT STDMETHODCALLTYPE get_Bounds(Rect* value) override;
    HRESULT STDMETHODCALLTYPE get_CustomProperties(Collections::IPropertySet** value) override;
    HRESULT STDMETHODCALLTYPE get_Dispatcher(ICoreDispatcher** value) override;
    HRESULT STDMETHODCALLTYPE get_FlowDirection(CoreWindowFlowDirection* value) override;
    HRESULT STDMETHODCALLTYPE put_FlowDirection(CoreWindowFlowDirection value) override;
    HRESULT STDMETHODCALLTYPE get_IsInputEnabled(boolean* value) override;
    HRESULT STDMETHODCALLTYPE put_IsInputEnabled(boolean value) override;
    HRESULT STDMETHODCALLTYPE get_PointerCursor(ICoreCursor** value) override;
    HRESULT STDMETHODCALLTYPE put_PointerCursor(ICoreCursor* value) override;
    HRESULT STDMETHODCALLTYPE get_PointerPosition(Point* value) override;
    HRESULT STDMETHODCALLTYPE get_Visible(boolean* value) override;
    HRESULT STDMETHODCALLTYPE Activate() override;
    HRESULT STDMETHODCALLTYPE Close() override;
    HRESULT STDMETHODCALLTYPE GetAsyncKeyState(VirtualKey value, CoreVirtualKeyStates* value_1) override;
    HRESULT STDMETHODCALLTYPE GetKeyState(VirtualKey value, CoreVirtualKeyStates* value_1) override;
    HRESULT STDMETHODCALLTYPE ReleasePointerCapture() override;
    HRESULT STDMETHODCALLTYPE SetPointerCapture() override;
    HRESULT STDMETHODCALLTYPE add_Activated(ITypedEventHandler<CoreWindow*, WindowActivatedEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_Activated(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_AutomationProviderRequested(ITypedEventHandler<CoreWindow*, AutomationProviderRequestedEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_AutomationProviderRequested(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_CharacterReceived(ITypedEventHandler<CoreWindow*, CharacterReceivedEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_CharacterReceived(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_Closed(ITypedEventHandler<CoreWindow*, CoreWindowEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_Closed(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_InputEnabled(ITypedEventHandler<CoreWindow*, InputEnabledEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_InputEnabled(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_KeyDown(ITypedEventHandler<CoreWindow*, KeyEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_KeyDown(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_KeyUp(ITypedEventHandler<CoreWindow*, KeyEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_KeyUp(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerCaptureLost(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerCaptureLost(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerEntered(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerEntered(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerExited(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerExited(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerMoved(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerMoved(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerPressed(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerPressed(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerReleased(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerReleased(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_TouchHitTesting(ITypedEventHandler<CoreWindow*, TouchHitTestingEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_TouchHitTesting(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_PointerWheelChanged(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_PointerWheelChanged(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_SizeChanged(ITypedEventHandler<CoreWindow*, WindowSizeChangedEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_SizeChanged(EventRegistrationToken token) override;
    HRESULT STDMETHODCALLTYPE add_VisibilityChanged(ITypedEventHandler<CoreWindow*, VisibilityChangedEventArgs*>* handler, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_VisibilityChanged(EventRegistrationToken token) override;

    HRESULT STDMETHODCALLTYPE get_WindowHandle(HWND* hwnd) override;
    HRESULT STDMETHODCALLTYPE put_MessageHandled(boolean value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    HWND m_hwnd = nullptr;
    ComPtr<ITypedEventHandler<CoreWindow*, WindowActivatedEventArgs*>> m_activated;
    ComPtr<ITypedEventHandler<CoreWindow*, VisibilityChangedEventArgs*>> m_visible;
};

class WDCoreWindowStatics : public RuntimeClass<IActivationFactory, ICoreWindowStatic>
{
public:
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;
    HRESULT STDMETHODCALLTYPE GetForCurrentThread(ICoreWindow** instance) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif