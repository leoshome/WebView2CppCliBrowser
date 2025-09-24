#pragma once

#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Threading::Tasks;
using namespace Microsoft::Web::WebView2::Core;
using namespace Microsoft::Web::WebView2::WinForms;

namespace WebView2CppCliBrowser {

    // 自訂輸入對話框類
    public ref class InputDialog : public System::Windows::Forms::Form
    {
    private:
        System::Windows::Forms::Label^ promptLabel;
        System::Windows::Forms::TextBox^ inputTextBox;
        System::Windows::Forms::Button^ okButton;
        System::Windows::Forms::Button^ cancelButton;

    public:
        InputDialog(System::String^ prompt, System::String^ title, System::String^ defaultValue)
        {
            InitializeDialog(prompt, title, defaultValue);
        }

        property System::String^ InputText
        {
            System::String^ get() { return inputTextBox->Text; }
        }

    private:
        void InitializeDialog(System::String^ prompt, System::String^ title, System::String^ defaultValue)
        {
            this->promptLabel = gcnew System::Windows::Forms::Label();
            this->inputTextBox = gcnew System::Windows::Forms::TextBox();
            this->okButton = gcnew System::Windows::Forms::Button();
            this->cancelButton = gcnew System::Windows::Forms::Button();

            this->SuspendLayout();

            this->Text = title;
            this->Size = System::Drawing::Size(400, 180);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;

            this->promptLabel->Text = prompt;
            this->promptLabel->Location = System::Drawing::Point(12, 15);
            this->promptLabel->Size = System::Drawing::Size(360, 20);
            this->promptLabel->AutoSize = true;

            this->inputTextBox->Text = defaultValue;
            this->inputTextBox->Location = System::Drawing::Point(12, 40);
            this->inputTextBox->Size = System::Drawing::Size(360, 60);
            this->inputTextBox->Multiline = true;
            this->inputTextBox->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->inputTextBox->AcceptsReturn = true;
            this->inputTextBox->AcceptsTab = true;

            this->okButton->Text = L"確定";
            this->okButton->Location = System::Drawing::Point(217, 110);
            this->okButton->Size = System::Drawing::Size(75, 23);
            this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->okButton->UseVisualStyleBackColor = true;

            this->cancelButton->Text = L"取消";
            this->cancelButton->Location = System::Drawing::Point(297, 110);
            this->cancelButton->Size = System::Drawing::Size(75, 23);
            this->cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->cancelButton->UseVisualStyleBackColor = true;

            this->Controls->Add(this->promptLabel);
            this->Controls->Add(this->inputTextBox);
            this->Controls->Add(this->okButton);
            this->Controls->Add(this->cancelButton);

            this->AcceptButton = this->okButton;
            this->CancelButton = this->cancelButton;

            this->ResumeLayout(false);
        }
    };

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void);

    protected:
        ~Form1();

    private:
        // WebView 和工具列相關控制項
        Microsoft::Web::WebView2::WinForms::WebView2^ webView;
        System::Windows::Forms::ToolStrip^ toolStrip1;
        System::Windows::Forms::ToolStripButton^ btnBack;
        System::Windows::Forms::ToolStripButton^ btnForward;
        System::Windows::Forms::ToolStripButton^ btnReload;
        System::Windows::Forms::ToolStripButton^ btnStop;
        System::Windows::Forms::ToolStripTextBox^ txtAddress;
        System::Windows::Forms::ToolStripButton^ btnGo;

        // 狀態列控制項
        System::Windows::Forms::StatusStrip^ statusStrip1;
        System::Windows::Forms::ToolStripStatusLabel^ statusLabel;
        System::Windows::Forms::ToolStripProgressBar^ progressBar;

        System::ComponentModel::Container^ components;

        // 選單結構
        System::Windows::Forms::MenuStrip^ menuStrip1;

        // File 選單 (擴充功能)
        System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ newWindowToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ printToPDFToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ printToPDFPortraitToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ printToPDFLandscapeToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ getDocumentTitleToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ getUserDataFolderToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;

        // Process 選單 (新增)
        System::Windows::Forms::ToolStripMenuItem^ processToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ browserProcessInfoToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ crashBrowserProcessToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ crashRenderProcessToolStripMenuItem;

        // Window 選單 (新增)
        System::Windows::Forms::ToolStripMenuItem^ windowToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ closeWebViewToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ createNewWebViewToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ createNewWindowToolStripMenuItem;

        // Settings 選單 (擴充)
        System::Windows::Forms::ToolStripMenuItem^ settingsToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ userAgentToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ cookieManagerToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ clearCacheToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ domContentLoadedToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webMessagesToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ addHostObjectToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webResourceRequestToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ customSchemeRegistrationToolStripMenuItem;

        // View 選單 (保持原有)
        System::Windows::Forms::ToolStripMenuItem^ viewToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoomToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoomInToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoomOutToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoomResetToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoom50ToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoom75ToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoom100ToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoom125ToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ zoom150ToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ backgroundColorToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ whiteBackgroundToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ blackBackgroundToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ blueBackgroundToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ transparentBackgroundToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ devToolsToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ viewSourceToolStripMenuItem;

        // Script 選單 (擴充)
        System::Windows::Forms::ToolStripMenuItem^ scriptToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ injectScriptToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ executeJavaScriptToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ postWebMessageJSONToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ postWebMessageStringToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ subscribeToDevToolsProtocolToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ callDevToolsProtocolToolStripMenuItem;

        // Scenario 選單 (新增)
        System::Windows::Forms::ToolStripMenuItem^ scenarioToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webViewEventMonitorToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ authenticationToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ cookieManagementToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ downloadManagementToolStripMenuItem;

        // Audio 選單 (新增)
        System::Windows::Forms::ToolStripMenuItem^ audioToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ toggleMuteStateToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ audioStateToolStripMenuItem;

        // Help 選單 (新增)
        System::Windows::Forms::ToolStripMenuItem^ helpToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ aboutToolStripMenuItem;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void);
