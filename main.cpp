#define UNICODE
#include <windows.h>
#include <string>
#include <vector>
#include <commdlg.h>
#include <shellapi.h>
using namespace std;

string text = {""};
int Y = 0;  
bool showCursor = true;
int cursor_pos = 0;

void LoadFileFromPath(const string& path) {
    FILE* file = fopen(path.c_str(), "r");
    if (!file) return;
    text.clear();
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = 0;
        text += buffer;
        text += '\n';
    }
    fclose(file);
    cursor_pos = 0;
}

void RegisterFileAssociation() {
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);

    string cmd = "\"";
    cmd += exePath;
    cmd += "\" \"%1\"";

    HKEY key;

    RegCreateKeyA(HKEY_CLASSES_ROOT, "MyTextEditor", &key);
    RegSetValueExA(key, NULL, 0, REG_SZ, (BYTE*)"Text File", 10);
    RegCloseKey(key);

    RegCreateKeyA(HKEY_CLASSES_ROOT, "MyTextEditor\\shell\\open\\command", &key);
    RegSetValueExA(key, NULL, 0, REG_SZ, (BYTE*)cmd.c_str(), cmd.size() + 1);
    RegCloseKey(key);

    RegCreateKeyA(HKEY_CLASSES_ROOT, ".txt\\OpenWithProgids", &key);
    RegSetValueExA(key, "MyTextEditor", 0, REG_SZ, (BYTE*)"", 1);
    RegCloseKey(key);

    MessageBoxA(NULL, "Registered! Right-click any .txt file and choose 'Open with' to select this editor.", "Success", MB_OK);
}

