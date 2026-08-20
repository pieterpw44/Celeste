#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

// *****************************************************************************************
//                              Defines
// *****************************************************************************************
#ifdef _WIN32
#define DEBUG_BREAK() __debugbreak()
#elif __linux__
#define DEBUG_BREAK() __builtin_debugtrap()
#elif __APPLE__
#define DEBUG_BREAK() __builtin_trap()
#endif

#define BIT(x) 1 << (x)
#define KB(x) ((unsigned long long)1024 * (x))
#define MB(x) ((unsigned long long)1024 * KB(x))
#define GB(x) ((unsigned long long)1024 * MB(x))
// *****************************************************************************************
//                              LOGGING
// *****************************************************************************************
enum TextColour
{
    TEXT_COLOR_BLACK,
    TEXT_COLOR_RED,
    TEXT_COLOR_GREEN,
    TEXT_COLOR_YELLOW,
    TEXT_COLOR_BLUE,
    TEXT_COLOR_MAGENTA,
    TEXT_COLOR_CYAN,
    TEXT_COLOR_WHITE,
    TEXT_COLOR_BRIGHT_BLACK,
    TEXT_COLOR_BRIGHT_RED,
    TEXT_COLOR_BRIGHT_GREEN,
    TEXT_COLOR_BRIGHT_YELLOW,
    TEXT_COLOR_BRIGHT_BLUE,
    TEXT_COLOR_BRIGHT_MAGENTA,
    TEXT_COLOR_BRIGHT_CYAN,
    TEXT_COLOR_BRIGHT_WHITE,
    COUNT
};

template<typename ...Args>
void _log(const char* prefix, const char* msg, TextColour colour, Args ...args)
{
    static const char* ColourTable[COUNT] =
    {
        "\x1b[30m",         //TEXT_COLOR_BLACK
        "\x1b[31m",         //TEXT_COLOR_RED   
        "\x1b[32m",         //TEXT_COLOR_GREEN
        "\x1b[33m",         //TEXT_COLOR_YELLOW
        "\x1b[34m",         //TEXT_COLOR_BLUE
        "\x1b[35m",         //TEXT_COLOR_MAGENTA
        "\x1b[36m",         //TEXT_COLOR_CYAN
        "\x1b[37m",         //TEXT_COLOR_WHITE
        "\x1b[90m",         //TEXT_COLOR_BRIGHT_BLACK
        "\x1b[91m",         //TEXT_COLOR_BRIGHT_RED 
        "\x1b[92m",         //TEXT_COLOR_BRIGHT_GREEN
        "\x1b[93m",         //TEXT_COLOR_BRIGHT_YELLOW
        "\x1b[94m",         //TEXT_COLOR_BRIGHT_BLUE
        "\x1b[95m",         //TEXT_COLOR_BRIGHT_MAGENTA
        "\x1b[96m",         //TEXT_COLOR_BRIGHT_CYAN
        "\x1b[97m",         //TEXT_COLOR_BRIGHT_WHITE
    };

    char formatBuffer[8192] = {};
    sprintf(formatBuffer, "%s %s %s \033[0m", ColourTable[colour], prefix, msg);

    char textBuffer[8192] = {};
    sprintf(textBuffer, formatBuffer, args...);

    puts(textBuffer);
}

#define SM_TRACE(msg, ...) _log("TRACE: ", msg, TextColour::TEXT_COLOR_GREEN, ##__VA_ARGS__);
#define SM_WARN(msg, ...) _log("WARN: ", msg, TextColour::TEXT_COLOR_YELLOW, ##__VA_ARGS__);
#define SM_ERROR(msg, ...) _log("ERROR: ", msg, TextColour::TEXT_COLOR_RED, ##__VA_ARGS__);
#define SM_ASSERT(x, msg, ...) {if (!(x)) SM_ERROR(msg, ##__VA_ARGS__); DEBUG_BREAK();}

// *****************************************************************************************
//                              BUMP ALLOCATOR
// *****************************************************************************************
struct BumpAllocator
{
    size_t capacity;
    size_t used;
    char* memory;
};

