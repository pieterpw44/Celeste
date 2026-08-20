#include "celeste_lib.h"
#include "platform.h"
#include "glcorearb.h"

#ifdef _WIN32
#include "win32_platform.cpp"
#endif

#include "gl_renderer.h"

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