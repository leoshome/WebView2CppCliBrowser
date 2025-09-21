#include "Form1.h"

namespace WebView2CppCliBrowser {

    Form1::Form1(void)
    {
        InitializeComponent();
        InitializeAsync();

        // WebView 事件
        this->webView->CoreWebView2InitializationCompleted += gcnew EventHandler<CoreWebView2InitializationCompletedEventArgs^>(this, &Form1::WebView_CoreWebView2InitializationCompleted);
        this->webView->NavigationStarting += gcnew EventHandler<CoreWebView2NavigationStartingEventArgs^>(this, &Form1::WebView_NavigationStarting);
        this->webView->NavigationCompleted += gcnew EventHandler<CoreWebView2NavigationCompletedEventArgs^>(this, &Form1::WebView_NavigationCompleted);
        this->webView->SourceChanged += gcnew EventHandler<CoreWebView2SourceChangedEventArgs^>(this, &Form1::WebView_SourceChanged);

        // 導航按鈕事件
        this->btnBack->Click += gcnew EventHandler(this, &Form1::btnBack_Click);
        this->btnForward->Click += gcnew EventHandler(this, &Form1::btnForward_Click);
        this->btnReload->Click += gcnew EventHandler(this, &Form1::btnReload_Click);
        this->btnStop->Click += gcnew EventHandler(this, &Form1::btnStop_Click);
        this->btnGo->Click += gcnew EventHandler(this, &Form1::btnGo_Click);
        this->txtAddress->KeyDown += gcnew KeyEventHandler(this, &Form1::txtAddress_KeyDown);

        // File 選單事件
        this->exitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::exitToolStripMenuItem_Click);
        this->newWindowToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::newWindowToolStripMenuItem_Click);

        // Control 選單事件
        this->acceleratorKeysToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::acceleratorKeysToolStripMenuItem_Click);
        this->allowExternalDropToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::allowExternalDropToolStripMenuItem_Click);

        // View 選單事件
        this->zoomInToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomInToolStripMenuItem_Click);
        this->zoomOutToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomOutToolStripMenuItem_Click);
        this->zoomResetToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomResetToolStripMenuItem_Click);
        this->zoom50ToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomLevelToolStripMenuItem_Click);
        this->zoom75ToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomLevelToolStripMenuItem_Click);
        this->zoom100ToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomLevelToolStripMenuItem_Click);
        this->zoom125ToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomLevelToolStripMenuItem_Click);
        this->zoom150ToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::zoomLevelToolStripMenuItem_Click);
        this->whiteBackgroundToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::backgroundColorToolStripMenuItem_Click);
        this->blackBackgroundToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::backgroundColorToolStripMenuItem_Click);
        this->blueBackgroundToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::backgroundColorToolStripMenuItem_Click);
        this->transparentBackgroundToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::backgroundColorToolStripMenuItem_Click);
        this->devToolsToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::devToolsToolStripMenuItem_Click);
        this->viewSourceToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::viewSourceToolStripMenuItem_Click);

        // Script 選單事件
        this->injectScriptToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::injectScriptToolStripMenuItem_Click);
        this->executeJavaScriptToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::executeJavaScriptToolStripMenuItem_Click);
        this->addHostObjectToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::addHostObjectToolStripMenuItem_Click);

        // Settings 選單事件
        this->userAgentToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::userAgentToolStripMenuItem_Click);
        this->cookieManagerToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::cookieManagerToolStripMenuItem_Click);
        this->clearCacheToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clearCacheToolStripMenuItem_Click);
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
        this->components = (gcnew System::ComponentModel::Container());
        this->webView = (gcnew Microsoft::Web::WebView2::WinForms::WebView2());
        this->toolStrip1 = (gcnew System::Windows::Forms::ToolStrip());
        this->btnBack = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnForward = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnReload = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnStop = (gcnew System::Windows::Forms::ToolStripButton());
        this->txtAddress = (gcnew System::Windows::Forms::ToolStripTextBox());
        this->btnGo = (gcnew System::Windows::Forms::ToolStripButton());
        this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
        this->statusLabel = (gcnew System::Windows::Forms::ToolStripStatusLabel());
        this->progressBar = (gcnew System::Windows::Forms::ToolStripProgressBar());

        // 選單結構
        this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
        this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->newWindowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        this->controlToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->acceleratorKeysToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->allowExternalDropToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        this->viewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoomToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoomInToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoomOutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoomResetToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoom50ToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoom75ToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoom100ToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoom125ToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->zoom150ToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->backgroundColorToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->whiteBackgroundToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->blackBackgroundToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->blueBackgroundToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->transparentBackgroundToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->devToolsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->viewSourceToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        this->scriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->injectScriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->executeJavaScriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->addHostObjectToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        this->settingsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->userAgentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->cookieManagerToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clearCacheToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        this->SuspendLayout();

        // WebView 設定
        this->webView->AllowExternalDrop = true;
        this->webView->CreationProperties = nullptr;
        this->webView->DefaultBackgroundColor = System::Drawing::Color::White;
        this->webView->Dock = System::Windows::Forms::DockStyle::Fill;
        this->webView->Location = System::Drawing::Point(0, 49);
        this->webView->Name = L"webView";
        this->webView->Size = System::Drawing::Size(1000, 728);
        this->webView->TabIndex = 0;
        this->webView->ZoomFactor = 1;

        // 工具列設定
        this->toolStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(6) {
            this->btnBack, this->btnForward, this->btnReload, this->btnStop, this->txtAddress, this->btnGo
        });
        this->toolStrip1->Location = System::Drawing::Point(0, 24);
        this->toolStrip1->Name = L"toolStrip1";
        this->toolStrip1->Size = System::Drawing::Size(1000, 25);
        this->toolStrip1->TabIndex = 1;

        // 導航按鈕設定
        this->btnBack->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnBack->Name = L"btnBack";
        this->btnBack->Size = System::Drawing::Size(35, 22);
        this->btnBack->Text = L"←";

        this->btnForward->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnForward->Name = L"btnForward";
        this->btnForward->Size = System::Drawing::Size(35, 22);
        this->btnForward->Text = L"→";

        this->btnReload->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnReload->Name = L"btnReload";
        this->btnReload->Size = System::Drawing::Size(50, 22);
        this->btnReload->Text = L"重新整理";

        this->btnStop->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnStop->Name = L"btnStop";
        this->btnStop->Size = System::Drawing::Size(35, 22);
        this->btnStop->Text = L"停止";

        this->txtAddress->Name = L"txtAddress";
        this->txtAddress->Size = System::Drawing::Size(500, 25);

        this->btnGo->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnGo->Name = L"btnGo";
        this->btnGo->Size = System::Drawing::Size(35, 22);
        this->btnGo->Text = L"前往";

        // 狀態列設定
        this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->statusLabel, this->progressBar
        });
        this->statusStrip1->Location = System::Drawing::Point(0, 777);
        this->statusStrip1->Name = L"statusStrip1";
        this->statusStrip1->Size = System::Drawing::Size(1000, 23);
        this->statusStrip1->TabIndex = 3;

        this->statusLabel->Name = L"statusLabel";
        this->statusLabel->Size = System::Drawing::Size(43, 18);
        this->statusLabel->Text = L"就緒";

        this->progressBar->Name = L"progressBar";
        this->progressBar->Size = System::Drawing::Size(200, 17);

        // 選單設定
        this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->fileToolStripMenuItem, this->controlToolStripMenuItem, this->viewToolStripMenuItem,
                this->scriptToolStripMenuItem, this->settingsToolStripMenuItem
        });
        this->menuStrip1->Location = System::Drawing::Point(0, 0);
        this->menuStrip1->Name = L"menuStrip1";
        this->menuStrip1->Size = System::Drawing::Size(1000, 24);
        this->menuStrip1->TabIndex = 2;

        // File 選單
        this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->newWindowToolStripMenuItem, this->exitToolStripMenuItem
        });
        this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
        this->fileToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->fileToolStripMenuItem->Text = L"檔案";

        this->newWindowToolStripMenuItem->Name = L"newWindowToolStripMenuItem";
        this->newWindowToolStripMenuItem->Size = System::Drawing::Size(122, 22);
        this->newWindowToolStripMenuItem->Text = L"新視窗";

        this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
        this->exitToolStripMenuItem->Size = System::Drawing::Size(122, 22);
        this->exitToolStripMenuItem->Text = L"離開";

        // Control 選單
        this->controlToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->acceleratorKeysToolStripMenuItem, this->allowExternalDropToolStripMenuItem
        });
        this->controlToolStripMenuItem->Name = L"controlToolStripMenuItem";
        this->controlToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->controlToolStripMenuItem->Text = L"控制";

        this->acceleratorKeysToolStripMenuItem->CheckOnClick = true;
        this->acceleratorKeysToolStripMenuItem->Checked = true;
        this->acceleratorKeysToolStripMenuItem->Name = L"acceleratorKeysToolStripMenuItem";
        this->acceleratorKeysToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->acceleratorKeysToolStripMenuItem->Text = L"快速鍵";

        this->allowExternalDropToolStripMenuItem->CheckOnClick = true;
        this->allowExternalDropToolStripMenuItem->Checked = true;
        this->allowExternalDropToolStripMenuItem->Name = L"allowExternalDropToolStripMenuItem";
        this->allowExternalDropToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->allowExternalDropToolStripMenuItem->Text = L"允許外部拖放";

        // View 選單
        this->viewToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
            this->zoomToolStripMenuItem, this->backgroundColorToolStripMenuItem,
                this->devToolsToolStripMenuItem, this->viewSourceToolStripMenuItem
        });
        this->viewToolStripMenuItem->Name = L"viewToolStripMenuItem";
        this->viewToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->viewToolStripMenuItem->Text = L"檢視";

        // Zoom 子選單 - 更好的寫法
        this->zoomToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->zoomInToolStripMenuItem, this->zoomOutToolStripMenuItem, this->zoomResetToolStripMenuItem,
                gcnew System::Windows::Forms::ToolStripSeparator(),
                this->zoom50ToolStripMenuItem, this->zoom75ToolStripMenuItem,
                this->zoom100ToolStripMenuItem, this->zoom125ToolStripMenuItem, this->zoom150ToolStripMenuItem
        });
        this->zoomToolStripMenuItem->Name = L"zoomToolStripMenuItem";
        this->zoomToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->zoomToolStripMenuItem->Text = L"縮放";

        this->zoomInToolStripMenuItem->Name = L"zoomInToolStripMenuItem";
        this->zoomInToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::Oemplus);
        this->zoomInToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomInToolStripMenuItem->Text = L"放大";

        this->zoomOutToolStripMenuItem->Name = L"zoomOutToolStripMenuItem";
        this->zoomOutToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::OemMinus);
        this->zoomOutToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomOutToolStripMenuItem->Text = L"縮小";

        this->zoomResetToolStripMenuItem->Name = L"zoomResetToolStripMenuItem";
        this->zoomResetToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::D0);
        this->zoomResetToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomResetToolStripMenuItem->Text = L"重設縮放";

        this->zoom50ToolStripMenuItem->Name = L"zoom50ToolStripMenuItem";
        this->zoom50ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom50ToolStripMenuItem->Text = L"50%";
        this->zoom50ToolStripMenuItem->Tag = 0.5;

        this->zoom75ToolStripMenuItem->Name = L"zoom75ToolStripMenuItem";
        this->zoom75ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom75ToolStripMenuItem->Text = L"75%";
        this->zoom75ToolStripMenuItem->Tag = 0.75;

        this->zoom100ToolStripMenuItem->Checked = true;
        this->zoom100ToolStripMenuItem->Name = L"zoom100ToolStripMenuItem";
        this->zoom100ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom100ToolStripMenuItem->Text = L"100%";
        this->zoom100ToolStripMenuItem->Tag = 1.0;

        this->zoom125ToolStripMenuItem->Name = L"zoom125ToolStripMenuItem";
        this->zoom125ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom125ToolStripMenuItem->Text = L"125%";
        this->zoom125ToolStripMenuItem->Tag = 1.25;

        this->zoom150ToolStripMenuItem->Name = L"zoom150ToolStripMenuItem";
        this->zoom150ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom150ToolStripMenuItem->Text = L"150%";
        this->zoom150ToolStripMenuItem->Tag = 1.5;

        // Background Color 子選單
        this->backgroundColorToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
            this->whiteBackgroundToolStripMenuItem, this->blackBackgroundToolStripMenuItem,
                this->blueBackgroundToolStripMenuItem, this->transparentBackgroundToolStripMenuItem
        });
        this->backgroundColorToolStripMenuItem->Name = L"backgroundColorToolStripMenuItem";
        this->backgroundColorToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->backgroundColorToolStripMenuItem->Text = L"背景顏色";

        this->whiteBackgroundToolStripMenuItem->Checked = true;
        this->whiteBackgroundToolStripMenuItem->Name = L"whiteBackgroundToolStripMenuItem";
        this->whiteBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->whiteBackgroundToolStripMenuItem->Text = L"白色";
        this->whiteBackgroundToolStripMenuItem->Tag = System::Drawing::Color::White;

        this->blackBackgroundToolStripMenuItem->Name = L"blackBackgroundToolStripMenuItem";
        this->blackBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->blackBackgroundToolStripMenuItem->Text = L"黑色";
        this->blackBackgroundToolStripMenuItem->Tag = System::Drawing::Color::Black;

        this->blueBackgroundToolStripMenuItem->Name = L"blueBackgroundToolStripMenuItem";
        this->blueBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->blueBackgroundToolStripMenuItem->Text = L"藍色";
        this->blueBackgroundToolStripMenuItem->Tag = System::Drawing::Color::Blue;

        this->transparentBackgroundToolStripMenuItem->Name = L"transparentBackgroundToolStripMenuItem";
        this->transparentBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->transparentBackgroundToolStripMenuItem->Text = L"透明";
        this->transparentBackgroundToolStripMenuItem->Tag = System::Drawing::Color::Transparent;

        this->devToolsToolStripMenuItem->Name = L"devToolsToolStripMenuItem";
        this->devToolsToolStripMenuItem->ShortcutKeys = System::Windows::Forms::Keys::F12;
        this->devToolsToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->devToolsToolStripMenuItem->Text = L"開發者工具";

        this->viewSourceToolStripMenuItem->Name = L"viewSourceToolStripMenuItem";
        this->viewSourceToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::U);
        this->viewSourceToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->viewSourceToolStripMenuItem->Text = L"檢視原始碼";

        // Script 選單 (繼續)
        this->scriptToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
            this->injectScriptToolStripMenuItem, this->executeJavaScriptToolStripMenuItem, this->addHostObjectToolStripMenuItem
        });
        this->scriptToolStripMenuItem->Name = L"scriptToolStripMenuItem";
        this->scriptToolStripMenuItem->Size = System::Drawing::Size(56, 20);
        this->scriptToolStripMenuItem->Text = L"腳本";

        this->injectScriptToolStripMenuItem->Name = L"injectScriptToolStripMenuItem";
        this->injectScriptToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->injectScriptToolStripMenuItem->Text = L"注入腳本";

        this->executeJavaScriptToolStripMenuItem->Name = L"executeJavaScriptToolStripMenuItem";
        this->executeJavaScriptToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->executeJavaScriptToolStripMenuItem->Text = L"執行JavaScript";

        this->addHostObjectToolStripMenuItem->Name = L"addHostObjectToolStripMenuItem";
        this->addHostObjectToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->addHostObjectToolStripMenuItem->Text = L"加入主機物件";

        // Settings 選單
        this->settingsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
            this->userAgentToolStripMenuItem, this->cookieManagerToolStripMenuItem, this->clearCacheToolStripMenuItem
        });
        this->settingsToolStripMenuItem->Name = L"settingsToolStripMenuItem";
        this->settingsToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->settingsToolStripMenuItem->Text = L"設定";

        this->userAgentToolStripMenuItem->Name = L"userAgentToolStripMenuItem";
        this->userAgentToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->userAgentToolStripMenuItem->Text = L"用戶代理";

        this->cookieManagerToolStripMenuItem->Name = L"cookieManagerToolStripMenuItem";
        this->cookieManagerToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->cookieManagerToolStripMenuItem->Text = L"Cookie 管理";

        this->clearCacheToolStripMenuItem->Name = L"clearCacheToolStripMenuItem";
        this->clearCacheToolStripMenuItem->Size = System::Drawing::Size(148, 22);
        this->clearCacheToolStripMenuItem->Text = L"清除快取";

        // 表單設定
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 12);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(1000, 800);
        this->Controls->Add(this->webView);
        this->Controls->Add(this->toolStrip1);
        this->Controls->Add(this->statusStrip1);
        this->Controls->Add(this->menuStrip1);
        this->MainMenuStrip = this->menuStrip1;
        this->Name = L"Form1";
        this->Text = L"WebView2 瀏覽器";

        this->ResumeLayout(false);
        this->PerformLayout();
    }
    void Form1::InitializeAsync()
    {
        // WebView2 初始化
        if (this->webView != nullptr)
        {
            try
            {
                this->webView->EnsureCoreWebView2Async(nullptr, nullptr);
            }
            catch (System::Exception^ ex)
            {
                MessageBox::Show("WebView2 初始化失敗: " + ex->Message, "錯誤",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    void Form1::OnWebViewInitialized(Task^ task)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            UpdateNavButtons();
        }
    }

    void Form1::UpdateNavButtons()
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->btnBack->Enabled = this->webView->CoreWebView2->CanGoBack;
            this->btnForward->Enabled = this->webView->CoreWebView2->CanGoForward;
        }
    }

    void Form1::WebView_CoreWebView2InitializationCompleted(Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e)
    {
        if (e->IsSuccess)
        {
            // 註冊額外事件
            this->webView->CoreWebView2->DocumentTitleChanged += gcnew EventHandler<Object^>(this, &Form1::WebView_DocumentTitleChanged);
            this->webView->CoreWebView2->WindowCloseRequested += gcnew EventHandler<Object^>(this, &Form1::WebView_WindowCloseRequested);
            this->webView->CoreWebView2->NewWindowRequested += gcnew EventHandler<CoreWebView2NewWindowRequestedEventArgs^>(this, &Form1::WebView_NewWindowRequested);

            // 導航到預設頁面
            this->webView->CoreWebView2->Navigate("https://www.google.com");
            this->statusLabel->Text = "WebView2 初始化完成";
        }
        else
        {
            MessageBox::Show("WebView2 初始化失敗: " + e->InitializationException->Message,
                "錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void Form1::WebView_NavigationStarting(Object^ sender, CoreWebView2NavigationStartingEventArgs^ e)
    {
        this->statusLabel->Text = "正在載入...";
        this->progressBar->Value = 0;
        this->progressBar->Visible = true;
        UpdateNavButtons();
    }

    void Form1::WebView_NavigationCompleted(Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e)
    {
        this->progressBar->Visible = false;
        if (e->IsSuccess)
        {
            this->statusLabel->Text = "載入完成";
        }
        else
        {
            this->statusLabel->Text = "載入失敗";
        }
        UpdateNavButtons();
    }

    void Form1::WebView_SourceChanged(Object^ sender, CoreWebView2SourceChangedEventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->txtAddress->Text = this->webView->Source->AbsoluteUri;
        }
    }

    void Form1::WebView_DocumentTitleChanged(Object^ sender, Object^ e)
    {
        if (this->webView->CoreWebView2 != nullptr &&
            !String::IsNullOrEmpty(this->webView->CoreWebView2->DocumentTitle))
        {
            this->Text = this->webView->CoreWebView2->DocumentTitle + " - WebView2 瀏覽器";
        }
    }

    void Form1::WebView_WindowCloseRequested(Object^ sender, Object^ e)
    {
        this->Close();
    }

    void Form1::WebView_NewWindowRequested(Object^ sender, CoreWebView2NewWindowRequestedEventArgs^ e)
    {
        // 在新視窗中開啟連結
        e->NewWindow = (gcnew Form1())->webView->CoreWebView2;
    }

    // 導航按鈕事件
    void Form1::btnBack_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr && this->webView->CoreWebView2->CanGoBack)
        {
            this->webView->CoreWebView2->GoBack();
        }
    }

    void Form1::btnForward_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr && this->webView->CoreWebView2->CanGoForward)
        {
            this->webView->CoreWebView2->GoForward();
        }
    }

    void Form1::btnReload_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->Reload();
        }
    }

    void Form1::btnStop_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->Stop();
        }
    }

    void Form1::btnGo_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr && !String::IsNullOrEmpty(this->txtAddress->Text))
        {
            String^ url = this->txtAddress->Text->Trim();
            if (!url->StartsWith("http://") && !url->StartsWith("https://"))
            {
                url = "https://" + url;
            }
            this->webView->CoreWebView2->Navigate(url);
        }
    }

    void Form1::txtAddress_KeyDown(Object^ sender, KeyEventArgs^ e)
    {
        if (e->KeyCode == Keys::Enter)
        {
            this->btnGo_Click(nullptr, nullptr);
        }
    }

    // File 選單事件
    void Form1::exitToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        Application::Exit();
    }

    void Form1::newWindowToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        Form1^ newForm = gcnew Form1();
        newForm->Show();
    }

    // Control 選單事件
    void Form1::acceleratorKeysToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            bool enabled = this->acceleratorKeysToolStripMenuItem->Checked;
            // 設定快速鍵啟用狀態
            // 注意：WebView2 的快速鍵控制需要透過 Settings
            this->webView->CoreWebView2->Settings->AreDefaultContextMenusEnabled = enabled;
            this->webView->CoreWebView2->Settings->AreDevToolsEnabled = enabled;
        }
    }

    void Form1::allowExternalDropToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        this->webView->AllowExternalDrop = this->allowExternalDropToolStripMenuItem->Checked;
    }

    // View 選單事件
    void Form1::zoomInToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            double currentZoom = this->webView->ZoomFactor;
            SetZoomLevel(Math::Min(currentZoom * 1.25, 3.0));
        }
    }

    void Form1::zoomOutToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            double currentZoom = this->webView->ZoomFactor;
            SetZoomLevel(Math::Max(currentZoom * 0.8, 0.25));
        }
    }

    void Form1::zoomResetToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        SetZoomLevel(1.0);
    }

    void Form1::zoomLevelToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        ToolStripMenuItem^ menuItem = safe_cast<ToolStripMenuItem^>(sender);
        if (menuItem->Tag != nullptr)
        {
            double zoomLevel = Convert::ToDouble(menuItem->Tag);
            SetZoomLevel(zoomLevel);
        }
    }

    void Form1::backgroundColorToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        ToolStripMenuItem^ menuItem = safe_cast<ToolStripMenuItem^>(sender);
        if (menuItem->Tag != nullptr)
        {
            System::Drawing::Color color = safe_cast<System::Drawing::Color>(menuItem->Tag);
            SetBackgroundColor(color);

            // 更新選中狀態
            this->whiteBackgroundToolStripMenuItem->Checked = (menuItem == this->whiteBackgroundToolStripMenuItem);
            this->blackBackgroundToolStripMenuItem->Checked = (menuItem == this->blackBackgroundToolStripMenuItem);
            this->blueBackgroundToolStripMenuItem->Checked = (menuItem == this->blueBackgroundToolStripMenuItem);
            this->transparentBackgroundToolStripMenuItem->Checked = (menuItem == this->transparentBackgroundToolStripMenuItem);
        }
    }

    void Form1::devToolsToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->OpenDevToolsWindow();
        }
    }

    void Form1::viewSourceToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ currentUrl = this->webView->Source->AbsoluteUri;
            String^ viewSourceUrl = "view-source:" + currentUrl;
            this->webView->CoreWebView2->Navigate(viewSourceUrl);
        }
    }

    void Form1::cookieManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            MessageBox::Show("Cookie 管理功能需要使用 CoreWebView2 的 CookieManager API", "資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }
    void Form1::clearCacheToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            auto result = MessageBox::Show("確定要清除所有瀏覽資料嗎？", "確認",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question);
            if (result == System::Windows::Forms::DialogResult::Yes)
            {
                // 清除所有瀏覽資料
                auto kinds = CoreWebView2BrowsingDataKinds::AllDomStorage |
                    CoreWebView2BrowsingDataKinds::AllProfile |
                    CoreWebView2BrowsingDataKinds::BrowsingHistory |
                    CoreWebView2BrowsingDataKinds::Cookies |
                    CoreWebView2BrowsingDataKinds::DiskCache;

                this->webView->CoreWebView2->Profile->ClearBrowsingDataAsync(kinds);
                MessageBox::Show("瀏覽資料清除完成", "資訊",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }
    // 輔助方法
    void Form1::SetZoomLevel(double zoomLevel)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->ZoomFactor = zoomLevel;
            UpdateZoomMenuItems(zoomLevel);
        }
    }

    void Form1::SetBackgroundColor(System::Drawing::Color color)
    {
        this->webView->DefaultBackgroundColor = color;
    }

    void Form1::UpdateZoomMenuItems(double currentZoom)
    {
        // 更新縮放選單項的選中狀態
        this->zoom50ToolStripMenuItem->Checked = (Math::Abs(currentZoom - 0.5) < 0.01);
        this->zoom75ToolStripMenuItem->Checked = (Math::Abs(currentZoom - 0.75) < 0.01);
        this->zoom100ToolStripMenuItem->Checked = (Math::Abs(currentZoom - 1.0) < 0.01);
        this->zoom125ToolStripMenuItem->Checked = (Math::Abs(currentZoom - 1.25) < 0.01);
        this->zoom150ToolStripMenuItem->Checked = (Math::Abs(currentZoom - 1.5) < 0.01);
    }

    // 在現有的 Form1.cpp 中加入這些方法

    String^ Form1::ShowInputDialog(String^ prompt, String^ title, String^ defaultValue)
    {
        InputDialog^ dialog = gcnew InputDialog(prompt, title, defaultValue);
        if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            return dialog->InputText;
        }
        return nullptr;
    }

    void Form1::injectScriptToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ script = ShowInputDialog(
                "請輸入要注入的 JavaScript 代碼:",
                "注入腳本",
                "alert('Hello from injected script!');");

            if (!String::IsNullOrEmpty(script))
            {
                this->webView->CoreWebView2->ExecuteScriptAsync(script);
            }
        }
    }

    void Form1::executeJavaScriptToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ script = ShowInputDialog(
                "請輸入要執行的 JavaScript:",
                "執行 JavaScript",
                "document.title");

            if (!String::IsNullOrEmpty(script))
            {
                // 執行腳本並處理結果
                auto task = this->webView->CoreWebView2->ExecuteScriptAsync(script);
                task->ContinueWith(gcnew System::Action<Task<String^>^>(this, &Form1::OnScriptExecuted));
            }
        }
    }

    void Form1::userAgentToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ currentUA = this->webView->CoreWebView2->Settings->UserAgent;
            if (String::IsNullOrEmpty(currentUA))
            {
                currentUA = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36";
            }

            String^ newUA = ShowInputDialog(
                "請輸入新的 User Agent:",
                "設定 User Agent",
                currentUA);

            if (!String::IsNullOrEmpty(newUA))
            {
                this->webView->CoreWebView2->Settings->UserAgent = newUA;
                MessageBox::Show("User Agent 已更新，重新載入頁面後生效", "資訊",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::addHostObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ objectName = ShowInputDialog(
                "請輸入要加入的主機物件名稱:",
                "加入主機物件",
                "hostObject");

            if (!String::IsNullOrEmpty(objectName))
            {
                MessageBox::Show("Host Object 功能需要創建自訂類別來實現\n物件名稱: " + objectName,
                    "資訊", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }
    void Form1::OnScriptExecuted(Task<String^>^ task)
    {
        if (task->IsCompleted && !task->IsFaulted)
        {
            String^ result = task->Result;
            if (!String::IsNullOrEmpty(result) && result != "null")
            {
                // 在UI線程中顯示結果
                this->Invoke(gcnew Action<String^>(this, &Form1::ShowScriptResult), result);
            }
        }
    }

    void Form1::ShowScriptResult(String^ result)
    {
        MessageBox::Show("腳本執行結果:\n" + result, "JavaScript 結果",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }



}