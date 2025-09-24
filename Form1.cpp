#include "Form1.h"

namespace WebView2CppCliBrowser {

    Form1::Form1(void)
    {
        InitializeComponent();
        InitializeAsync();

        // WebView events
        this->webView->CoreWebView2InitializationCompleted += gcnew EventHandler<CoreWebView2InitializationCompletedEventArgs^>(this, &Form1::WebView_CoreWebView2InitializationCompleted);
        this->webView->NavigationStarting += gcnew EventHandler<CoreWebView2NavigationStartingEventArgs^>(this, &Form1::WebView_NavigationStarting);
        this->webView->NavigationCompleted += gcnew EventHandler<CoreWebView2NavigationCompletedEventArgs^>(this, &Form1::WebView_NavigationCompleted);
        this->webView->SourceChanged += gcnew EventHandler<CoreWebView2SourceChangedEventArgs^>(this, &Form1::WebView_SourceChanged);

        // Navigation button events
        this->btnBack->Click += gcnew EventHandler(this, &Form1::btnBack_Click);
        this->btnForward->Click += gcnew EventHandler(this, &Form1::btnForward_Click);
        this->btnReload->Click += gcnew EventHandler(this, &Form1::btnReload_Click);
        this->btnStop->Click += gcnew EventHandler(this, &Form1::btnStop_Click);
        this->btnGo->Click += gcnew EventHandler(this, &Form1::btnGo_Click);
        this->txtAddress->KeyDown += gcnew KeyEventHandler(this, &Form1::txtAddress_KeyDown);

        // File menu events
        this->newWindowToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::newWindowToolStripMenuItem_Click);
        this->exitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::exitToolStripMenuItem_Click);

        // View menu events
        this->printToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToolStripMenuItem_Click);
        this->printToPDFPortraitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFPortraitToolStripMenuItem_Click);
        this->printToPDFLandscapeToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFLandscapeToolStripMenuItem_Click);
        this->runJavaScriptToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::runJavaScriptToolStripMenuItem_Click);
        this->webViewDevToolsToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webViewDevToolsToolStripMenuItem_Click);
        this->clearCookiesToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clearCookiesToolStripMenuItem_Click);
        this->clearCacheToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clearCacheToolStripMenuItem_Click);
        this->domContentLoadedToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::domContentLoadedToolStripMenuItem_Click);
        this->webMessagesToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webMessagesToolStripMenuItem_Click);
        this->addHostObjectToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::addHostObjectToolStripMenuItem_Click);
        this->webResourceRequestToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webResourceRequestToolStripMenuItem_Click);
        this->customSchemeRegistrationToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::customSchemeRegistrationToolStripMenuItem_Click);

        // Scenario menu events
        this->webViewEventMonitorToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webViewEventMonitorToolStripMenuItem_Click);
        this->authenticationToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::authenticationToolStripMenuItem_Click);
        this->cookieManagementToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::cookieManagementToolStripMenuItem_Click);
        this->downloadManagementToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::downloadManagementToolStripMenuItem_Click);

        // Audio menu events
        this->toggleMuteStateToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::toggleMuteStateToolStripMenuItem_Click);
        this->audioStateToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::audioStateToolStripMenuItem_Click);

        // Help menu events
        this->aboutToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::aboutToolStripMenuItem_Click);
    }

    Form1::~Form1()
    {
        if (components)
        {
            delete components;
        }
    }

    void Form1::InitializeComponent(void)
    {
        this->components = gcnew System::ComponentModel::Container();
        this->menuStrip1 = gcnew System::Windows::Forms::MenuStrip();
        this->fileToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->newWindowToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->exitToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->viewToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->goBackToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->goForwardToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->reloadToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->stopToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->printToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->printToPDFPortraitToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->printToPDFLandscapeToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->runJavaScriptToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->webViewDevToolsToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->clearCookiesToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->clearCacheToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->domContentLoadedToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->webMessagesToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->addHostObjectToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->webResourceRequestToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->customSchemeRegistrationToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->scenarioToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->webViewEventMonitorToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->authenticationToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->cookieManagementToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->downloadManagementToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->audioToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->toggleMuteStateToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->audioStateToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->helpToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->aboutToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
        this->panel1 = gcnew System::Windows::Forms::Panel();
        this->txtAddress = gcnew System::Windows::Forms::TextBox();
        this->btnGo = gcnew System::Windows::Forms::Button();
        this->btnForward = gcnew System::Windows::Forms::Button();
        this->btnBack = gcnew System::Windows::Forms::Button();
        this->btnStop = gcnew System::Windows::Forms::Button();
        this->btnReload = gcnew System::Windows::Forms::Button();
        this->webView = gcnew Microsoft::Web::WebView2::WinForms::WebView2();

        //
        // menuStrip1
        //
        this->menuStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
        this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->fileToolStripMenuItem,
            this->viewToolStripMenuItem,
            this->scenarioToolStripMenuItem,
            this->audioToolStripMenuItem,
            this->helpToolStripMenuItem
        });
        this->menuStrip1->Location = System::Drawing::Point(0, 0);
        this->menuStrip1->Name = L"menuStrip1";
        this->menuStrip1->Size = System::Drawing::Size(800, 28);
        this->menuStrip1->TabIndex = 0;
        this->menuStrip1->Text = L"menuStrip1";

        //
        // fileToolStripMenuItem
        //
        this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->newWindowToolStripMenuItem,
            this->exitToolStripMenuItem
        });
        this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
        this->fileToolStripMenuItem->Size = System::Drawing::Size(62, 24);
        this->fileToolStripMenuItem->Text = L"檔案";

        //
        // newWindowToolStripMenuItem
        //
        this->newWindowToolStripMenuItem->Name = L"newWindowToolStripMenuItem";
        this->newWindowToolStripMenuItem->Size = System::Drawing::Size(152, 26);
        this->newWindowToolStripMenuItem->Text = L"新視窗";

        //
        // exitToolStripMenuItem
        //
        this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
        this->exitToolStripMenuItem->Size = System::Drawing::Size(152, 26);
        this->exitToolStripMenuItem->Text = L"離開";

        //
        // viewToolStripMenuItem
        //
        this->viewToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(16) {
            this->goBackToolStripMenuItem,
            this->goForwardToolStripMenuItem,
            this->reloadToolStripMenuItem,
            this->stopToolStripMenuItem,
            this->printToolStripMenuItem,
            this->printToPDFPortraitToolStripMenuItem,
            this->printToPDFLandscapeToolStripMenuItem,
            this->runJavaScriptToolStripMenuItem,
            this->webViewDevToolsToolStripMenuItem,
            this->clearCookiesToolStripMenuItem,
            this->clearCacheToolStripMenuItem,
            this->domContentLoadedToolStripMenuItem,
            this->webMessagesToolStripMenuItem,
            this->addHostObjectToolStripMenuItem,
            this->webResourceRequestToolStripMenuItem,
            this->customSchemeRegistrationToolStripMenuItem
        });
        this->viewToolStripMenuItem->Name = L"viewToolStripMenuItem";
        this->viewToolStripMenuItem->Size = System::Drawing::Size(62, 24);
        this->viewToolStripMenuItem->Text = L"檢視";

        //
        // goBackToolStripMenuItem
        //
        this->goBackToolStripMenuItem->Name = L"goBackToolStripMenuItem";
        this->goBackToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->goBackToolStripMenuItem->Text = L"上一頁";

        //
        // goForwardToolStripMenuItem
        //
        this->goForwardToolStripMenuItem->Name = L"goForwardToolStripMenuItem";
        this->goForwardToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->goForwardToolStripMenuItem->Text = L"下一頁";

        //
        // reloadToolStripMenuItem
        //
        this->reloadToolStripMenuItem->Name = L"reloadToolStripMenuItem";
        this->reloadToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->reloadToolStripMenuItem->Text = L"重新整理";

        //
        // stopToolStripMenuItem
        //
        this->stopToolStripMenuItem->Name = L"stopToolStripMenuItem";
        this->stopToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->stopToolStripMenuItem->Text = L"停止";

        //
        // printToolStripMenuItem
        //
        this->printToolStripMenuItem->Name = L"printToolStripMenuItem";
        this->printToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->printToolStripMenuItem->Text = L"列印";

        //
        // printToPDFPortraitToolStripMenuItem
        //
        this->printToPDFPortraitToolStripMenuItem->Name = L"printToPDFPortraitToolStripMenuItem";
        this->printToPDFPortraitToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->printToPDFPortraitToolStripMenuItem->Text = L"列印成 PDF (直式)";

        //
        // printToPDFLandscapeToolStripMenuItem
        //
        this->printToPDFLandscapeToolStripMenuItem->Name = L"printToPDFLandscapeToolStripMenuItem";
        this->printToPDFLandscapeToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->printToPDFLandscapeToolStripMenuItem->Text = L"列印成 PDF (橫式)";

        //
        // runJavaScriptToolStripMenuItem
        //
        this->runJavaScriptToolStripMenuItem->Name = L"runJavaScriptToolStripMenuItem";
        this->runJavaScriptToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->runJavaScriptToolStripMenuItem->Text = L"執行 JavaScript";

        //
        // webViewDevToolsToolStripMenuItem
        //
        this->webViewDevToolsToolStripMenuItem->Name = L"webViewDevToolsToolStripMenuItem";
        this->webViewDevToolsToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->webViewDevToolsToolStripMenuItem->Text = L"開啟開發者工具";

        //
        // clearCookiesToolStripMenuItem
        //
        this->clearCookiesToolStripMenuItem->Name = L"clearCookiesToolStripMenuItem";
        this->clearCookiesToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->clearCookiesToolStripMenuItem->Text = L"清除 Cookies";

        //
        // clearCacheToolStripMenuItem
        //
        this->clearCacheToolStripMenuItem->Name = L"clearCacheToolStripMenuItem";
        this->clearCacheToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->clearCacheToolStripMenuItem->Text = L"清除快取";

        //
        // domContentLoadedToolStripMenuItem
        //
        this->domContentLoadedToolStripMenuItem->Name = L"domContentLoadedToolStripMenuItem";
        this->domContentLoadedToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->domContentLoadedToolStripMenuItem->Text = L"監控 DOMContentLoaded 事件";

        //
        // webMessagesToolStripMenuItem
        //
        this->webMessagesToolStripMenuItem->Name = L"webMessagesToolStripMenuItem";
        this->webMessagesToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->webMessagesToolStripMenuItem->Text = L"監控網頁訊息";

        //
        // addHostObjectToolStripMenuItem
        //
        this->addHostObjectToolStripMenuItem->Name = L"addHostObjectToolStripMenuItem";
        this->addHostObjectToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->addHostObjectToolStripMenuItem->Text = L"新增主機物件";

        //
        // webResourceRequestToolStripMenuItem
        //
        this->webResourceRequestToolStripMenuItem->Name = L"webResourceRequestToolStripMenuItem";
        this->webResourceRequestToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->webResourceRequestToolStripMenuItem->Text = L"攔截網頁資源請求";

        //
        // customSchemeRegistrationToolStripMenuItem
        //
        this->customSchemeRegistrationToolStripMenuItem->Name = L"customSchemeRegistrationToolStripMenuItem";
        this->customSchemeRegistrationToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->customSchemeRegistrationToolStripMenuItem->Text = L"自訂協定註冊";

        //
        // scenarioToolStripMenuItem
        //
        this->scenarioToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
            this->webViewEventMonitorToolStripMenuItem,
            this->authenticationToolStripMenuItem,
            this->cookieManagementToolStripMenuItem,
            this->downloadManagementToolStripMenuItem
        });
        this->scenarioToolStripMenuItem->Name = L"scenarioToolStripMenuItem";
        this->scenarioToolStripMenuItem->Size = System::Drawing::Size(62, 24);
        this->scenarioToolStripMenuItem->Text = L"情境";

        //
        // webViewEventMonitorToolStripMenuItem
        //
        this->webViewEventMonitorToolStripMenuItem->Name = L"webViewEventMonitorToolStripMenuItem";
        this->webViewEventMonitorToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->webViewEventMonitorToolStripMenuItem->Text = L"WebView 事件監控";

        //
        // authenticationToolStripMenuItem
        //
        this->authenticationToolStripMenuItem->Name = L"authenticationToolStripMenuItem";
        this->authenticationToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->authenticationToolStripMenuItem->Text = L"驗證";

        //
        // cookieManagementToolStripMenuItem
        //
        this->cookieManagementToolStripMenuItem->Name = L"cookieManagementToolStripMenuItem";
        this->cookieManagementToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->cookieManagementToolStripMenuItem->Text = L"Cookie 管理";

        //
        // downloadManagementToolStripMenuItem
        //
        this->downloadManagementToolStripMenuItem->Name = L"downloadManagementToolStripMenuItem";
        this->downloadManagementToolStripMenuItem->Size = System::Drawing::Size(209, 26);
        this->downloadManagementToolStripMenuItem->Text = L"下載管理";

        //
        // audioToolStripMenuItem
        //
        this->audioToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->toggleMuteStateToolStripMenuItem,
            this->audioStateToolStripMenuItem
        });
        this->audioToolStripMenuItem->Name = L"audioToolStripMenuItem";
        this->audioToolStripMenuItem->Size = System::Drawing::Size(62, 24);
        this->audioToolStripMenuItem->Text = L"音訊";

        //
        // toggleMuteStateToolStripMenuItem
        //
        this->toggleMuteStateToolStripMenuItem->Name = L"toggleMuteStateToolStripMenuItem";
        this->toggleMuteStateToolStripMenuItem->Size = System::Drawing::Size(182, 26);
        this->toggleMuteStateToolStripMenuItem->Text = L"切換靜音狀態";

        //
        // audioStateToolStripMenuItem
        //
        this->audioStateToolStripMenuItem->Name = L"audioStateToolStripMenuItem";
        this->audioStateToolStripMenuItem->Size = System::Drawing::Size(182, 26);
        this->audioStateToolStripMenuItem->Text = L"音訊狀態";

        //
        // helpToolStripMenuItem
        //
        this->helpToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->aboutToolStripMenuItem });
        this->helpToolStripMenuItem->Name = L"helpToolStripMenuItem";
        this->helpToolStripMenuItem->Size = System::Drawing::Size(62, 24);
        this->helpToolStripMenuItem->Text = L"說明";

        //
        // aboutToolStripMenuItem
        //
        this->aboutToolStripMenuItem->Name = L"aboutToolStripMenuItem";
        this->aboutToolStripMenuItem->Size = System::Drawing::Size(122, 26);
        this->aboutToolStripMenuItem->Text = L"關於";

        //
        // panel1
        //
        this->panel1->Controls->Add(this->btnBack);
        this->panel1->Controls->Add(this->btnForward);
        this->panel1->Controls->Add(this->btnReload);
        this->panel1->Controls->Add(this->btnStop);
        this->panel1->Controls->Add(this->btnGo);
        this->panel1->Controls->Add(this->txtAddress);
        this->panel1->Dock = System::Windows::Forms::DockStyle::Top;
        this->panel1->Location = System::Drawing::Point(0, 28);
        this->panel1->Name = L"panel1";
        this->panel1->Size = System::Drawing::Size(800, 46);
        this->panel1->TabIndex = 1;

        //
        // txtAddress
        //
        this->txtAddress->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
        this->txtAddress->Location = System::Drawing::Point(145, 12);
        this->txtAddress->Name = L"txtAddress";
        this->txtAddress->Size = System::Drawing::Size(582, 25);
        this->txtAddress->TabIndex = 4;
        this->txtAddress->Text = L"https://www.google.com";

        //
        // btnGo
        //
        this->btnGo->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
        this->btnGo->Location = System::Drawing::Point(733, 11);
        this->btnGo->Name = L"btnGo";
        this->btnGo->Size = System::Drawing::Size(55, 25);
        this->btnGo->TabIndex = 5;
        this->btnGo->Text = L"Go";
        this->btnGo->UseVisualStyleBackColor = true;

        //
        // btnForward
        //
        this->btnForward->Location = System::Drawing::Point(48, 11);
        this->btnForward->Name = L"btnForward";
        this->btnForward->Size = System::Drawing::Size(30, 25);
        this->btnForward->TabIndex = 1;
        this->btnForward->Text = L"->";
        this->btnForward->UseVisualStyleBackColor = true;

        //
        // btnBack
        //
        this->btnBack->Location = System::Drawing::Point(12, 11);
        this->btnBack->Name = L"btnBack";
        this->btnBack->Size = System::Drawing::Size(30, 25);
        this->btnBack->TabIndex = 0;
        this->btnBack->Text = L"<-";
        this->btnBack->UseVisualStyleBackColor = true;

        //
        // btnStop
        //
        this->btnStop->Location = System::Drawing::Point(111, 11);
        this->btnStop->Name = L"btnStop";
        this->btnStop->Size = System::Drawing::Size(30, 25);
        this->btnStop->TabIndex = 3;
        this->btnStop->Text = L"■";
        this->btnStop->UseVisualStyleBackColor = true;

        //
        // btnReload
        //
        this->btnReload->Location = System::Drawing::Point(79, 11);
        this->btnReload->Name = L"btnReload";
        this->btnReload->Size = System::Drawing::Size(30, 25);
        this->btnReload->TabIndex = 2;
        this->btnReload->Text = L"↻";
        this->btnReload->UseVisualStyleBackColor = true;

        //
        // webView
        //
        this->webView->CreationProperties = nullptr;
        this->webView->DefaultBackgroundColor = System::Drawing::Color::White;
        this->webView->Dock = System::Windows::Forms::DockStyle::Fill;
        this->webView->Location = System::Drawing::Point(0, 74);
        this->webView->Name = L"webView";
        this->webView->Size = System::Drawing::Size(800, 526);
        this->webView->TabIndex = 2;
        this->webView->ZoomFactor = 1;

        //
        // Form1
        //
        this->AutoScaleDimensions = System::Drawing::SizeF(8, 15);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(800, 600);
        this->Controls->Add(this->webView);
        this->Controls->Add(this->panel1);
        this->Controls->Add(this->menuStrip1);
        this->Name = L"Form1";
        this->Text = L"WebView2 C++/CLI 瀏覽器";
        this->menuStrip1->ResumeLayout(false);
        this->menuStrip1->PerformLayout();
        this->panel1->ResumeLayout(false);
        this->panel1->PerformLayout();
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->webView))->EndInit();
        this->ResumeLayout(false);
        this->PerformLayout();
    }

    void Form1::InitializeAsync()
    {
        this->webView->EnsureCoreWebView2Async(); // Corrected
    }

    void Form1::WebView_CoreWebView2InitializationCompleted(System::Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e)
    {
        if (e->IsSuccess)
        {
            this->webView->CoreWebView2->ProcessFailed += gcnew EventHandler<CoreWebView2ProcessFailedEventArgs^>(this, &Form1::OnProcessFailed);
            this->webView->CoreWebView2->DOMContentLoaded += gcnew EventHandler<CoreWebView2DOMContentLoadedEventArgs^>(this, &Form1::OnDomContentLoaded);
            this->webView->CoreWebView2->WebMessageReceived += gcnew EventHandler<CoreWebView2WebMessageReceivedEventArgs^>(this, &Form1::OnWebMessageReceived);
            this->webView->CoreWebView2->DownloadStarting += gcnew EventHandler<CoreWebView2DownloadStartingEventArgs^>(this, &Form1::OnDownloadStarting);
        }
    }

    void Form1::WebView_NavigationStarting(System::Object^ sender, CoreWebView2NavigationStartingEventArgs^ e)
    {
        // 導航開始，您可以在這裡執行一些邏輯
    }

    void Form1::WebView_NavigationCompleted(System::Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->btnBack->Enabled = this->webView->CoreWebView2->CanGoBack;
            this->btnForward->Enabled = this->webView->CoreWebView2->CanGoForward;
        }
    }

    void Form1::WebView_SourceChanged(System::Object^ sender, CoreWebView2SourceChangedEventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->txtAddress->Text = this->webView->CoreWebView2->Source;
        }
    }

    // Navigation button event implementations
    void Form1::btnBack_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->GoBack();
        }
    }

    void Form1::btnForward_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->GoForward();
        }
    }

    void Form1::btnReload_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->Reload();
        }
    }

    void Form1::btnStop_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->Stop();
        }
    }

    void Form1::btnGo_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr && this->txtAddress->Text->Length > 0)
        {
            System::String^ url = this->txtAddress->Text;
            if (!url->StartsWith("http://") && !url->StartsWith("https://"))
            {
                url = "https://" + url;
            }
            this->webView->CoreWebView2->Navigate(url);
        }
    }

    void Form1::txtAddress_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
    {
        if (e->KeyCode == Keys::Enter)
        {
            this->btnGo_Click(sender, e);
            e->Handled = true;
        }
    }

    // File menu event implementations
    void Form1::newWindowToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        (gcnew Form1())->Show();
    }

    void Form1::exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        Application::Exit();
    }

    // View menu event implementations
    void Form1::printToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->ShowPrintUI();
        }
    }

    void Form1::HandlePrintToPdfAsync(Task<bool>^ task)
    {
        if (task->IsCompleted)
        {
            if (task->IsFaulted)
            {
                MessageBox::Show(L"列印至 PDF 失敗。", L"錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            else
            {
                MessageBox::Show(L"成功列印至 PDF。", L"完成", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::printToPDFPortraitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            SaveFileDialog^ saveFileDialog1 = gcnew SaveFileDialog();
            saveFileDialog1->Filter = L"PDF 檔案 (*.pdf)|*.pdf";
            saveFileDialog1->Title = L"儲存 PDF 檔案";

            if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ filePath = saveFileDialog1->FileName;
                
                Microsoft::Web::WebView2::Core::CoreWebView2PrintToPdfOptions^ pdfOptions = gcnew Microsoft::Web::WebView2::Core::CoreWebView2PrintToPdfOptions();

                Task<bool>^ task = this->webView->CoreWebView2->PrintToPdfAsync(filePath, pdfOptions);

                task->ContinueWith(
                    gcnew Action<Task<bool>^>(this, &Form1::HandlePrintToPdfAsync)
                );
            }
        }
    }

    void Form1::HandlePrintToPdfAsyncLanscape(Task<bool>^ task)
    {
        if (task->IsCompleted)
        {
            if (task->IsFaulted)
            {
                MessageBox::Show(L"列印至 PDF 失敗。", L"錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            else
            {
                MessageBox::Show(L"成功列印至 PDF。", L"完成", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::printToPDFLandscapeToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            SaveFileDialog^ saveFileDialog1 = gcnew SaveFileDialog();
            saveFileDialog1->Filter = L"PDF 檔案 (*.pdf)|*.pdf";
            saveFileDialog1->Title = L"儲存 PDF 檔案";

            if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ filePath = saveFileDialog1->FileName;
                
                Microsoft::Web::WebView2::Core::CoreWebView2PrintToPdfOptions^ pdfOptions = gcnew Microsoft::Web::WebView2::Core::CoreWebView2PrintToPdfOptions();
                pdfOptions->Orientation = Microsoft::Web::WebView2::Core::CoreWebView2PrintToPdfOrientation::Landscape;

                Task<bool>^ task = this->webView->CoreWebView2->PrintToPdfAsync(filePath, pdfOptions);

                task->ContinueWith(
                    gcnew Action<Task<bool>^>(this, &Form1::HandlePrintToPdfAsyncLanscape)
                );
            }
        }
    }

    void Form1::HandleExecuteScriptAsyncCompletion(Task<System::String^>^ task)
    {
        if (task->IsCompleted)
        {
            if (task->IsFaulted)
            {
                MessageBox::Show(L"JavaScript 執行失敗。", L"錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            else
            {
                MessageBox::Show(L"JavaScript 執行結果: " + task->Result, L"結果", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::runJavaScriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            InputDialog^ inputDialog = gcnew InputDialog(L"輸入要執行的 JavaScript 程式碼", L"執行 JavaScript", L"");
            if (inputDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ script = inputDialog->InputText;
                Task<System::String^>^ task = this->webView->CoreWebView2->ExecuteScriptAsync(script);
                task->ContinueWith(
                    gcnew Action<Task<System::String^>^>(this, &Form1::HandleExecuteScriptAsyncCompletion)
                );
            }
        }
    }

    void Form1::webViewDevToolsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->OpenDevToolsWindow();
        }
    }

    void Form1::clearCookiesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->CookieManager->DeleteAllCookies();
            MessageBox::Show(L"所有 Cookies 已清除。", L"完成", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::clearCacheToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // Note: Clearing the cache requires a browser restart to be fully effective.
            // This is just to demonstrate the API call.
            // A more complete solution would involve creating a new WebView2Environment.
            this->webView->CoreWebView2->Profile->ClearBrowsingDataAsync(CoreWebView2BrowsingDataKinds::All); // Corrected
            MessageBox::Show(L"瀏覽器快取已清除。請重新啟動程式以確保完全生效。", L"完成", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::domContentLoadedToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->DOMContentLoaded += gcnew EventHandler<CoreWebView2DOMContentLoadedEventArgs^>(this, &Form1::OnDomContentLoaded);
            MessageBox::Show(L"已開始監控 DOMContentLoaded 事件。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::OnDomContentLoaded(System::Object^ sender, CoreWebView2DOMContentLoadedEventArgs^ e)
    {
        MessageBox::Show(L"DOMContentLoaded 事件觸發。", L"事件", MessageBoxButtons::OK, MessageBoxIcon::Information);
        this->webView->CoreWebView2->DOMContentLoaded -= gcnew EventHandler<CoreWebView2DOMContentLoadedEventArgs^>(this, &Form1::OnDomContentLoaded);
    }

    void Form1::webMessagesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->WebMessageReceived += gcnew EventHandler<CoreWebView2WebMessageReceivedEventArgs^>(this, &Form1::OnWebMessageReceived);
            MessageBox::Show(L"已開始監控網頁訊息。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::OnWebMessageReceived(System::Object^ sender, CoreWebView2WebMessageReceivedEventArgs^ e)
    {
        MessageBox::Show(L"收到網頁訊息: " + e->WebMessageAsJson, L"網頁訊息", MessageBoxButtons::OK, MessageBoxIcon::Information);
        this->webView->CoreWebView2->WebMessageReceived -= gcnew EventHandler<CoreWebView2WebMessageReceivedEventArgs^>(this, &Form1::OnWebMessageReceived);
    }

    void Form1::addHostObjectToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show(L"此功能尚未實作。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void Form1::webResourceRequestToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show(L"此功能尚未實作。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void Form1::customSchemeRegistrationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show(L"此功能尚未實作。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    // Scenario menu event implementations
    void Form1::webViewEventMonitorToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show(L"此功能尚未實作。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void Form1::authenticationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show(L"此功能尚未實作。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void Form1::cookieManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show(L"此功能尚未實作。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void Form1::downloadManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->DownloadStarting += gcnew EventHandler<CoreWebView2DownloadStartingEventArgs^>(this, &Form1::OnDownloadStarting);
            MessageBox::Show(L"已開始監控下載事件。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::OnDownloadStarting(System::Object^ sender, CoreWebView2DownloadStartingEventArgs^ e)
    {
        // Cancel the download and show a message to the user
        e->Cancel = true;
        
        System::String^ downloadInfo = L"下載已開始：\n檔案名稱: " + e->DownloadOperation->Uri + L"\n將取消下載。";
        MessageBox::Show(downloadInfo, L"下載管理", MessageBoxButtons::OK, MessageBoxIcon::Information);

        this->webView->CoreWebView2->DownloadStarting -= gcnew EventHandler<CoreWebView2DownloadStartingEventArgs^>(this, &Form1::OnDownloadStarting);
    }

    void Form1::OnProcessFailed(System::Object^ sender, CoreWebView2ProcessFailedEventArgs^ e)
    {
        System::String^ processInfo = L"處理程序失敗：\n原因: " + e->Reason.ToString();
        MessageBox::Show(processInfo, L"錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    // Audio menu event implementations
    void Form1::toggleMuteStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->IsMuted = !this->webView->CoreWebView2->IsMuted;
            MessageBox::Show(L"WebView2 的靜音狀態已切換。", L"通知", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::audioStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            bool isAudioMuted = this->webView->CoreWebView2->IsMuted;
            bool isDocumentPlayingAudio = this->webView->CoreWebView2->IsDocumentPlayingAudio;

            System::String^ audioInfo = L"WebView2 已靜音: " + (isAudioMuted ? L"是" : L"否") + L"\n";
            audioInfo += L"文件正在播放音訊: " + (isDocumentPlayingAudio ? L"是" : L"否");

            MessageBox::Show(audioInfo, L"音訊狀態",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    // Help menu event implementations
    void Form1::aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ aboutInfo = L"WebView2 C++/CLI 瀏覽器\n\n";
            aboutInfo += L"WebView2 版本: " + this->webView->CoreWebView2->Environment->BrowserVersionString + L"\n";
            aboutInfo += L"使用者資料夾: " + this->webView->CoreWebView2->Environment->UserDataFolder + L"\n";
            aboutInfo += L"瀏覽器進程 ID: " + this->webView->CoreWebView2->BrowserProcessId.ToString() + L"\n\n";
            aboutInfo += L"功能包含:\n";
            aboutInfo += L"• 完整的網頁瀏覽功能\n";
            aboutInfo += L"• PDF 列印支援\n";
            aboutInfo += L"• JavaScript 執行和注入\n";
            aboutInfo += L"• 開發者工具整合\n";
            aboutInfo += L"• Cookie 和快取管理\n";
            aboutInfo += L"• 音訊控制\n";
            aboutInfo += L"• 下載管理\n";
            aboutInfo += L"• 事件監控\n";

            MessageBox::Show(aboutInfo, L"關於 WebView2 C++/CLI 瀏覽器",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

} // namespace WebView2CppCliBrowser