#pragma endregion

    private:
        // 輔助方法
        System::String^ ShowInputDialog(System::String^ prompt, System::String^ title, System::String^ defaultValue);
        void SetZoomLevel(double zoomLevel);
        void SetBackgroundColor(System::Drawing::Color color);
        void UpdateZoomMenuItems(double currentZoom);
        void UpdateNavButtons();
        void OnScriptExecuted(System::Threading::Tasks::Task<System::String^>^ task);
        void ShowScriptResult(System::String^ result);

        void WebView_BasicAuthenticationRequested(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2BasicAuthenticationRequestedEventArgs^ e);
    void OnDevToolsProtocolMethodCompleted(System::Threading::Tasks::Task<System::String^>^ task);
    void ShowDevToolsProtocolResult(System::String^ result);
    void OnClearCacheCompleted(System::Threading::Tasks::Task^ task);
    void WebView_DownloadStarting(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2DownloadStartingEventArgs^ e);
    //void WebView_DownloadStarting(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2DownloadStartingEventArgs^ e);
    void Download_StateChanged(System::Object^ sender, System::Object^ e);
        // WebView 初始化
        void InitializeAsync();
        void OnWebViewInitialized(System::Threading::Tasks::Task^ task);

        // WebView 事件處理
        void WebView_CoreWebView2InitializationCompleted(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2InitializationCompletedEventArgs^ e);
        void WebView_NavigationStarting(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2NavigationStartingEventArgs^ e);
        void WebView_NavigationCompleted(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2NavigationCompletedEventArgs^ e);
        void WebView_SourceChanged(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2SourceChangedEventArgs^ e);
        void WebView_DocumentTitleChanged(System::Object^ sender, System::Object^ e);
        void WebView_WindowCloseRequested(System::Object^ sender, System::Object^ e);
        void WebView_NewWindowRequested(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2NewWindowRequestedEventArgs^ e);

        // 導航按鈕事件
        void btnBack_Click(System::Object^ sender, System::EventArgs^ e);
        void btnForward_Click(System::Object^ sender, System::EventArgs^ e);
        void btnReload_Click(System::Object^ sender, System::EventArgs^ e);
        void btnStop_Click(System::Object^ sender, System::EventArgs^ e);
        void btnGo_Click(System::Object^ sender, System::EventArgs^ e);
        void txtAddress_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);

        // File 選單事件
        void newWindowToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void printToPDFPortraitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void printToPDFLandscapeToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void getDocumentTitleToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void getUserDataFolderToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Process 選單事件
        void browserProcessInfoToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void crashBrowserProcessToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void crashRenderProcessToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Window 選單事件
        void closeWebViewToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void createNewWebViewToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void createNewWindowToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // View 選單事件 (保持原有)
        void zoomInToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void zoomOutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void zoomResetToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void zoomLevelToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void backgroundColorToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void devToolsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void viewSourceToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Script 選單事件
        void injectScriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void executeJavaScriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void postWebMessageJSONToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void postWebMessageStringToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void subscribeToDevToolsProtocolToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void callDevToolsProtocolToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Settings 選單事件
        void userAgentToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void cookieManagerToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void clearCacheToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void domContentLoadedToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void webMessagesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void addHostObjectToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void webResourceRequestToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void customSchemeRegistrationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Scenario 選單事件
        void webViewEventMonitorToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void authenticationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void cookieManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void downloadManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Audio 選單事件
        void toggleMuteStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void audioStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);

        // Help 選單事件
        void aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
    };
}