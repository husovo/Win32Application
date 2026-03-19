#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct appState{
    wchar_t text[256];
    int textLen;
}appState;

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

    // Allocate and innitialise the state
    appState *state = malloc(sizeof(appState));
    state->text[0] = L'0';
    state->textLen = 0;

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
        state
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
    appState *state = (appState*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    switch(uMsg)
    {
        case WM_DESTROY:
            if(state)
            free(state);

            PostQuitMessage(0);
        return 0;
        case WM_CREATE:
        {
            // recieve the state
            CREATESTRUCT *cs = (CREATESTRUCT *)lParam;
            appState *initial = (appState *)cs->lpCreateParams;
            SetWindowLongPtr(hwnd,GWLP_USERDATA,(LONG_PTR)initial);
        }
        return 0;
        case WM_CHAR:
        if (state && state->textLen < 255){
            wchar_t ch = (wchar_t)wParam;
            if(ch >= 32)
            {
                // add the ch to the buffer then null terminte it
                state->text[state->textLen++] = ch;
                state->text[state->textLen] = L'0';
                InvalidateRect(hwnd,NULL,TRUE);
            }

        }
        return 0;
        case WM_KEYDOWN:{
        if(wParam == VK_BACK && state->textLen > 0)
        {
            // handle space bar,
            state->textLen--;
            state->text[state->textLen] = L'\0';
            InvalidateRect(hwnd,NULL,TRUE);
        }
        if(wParam ==VK_RETURN)
        {
            // handle newline
            if(state->textLen < 255)
            state->text[state->textLen++] = L'\n';
            state->text[state->textLen] = L'\0';
            InvalidateRect(hwnd,NULL,TRUE);
        }
        if(wParam ==VK_TAB)
        {
            // handle tabs
            if(state->textLen < 255)
            state->text[state->textLen++] = L'\t';
            state->text[state->textLen] = L'\0';
            InvalidateRect(hwnd,NULL,TRUE);
        }
        }
        return 0;
        
        case WM_PAINT:
        {
            PAINTSTRUCT paint_struct;
            HDC hdc = BeginPaint(hwnd,&paint_struct);

            // all painting occurs here, between BeginPaint() and EndPaint()
            FillRect(hdc,&paint_struct.rcPaint,(HBRUSH)(COLOR_WINDOW + 1));
            if(state)
            {
                // print the text and format escape sequences
                RECT rc;
                GetClientRect(hwnd,&rc);
                DrawText(hdc,state->text,state->textLen,&rc,DT_LEFT | DT_TOP | DT_WORDBREAK | DT_EXPANDTABS);
            }

            EndPaint(hwnd,&paint_struct);
        }
        return 0;
        
    }
    return DefWindowProc(hwnd,uMsg,wParam,lParam);
}