#pragma once
#include "Platform/IWindow.h"

class Win32Window : public IWindow
{
public:
    Win32Window() = default;
    ~Win32Window() override { Shutdown(); }

    bool Init(int _width, int _height, const wchar_t* _title) override;
    void Shutdown() override;

    void PollEvents() override;
    bool PopEvent(WindowEvent& _outEvent) override;

    int GcWidth() const override { return m_width; }
    int GcHeight() const override { return m_height; }
    bool GcIsFocused() const override;
    void* GNativeHandle() const override { return (void*)m_hwnd; }
    void SHideCursor(bool _hide) override;
    bool GcMousePosition(int& _x, int& _y) const override;
    void SMousePosition(int _x, int _y) override;
    void STitle(const wchar_t* _title) override;

protected:
private:
    static LRESULT CALLBACK WndProc(HWND _hwnd, UINT _msg, WPARAM _wParam, LPARAM _lParam);
    void PushEvent(const WindowEvent& _event);

private:
    HWND m_hwnd = nullptr;
    int m_width = 0;
    int m_height = 0;

    static constexpr int k_max_events = 256;
    WindowEvent m_events[k_max_events] = {};
    int m_event_head = 0;
    int m_event_tail = 0;
};