#include "celeste_lib.h"

// *****************************************************************************************
//                              Platform Globals
// *****************************************************************************************
static bool running{true};

// *****************************************************************************************
//                              Platform Functions
// *****************************************************************************************
bool create_window(int w, int h, const char* title);
void update_window();

// *****************************************************************************************
//                              Windows Platform
// *****************************************************************************************
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
// *****************************************************************************************
//                              Windows Globals
// *****************************************************************************************
static HWND window;

// *****************************************************************************************
//                              Platform Implementation
// *****************************************************************************************
LRESULT CALLBACK window_callback(HWND wnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;

    switch (msg)
    {
        case WM_CLOSE:
        {
            running = false;
            break;
        }

        default:
        {
            result = DefWindowProc(wnd, msg, wParam, lParam);
        }
    }

    return result;
}

bool create_window(int w, int h, const char* title)
{
    HINSTANCE instance = GetModuleHandleA(0);

    WNDCLASSA wc = {};
    wc.hInstance = instance;
    wc.hIcon = LoadIcon(instance, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpfnWndProc = window_callback;
    wc.lpszClassName = "CelesteWindow";

    if (!RegisterClassA(&wc))
    {
        return false;
    }

    int dwStyle = WS_OVERLAPPEDWINDOW;

    window = CreateWindowExA(0, wc.lpszClassName, title, dwStyle, CW_USEDEFAULT, CW_USEDEFAULT, w, h, NULL, NULL, instance, NULL);

    if (window == NULL)
    {
        return false;
    }

    ShowWindow(window, SW_SHOW);

    return true;
}

void update_window()
{
    MSG msg = {};

    while (PeekMessage(&msg, window, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

#endif


int main(void)
{
    if (create_window(1200, 720, "Celeste Clone"))
    {
        SM_TRACE("Test");
        SM_ERROR("Test");
        SM_WARN("Test");
    }
 
    while (running)
    {
        update_window();    

    }

    return 0;
}