#include <Windows.h>
#include <cstdio>

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_MOUSEMOVE:
        printf("Mouse moving\n");
        return 0;

    case WM_KEYDOWN:
        printf("Key down: %u\n",
            static_cast<unsigned>(wParam));
        return 0;
    }

    return DefWindowProcW(
        hwnd, msg, wParam, lParam);
}

int main()
{
    HINSTANCE instance =
        GetModuleHandleW(nullptr);

    const wchar_t CLASS_NAME[] =
        L"HYD Window";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;

    if (!RegisterClassW(&wc))
    {
        printf("RegisterClass failed\n");
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"HYD Engine",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1280,
        720,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!hwnd)
    {
        printf("CreateWindowEx failed\n");
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);

    MSG msg = {};

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}