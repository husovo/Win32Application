#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <stdio.h>
 // compile with gcc main.c -municode -lgdi32 -luser32 -o app.exe
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    // register the window class
    const wchar_t CLASS_NAME[] = L"simple window class"; // wchat_t == TCHAR
    WNDCLASS wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;


    RegisterClass(&wc);

    //create the window
    HWND hwnd = CreateWindowEx(
        0, // optional window style
        CLASS_NAME, // window class
        L"Main Window", // window text
        WS_OVERLAPPEDWINDOW, // window style
        // size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        NULL, // parernt window
        NULL, // menue
        hInstance, // isntance handle
        NULL
    );
    
    if(!hwnd)
    {
        MessageBox(NULL,L"Failed",L"Error",MB_ICONERROR);
        return 0;
    }

    ShowWindow(hwnd,nCmdShow);
    // Run the message loop.
    MSG msg = { };

    while(GetMessage(&msg,NULL,0,0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    //print the screen dimentions to the console
    int  x = GetSystemMetrics(SM_CXSCREEN);
    int  y = GetSystemMetrics(SM_CYSCREEN);

    printf("The screen size is: %dx%d\n", x, y);
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd,UINT uMsg,WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
        case WM_PAINT:
        {
            PAINTSTRUCT paint_struct;
            HDC hdc = BeginPaint(hwnd,&paint_struct);

            // all painting occurs here, between BeginPaint() and EndPaint()
            FillRect(hdc,&paint_struct.rcPaint,(HBRUSH)(COLOR_WINDOW + 1));

            EndPaint(hwnd,&paint_struct);
        }
        return 0;
        case WM_LBUTTONDOWN:
        {
            WCHAR szFilename[MAX_PATH];
            HINSTANCE hIns = GetModuleHandle(NULL);
            GetModuleFileName(hIns,szFilename,MAX_PATH);
            MessageBox(hwnd,szFilename,L"The program file is:",MB_OK | MB_ICONINFORMATION);
        }
        return 0;
    }
    return DefWindowProc(hwnd,uMsg,wParam,lParam);
}