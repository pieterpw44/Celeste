#pragma once

// *****************************************************************************************
//                              Platform Globals
// *****************************************************************************************
static bool running{true};

// *****************************************************************************************
//                              Platform Functions
// *****************************************************************************************
bool create_window(int w, int h, const char* title);
void update_window();
void* platform_load_gl_function(char* funcName);
void  platform_swap_buffers();