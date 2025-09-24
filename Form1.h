#pragma once

#include <msclr/marshal_cppstd.h>
#include <vector>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Threading::Tasks;
using namespace Microsoft::Web::WebView2::Core;
using namespace Microsoft::Web::WebView2::WinForms;
using namespace System::Collections::Generic;

namespace WebView2CppCliBrowser {

    // Custom input dialog class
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

            // Set dialog properties
            this->Text = title;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->AcceptButton = okButton;
            this->CancelButton = cancelButton;
            this->Size = System::Drawing::Size(400, 150);

            // Set prompt label properties
            this->promptLabel->AutoSize = true;
            this->promptLabel->Location = System::Drawing::Point(12, 12);
            this->promptLabel->Text = prompt;

            // Set input text box properties
            this->inputTextBox->Location = System::Drawing::Point(12, 35);
            this->inputTextBox->Size = System::Drawing::Size(360, 25);
            this->inputTextBox->Text = defaultValue;

            // Set OK button properties
            this->okButton->Location = System::Drawing::Point(120, 70);
            this->okButton->Text = "確定";
            this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;

            // Set Cancel button properties
            this->cancelButton->Location = System::Drawing::Point(210, 70);
            this->cancelButton->Text = "取消";
            this->cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;

            // Add controls to form
            this->Controls->Add(this->promptLabel);
            this->Controls->Add(this->inputTextBox);
            this->Controls->Add(this->okButton);
            this->Controls->Add(this->cancelButton);
        }
    };

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void);
        void InitializeAsync();

    protected:
        ~Form1();

    private:
        System::ComponentModel::Container^ components;
        System::Windows::Forms::MenuStrip^ menuStrip1;
        System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ newWindowToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ viewToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ goBackToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ goForwardToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ reloadToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ stopToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ printToolStripMenuItem;
        // System::Windows::Forms::ToolStripMenuItem^ printToPDFPortraitToolStripMenuItem; // Removed due to compilation errors
        // System::Windows::Forms::ToolStripMenuItem^ printToPDFLandscapeToolStripMenuItem; // Removed due to compilation errors
        System::Windows::Forms::ToolStripMenuItem^ runJavaScriptToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webViewDevToolsToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ clearCookiesToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ clearCacheToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ domContentLoadedToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webMessagesToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ addHostObjectToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webResourceRequestToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ customSchemeRegistrationToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ helpToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ aboutToolStripMenuItem;
        System::Windows::Forms::Panel^ panel1;
        System::Windows::Forms::TextBox^ txtAddress;
        System::Windows::Forms::Button^ btnGo;
        System::Windows::Forms::Button^ btnForward;
        System::Windows::Forms::Button^ btnBack;
        System::Windows::Forms::Button^ btnStop;
        System::Windows::Forms::Button^ btnReload;
        Microsoft::Web::WebView2::WinForms::WebView2^ webView;
        System::Windows::Forms::ToolStripMenuItem^ scenarioToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ webViewEventMonitorToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ authenticationToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ cookieManagementToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ downloadManagementToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ audioToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ toggleMuteStateToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ audioStateToolStripMenuItem;

        // Private member functions
        // void HandlePrintToPdfAsync(Task<bool>^ task); // Removed due to compilation errors
        // void HandlePrintToPdfAsyncLanscape(Task<bool>^ task); // Removed due to compilation errors
        void OnInitializationCompleted(CoreWebView2InitializationCompletedEventArgs^ e);
        void OnDomContentLoaded(System::Object^ sender, CoreWebView2DOMContentLoadedEventArgs^ e); // Modified signature
        void OnWebMessageReceived(System::Object^ sender, CoreWebView2WebMessageReceivedEventArgs^ e); // Modified signature
        void OnDownloadStarting(System::Object^ sender, CoreWebView2DownloadStartingEventArgs^ e); // Modified signature
        void OnProcessFailed(System::Object^ sender, CoreWebView2ProcessFailedEventArgs^ e); // Modified signature
        void HandleExecuteScriptAsyncCompletion(Task<System::String^>^ task); // New method for JavaScript execution

    private:
        // Windows Form Designer generated code
        void InitializeComponent();
        void WebView_CoreWebView2InitializationCompleted(System::Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e);
        void WebView_NavigationStarting(System::Object^ sender, CoreWebView2NavigationStartingEventArgs^ e);
        void WebView_NavigationCompleted(System::Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e);
        void WebView_SourceChanged(System::Object^ sender, CoreWebView2SourceChangedEventArgs^ e);
        void btnBack_Click(System::Object^ sender, System::EventArgs^ e);
        void btnForward_Click(System::Object^ sender, System::EventArgs^ e);
        void btnReload_Click(System::Object^ sender, System::EventArgs^ e);
        void btnStop_Click(System::Object^ sender, System::EventArgs^ e);
        void btnGo_Click(System::Object^ sender, System::EventArgs^ e);
        void txtAddress_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);
        void newWindowToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void printToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        // void printToPDFPortraitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e); // Removed due to compilation errors
        // void printToPDFLandscapeToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e); // Removed due to compilation errors
        void runJavaScriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void webViewDevToolsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void clearCookiesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void clearCacheToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void domContentLoadedToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void webMessagesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void addHostObjectToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void webResourceRequestToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void customSchemeRegistrationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void webViewEventMonitorToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void authenticationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void cookieManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void downloadManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void toggleMuteStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void audioStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
        void aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
    };
}
