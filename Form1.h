#pragma once

#include <msclr/marshal_cppstd.h>

namespace WebView2CppCliBrowser {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace Microsoft::Web::WebView2::Core;
    using namespace Microsoft::Web::WebView2::WinForms;
    using namespace System::Threading::Tasks;

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void);

    protected:
        ~Form1();

    private:
        WebView2^ webView;
        ToolStrip^ toolStrip1;
        ToolStripButton^ btnBack;
        ToolStripButton^ btnForward;
        ToolStripButton^ btnReload;
        ToolStripButton^ btnStop;
        ToolStripTextBox^ txtAddress;
        ToolStripButton^ btnGo;
        System::ComponentModel::Container^ components;

        // 新增的選單列相關成員
        MenuStrip^ menuStrip1;
        ToolStripMenuItem^ fileToolStripMenuItem;
        ToolStripMenuItem^ exitToolStripMenuItem;


#pragma region Windows Form Designer generated code
        void InitializeComponent(void);
#pragma endregion

    private:
        void InitializeAsync();
        void OnWebViewInitialized(Task^ task);
        void UpdateNavButtons();
        void WebView_CoreWebView2InitializationCompleted(Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e);
        void WebView_NavigationStarting(Object^ sender, CoreWebView2NavigationStartingEventArgs^ e);
        void WebView_NavigationCompleted(Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e);
        void WebView_SourceChanged(Object^ sender, CoreWebView2SourceChangedEventArgs^ e);
        void btnBack_Click(Object^ sender, EventArgs^ e);
        void btnForward_Click(Object^ sender, EventArgs^ e);
        void btnReload_Click(Object^ sender, EventArgs^ e);
        void btnStop_Click(Object^ sender, EventArgs^ e);
        void btnGo_Click(Object^ sender, EventArgs^ e);
        void txtAddress_KeyDown(Object^ sender, KeyEventArgs^ e);

        // 新增的選單項目事件處理函式
        void exitToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
    };
}