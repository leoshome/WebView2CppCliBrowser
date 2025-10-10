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
    private: System::Void InitializeComponent() {
        this->SuspendLayout();
        // 
        // InputDialog
        // 
        this->ClientSize = System::Drawing::Size(282, 253);
        this->Font = (gcnew System::Drawing::Font(L"新細明體", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
            static_cast<System::Byte>(136)));
        this->Name = L"InputDialog";
        this->ResumeLayout(false);
    }
    };

    // 新增的 NewWindowOptionsDialog 類別定義
    public ref class NewWindowOptionsDialog : public Form
    {
    public:
        property bool IsInPrivate;
        property String^ UserDataFolder;
        property String^ Language;
        property String^ ProfileName;

        NewWindowOptionsDialog();

    private:
        CheckBox^ inPrivateCheckBox;
        TextBox^ userDataFolderTextBox;
        Button^ selectFolderButton;
        TextBox^ languageTextBox;
        TextBox^ profileNameTextBox;
        Button^ okButton;
        Button^ cancelButton;

        void InitializeComponents();
        void okButton_Click(Object^ sender, EventArgs^ e);
        void cancelButton_Click(Object^ sender, EventArgs^ e);
        void selectFolderButton_Click(Object^ sender, EventArgs^ e);
    };

    // Forward declaration of Form1 is needed because FrameScriptInjector uses it.
    ref class Form1;

    // 輔助類別，用於處理非同步的框架腳本注入
    ref class FrameScriptInjector;

    private ref class FrameScriptInjector
    {
    public:
        Form1^ parentForm;
        String^ scriptToInject;

        void OnGetFrameTreeCompleted(Task<String^>^ completedTask);
        void InvokeShowFrameInjectionResult(Object^ taskObject);
    };

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void);
        static void RunNewFormInThread();
        Form1(CoreWebView2CreationProperties^ creationProperties);

    protected:
        ~Form1();

    private:
        System::ComponentModel::Container^ components;
        //HostObject^ hostObject;
        bool m_isCustomCertificateHandlingEnabled;
        CoreWebView2CreationProperties^ m_creationProperties;

        // WebView2 控制項
        Microsoft::Web::WebView2::WinForms::WebView2^ webView2Control;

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
        ToolStripMenuItem^ printToPDFToolStripMenuItem;
        ToolStripMenuItem^ printToPDFPortraitToolStripMenuItem;
        ToolStripMenuItem^ printToPDFLandscapeToolStripMenuItem;
        ToolStripMenuItem^ getDocumentTitleToolStripMenuItem;
        ToolStripMenuItem^ getUserDataFolderToolStripMenuItem;
        ToolStripMenuItem^ exitToolStripMenuItem;

        // Process 選單
        ToolStripMenuItem^ processToolStripMenuItem;
        ToolStripMenuItem^ showBrowserProcessInfoMenuItem;
        ToolStripMenuItem^ crashBrowserProcessMenuItem;
        ToolStripMenuItem^ crashRendererProcessMenuItem;
        ToolStripMenuItem^ showPerformanceInfoMenuItem;

        // Window 選單
        ToolStripMenuItem^ windowToolStripMenuItem;
        ToolStripMenuItem^ newWindowToolStripMenuItem;
        ToolStripMenuItem^ closeWebViewToolStripMenuItem;
        ToolStripMenuItem^ createWebViewToolStripMenuItem;
        ToolStripMenuItem^ newWindowWithOptionsToolStripMenuItem;
        ToolStripMenuItem^ createNewThreadToolStripMenuItem;

        // Settings 選單
        ToolStripMenuItem^ settingsToolStripMenuItem;
        ToolStripMenuItem^ setUsersAgentMenuItem;
        ToolStripMenuItem^ cookieManagerToolStripMenuItem;
        ToolStripMenuItem^ clearCacheToolStripMenuItem;
        ToolStripMenuItem^ toggleVisibilityToolStripMenuItem;

        ToolStripMenuItem^ controlToolStripMenuItem;
        ToolStripMenuItem^ acceleratorKeysToolStripMenuItem;
        ToolStripMenuItem^ allowExternalDropMenuItem;
        ToolStripMenuItem^ toggleDefaultScriptDialogsMenuItem;
        ToolStripMenuItem^ serverCertificateErrorToolStripMenuItem;
        ToolStripMenuItem^ toggleCustomServerCertificateSupportMenuItem;
        ToolStripMenuItem^ clearServerCertificateErrorActionsMenuItem;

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
        ToolStripMenuItem^ injectScriptMenuItem;
        ToolStripMenuItem^ injectScriptIntoFrameMenuItem;
        ToolStripMenuItem^ addHostObjectToolStripMenuItem;

        // Scenario 選單
        ToolStripMenuItem^ scenarioToolStripMenuItem;
        ToolStripMenuItem^ AuthenticationMenuItem;
        ToolStripMenuItem^ clearBrowsingDataToolStripMenuItem;
        ToolStripMenuItem^ clientCertificateRequestToolStripMenuItem;
        ToolStripMenuItem^ cookieManagementToolStripMenuItem;
        ToolStripMenuItem^ addRemoteObjectToolStripMenuItem;
        ToolStripMenuItem^ domContentLoadedToolStripMenuItem;
        ToolStripMenuItem^ navigateWithWebResourceRequestToolStripMenuItem;
        ToolStripMenuItem^ webMessageToolStripMenuItem;

        // Audio 選單
        ToolStripMenuItem^ audioToolStripMenuItem;
        ToolStripMenuItem^ toggleMuteStateStripMenuItem;

        // Help 選單
        ToolStripMenuItem^ helpToolStripMenuItem;
        ToolStripMenuItem^ aboutToolStripMenuItem;
        ToolStripMenuItem^ openWebView2DevToolsToolStripMenuItem;

        void InitializeComponent(void);
        void InitializeAsync();

        // 選單和按鈕事件
        void aboutToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void openWebView2DevToolsToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void OnWebViewInitialized(Task^ task);
        void UpdateNavButtons();
        void WebView_CoreWebView2InitializationCompleted(Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e);
        void WebView_NavigationStarting(Object^ sender, CoreWebView2NavigationStartingEventArgs^ e);
        void WebView_NavigationCompleted(Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e);
        void WebView_ServerCertificateErrorDetected(Object^ sender, CoreWebView2ServerCertificateErrorDetectedEventArgs^ e);
        void WebView_SourceChanged(Object^ sender, CoreWebView2SourceChangedEventArgs^ e);
        void WebView_DocumentTitleChanged(Object^ sender, Object^ e);
        void WebView_WindowCloseRequested(Object^ sender, Object^ e);
        void WebView_NewWindowRequested(Object^ sender, CoreWebView2NewWindowRequestedEventArgs^ e);

        void btnBack_Click(Object^ sender, EventArgs^ e);
        void btnForward_Click(Object^ sender, EventArgs^ e);
        void btnReload_Click(Object^ sender, EventArgs^ e);
        void btnStop_Click(Object^ sender, EventArgs^ e);
        void btnGo_Click(Object^ sender, EventArgs^ e);
        void txtAddress_KeyDown(Object^ sender, KeyEventArgs^ e);

        void exitToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void newWindowToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void printToPDFPortraitToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void printToPDFLandscapeToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void closeWebViewToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void createWebViewToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void newWindowWithOptionsToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void createNewThreadToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void EnsureProcessIsClose(unsigned int pid);  // 強制關閉進程的方法
        void HandleResize();  // 調整控制項大小的方法

        void getDocumentTitleToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void getUserDataFolderToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        void showBrowserProcessInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void crashBrowserProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void crashRendererProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void showPerformanceInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        void acceleratorKeysToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void allowExternalDropMenuItem_Click(Object^ sender, EventArgs^ e);
        void toggleDefaultScriptDialogsMenuItem_Click(Object^ sender, EventArgs^ e);
        void toggleCustomServerCertificateSupportMenuItem_Click(Object^ sender, EventArgs^ e);
        void clearServerCertificateErrorActionsToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        void zoomInToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void zoomOutToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void zoomResetToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void zoomLevelToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void backgroundColorToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void devToolsToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void viewSourceToolStripMenuItem_Click(Object^ sender, EventArgs^ e);


        // 事件處理方法宣告
        void authenticationToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void clearBrowsingDataToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void clientCertificateRequestToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void addRemoteObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void domContentLoadedToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void navigateWithWebResourceRequestToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        // Cookie Management
        void cookieManagementToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void webMessageToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        // 新增助手方法宣告
        //void OnClearBrowsingDataCompleted(System::Threading::Tasks::Task^ task);
        //void ShowPdfResult(String^ message);
        void InvokeShowBrowsingDataClearComplete();
        void InvokeShowDOMContentLoaded();
        void InvokeShowWebMessage(String^ message);
        void OnGetCookiesCompleted(Task<System::Collections::Generic::IList<Microsoft::Web::WebView2::Core::CoreWebView2Cookie^>^>^ task);
        void ShowCookieInfo(System::String^ cookieInfo);


        // WebView2 事件處理
        void WebView_BasicAuthenticationRequested(Object^ sender, CoreWebView2BasicAuthenticationRequestedEventArgs^ e);
        void WebView_ClientCertificateRequested(Object^ sender, CoreWebView2ClientCertificateRequestedEventArgs^ e);
        void WebView_DOMContentLoaded(Object^ sender, CoreWebView2DOMContentLoadedEventArgs^ e);
        void WebView_WebMessageReceived(Object^ sender, CoreWebView2WebMessageReceivedEventArgs^ e);

        // 添加缺少的方法宣告到 Form1.h
        void OnClearBrowsingDataCompleted(Task^ task);
        void OnClearServerCertificateErrorActionsCompleted(Task^ task);
        void InvokeShowClearServerCertificateActionsResult(Object^ taskObject);

        void injectScriptMenuItem_Click(Object^ sender, EventArgs^ e);
        void injectScriptIntoFrameMenuItem_Click(Object^ sender, EventArgs^ e);
        void addHostObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        void setUsersAgentMenuItem_Click(Object^ sender, EventArgs^ e);
        void cookieManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        void clearCacheToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

        void SetZoomLevel(double zoomLevel);
        void SetBackgroundColor(System::Drawing::Color color);
        void UpdateZoomMenuItems(double currentZoom);
        String^ ShowInputDialog(String^ prompt, String^ title, String^ defaultValue);
        void OnScriptExecuted(Task<String^>^ task);
        void ShowScriptResult(String^ result);

        void PrintToPDFWithOrientation(bool isLandscape);
        void OnPrintToPdfCompleted(Task<bool>^ task);
        void ShowPdfResult(System::String^ message);

        // Audio 選單事件
        void toggleMuteStateToolStripMenuItem_Click(Object^ sender, EventArgs^ e);
        // View 選單事件 (在現有事件後新增)
        void toggleVisibilityToolStripMenuItem_Click(Object^ sender, EventArgs^ e);

    public:
        property Microsoft::Web::WebView2::WinForms::WebView2^ WebViewControl
        {
            Microsoft::Web::WebView2::WinForms::WebView2^ get() { return webView2Control; }
        }
    };
}
/*
ref class HostObject
{
public:
    property String^ LastMessage;
    property int MessageCount;

    HostObject()
    {
        LastMessage = "";
        MessageCount = 0;
    }

    void ProcessMessage(String^ message)
    {
        LastMessage = message;
        MessageCount++;
        System::Console::WriteLine("Received message: " + message);
    }

    String^ GetStatus()
    {
        return "Message count: " + MessageCount;
    }
};
*/