BumpAllocator make_allocator(size_t size)
{
    BumpAllocator ba = {};
    ba.memory = (char*)malloc(size);

    if (ba.memory)
    {
        ba.capacity = size;
        memset(ba.memory, 0, size);
    }
    else
    {
        SM_ASSERT(false, "Failed to create memory");
    }

    return ba;
}

char* bump_alloc(BumpAllocator* bumpAllocator, size_t size)
{
    char* result = nullptr;
    size_t alignedSize = (size + 7) & ~ 7;              // First 4 bits are set to 0
    if (bumpAllocator->used + alignedSize <= bumpAllocator->capacity)
    {
        result = bumpAllocator->memory + bumpAllocator->used;
        bumpAllocator->used += alignedSize;
    }   
    else
    {
        SM_ASSERT(false, "BumpAllocator is full");
    }

    return result;
}
// *****************************************************************************************
//                              File I/O
// *****************************************************************************************
long long get_timestamp(char* file)
{
    struct stat file_stat = {};
    stat(file, &file_stat);
    return file_stat.st_mtime;
}

bool file_exists(char* filePath)
{
    SM_ASSERT(filePath, "No filePath supplied");

    auto file = fopen(filePath, "rb");
    if (!file)
    {
        return false;
    }
    fclose(file);

    return true;
}

long get_file_size(char* filePath)
{
    //SM_ASSERT(filePath, "No filePath supplied");

    long fileSize = 0;
    auto file = fopen(filePath, "rb");
    if (!file)
    {
        SM_ERROR("Failed to open file: %s", filePath);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    fclose(file);

    return fileSize;
}

char* read_file(char* filePath, int* fileSize, char* buffer)
{
    // SM_ASSERT(filePath, "No filePath supplied");
    // SM_ASSERT(fileSize, "No file size supplied");
    // SM_ASSERT(buffer, "No buffer supplied");

    *fileSize = 0;
    auto file = fopen(filePath, "rb");
    if (!file)
    {
        SM_ERROR("Failed to open file");
        return nullptr;
    }

    fseek(file, 0, SEEK_END);
    *fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    memset(buffer, 0, *fileSize + 1);
    fread(buffer, sizeof(char), *fileSize, file);

    fclose(file);

    return buffer;
}

char* read_file(char* filePath, int* fileSize, BumpAllocator* bumpAllocator)
{
    char* file = nullptr;
    long fileSize2 = get_file_size(filePath);

    if (fileSize2)
    {
        char* buffer = bump_alloc(bumpAllocator, fileSize2 + 1);

        file = read_file(filePath, fileSize, buffer);
    }

    return file;
}

void write_file(char* filePath, char* buffer, int size)
{
    SM_ASSERT(filePath, "No filePath supplied");
    SM_ASSERT(buffer, "No buffer supplied");

    auto file = fopen(filePath, "wb");
    if (!file)
    {
        SM_ERROR("Failed to open file");
        return;
    }
    
    fwrite(buffer, sizeof(char), size, file);

    fclose(file);
}

bool copy_file(char* fileName, char* outName, char* buffer)
{
    int fileSize = 0;
    char* data = read_file(fileName, &fileSize, buffer);

    auto outputFile = fopen(outName, "wb");
    if (!outputFile)
    {
        SM_ERROR("Failed to create file: %s", outName);
        return false;
    }

    int result = fwrite(data, sizeof(char), fileSize, outputFile);
    if (!result)
    {
        SM_ERROR("Failed to write new file: %s", outName);
        return false;
    }

    fclose(outputFile);

    return true;
}

bool copy_file(char* fileName, char* outName, BumpAllocator* bumpAllocator)
{
    char* file = nullptr;
    long fileSize2 = get_file_size(fileName);

    if (fileSize2)
    {
        char* buffer = bump_alloc(bumpAllocator, fileSize2 + 1);

        return copy_file(fileName, outName, buffer);
    }

    return false;
}
