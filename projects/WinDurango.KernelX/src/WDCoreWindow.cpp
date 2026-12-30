#include "WDCoreWindow.h"
#include "EraCoreApplication.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDWindowActivatedEventArgs::get_WindowActivationState(CoreWindowActivationState* value)
{
    OutputDebugStringA("get_WindowActivationState");
    if (!value)
    {
        return E_POINTER;
    }

    *value = CoreWindowActivationState_CodeActivated;

    return S_OK;
}

HRESULT WDWindowActivatedEventArgs::get_Handled(boolean* value)
{
    OutputDebugStringA("get_Handled");
    if (!value)
    {
        return E_POINTER;
    }

    *value = handled;

    return S_OK;
}

HRESULT WDWindowActivatedEventArgs::put_Handled(boolean value)
{
    OutputDebugStringA("put_Handled");
    if (!value)
    {
        return E_POINTER;
    }

    handled = value;

    return S_OK;
}

HRESULT WDWindowActivatedEventArgs::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.UI.Core.WindowActivatedEventArgs", 40, className);
}

HRESULT WDWindowActivatedEventArgs::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDVisibilityChangedEventArgs::get_Visible(boolean* value) 
{
    OutputDebugStringA("get_Visible WDVisibilityChangedEventArgs");
    if (!value)
    {
        return E_POINTER;
    }

    *value = true;

    return S_OK;
}

HRESULT WDVisibilityChangedEventArgs::get_Handled(boolean* value)
{
    OutputDebugStringA("get_Handled WDVisibilityChangedEventArgs");
    if (!value)
    {
        return E_POINTER;
    }

    *value = handled;

    return S_OK;
}

HRESULT WDVisibilityChangedEventArgs::put_Handled(boolean value)
{
    OutputDebugStringA("put_Handled WDVisibilityChangedEventArgs");
    if (!value)
    {
        return E_POINTER;
    }

    handled = value;

    return S_OK;
}

HRESULT WDVisibilityChangedEventArgs::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.UI.Core.VisibilityChangedEventArgs", 42, className);
}

HRESULT WDVisibilityChangedEventArgs::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

WDCoreWindow::WDCoreWindow() 
{
    /**
     * @note from:
     * https://learn.microsoft.com/en-us/windows/win32/learnwin32/creating-a-window
     */
    WNDCLASSW wc = { };
    wc.lpfnWndProc   = DefWindowProcW;
    wc.hInstance     = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"WinDurango";

    RegisterClassW(&wc);

    m_hwnd = CreateWindowExW(
        0,                              // Optional window styles.
        wc.lpszClassName,               // Window class
        L"WinDurango",                  // Window text
        WS_OVERLAPPEDWINDOW,            // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720,

        NULL,       // Parent window    
        NULL,       // Menu
        wc.hInstance,// Instance handle
        NULL        // Additional application data
    );
}

