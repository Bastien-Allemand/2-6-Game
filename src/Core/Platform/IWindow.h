#pragma once

enum class WINDOW_EVENT_TYPE
{
    NONE = 0,
    CLOSE,
    RESIZE,
    FOCUS_GAINED,
    FOCUS_LOST
};

struct WindowEvent
{
    WINDOW_EVENT_TYPE type = WINDOW_EVENT_TYPE::NONE;
    int width = 0;
    int height = 0;
};

class IWindow
{
public:
    virtual ~IWindow() = default;
    virtual bool Init(int _width, int _height, const wchar_t* _title) = 0;
    virtual void Shutdown() = 0;
    virtual void PollEvents() = 0;
    virtual bool PopEvent(WindowEvent& _outEvent) = 0;
    virtual int GcWidth() const = 0;
    virtual int GcHeight() const = 0;
    virtual bool GcIsFocused() const = 0;
    virtual void* GNativeHandle() const = 0;
    virtual void SHideCursor(bool _hide) = 0;
    virtual bool GcMousePosition(int& _x, int& _y) const = 0;
    virtual void SMousePosition(int _x, int _y) = 0;
    virtual void STitle(const wchar_t* _title) = 0;

protected:
};