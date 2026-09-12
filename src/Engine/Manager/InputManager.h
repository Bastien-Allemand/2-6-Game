#pragma once
class IWindow;

class InputManager
{
public:
    static InputManager* GInstance();

    void Init(IWindow* _window);
    void Update();

    void ResetKeyStates() { memset(m_keyState, 0, sizeof(m_keyState)); memset(m_prevKeyState, 0, sizeof(m_prevKeyState)); }
    bool IsKeyDown(int32 _vKey);
    bool IsKeyPressed(int32 _vKey);
    bool IsKeyReleased(int32 _vKey);
    bool IskeyUp(int32 _vKey) { return !IsKeyDown(_vKey); }

private:
    InputManager();
    ~InputManager() = default;
    bool m_initialized = false;

    static InputManager* m_instance;

    IWindow* m_window = nullptr;

    bool m_keyState[256] = { false };
    bool m_prevKeyState[256] = { false };
};