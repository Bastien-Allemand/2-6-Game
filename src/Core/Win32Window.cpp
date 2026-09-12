#include "pch.h"
#include "Win32Window.h"

bool Win32Window::Init(int _width, int _height, const wchar_t* _title)
{
    m_width = _width;
    m_height = _height;

    WNDCLASS wc = {};
    wc.lpfnWndProc = Win32Window::WndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"EngineWindowClass";
    RegisterClass(&wc);

    m_hwnd = CreateWindowEx(
        0, wc.lpszClassName, _title, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, _width, _height,
        nullptr, nullptr, wc.hInstance, this);

    if (!m_hwnd) return true;

    ShowWindow(m_hwnd, SW_SHOW);
    UpdateWindow(m_hwnd);
    return false;
}

void Win32Window::Shutdown()
{
    if (m_hwnd)
    {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
}

void Win32Window::PollEvents()
{
    MSG msg = {};
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

bool Win32Window::PopEvent(WindowEvent& _outEvent)
{
    if (m_event_head == m_event_tail) return false;
    _outEvent = m_events[m_event_head];
    m_event_head = (m_event_head + 1) % k_max_events;
    return true;
}

bool Win32Window::GcIsFocused() const
{
    return GetForegroundWindow() == m_hwnd;
}

void Win32Window::SHideCursor(bool _hide)
{
    ShowCursor(!_hide);
}

bool Win32Window::GcMousePosition(int& _x, int& _y) const
{
    POINT p;
    if (!GetCursorPos(&p)) return false;
    if (!ScreenToClient(m_hwnd, &p)) return false;

    _x = p.x;
    _y = p.y;
    return true;
}

void Win32Window::SMousePosition(int _x, int _y)
{
    POINT p = { _x, _y };
    if (ClientToScreen(m_hwnd, &p))
    {
        SetCursorPos(p.x, p.y);
    }
}

void Win32Window::STitle(const wchar_t* _title)
{
    if (m_hwnd)
    {
        SetWindowText(m_hwnd, _title);
    }
}

void Win32Window::PushEvent(const WindowEvent& _event)
{
    m_events[m_event_tail] = _event;
    m_event_tail = (m_event_tail + 1) % k_max_events;
    if (m_event_tail == m_event_head)
    {
        m_event_head = (m_event_head + 1) % k_max_events;
    }
}

LRESULT CALLBACK Win32Window::WndProc(HWND _hwnd, UINT _msg, WPARAM _wParam, LPARAM _lParam)
{
    Win32Window* window = (Win32Window*)GetWindowLongPtr(_hwnd, GWLP_USERDATA);

    if (_msg == WM_NCCREATE)
    {
        CREATESTRUCT* cs = (CREATESTRUCT*)_lParam;
        Win32Window* createdWindow = (Win32Window*)cs->lpCreateParams;
        SetWindowLongPtr(_hwnd, GWLP_USERDATA, (LONG_PTR)createdWindow);
        return DefWindowProc(_hwnd, _msg, _wParam, _lParam);
    }

    if (window)
    {
        switch (_msg)
        {
        case WM_SIZE:
        {
            window->m_width = LOWORD(_lParam);
            window->m_height = HIWORD(_lParam);
            WindowEvent e;
            e.type = WINDOW_EVENT_TYPE::RESIZE;
            e.width = window->m_width;
            e.height = window->m_height;
            window->PushEvent(e);
            break;
        }
        case WM_SETFOCUS:
        {
            WindowEvent e;
            e.type = WINDOW_EVENT_TYPE::FOCUS_GAINED;
            window->PushEvent(e);
            break;
        }
        case WM_KILLFOCUS:
        {
            WindowEvent e;
            e.type = WINDOW_EVENT_TYPE::FOCUS_LOST;
            window->PushEvent(e);
            break;
        }
        case WM_DESTROY:
        {
            WindowEvent e;
            e.type = WINDOW_EVENT_TYPE::CLOSE;
            window->PushEvent(e);
            PostQuitMessage(0);
            return 0;
        }
        default:
            break;
        }
    }

    return DefWindowProc(_hwnd, _msg, _wParam, _lParam);
}