HRESULT WDCoreWindow::get_AutomationHostProvider(IInspectable** value) 
{
    OutputDebugStringA("get_AutomationHostProvider stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::get_Bounds(Rect* value) 
{
    OutputDebugStringA("get_Bounds");

    RECT rect{};
    GetClientRect(m_hwnd, &rect);

    *value = {
        0.0f, 0.0f, 
        float(rect.right), float(rect.bottom)
    };

    return S_OK;
}

HRESULT WDCoreWindow::get_CustomProperties(Collections::IPropertySet** value) 
{
    OutputDebugStringA("get_CustomProperties stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::get_Dispatcher(ICoreDispatcher** value) 
{
    OutputDebugStringA("get_Dispatcher");
    static ComPtr<WDCoreDispatcher> s_dispatcher = Make<WDCoreDispatcher>();
    return s_dispatcher.CopyTo(value);
}

HRESULT WDCoreWindow::get_FlowDirection(CoreWindowFlowDirection* value) 
{
    OutputDebugStringA("get_FlowDirection stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::put_FlowDirection(CoreWindowFlowDirection value) 
{
    OutputDebugStringA("put_FlowDirection stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::get_IsInputEnabled(boolean* value) 
{
    OutputDebugStringA("get_IsInputEnabled stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::put_IsInputEnabled(boolean value) 
{
    OutputDebugStringA("put_IsInputEnabled stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::get_PointerCursor(ICoreCursor** value) 
{
    OutputDebugStringA("get_PointerCursor stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::put_PointerCursor(ICoreCursor* value) 
{
    OutputDebugStringA("put_PointerCursor stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::get_PointerPosition(Point* value) 
{
    OutputDebugStringA("get_PointerPosition stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::get_Visible(boolean* value) 
{
    OutputDebugStringA("get_Visible");
    *value = IsWindowVisible(m_hwnd) != FALSE;
    return S_OK;
}

HRESULT WDCoreWindow::Activate() 
{
    OutputDebugStringA("Activate");

    ShowWindow(m_hwnd, SW_SHOWMAXIMIZED);

    if (m_visible)
    {
        m_visible->Invoke(this, Make<WDVisibilityChangedEventArgs>().Get());
    }
    if (m_activated)
    {
        m_activated->Invoke(this, Make<WDWindowActivatedEventArgs>().Get());
    }

    return S_OK;
}

HRESULT WDCoreWindow::Close() 
{
    OutputDebugStringA("Close");
    DestroyWindow(m_hwnd);
    return S_OK;
}

HRESULT WDCoreWindow::GetAsyncKeyState(VirtualKey value, CoreVirtualKeyStates* value_1) 
{
    OutputDebugStringA("GetAsyncKeyState stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::GetKeyState(VirtualKey value, CoreVirtualKeyStates* value_1) 
{
    OutputDebugStringA("GetKeyState stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::ReleasePointerCapture() 
{
    OutputDebugStringA("ReleasePointerCapture stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::SetPointerCapture() 
{
    OutputDebugStringA("SetPointerCapture stubbed");
    return E_NOTIMPL;
}

HRESULT WDCoreWindow::add_Activated(ITypedEventHandler<CoreWindow*, WindowActivatedEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_Activated");
    
    m_activated = handler;

    return S_OK;
}

HRESULT WDCoreWindow::remove_Activated(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_Activated");
    m_activated.Reset();
    return S_OK;
}

HRESULT WDCoreWindow::add_AutomationProviderRequested(ITypedEventHandler<CoreWindow*, AutomationProviderRequestedEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_AutomationProviderRequested stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_AutomationProviderRequested(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_AutomationProviderRequested stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_CharacterReceived(ITypedEventHandler<CoreWindow*, CharacterReceivedEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_CharacterReceived stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_CharacterReceived(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_CharacterReceived stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_Closed(ITypedEventHandler<CoreWindow*, CoreWindowEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_Closed stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_Closed(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_Closed stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_InputEnabled(ITypedEventHandler<CoreWindow*, InputEnabledEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_InputEnabled stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_InputEnabled(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_InputEnabled stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_KeyDown(ITypedEventHandler<CoreWindow*, KeyEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_KeyDown stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_KeyDown(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_KeyDown stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_KeyUp(ITypedEventHandler<CoreWindow*, KeyEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_KeyUp stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_KeyUp(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_KeyUp stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerCaptureLost(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerCaptureLost stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerCaptureLost(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerCaptureLost stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerEntered(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerEntered stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerEntered(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerEntered stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerExited(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerExited stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerExited(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerExited stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerMoved(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerMoved stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerMoved(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerMoved stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerPressed(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerPressed stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerPressed(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerPressed stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerReleased(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerReleased stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerReleased(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerReleased stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_TouchHitTesting(ITypedEventHandler<CoreWindow*, TouchHitTestingEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_TouchHitTesting stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_TouchHitTesting(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_TouchHitTesting stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_PointerWheelChanged(ITypedEventHandler<CoreWindow*, PointerEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_PointerWheelChanged stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_PointerWheelChanged(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_PointerWheelChanged stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_SizeChanged(ITypedEventHandler<CoreWindow*, WindowSizeChangedEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_SizeChanged stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreWindow::remove_SizeChanged(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_SizeChanged stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::add_VisibilityChanged(ITypedEventHandler<CoreWindow*, VisibilityChangedEventArgs*>* handler, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_VisibilityChanged");
    m_visible = handler;
    return S_OK;
}

HRESULT WDCoreWindow::remove_VisibilityChanged(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_VisibilityChanged");
    m_visible.Reset();
    return S_OK;
}

HRESULT WDCoreWindow::get_WindowHandle(HWND* hwnd) 
{
    if (!hwnd) 
    {
        return E_POINTER;
    }
    
    if (!m_hwnd)
    {
        return E_FAIL;
    }

    *hwnd = m_hwnd;
    return S_OK;
}

HRESULT WDCoreWindow::put_MessageHandled(boolean value) 
{
    OutputDebugStringA("put_MessageHandled stubbed");
    return S_OK;
}

HRESULT WDCoreWindow::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.UI.Core.CoreWindow", 26, className);
}

HRESULT WDCoreWindow::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDCoreDispatcher::get_HasThreadAccess(boolean* value) 
{
    *value = true;
    return S_OK;
}

/**
 * @note Based of the win32 events thing
 */
HRESULT WDCoreDispatcher::ProcessEvents(CoreProcessEventsOption options) 
{
    MSG message;

    OutputDebugStringA("ProcessEvents");

    if (options == CoreProcessEventsOption_ProcessUntilQuit)
    {
        while (GetMessageW(&message, nullptr, 0, 0) > 0) 
        { 
            TranslateMessage(&message); 
            DispatchMessageW(&message); 
        }
    
        OutputDebugStringA("ProcessEvents1");
        return S_OK;
    }

    if (options == CoreProcessEventsOption_ProcessOneAndAllPending)
    {
        if (!PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE))
        {
            WaitMessage();
        }
    }

    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) 
    {
        TranslateMessage(&message); DispatchMessageW(&message);
    }

    OutputDebugStringA("ProcessEvents2");

    return S_OK;
}

HRESULT WDCoreDispatcher::RunAsync(CoreDispatcherPriority priority, IDispatchedHandler* agileCallback, IAsyncAction** value) 
{
    OutputDebugStringA("RunAsync stubbed");
    *value = nullptr;
    return S_OK;
}

HRESULT WDCoreDispatcher::RunIdleAsync(IIdleDispatchedHandler* agileCallback, IAsyncAction** value) 
{
    OutputDebugStringA("RunIdleAsync stubbed");
    *value = nullptr;
    return E_NOTIMPL;
}

HRESULT WDCoreDispatcher::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.UI.Core.CoreDispatcher", 30, className);
}

HRESULT WDCoreDispatcher::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDCoreWindowStatics::ActivateInstance(IInspectable** instance) 
{
    OutputDebugStringA("ActivateInstance stubbed");
    if (!instance) 
    {
        return E_POINTER;
    }

    *instance = nullptr;

    return E_NOTIMPL;
}

HRESULT WDCoreWindowStatics::GetForCurrentThread(ICoreWindow** instance) 
{
    if (!instance) 
    {
        return E_POINTER;
    }

    *instance = get_CoreWindowEra();
    (*instance)->AddRef();

    return S_OK;
}

HRESULT WDCoreWindowStatics::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.UI.Core.CoreWindow", 26, className);
}

HRESULT WDCoreWindowStatics::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

#endif