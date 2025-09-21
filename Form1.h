#pragma once
#include <Windows.h>
#include <iostream>
#include <map>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace Microsoft::Web::WebView2::Core;
using namespace Microsoft::Web::WebView2::WinForms;
using namespace System::Threading::Tasks;

namespace WebView2CppCliBrowser {

    // InputDialog 類別定義
    public ref class InputDialog : public Form
    {
    private:
        TextBox^ textBox;
        Button^ okButton;
        Button^ cancelButton;
        Label^ promptLabel;

    public:
        property String^ InputText
        {
            String^ get() { return textBox->Text; }
            void set(String^ value) { textBox->Text = value; }
        }

        InputDialog(String^ prompt, String^ title, String^ defaultValue);

    private:
        void InitializeComponents(String^ prompt, String^ title, String^ defaultValue);
        void okButton_Click(Object^ sender, EventArgs^ e);
        void cancelButton_Click(Object^ sender, EventArgs^ e);
    };

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void);

    protected:
        ~Form1();

    private:
        System::ComponentModel::Container^ components;

        // WebView2 控制項
        Microsoft::Web::WebView2::WinForms::WebView2^ webView;

        // 工具列控制項
        ToolStrip^ toolStrip1;
        ToolStripButton^ btnBack;
        ToolStripButton^ btnForward;
        ToolStripButton^ btnReload;
        ToolStripButton^ btnStop;
        ToolStripTextBox^ txtAddress;
        ToolStripButton^ btnGo;

        // 狀態列控制項
        StatusStrip^ statusStrip1;
        ToolStripStatusLabel^ statusLabel;
        ToolStripProgressBar^ progressBar;

        // 選單控制項
        MenuStrip^ menuStrip1;

        // File 選單
        ToolStripMenuItem^ fileToolStripMenuItem;
        ToolStripMenuItem^ newWindowToolStripMenuItem;
        ToolStripMenuItem^ printToPDFToolStripMenuItem;
        ToolStripMenuItem^ printToPDFPortraitToolStripMenuItem;  // Portrait 子選單
        ToolStripMenuItem^ printToPDFLandscapeToolStripMenuItem; // Landscape 子選單        
        ToolStripMenuItem^ getDocumentTitleToolStripMenuItem;
        ToolStripMenuItem^ getUserDataFolderToolStripMenuItem;
        ToolStripMenuItem^ exitToolStripMenuItem;

        // Process 選單項目
        ToolStripMenuItem^ processToolStripMenuItem;
        ToolStripMenuItem^ browserProcessInfoToolStripMenuItem;
        ToolStripMenuItem^ crashBrowserProcessToolStripMenuItem;
        ToolStripMenuItem^ crashRenderProcessToolStripMenuItem;
        ToolStripMenuItem^ performanceInfoToolStripMenuItem;
        ToolStripMenuItem^ taskManagerToolStripMenuItem;        

        // Window 選單 (新增 - 如圖片中所見)
        ToolStripMenuItem^ windowToolStripMenuItem;

        // Settings 選單
        ToolStripMenuItem^ settingsToolStripMenuItem;
        ToolStripMenuItem^ userAgentToolStripMenuItem;
        ToolStripMenuItem^ cookieManagerToolStripMenuItem;
        ToolStripMenuItem^ clearCacheToolStripMenuItem;

        // Control 選單 (移至 Settings 下的子選單)
        ToolStripMenuItem^ controlToolStripMenuItem;
        ToolStripMenuItem^ acceleratorKeysToolStripMenuItem;
        ToolStripMenuItem^ allowExternalDropToolStripMenuItem;

        // View 選單
        ToolStripMenuItem^ viewToolStripMenuItem;
        ToolStripMenuItem^ zoomToolStripMenuItem;
        ToolStripMenuItem^ zoomInToolStripMenuItem;
        ToolStripMenuItem^ zoomOutToolStripMenuItem;
        ToolStripMenuItem^ zoomResetToolStripMenuItem;
        ToolStripMenuItem^ zoom50ToolStripMenuItem;
        ToolStripMenuItem^ zoom75ToolStripMenuItem;
        ToolStripMenuItem^ zoom100ToolStripMenuItem;
        ToolStripMenuItem^ zoom125ToolStripMenuItem;
        ToolStripMenuItem^ zoom150ToolStripMenuItem;
        ToolStripMenuItem^ backgroundColorToolStripMenuItem;
        ToolStripMenuItem^ whiteBackgroundToolStripMenuItem;
        ToolStripMenuItem^ blackBackgroundToolStripMenuItem;
        ToolStripMenuItem^ blueBackgroundToolStripMenuItem;
        ToolStripMenuItem^ transparentBackgroundToolStripMenuItem;
        ToolStripMenuItem^ devToolsToolStripMenuItem;
        ToolStripMenuItem^ viewSourceToolStripMenuItem;

        // Script 選單
        ToolStripMenuItem^ scriptToolStripMenuItem;
        ToolStripMenuItem^ injectScriptToolStripMenuItem;
        ToolStripMenuItem^ executeJavaScriptToolStripMenuItem;
        ToolStripMenuItem^ addHostObjectToolStripMenuItem;

        // Scenario 選單 (新增 - 如圖片中所見)
        ToolStripMenuItem^ scenarioToolStripMenuItem;

        // Audio 選單 (新增 - 如圖片中所見)
        ToolStripMenuItem^ audioToolStripMenuItem;

        // Help 選單 (新增 - 如圖片中所見)
        ToolStripMenuItem^ helpToolStripMenuItem;

        void InitializeComponent(void);
        void InitializeAsync();

        // WebView2 事件處理
        void OnWebViewInitialized(Task^ task);
        void UpdateNavButtons();
        void WebView_CoreWebView2InitializationCompleted(Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e);
        void WebView_NavigationStarting(Object^ sender, CoreWebView2NavigationStartingEventArgs^ e);
        void WebView_NavigationCompleted(Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e);
        void WebView_SourceChanged(Object^ sender, CoreWebView2SourceChangedEventArgs^ e);
        void WebView_DocumentTitleChanged(Object^ sender, Object^ e);
        void WebView_WindowCloseRequested(Object^ sender, Object^ e);
        void WebView_NewWindowRequested(Object^ sender, CoreWebView2NewWindowRequestedEventArgs^ e);

        // 導航按鈕事件
        void btnBack_Click(Object^ sender, EventArgs^ e);
        void btnForward_Click(Object^ sender, EventArgs^ e);
        void btnReload_Click(Object^ sender, EventArgs^ e);
        void btnStop_Click(Object^ sender, EventArgs^ e);
        void btnGo_Click(Object^ sender, EventArgs^ e);
        void txtAddress_KeyDown(Object^ sender, KeyEventArgs^ e);

        // File 選單事件
        void exitToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void newWindowToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        // 移除原本的 printToPDFToolStripMenuItem_Click，改用子選單
        void printToPDFPortraitToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void printToPDFLandscapeToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void getDocumentTitleToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void getUserDataFolderToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        // Process 選單事件
        void browserProcessInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void crashBrowserProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void crashRenderProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void performanceInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void taskManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        // Process 相關輔助方法
        void ShowProcessInfo();
        void OnProcessInfoReceived(String^ info);
        void WebView_ProcessFailed(Object^ sender, CoreWebView2ProcessFailedEventArgs^ e);
        // Control 選單事件
        void acceleratorKeysToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void allowExternalDropToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        // View 選單事件
        void zoomInToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void zoomOutToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void zoomResetToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void zoomLevelToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void backgroundColorToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void devToolsToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void viewSourceToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        // Script 選單事件
        void injectScriptToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void executeJavaScriptToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void addHostObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        // Settings 選單事件
        void userAgentToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void cookieManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void clearCacheToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        // 輔助方法
        void SetZoomLevel(double zoomLevel);
        void SetBackgroundColor(System::Drawing::Color color);
        void UpdateZoomMenuItems(double currentZoom);
        String^ ShowInputDialog(String^ prompt, String^ title, String^ defaultValue);
        void OnScriptExecuted(Task<String^>^ task);
        void ShowScriptResult(String^ result);

        // Print to PDF 相關方法
        void PrintToPDFWithOrientation(bool isLandscape);
        void OnPrintToPdfCompleted(Task<bool>^ task);

        // 移除重複的 ShowPdfResult 方法，統一使用 OnPrintToPdfCompleted

        // Add the ShowPdfResult declaration
        void ShowPdfResult(System::String^ message);

    public:
        // 公共屬性和方法
        property Microsoft::Web::WebView2::WinForms::WebView2^ WebViewControl
        {
            Microsoft::Web::WebView2::WinForms::WebView2^ get() { return webView; }
        }
    };
}
