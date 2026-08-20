#include "celeste_lib.h"
#include "input.h"

#define GL_GLEXT_PROTOTYPES
#include "glcorearb.h"
#include "platform.h"

#ifdef _WIN32
#include "win32_platform.cpp"
#endif

#include "gl_renderer.cpp"

int main(void)
{
    BumpAllocator transientStorage = make_allocator(MB(50));

    if (!create_window(1200, 720, "Celeste Clone"))
    {
        SM_ASSERT(false, "Failed to create window.");
        return -1;
    }
    input.screenSizeX = 1200;
    input.screenSizeY = 720;

    if (!gl_init(&transientStorage))
    {

    }
 
    while (running)
    {
        update_window();     
        gl_render();

        platform_swap_buffers();
    }

    return 0;
}