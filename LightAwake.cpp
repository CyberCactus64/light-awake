//#include <Windows.h>
//#include <iostream>
//
//using namespace std;
//
//
//// tray menu IDs
//constexpr int EXIT_ID = 1001; // "Exit" button ID
//constexpr int START_ID = 1002; // "Start" button ID
//constexpr int STOP_ID = 1003; // "Stop" button ID
//
//constexpr auto IDI_APPICON1 = 101; // icon identifier (from resources)
//NOTIFYICONDATA icon_data = {}; // tray bar icon data
//
//static EXECUTION_STATE g_executionState = ES_CONTINUOUS;
//
//
//// deactivate Awake functionality
//static void StopAwake(HWND parent) {
//    g_executionState = SetThreadExecutionState(ES_CONTINUOUS);  // Reset to default power behavior
//    MessageBox(parent, TEXT("Awake disabled - PC can now sleep/shutdown."), TEXT("Awake"), MB_OK | MB_ICONINFORMATION);
//}
//
//// activate Awake functionality
//static void StartAwake(HWND parent) {
//    g_executionState = SetThreadExecutionState(ES_AWAYMODE_REQUIRED | ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);
//    if (g_executionState != NULL) {
//        MessageBox(parent, TEXT("Awake enabled - PC won't sleep/shutdown until stopped."), TEXT("Awake"), MB_OK | MB_ICONINFORMATION);
//    }
//    else {
//        MessageBox(parent, TEXT("Failed to enable Awake."), TEXT("Awake"), MB_OK | MB_ICONERROR);
//    }
//}
//
//// handle tray menu actions
//static void HandleTrayMenu(HWND hwnd, WPARAM wParam) {
//    switch (LOWORD(wParam)) {
//        case EXIT_ID: {
//            int exit_choice = MessageBox(NULL, TEXT("Do you really want to exit?"), TEXT("Awake"), MB_YESNO | MB_ICONQUESTION);
//            if (exit_choice == IDYES) DestroyWindow(hwnd);
//            else MessageBox(NULL, TEXT("Operation cancelled."), TEXT("Awake"), MB_OK | MB_ICONINFORMATION);
//            break;
//        }
//        case START_ID: {
//            StartAwake(hwnd);
//            break;
//        }
//        case STOP_ID: {
//            StopAwake(hwnd);
//            break;
//        }
//    }
//}
//
//// create tray menu
//static void CreateTrayMenu(HWND hwnd) {
//    HMENU popupMenu = CreatePopupMenu();
//
//    // "Start Awake" option
//    AppendMenu(popupMenu, MF_STRING, START_ID, TEXT("Start Awake"));
//
//    // "Stop Awake" option
//    AppendMenu(popupMenu, MF_STRING, STOP_ID, TEXT("Stop Awake"));
//
//    // separator
//    AppendMenu(popupMenu, MF_SEPARATOR, 0, NULL);
//
//    // "Exit" option
//    AppendMenu(popupMenu, MF_STRING, EXIT_ID, TEXT("Exit"));
//
//    // show the popup menu at cursor position
//    POINT pt;
//    GetCursorPos(&pt);
//    SetForegroundWindow(hwnd);
//    TrackPopupMenu(popupMenu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, hwnd, NULL);
//    PostMessage(hwnd, WM_NULL, 0, 0);
//}
//
//// tray icon window procedure
//static LRESULT CALLBACK TraybarIcon(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
//    switch (msg) {
//        case WM_CREATE:
//            // set up the tray icon
//            icon_data.cbSize = sizeof(NOTIFYICONDATA);
//            icon_data.hWnd = hwnd;
//            icon_data.uID = 1;
//            icon_data.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
//            icon_data.uCallbackMessage = WM_USER + 1;
//            icon_data.hIcon = LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_APPICON1)); // load icon from resources
//
//            if (!Shell_NotifyIcon(NIM_ADD, &icon_data))
//                cerr << "Error while loading the tray icon: " << GetLastError() << endl;
//            break;
//        case WM_USER + 1:
//            // if right click on tray icon, show menu
//            if (lParam == WM_RBUTTONDOWN || lParam == WM_CONTEXTMENU)
//                CreateTrayMenu(hwnd);
//            break;
//        case WM_COMMAND:
//            // handle menu actions
//            HandleTrayMenu(hwnd, wParam);
//            break;
//        case WM_DESTROY:
//            // remove tray icon on exit
//            Shell_NotifyIcon(NIM_DELETE, &icon_data);
//            PostQuitMessage(0);
//            break;
//        default:
//            return DefWindowProc(hwnd, msg, wParam, lParam);
//    }
//    return 0;
//}
//
//// MAIN
//int WINAPI WinMain(
//    _In_ HINSTANCE hInstance,
//    _In_opt_ HINSTANCE hPrevInstance,
//    _In_ LPSTR lpCmdLine,
//    _In_ int nCmdShow
//) {
//    MessageBox(NULL, TEXT("Right-click the tray icon to Start or Exit."), TEXT("Awake"), MB_OK | MB_ICONINFORMATION);
//
//    // register window class for tray icon
//    WNDCLASS wc = {};
//    wc.lpfnWndProc = TraybarIcon;
//    wc.hInstance = hInstance;
//    wc.lpszClassName = TEXT("TrayWindowClass");
//    RegisterClass(&wc);
//
//    // create invisible window to host the tray icon
//    HWND g_hWnd = CreateWindow(wc.lpszClassName, TEXT("Tray Window"), 0, 0, 0, 0, 0, nullptr, nullptr, hInstance, nullptr);
//    if (!g_hWnd) {
//        cerr << "Failed to create tray window." << endl;
//        return 1;
//    }
//
//    // message loop
//    MSG msg;
//    while (GetMessage(&msg, nullptr, 0, 0)) {
//        TranslateMessage(&msg);
//        DispatchMessage(&msg);
//    }
//
//    return 0;
//}


