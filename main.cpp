#include "Form1.h"
#include <windows.h>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Runtime::InteropServices;

// 定義 DPI Awareness Context
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 ((HANDLE)-4)

// 引入 Windows API
[DllImport("user32.dll")]
extern bool SetProcessDpiAwarenessContext(IntPtr dpiFlag);

[STAThreadAttribute]
int main(array<String^>^ args)
{
    // 設定 Per-Monitor V2 DPI Awareness (Windows 10 1703+)
    SetProcessDpiAwarenessContext((IntPtr)DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    WebView2CppCliBrowser::Form1 form;
    Application::Run(% form);
    return 0;
}
