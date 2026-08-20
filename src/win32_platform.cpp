#include "platform.h"
#include "celeste_lib.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "wglext.h"
// *****************************************************************************************
//                              Windows Globals
// *****************************************************************************************
static HWND window;
static HDC DC;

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

        case WM_SIZE:
        {
            RECT rect = {};
            GetClientRect(wnd, &rect);
            input.screenSizeX = rect.right - rect.left;
            input.screenSizeY = rect.bottom - rect.top;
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
    PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB = nullptr;
    PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB = nullptr;

    // Fake Window Initialisation - for Opengl context acquisition
    {
        window = CreateWindowExA(0, wc.lpszClassName, title, dwStyle, CW_USEDEFAULT, CW_USEDEFAULT, w, h, NULL, NULL, instance, NULL);

        if (window == NULL)
        {
            SM_ASSERT(false, "Failed to create Window");
            return false;
        }

        HDC fakeDC = GetDC(window);
        if (!fakeDC)
        {
            SM_ASSERT(false, "Failed to acquire DC");
            return false;
        }

        PIXELFORMATDESCRIPTOR pfd = {0};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cRedBits = 8;
        pfd.cGreenBits = 8;
        pfd.cBlueBits = 8;
        pfd.cAlphaBits = 8;
        pfd.cDepthBits = 24;

        int pixelformat = ChoosePixelFormat(fakeDC, &pfd);
        if (!pixelformat)
        {
            SM_ASSERT(false, "Failed to set Pixel Dexscriptor");
            return false;
        }

        if (!SetPixelFormat(fakeDC, pixelformat, &pfd))
        {
            SM_ASSERT(false, "Failed to set pixel format");
            return false;
        }

        HGLRC fakeRC = wglCreateContext(fakeDC);
        if (!fakeRC)
        {
            SM_ASSERT(false, "Failed to create rendering context");
            return false;
        }

        if (!wglMakeCurrent(fakeDC, fakeRC))
        {
            SM_ASSERT(false, "Failed to make context current");
            return false;
        }

        wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)platform_load_gl_function("wglChoosePixelFormatARB");
        wglCreateContextAttribsARB = (PFNWGLCREATECONTEXTATTRIBSARBPROC)platform_load_gl_function("wglCreateContextAttribsARB");

        if (!wglChoosePixelFormatARB || !wglCreateContextAttribsARB)
        {
            SM_ASSERT(false, "Failed to retrieve proc address");
            return false;
        }

        // Clean up
        wglMakeCurrent(fakeDC, 0);
        wglDeleteContext(fakeRC);
        ReleaseDC(window, fakeDC);

        // Cannot reuse the same (Device)Context
        DestroyWindow(window);
    }

    // Actual OpenGL initialisation
    {
        {
            RECT borderRect = {};
            AdjustWindowRectEx(&borderRect, dwStyle, 0, 0);

            w += borderRect.right - borderRect.left;
            h += borderRect.bottom - borderRect.top;
        }

        window = CreateWindowExA(0, wc.lpszClassName, title, dwStyle, CW_USEDEFAULT, CW_USEDEFAULT, w, h, NULL, NULL, instance, NULL);

        if (window == NULL)
        {
            SM_ASSERT(false, "Failed to create Window");
            return false;
        }

        DC = GetDC(window);
        if (!DC)
        {
            SM_ASSERT(false, "Failed to acquire DC");
            return false;
        }

        const int pixelAttribs[] = 
        {
            WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
            WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
            WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
            WGL_SWAP_METHOD_ARB, WGL_SWAP_COPY_ARB,
            WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
            WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB,
            WGL_COLOR_BITS_ARB, 32,
            WGL_ALPHA_BITS_ARB, 8,
            WGL_DEPTH_BITS_ARB, 24,
            0
        };

        UINT numPixelFormats;
        int pixelFormat = 0;
        if (!wglChoosePixelFormatARB(DC, pixelAttribs, 0, 1, &pixelFormat, &numPixelFormats))
        {
            SM_ASSERT(0, "Failed on wglChoosePixelFormatARB");
            return false;
        }

        PIXELFORMATDESCRIPTOR pfd = {0};
        DescribePixelFormat(DC, pixelFormat, sizeof(PIXELFORMATDESCRIPTOR), &pfd);

        if (!SetPixelFormat(DC, pixelFormat, &pfd))
        {
            SM_ASSERT(false, "Failed to set the picel format");
            return false;
        }

        const int contextAttribs[] = 
        {
            WGL_CONTEXT_MAJOR_VERSION_ARB, 4,
            WGL_CONTEXT_MINOR_VERSION_ARB, 3,
            WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
            WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_DEBUG_BIT_ARB,
            0
        };

        HGLRC RC = wglCreateContextAttribsARB(DC, 0, contextAttribs);
        if (!RC)
        {
            SM_ASSERT(false, "Failed to set the rendering context");
            return false;
        }

        if (!wglMakeCurrent(DC, RC))
        {
            SM_ASSERT(false, "Failed to make context current");
            return false;
        }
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

void* platform_load_gl_function(char* funcName)
{
    PROC proc = wglGetProcAddress(funcName);

    if (!proc)
    {
        static HMODULE openglDLL = LoadLibraryA("opengl32.dll");
        proc = GetProcAddress(openglDLL, funcName);

        if (!proc)
        {
            SM_ASSERT(false, "Failed to load %s", funcName);
            return nullptr;
        }
    }

    return (void*)proc;
}

void platform_swap_buffers()
{
    SwapBuffers(DC);
}