void OpenFile(HWND hwnd) {
    char filename[MAX_PATH] = "";
    OPENFILENAMEA ofn = {0};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST;

    if (GetOpenFileNameA(&ofn)) {
        FILE* file = fopen(filename, "r");
        if (!file) {
            MessageBoxA(hwnd, "Failed to open file", "Error", MB_OK);
            return;
        }
        text.clear();
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), file)) {
            buffer[strcspn(buffer, "\n")] = 0;
            text += buffer;
            text += '\n';
        }
        fclose(file);
        cursor_pos = 0;
        InvalidateRect(hwnd, NULL, TRUE);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    SIZE textSize = {0};

    switch (uMsg)
    {
        case WM_CREATE:
            SetTimer(hwnd, 1, 500, NULL);
            return 0;
    
        case WM_TIMER:
            showCursor = !showCursor;
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;

        case WM_CHAR:
        {
            char keyChar = (char)wParam;
            
            if (keyChar == '\b')
            {
                if (cursor_pos > 0)
                {
                    text.erase(cursor_pos - 1, 1);
                    cursor_pos--;
                }
            }
            else if (keyChar == '\r')
            {
                text.insert(cursor_pos, 1, '\n');
                cursor_pos++;
            }
            else if (keyChar >= 32 && keyChar <= 126)
            {
                text.insert(cursor_pos, 1, keyChar);
                cursor_pos++;
            }
            showCursor = true;
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;
        }
        
        case WM_KEYDOWN:
        {
            int key = (int)wParam;
            
            switch (key)
            {
                case VK_LEFT:
                    if (cursor_pos > 0)
                        cursor_pos--;
                    showCursor = true;
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;

                case VK_RIGHT:
                    if (cursor_pos < (int)text.length())
                        cursor_pos++;
                    showCursor = true;
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;

                case VK_UP:
                {
                    int col = 0;
                    for (int i = cursor_pos - 1; i >= 0 && text[i] != '\n'; i--)
                        col++;
                    int lineStart = cursor_pos - col;
                    if (lineStart > 0)
                    {
                        int prevLineEnd = lineStart - 1;
                        int prevLineStart = 0;
                        for (int i = prevLineEnd - 1; i >= 0; i--) {
                            if (text[i] == '\n') { prevLineStart = i + 1; break; }
                        }
                        int prevLineLen = prevLineEnd - prevLineStart;
                        cursor_pos = prevLineStart + min(col, prevLineLen);
                    }
                    showCursor = true;
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                }

                case VK_DOWN:
                {
                    int col = 0;
                    for (int i = cursor_pos - 1; i >= 0 && text[i] != '\n'; i--)
                        col++;
                    int lineEnd = cursor_pos;
                    while (lineEnd < (int)text.length() && text[lineEnd] != '\n')
                        lineEnd++;
                    if (lineEnd < (int)text.length())
                    {
                        int nextLineStart = lineEnd + 1;
                        int nextLineEnd = nextLineStart;
                        while (nextLineEnd < (int)text.length() && text[nextLineEnd] != '\n')
                            nextLineEnd++;
                        int nextLineLen = nextLineEnd - nextLineStart;
                        cursor_pos = nextLineStart + min(col, nextLineLen);
                    }
                    showCursor = true;
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                }

                case 'S':
                    if (GetAsyncKeyState(VK_CONTROL) & 0x8000)
                    {
                        // Ctrl+S to save
                        char filename[MAX_PATH] = "";
                        OPENFILENAMEA ofn = {0};
                        ofn.lStructSize = sizeof(ofn);
                        ofn.hwndOwner = hwnd;
                        ofn.lpstrFilter = "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
                        ofn.lpstrFile = filename;
                        ofn.nMaxFile = MAX_PATH;
                        ofn.Flags = OFN_EXPLORER | OFN_OVERWRITEPROMPT;
                        ofn.lpstrDefExt = "txt";
                        if (GetSaveFileNameA(&ofn))
                        {
                            FILE* file = fopen(filename, "w");
                            if (file) {
                                fwrite(text.c_str(), 1, text.size(), file);
                                fclose(file);
                            }
                        }
                    }
                    break;

                case 'O':
                    if (GetAsyncKeyState(VK_CONTROL) & 0x8000)
                        OpenFile(hwnd);
                    break;

                case 'R':
                    if (GetAsyncKeyState(VK_CONTROL) & 0x8000)
                        RegisterFileAssociation();
                    break;

                case VK_ESCAPE:
                    KillTimer(hwnd, 1);
                    PostQuitMessage(0);
                    break;
            }
            return 0;
        }
        
        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            RECT rect;
            GetClientRect(hwnd, &rect);
            
            SetTextAlign(hdc, TA_LEFT | TA_TOP);
            SetTextColor(hdc, RGB(255, 255, 255));
            SetBkMode(hdc, TRANSPARENT);

            string c_text = text;
            size_t pos = 0;
            Y = 0;
            while ((pos = c_text.find('\n')) != string::npos) {
                TextOutA(hdc, 5, 5 + (Y * 15), c_text.substr(0, pos).c_str(), (int)c_text.substr(0, pos).length());
                Y++;
                c_text.erase(0, pos + 1);
            }
            if (!c_text.empty()) {
                TextOutA(hdc, 5, 5 + (Y * 15), c_text.c_str(), (int)c_text.length());
            }

            if (showCursor)
            {
                int cursorLine = 0;
                int cursorCol = 0;

                for (int i = 0; i < cursor_pos && i < (int)text.length(); i++)
                {
                    if (text[i] == '\n') {
                        cursorLine++;
                        cursorCol = 0;
                    } else {
                        cursorCol++;
                    }
                }

                size_t lineStart = text.rfind('\n', cursor_pos == 0 ? 0 : cursor_pos - 1);
                if (lineStart == string::npos) lineStart = 0;
                else lineStart++;

                string currentLine = text.substr(lineStart, cursorCol);

                SIZE textSize = {0};
                GetTextExtentPoint32A(hdc, currentLine.c_str(), (int)currentLine.length(), &textSize);

                int cursorX = 5 + textSize.cx;
                int cursorY = 5 + cursorLine * 15;

                HPEN hPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 255));
                HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

                MoveToEx(hdc, cursorX, cursorY, NULL);
                LineTo(hdc, cursorX, cursorY + 15);

                SelectObject(hdc, hOldPen);
                DeleteObject(hPen);
            }
            
            EndPaint(hwnd, &ps);
            return 0;
        }
        
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{

    HICON hIcon = LoadIconA(hInstance, MAKEINTRESOURCEA(1));
    const wchar_t CLASS_NAME[] = L"Sample Window Class";
    
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(RGB(0, 0, 0));

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME,
        L"Text Editor",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        800, 500,
        NULL, NULL, hInstance, NULL
    );
    SendMessage(hwnd, WM_SETICON, ICON_BIG,   (LPARAM)hIcon);
    SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // Use GetCommandLineW for reliable Unicode path handling
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argc >= 2)
    {
        char path[MAX_PATH];
        WideCharToMultiByte(CP_ACP, 0, argv[1], -1, path, MAX_PATH, NULL, NULL);
        LoadFileFromPath(string(path));
        InvalidateRect(hwnd, NULL, TRUE);
    }
    LocalFree(argv);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}