#include <Windows.h>

using namespace std;

// tray menu IDs
constexpr int EXIT_ID = 1001; // "Exit" button ID
constexpr int START_ID = 1002; // "Start" button ID
constexpr int STOP_ID = 1003; // "Stop" button ID

constexpr auto IDI_APPICON1 = 101; // icon identifier (from resources)
NOTIFYICONDATA icon_data = {};


// utilize user power settings
static void StopAwake(HWND hwnd) {
    SetThreadExecutionState(ES_CONTINUOUS);
    MessageBox(hwnd, TEXT("Your system will now use your previous power settings"), TEXT("Light Awake"), MB_OK | MB_ICONINFORMATION);
}

// do not turn off monitor and CPU
static void StartAwake(HWND hwnd) {
    EXECUTION_STATE es = SetThreadExecutionState(ES_AWAYMODE_REQUIRED | ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);
    if (es) MessageBox(hwnd, TEXT("Light Awake will keep your system up for you!"), TEXT("Light Awake"), MB_OK | MB_ICONINFORMATION);
    else MessageBox(hwnd, TEXT("Error while trying to start Light Awake"), TEXT("Light Awake"), MB_OK | MB_ICONERROR);
}

// handle tray menu actions
static void HandleMenu(HWND hwnd, WPARAM wParam) {
    switch (LOWORD(wParam)) {
    case START_ID: StartAwake(hwnd); break;
    case STOP_ID: StopAwake(hwnd); break;
    case EXIT_ID:
        if (MessageBox(hwnd, TEXT("Exit?"), TEXT("Light Awake"), MB_YESNO | MB_ICONQUESTION) == IDYES) {
            Shell_NotifyIcon(NIM_DELETE, &icon_data);
            PostQuitMessage(0);
        }
        break;
    }
}

// create tray menu
static void CreateTrayMenu(HWND hwnd) {
    HMENU hMenu = CreatePopupMenu();
    AppendMenu(hMenu, MF_STRING, START_ID, TEXT("START"));
    AppendMenu(hMenu, MF_STRING, STOP_ID, TEXT("STOP"));
    AppendMenu(hMenu, MF_SEPARATOR, 0, 0);
    AppendMenu(hMenu, MF_STRING, EXIT_ID, TEXT("Exit")); 

    POINT pt; GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(hMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, 0);
    PostMessage(hwnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);
}

// tray icon window procedure
static LRESULT CALLBACK TraybarIconProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: 
            // set up tray icon
            icon_data.cbSize = sizeof(NOTIFYICONDATA);
            icon_data.hWnd = hwnd;
            icon_data.uID = 1;
            icon_data.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
            icon_data.uCallbackMessage = WM_USER + 1;
            icon_data.hIcon = LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_APPICON1)); // load icon from resources
            lstrcpy(icon_data.szTip, TEXT("Light Awake"));
            Shell_NotifyIcon(NIM_ADD, &icon_data);
            break;
        case WM_USER + 1:
            // if right click on tray icon show menu
            if (lParam == WM_RBUTTONDOWN) CreateTrayMenu(hwnd);
            break;
        case WM_COMMAND:
            // handle tray menu actions
            HandleMenu(hwnd, wParam);
            break;
        case WM_DESTROY:
            Shell_NotifyIcon(NIM_DELETE, &icon_data);
            PostQuitMessage(0);
            break;
        default: return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// MAIN
int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow
) {
    MessageBox(NULL, TEXT("Right-click the tray icon to Start or Exit."), TEXT("Light Awake"), MB_OK | MB_ICONINFORMATION);

    // register window class for tray icon
    WNDCLASS wc = {};
    wc.lpfnWndProc = TraybarIconProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = TEXT("LightAwakeTray");
    RegisterClass(&wc);

    // create invisible window to host the tray icon
    HWND hwnd = CreateWindowEx(WS_EX_TOOLWINDOW, wc.lpszClassName, 0, WS_POPUP, 0, 0, 0, 0, HWND_MESSAGE, 0, hInstance, 0);
    if (!hwnd) return 1;

    // messages loop
    MSG msg;
    while (GetMessage(&msg, 0, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}