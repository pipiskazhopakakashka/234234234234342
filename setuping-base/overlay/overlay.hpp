#pragma once
#include <windows.h>
#include <dwmapi.h>
#include <string>

#pragma comment(lib, "dwmapi.lib")

class overlayxd {
public:
    HWND wnd = NULL;
    HWND target_wnd = NULL;
    int w, h;

    overlayxd(const char* name) {
        target_wnd = FindWindowA(NULL, name);
        if (!target_wnd) return;
        RECT r;
        GetWindowRect(target_wnd, &r);
        w = r.right - r.left;
        h = r.bottom - r.top;
        WNDCLASSEXA wc = { sizeof(WNDCLASSEXA), CS_HREDRAW | CS_VREDRAW, wnd_proc, 0, 0, GetModuleHandle(NULL), NULL, NULL, (HBRUSH)GetStockObject(BLACK_BRUSH), NULL, "OverlayClass", NULL };
        RegisterClassExA(&wc);
        wnd = CreateWindowExA(WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED, "OverlayClass", "Overlay", WS_POPUP, r.left, r.top, w, h, NULL, NULL, wc.hInstance, NULL);
        SetLayeredWindowAttributes(wnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
        const MARGINS m = { -1 };
        DwmExtendFrameIntoClientArea(wnd, &m);
        ShowWindow(wnd, SW_SHOW);
    }

    void update_pos() {
        if (!target_wnd) return;
        RECT r;
        GetWindowRect(target_wnd, &r);
        w = r.right - r.left;
        h = r.bottom - r.top;
        SetWindowPos(wnd, HWND_TOPMOST, r.left, r.top, w, h, SWP_NOACTIVATE);
    }

    static LRESULT CALLBACK wnd_proc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
        switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(wnd, &ps);
            EndPaint(wnd, &ps);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcA(wnd, msg, wp, lp);
    }

    bool is_running() {
        MSG m;
        while (PeekMessage(&m, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessage(&m);
            if (m.message == WM_QUIT) return false;
        }
        return true;
    }
};
