#include "core.h"

IN_VAR bool running = true;

IN LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    if (msg == WM_CLOSE) {
        running = false;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wparam, lparam);
}

int main() {
    HINSTANCE hinstance = GetModuleHandleW(NULL);

    WNDCLASSW wndclass = {0};
    wndclass.lpfnWndProc    = window_proc;
    wndclass.hInstance      = hinstance;
    wndclass.hCursor        = LoadCursorW(NULL, IDC_ARROW);
    wndclass.hbrBackground  = NULL;
    wndclass.lpszClassName  = L"roundabout";
    RegisterClassW(&wndclass);

    DWORD wnd_exstyle   = 0;
    DWORD wnd_style     = WS_OVERLAPPEDWINDOW;

    RECT wnd_rect = { 0, 0, 1280, 720 };
    AdjustWindowRectEx(&wnd_rect, wnd_style, FALSE, wnd_exstyle);

    HWND hwnd = CreateWindowExW(
        wnd_exstyle,
        L"roundabout",
        L"Roundabout",
        wnd_style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wnd_rect.right - wnd_rect.left,
        wnd_rect.bottom - wnd_rect.top,
        NULL,
        NULL,
        hinstance,
        NULL
    );
    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (running) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            DispatchMessageW(&msg);
        }
    }

    DestroyWindow(hwnd);

    return 0;
}
