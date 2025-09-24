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
        this->newWindowToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::newWindowToolStripMenuItem_Click);
        this->printToPDFPortraitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFPortraitToolStripMenuItem_Click);
        this->printToPDFLandscapeToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFLandscapeToolStripMenuItem_Click);
        this->getDocumentTitleToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::getDocumentTitleToolStripMenuItem_Click);
        this->getUserDataFolderToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::getUserDataFolderToolStripMenuItem_Click);
        this->exitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::exitToolStripMenuItem_Click);

        // Process 選單事件
        this->browserProcessInfoToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::browserProcessInfoToolStripMenuItem_Click);
        this->crashBrowserProcessToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::crashBrowserProcessToolStripMenuItem_Click);
        this->crashRenderProcessToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::crashRenderProcessToolStripMenuItem_Click);

        // Window 選單事件
        this->closeWebViewToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::closeWebViewToolStripMenuItem_Click);
        this->createNewWebViewToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::createNewWebViewToolStripMenuItem_Click);
        this->createNewWindowToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::createNewWindowToolStripMenuItem_Click);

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
        this->postWebMessageJSONToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::postWebMessageJSONToolStripMenuItem_Click);
        this->postWebMessageStringToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::postWebMessageStringToolStripMenuItem_Click);
        this->subscribeToDevToolsProtocolToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::subscribeToDevToolsProtocolToolStripMenuItem_Click);
        this->callDevToolsProtocolToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::callDevToolsProtocolToolStripMenuItem_Click);

        // Settings 選單事件
        this->userAgentToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::userAgentToolStripMenuItem_Click);
        this->cookieManagerToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::cookieManagerToolStripMenuItem_Click);
        this->clearCacheToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clearCacheToolStripMenuItem_Click);
        this->domContentLoadedToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::domContentLoadedToolStripMenuItem_Click);
        this->webMessagesToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webMessagesToolStripMenuItem_Click);
        this->addHostObjectToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::addHostObjectToolStripMenuItem_Click);
        this->webResourceRequestToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webResourceRequestToolStripMenuItem_Click);
        this->customSchemeRegistrationToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::customSchemeRegistrationToolStripMenuItem_Click);

        // Scenario 選單事件
        this->webViewEventMonitorToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webViewEventMonitorToolStripMenuItem_Click);
        this->authenticationToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::authenticationToolStripMenuItem_Click);
        this->cookieManagementToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::cookieManagementToolStripMenuItem_Click);
        this->downloadManagementToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::downloadManagementToolStripMenuItem_Click);

        // Audio 選單事件
        this->toggleMuteStateToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::toggleMuteStateToolStripMenuItem_Click);
        this->audioStateToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::audioStateToolStripMenuItem_Click);

        // Help 選單事件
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

        // File 選單
        this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->newWindowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFPortraitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFLandscapeToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->getDocumentTitleToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->getUserDataFolderToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Process 選單
        this->processToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->browserProcessInfoToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->crashBrowserProcessToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->crashRenderProcessToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Window 選單
        this->windowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->closeWebViewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->createNewWebViewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->createNewWindowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Settings 選單
        this->settingsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->userAgentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->cookieManagerToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clearCacheToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->domContentLoadedToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->webMessagesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->addHostObjectToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->webResourceRequestToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->customSchemeRegistrationToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // View 選單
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

        // Script 選單
        this->scriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->injectScriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->executeJavaScriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->postWebMessageJSONToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->postWebMessageStringToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->subscribeToDevToolsProtocolToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->callDevToolsProtocolToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Scenario 選單
        this->scenarioToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->webViewEventMonitorToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->authenticationToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->cookieManagementToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->downloadManagementToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Audio 選單
        this->audioToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->toggleMuteStateToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->audioStateToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Help 選單
        this->helpToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->aboutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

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
        this->toolStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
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
        this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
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
        this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->fileToolStripMenuItem, this->processToolStripMenuItem, this->windowToolStripMenuItem,
                this->settingsToolStripMenuItem, this->viewToolStripMenuItem, this->scriptToolStripMenuItem,
                this->scenarioToolStripMenuItem, this->audioToolStripMenuItem, this->helpToolStripMenuItem
        });
        this->menuStrip1->Location = System::Drawing::Point(0, 0);
        this->menuStrip1->Name = L"menuStrip1";
        this->menuStrip1->Size = System::Drawing::Size(1000, 24);
        this->menuStrip1->TabIndex = 2;

        // File 選單設定
        this->printToPDFToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->printToPDFPortraitToolStripMenuItem, this->printToPDFLandscapeToolStripMenuItem
        });
        this->printToPDFToolStripMenuItem->Name = L"printToPDFToolStripMenuItem";
        this->printToPDFToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->printToPDFToolStripMenuItem->Text = L"Print to PDF";

        this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->printToPDFToolStripMenuItem, this->getDocumentTitleToolStripMenuItem,
                this->getUserDataFolderToolStripMenuItem, gcnew System::Windows::Forms::ToolStripSeparator(), this->exitToolStripMenuItem
        });
        this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
        this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
        this->fileToolStripMenuItem->Text = L"File";

        this->printToPDFPortraitToolStripMenuItem->Name = L"printToPDFPortraitToolStripMenuItem";
        this->printToPDFPortraitToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->printToPDFPortraitToolStripMenuItem->Text = L"Portrait";

        this->printToPDFLandscapeToolStripMenuItem->Name = L"printToPDFLandscapeToolStripMenuItem";
        this->printToPDFLandscapeToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->printToPDFLandscapeToolStripMenuItem->Text = L"Landscape";

        this->getDocumentTitleToolStripMenuItem->Name = L"getDocumentTitleToolStripMenuItem";
        this->getDocumentTitleToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->getDocumentTitleToolStripMenuItem->Text = L"Get Document Title";

        this->getUserDataFolderToolStripMenuItem->Name = L"getUserDataFolderToolStripMenuItem";
        this->getUserDataFolderToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->getUserDataFolderToolStripMenuItem->Text = L"Get User Data Folder";

        this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
        this->exitToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->exitToolStripMenuItem->Text = L"Exit";

        // Process 選單設定
        this->processToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->browserProcessInfoToolStripMenuItem, this->crashBrowserProcessToolStripMenuItem, this->crashRenderProcessToolStripMenuItem
        });
        this->processToolStripMenuItem->Name = L"processToolStripMenuItem";
        this->processToolStripMenuItem->Size = System::Drawing::Size(59, 20);
        this->processToolStripMenuItem->Text = L"Process";

        this->browserProcessInfoToolStripMenuItem->Name = L"browserProcessInfoToolStripMenuItem";
        this->browserProcessInfoToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->browserProcessInfoToolStripMenuItem->Text = L"Browser Process Info";

        this->crashBrowserProcessToolStripMenuItem->Name = L"crashBrowserProcessToolStripMenuItem";
        this->crashBrowserProcessToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->crashBrowserProcessToolStripMenuItem->Text = L"Crash Browser Process";

        this->crashRenderProcessToolStripMenuItem->Name = L"crashRenderProcessToolStripMenuItem";
        this->crashRenderProcessToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->crashRenderProcessToolStripMenuItem->Text = L"Crash Render Process";

        // Window 選單設定
        this->windowToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->closeWebViewToolStripMenuItem, this->createNewWebViewToolStripMenuItem, this->createNewWindowToolStripMenuItem
        });
        this->windowToolStripMenuItem->Name = L"windowToolStripMenuItem";
        this->windowToolStripMenuItem->Size = System::Drawing::Size(63, 20);
        this->windowToolStripMenuItem->Text = L"Window";

        this->closeWebViewToolStripMenuItem->Name = L"closeWebViewToolStripMenuItem";
        this->closeWebViewToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->closeWebViewToolStripMenuItem->Text = L"Close WebView";

        this->createNewWebViewToolStripMenuItem->Name = L"createNewWebViewToolStripMenuItem";
        this->createNewWebViewToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->createNewWebViewToolStripMenuItem->Text = L"Create New WebView";

        this->createNewWindowToolStripMenuItem->Name = L"createNewWindowToolStripMenuItem";
        this->createNewWindowToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->createNewWindowToolStripMenuItem->Text = L"Create New Window";

        // Settings 選單設定
        this->settingsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->userAgentToolStripMenuItem, this->cookieManagerToolStripMenuItem, this->clearCacheToolStripMenuItem,
                this->domContentLoadedToolStripMenuItem, this->webMessagesToolStripMenuItem, this->addHostObjectToolStripMenuItem,
                this->webResourceRequestToolStripMenuItem, this->customSchemeRegistrationToolStripMenuItem
        });
        this->settingsToolStripMenuItem->Name = L"settingsToolStripMenuItem";
        this->settingsToolStripMenuItem->Size = System::Drawing::Size(61, 20);
        this->settingsToolStripMenuItem->Text = L"Settings";

        this->userAgentToolStripMenuItem->Name = L"userAgentToolStripMenuItem";
        this->userAgentToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->userAgentToolStripMenuItem->Text = L"User Agent";

        this->cookieManagerToolStripMenuItem->Name = L"cookieManagerToolStripMenuItem";
        this->cookieManagerToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->cookieManagerToolStripMenuItem->Text = L"Cookie Manager";

        this->clearCacheToolStripMenuItem->Name = L"clearCacheToolStripMenuItem";
        this->clearCacheToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->clearCacheToolStripMenuItem->Text = L"Clear Cache";

        this->domContentLoadedToolStripMenuItem->Name = L"domContentLoadedToolStripMenuItem";
        this->domContentLoadedToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->domContentLoadedToolStripMenuItem->Text = L"DOM Content Loaded";

        this->webMessagesToolStripMenuItem->Name = L"webMessagesToolStripMenuItem";
        this->webMessagesToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->webMessagesToolStripMenuItem->Text = L"Web Messages";

        this->addHostObjectToolStripMenuItem->Name = L"addHostObjectToolStripMenuItem";
        this->addHostObjectToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->addHostObjectToolStripMenuItem->Text = L"Add Host Object";

        this->webResourceRequestToolStripMenuItem->Name = L"webResourceRequestToolStripMenuItem";
        this->webResourceRequestToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->webResourceRequestToolStripMenuItem->Text = L"Web Resource Request";

        this->customSchemeRegistrationToolStripMenuItem->Name = L"customSchemeRegistrationToolStripMenuItem";
        this->customSchemeRegistrationToolStripMenuItem->Size = System::Drawing::Size(220, 22);
        this->customSchemeRegistrationToolStripMenuItem->Text = L"Custom Scheme Registration";

        // View 選單設定
        this->zoomToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->zoomInToolStripMenuItem, this->zoomOutToolStripMenuItem, this->zoomResetToolStripMenuItem,
                gcnew System::Windows::Forms::ToolStripSeparator(),
                this->zoom50ToolStripMenuItem, this->zoom75ToolStripMenuItem,
                this->zoom100ToolStripMenuItem, this->zoom125ToolStripMenuItem, this->zoom150ToolStripMenuItem
        });
        this->zoomToolStripMenuItem->Name = L"zoomToolStripMenuItem";
        this->zoomToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomToolStripMenuItem->Text = L"Zoom";

        this->backgroundColorToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->whiteBackgroundToolStripMenuItem, this->blackBackgroundToolStripMenuItem,
                this->blueBackgroundToolStripMenuItem, this->transparentBackgroundToolStripMenuItem
        });
        this->backgroundColorToolStripMenuItem->Name = L"backgroundColorToolStripMenuItem";
        this->backgroundColorToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->backgroundColorToolStripMenuItem->Text = L"Background Color";

        this->viewToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->zoomToolStripMenuItem, this->backgroundColorToolStripMenuItem,
                gcnew System::Windows::Forms::ToolStripSeparator(),
                this->devToolsToolStripMenuItem, this->viewSourceToolStripMenuItem
        });
        this->viewToolStripMenuItem->Name = L"viewToolStripMenuItem";
        this->viewToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->viewToolStripMenuItem->Text = L"View";

        // Zoom 子選單項目
        this->zoomInToolStripMenuItem->Name = L"zoomInToolStripMenuItem";
        this->zoomInToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::Oemplus);
        this->zoomInToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomInToolStripMenuItem->Text = L"Zoom In";

        this->zoomOutToolStripMenuItem->Name = L"zoomOutToolStripMenuItem";
        this->zoomOutToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::OemMinus);
        this->zoomOutToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomOutToolStripMenuItem->Text = L"Zoom Out";

        this->zoomResetToolStripMenuItem->Name = L"zoomResetToolStripMenuItem";
        this->zoomResetToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::D0);
        this->zoomResetToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomResetToolStripMenuItem->Text = L"Reset Zoom";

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

        // Background Color 子選單項目
        this->whiteBackgroundToolStripMenuItem->Checked = true;
        this->whiteBackgroundToolStripMenuItem->Name = L"whiteBackgroundToolStripMenuItem";
        this->whiteBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->whiteBackgroundToolStripMenuItem->Text = L"White";
        this->whiteBackgroundToolStripMenuItem->Tag = System::Drawing::Color::White;

        this->blackBackgroundToolStripMenuItem->Name = L"blackBackgroundToolStripMenuItem";
        this->blackBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->blackBackgroundToolStripMenuItem->Text = L"Black";
        this->blackBackgroundToolStripMenuItem->Tag = System::Drawing::Color::Black;

        this->blueBackgroundToolStripMenuItem->Name = L"blueBackgroundToolStripMenuItem";
        this->blueBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->blueBackgroundToolStripMenuItem->Text = L"Blue";
        this->blueBackgroundToolStripMenuItem->Tag = System::Drawing::Color::Blue;

        this->transparentBackgroundToolStripMenuItem->Name = L"transparentBackgroundToolStripMenuItem";
        this->transparentBackgroundToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->transparentBackgroundToolStripMenuItem->Text = L"Transparent";
        this->transparentBackgroundToolStripMenuItem->Tag = System::Drawing::Color::Transparent;

        this->devToolsToolStripMenuItem->Name = L"devToolsToolStripMenuItem";
        this->devToolsToolStripMenuItem->ShortcutKeys = System::Windows::Forms::Keys::F12;
        this->devToolsToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->devToolsToolStripMenuItem->Text = L"Dev Tools";

        this->viewSourceToolStripMenuItem->Name = L"viewSourceToolStripMenuItem";
        this->viewSourceToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::U);
        this->viewSourceToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->viewSourceToolStripMenuItem->Text = L"View Source";

        // Script 選單設定
        this->scriptToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->injectScriptToolStripMenuItem, this->executeJavaScriptToolStripMenuItem,
                this->postWebMessageJSONToolStripMenuItem, this->postWebMessageStringToolStripMenuItem,
                this->subscribeToDevToolsProtocolToolStripMenuItem, this->callDevToolsProtocolToolStripMenuItem
        });
        this->scriptToolStripMenuItem->Name = L"scriptToolStripMenuItem";
        this->scriptToolStripMenuItem->Size = System::Drawing::Size(49, 20);
        this->scriptToolStripMenuItem->Text = L"Script";

        this->injectScriptToolStripMenuItem->Name = L"injectScriptToolStripMenuItem";
        this->injectScriptToolStripMenuItem->Size = System::Drawing::Size(250, 22);
        this->injectScriptToolStripMenuItem->Text = L"Inject Script";

        this->executeJavaScriptToolStripMenuItem->Name = L"executeJavaScriptToolStripMenuItem";
        this->executeJavaScriptToolStripMenuItem->Size = System::Drawing::Size(250, 22);
        this->executeJavaScriptToolStripMenuItem->Text = L"Execute JavaScript";

        this->postWebMessageJSONToolStripMenuItem->Name = L"postWebMessageJSONToolStripMenuItem";
        this->postWebMessageJSONToolStripMenuItem->Size = System::Drawing::Size(250, 22);
        this->postWebMessageJSONToolStripMenuItem->Text = L"Post Web Message JSON";

        this->postWebMessageStringToolStripMenuItem->Name = L"postWebMessageStringToolStripMenuItem";
        this->postWebMessageStringToolStripMenuItem->Size = System::Drawing::Size(250, 22);
        this->postWebMessageStringToolStripMenuItem->Text = L"Post Web Message String";

        this->subscribeToDevToolsProtocolToolStripMenuItem->Name = L"subscribeToDevToolsProtocolToolStripMenuItem";
        this->subscribeToDevToolsProtocolToolStripMenuItem->Size = System::Drawing::Size(250, 22);
        this->subscribeToDevToolsProtocolToolStripMenuItem->Text = L"Subscribe to DevTools Protocol";

        this->callDevToolsProtocolToolStripMenuItem->Name = L"callDevToolsProtocolToolStripMenuItem";
        this->callDevToolsProtocolToolStripMenuItem->Size = System::Drawing::Size(250, 22);
        this->callDevToolsProtocolToolStripMenuItem->Text = L"Call DevTools Protocol";

        // Scenario 選單設定
        this->scenarioToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->webViewEventMonitorToolStripMenuItem, this->authenticationToolStripMenuItem,
                this->cookieManagementToolStripMenuItem, this->downloadManagementToolStripMenuItem
        });
        this->scenarioToolStripMenuItem->Name = L"scenarioToolStripMenuItem";
        this->scenarioToolStripMenuItem->Size = System::Drawing::Size(64, 20);
        this->scenarioToolStripMenuItem->Text = L"Scenario";

        this->webViewEventMonitorToolStripMenuItem->Name = L"webViewEventMonitorToolStripMenuItem";
        this->webViewEventMonitorToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->webViewEventMonitorToolStripMenuItem->Text = L"WebView Event Monitor";

        this->authenticationToolStripMenuItem->Name = L"authenticationToolStripMenuItem";
        this->authenticationToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->authenticationToolStripMenuItem->Text = L"Authentication";

        this->cookieManagementToolStripMenuItem->Name = L"cookieManagementToolStripMenuItem";
        this->cookieManagementToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->cookieManagementToolStripMenuItem->Text = L"Cookie Management";

        this->downloadManagementToolStripMenuItem->Name = L"downloadManagementToolStripMenuItem";
        this->downloadManagementToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->downloadManagementToolStripMenuItem->Text = L"Download Management";

        // Audio 選單設定
        this->audioToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->toggleMuteStateToolStripMenuItem, this->audioStateToolStripMenuItem
        });
        this->audioToolStripMenuItem->Name = L"audioToolStripMenuItem";
        this->audioToolStripMenuItem->Size = System::Drawing::Size(51, 20);
        this->audioToolStripMenuItem->Text = L"Audio";

        this->toggleMuteStateToolStripMenuItem->Name = L"toggleMuteStateToolStripMenuItem";
        this->toggleMuteStateToolStripMenuItem->Size = System::Drawing::Size(170, 22);
        this->toggleMuteStateToolStripMenuItem->Text = L"Toggle Mute State";

        this->audioStateToolStripMenuItem->Name = L"audioStateToolStripMenuItem";
        this->audioStateToolStripMenuItem->Size = System::Drawing::Size(170, 22);
        this->audioStateToolStripMenuItem->Text = L"Audio State";

        // Help 選單設定
        this->helpToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->aboutToolStripMenuItem
        });
        this->helpToolStripMenuItem->Name = L"helpToolStripMenuItem";
        this->helpToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->helpToolStripMenuItem->Text = L"Help";

        this->aboutToolStripMenuItem->Name = L"aboutToolStripMenuItem";
        this->aboutToolStripMenuItem->Size = System::Drawing::Size(107, 22);
        this->aboutToolStripMenuItem->Text = L"About";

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
        this->Text = L"WebView2 Browser";

        this->ResumeLayout(false);
        this->PerformLayout();
    }

    void Form1::InitializeAsync()
    {
        if (this->webView != nullptr)
        {
            try
            {
                this->webView->EnsureCoreWebView2Async();
            }
            catch (System::Exception^ ex)
            {
                MessageBox::Show("WebView2 初始化失敗: " + ex->Message, "錯誤",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    void Form1::OnWebViewInitialized(System::Threading::Tasks::Task^ task)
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

    void Form1::WebView_CoreWebView2InitializationCompleted(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2InitializationCompletedEventArgs^ e)
    {
        if (e->IsSuccess)
        {
            this->webView->CoreWebView2->DocumentTitleChanged += gcnew EventHandler<System::Object^>(this, &Form1::WebView_DocumentTitleChanged);
            this->webView->CoreWebView2->WindowCloseRequested += gcnew EventHandler<System::Object^>(this, &Form1::WebView_WindowCloseRequested);
            this->webView->CoreWebView2->NewWindowRequested += gcnew EventHandler<Microsoft::Web::WebView2::Core::CoreWebView2NewWindowRequestedEventArgs^>(this, &Form1::WebView_NewWindowRequested);

            this->webView->CoreWebView2->Navigate("https://www.google.com");
            this->statusLabel->Text = "WebView2 初始化完成";
        }
        else
        {
            MessageBox::Show("WebView2 初始化失敗: " + e->InitializationException->Message,
                "錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void Form1::WebView_NavigationStarting(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2NavigationStartingEventArgs^ e)
    {
        this->statusLabel->Text = "正在載入...";
        this->progressBar->Value = 0;
        this->progressBar->Visible = true;
        UpdateNavButtons();
    }

    void Form1::WebView_NavigationCompleted(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2NavigationCompletedEventArgs^ e)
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

    void Form1::WebView_SourceChanged(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2SourceChangedEventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->txtAddress->Text = this->webView->Source->AbsoluteUri;
        }
    }

    void Form1::WebView_DocumentTitleChanged(System::Object^ sender, System::Object^ e)
    {
        if (this->webView->CoreWebView2 != nullptr &&
            !System::String::IsNullOrEmpty(this->webView->CoreWebView2->DocumentTitle))
        {
            this->Text = this->webView->CoreWebView2->DocumentTitle + " - WebView2 Browser";
        }
    }

    void Form1::WebView_WindowCloseRequested(System::Object^ sender, System::Object^ e)
    {
        this->Close();
    }

    void Form1::WebView_NewWindowRequested(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2NewWindowRequestedEventArgs^ e)
    {
        Form1^ newForm = gcnew Form1();
        newForm->Show();
        e->NewWindow = newForm->webView->CoreWebView2;
    }

    // 導航按鈕事件實現
    void Form1::btnBack_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr && this->webView->CoreWebView2->CanGoBack)
        {
            this->webView->CoreWebView2->GoBack();
        }
    }

    void Form1::btnForward_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr && this->webView->CoreWebView2->CanGoForward)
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
        if (this->webView->CoreWebView2 != nullptr && !System::String::IsNullOrEmpty(this->txtAddress->Text))
        {
            System::String^ url = this->txtAddress->Text->Trim();
            if (!url->StartsWith("http://") && !url->StartsWith("https://"))
            {
                url = "https://" + url;
            }
            this->webView->CoreWebView2->Navigate(url);
        }
    }

    void Form1::txtAddress_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
    {
        if (e->KeyCode == System::Windows::Forms::Keys::Enter)
        {
            this->btnGo_Click(nullptr, nullptr);
        }
    }

    // 輔助方法實現
    System::String^ Form1::ShowInputDialog(System::String^ prompt, System::String^ title, System::String^ defaultValue)
    {
        InputDialog^ dialog = gcnew InputDialog(prompt, title, defaultValue);
        if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            return dialog->InputText;
        }
        return nullptr;
    }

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
        this->zoom50ToolStripMenuItem->Checked = (System::Math::Abs(currentZoom - 0.5) < 0.01);
        this->zoom75ToolStripMenuItem->Checked = (System::Math::Abs(currentZoom - 0.75) < 0.01);
        this->zoom100ToolStripMenuItem->Checked = (System::Math::Abs(currentZoom - 1.0) < 0.01);
        this->zoom125ToolStripMenuItem->Checked = (System::Math::Abs(currentZoom - 1.25) < 0.01);
        this->zoom150ToolStripMenuItem->Checked = (System::Math::Abs(currentZoom - 1.5) < 0.01);
    }

    void Form1::OnScriptExecuted(System::Threading::Tasks::Task<System::String^>^ task)
    {
        if (task->IsCompleted && !task->IsFaulted)
        {
            System::String^ result = task->Result;
            if (!System::String::IsNullOrEmpty(result) && result != "null")
            {
                this->Invoke(gcnew System::Action<System::String^>(this, &Form1::ShowScriptResult), result);
            }
        }
    }

    void Form1::ShowScriptResult(System::String^ result)
    {
        MessageBox::Show("腳本執行結果:\n" + result, "JavaScript 結果",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    // File 選單事件實現
    void Form1::newWindowToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        Form1^ newForm = gcnew Form1();
        newForm->Show();
    }

    void Form1::printToPDFPortraitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
            saveDialog->Filter = "PDF Files (*.pdf)|*.pdf";
            saveDialog->DefaultExt = "pdf";
            saveDialog->AddExtension = true;

            if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                auto printSettings = this->webView->CoreWebView2->Environment->CreatePrintSettings();
                printSettings->Orientation = CoreWebView2PrintOrientation::Portrait;

                auto task = this->webView->CoreWebView2->PrintToPdfAsync(saveDialog->FileName, printSettings);
                task->ContinueWith(gcnew System::Action<System::Threading::Tasks::Task<bool>^>([this](System::Threading::Tasks::Task<bool>^ printTask) {
                    if (printTask->Result)
                    {
                        this->Invoke(gcnew System::Action([this]() {
                            MessageBox::Show("PDF 列印完成", "資訊", MessageBoxButtons::OK, MessageBoxIcon::Information);
                            }));
                    }
                    else
                    {
                        this->Invoke(gcnew System::Action([this]() {
                            MessageBox::Show("PDF 列印失敗", "錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
                            }));
                    }
                    }));
            }
        }
    }

    void Form1::printToPDFLandscapeToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
            saveDialog->Filter = "PDF Files (*.pdf)|*.pdf";
            saveDialog->DefaultExt = "pdf";
            saveDialog->AddExtension = true;

            if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                auto printSettings = this->webView->CoreWebView2->Environment->CreatePrintSettings();
                printSettings->Orientation = CoreWebView2PrintOrientation::Landscape;

                auto task = this->webView->CoreWebView2->PrintToPdfAsync(saveDialog->FileName, printSettings);
                task->ContinueWith(gcnew System::Action<System::Threading::Tasks::Task<bool>^>([this](System::Threading::Tasks::Task<bool>^ printTask) {
                    if (printTask->Result)
                    {
                        this->Invoke(gcnew System::Action([this]() {
                            MessageBox::Show("PDF 列印完成", "資訊", MessageBoxButtons::OK, MessageBoxIcon::Information);
                            }));
                    }
                    else
                    {
                        this->Invoke(gcnew System::Action([this]() {
                            MessageBox::Show("PDF 列印失敗", "錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
                            }));
                    }
                    }));
            }
        }
    }

    void Form1::getDocumentTitleToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ title = this->webView->CoreWebView2->DocumentTitle;
            if (System::String::IsNullOrEmpty(title))
            {
                title = "無標題";
            }
            MessageBox::Show("文件標題: " + title, "文件標題",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::getUserDataFolderToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ userDataFolder = this->webView->CoreWebView2->Profile->DefaultDownloadFolderPath;
            if (System::String::IsNullOrEmpty(userDataFolder))
            {
                userDataFolder = "無法取得使用者資料夾路徑";
            }
            MessageBox::Show("使用者資料夾: " + userDataFolder, "使用者資料夾",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        Application::Exit();
    }

    // Process 選單事件實現
    void Form1::browserProcessInfoToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ info = "瀏覽器進程資訊:\n";
            info += "Process ID: " + this->webView->CoreWebView2->BrowserProcessId.ToString() + "\n";
            info += "Version: " + this->webView->CoreWebView2->Environment->BrowserVersionString + "\n";
            info += "User Data Folder: " + this->webView->CoreWebView2->Environment->UserDataFolder;

            MessageBox::Show(info, "瀏覽器進程資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::crashBrowserProcessToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            auto result = MessageBox::Show("這將導致瀏覽器進程崩潰，確定要繼續嗎？", "警告",
                MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
            if (result == System::Windows::Forms::DialogResult::Yes)
            {
                // 注意：這是用於測試的功能，實際應用中不應該使用
                this->webView->CoreWebView2->Navigate("edge://crash/");
            }
        }
    }

    void Form1::crashRenderProcessToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            auto result = MessageBox::Show("這將導致渲染進程崩潰，確定要繼續嗎？", "警告",
                MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
            if (result == System::Windows::Forms::DialogResult::Yes)
            {
                // 注意：這是用於測試的功能，實際應用中不應該使用
                this->webView->CoreWebView2->Navigate("edge://kill/");
            }
        }
    }

    // Window 選單事件實現
    void Form1::closeWebViewToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView != nullptr && this->webView->CoreWebView2 != nullptr)
        {
            // 導航到空白頁面來模擬"關閉"
            this->webView->CoreWebView2->Navigate("about:blank");
            this->statusLabel->Text = "WebView 已清空";
        }
    }

    void Form1::createNewWebViewToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView != nullptr)
        {
            if (this->webView->CoreWebView2 != nullptr)
            {
                // 導航到 Google 首頁
                this->webView->CoreWebView2->Navigate("https://www.google.com");
                this->statusLabel->Text = "已載入新頁面";
            }
            else
            {
                // 初始化 WebView
                InitializeAsync();
                this->statusLabel->Text = "正在初始化 WebView...";
            }
        }
    }

    void Form1::createNewWindowToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        Form1^ newForm = gcnew Form1();
        newForm->Show();
    }

    // View 選單事件實現
    void Form1::zoomInToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            double currentZoom = this->webView->ZoomFactor;
            SetZoomLevel(System::Math::Min(currentZoom * 1.25, 3.0));
        }
    }

    void Form1::zoomOutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            double currentZoom = this->webView->ZoomFactor;
            SetZoomLevel(System::Math::Max(currentZoom * 0.8, 0.25));
        }
    }

    void Form1::zoomResetToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        SetZoomLevel(1.0);
    }

    void Form1::zoomLevelToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        System::Windows::Forms::ToolStripMenuItem^ menuItem = safe_cast<System::Windows::Forms::ToolStripMenuItem^>(sender);
        if (menuItem->Tag != nullptr)
        {
            double zoomLevel = System::Convert::ToDouble(menuItem->Tag);
            SetZoomLevel(zoomLevel);
        }
    }

    void Form1::backgroundColorToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        System::Windows::Forms::ToolStripMenuItem^ menuItem = safe_cast<System::Windows::Forms::ToolStripMenuItem^>(sender);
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

    void Form1::devToolsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->OpenDevToolsWindow();
        }
    }

    void Form1::viewSourceToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ currentUrl = this->webView->Source->AbsoluteUri;
            System::String^ viewSourceUrl = "view-source:" + currentUrl;
            this->webView->CoreWebView2->Navigate(viewSourceUrl);
        }
    }

    // Script 選單事件實現
    void Form1::injectScriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ script = ShowInputDialog(
                "請輸入要注入的 JavaScript 代碼:",
                "注入腳本",
                "alert('Hello from injected script!');");

            if (!System::String::IsNullOrEmpty(script))
            {
                this->webView->CoreWebView2->ExecuteScriptAsync(script);
            }
        }
    }

    void Form1::executeJavaScriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ script = ShowInputDialog(
                "請輸入要執行的 JavaScript:",
                "執行 JavaScript",
                "document.title");

            if (!System::String::IsNullOrEmpty(script))
            {
                auto task = this->webView->CoreWebView2->ExecuteScriptAsync(script);
                task->ContinueWith(gcnew System::Action<System::Threading::Tasks::Task<System::String^>^>(this, &Form1::OnScriptExecuted));
            }
        }
    }

    void Form1::postWebMessageJSONToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ jsonMessage = ShowInputDialog(
                "請輸入要傳送的 JSON 訊息:",
                "傳送 Web 訊息 (JSON)",
                "{\"type\": \"greeting\", \"message\": \"Hello from host!\"}");

            if (!System::String::IsNullOrEmpty(jsonMessage))
            {
                try
                {
                    this->webView->CoreWebView2->PostWebMessageAsJson(jsonMessage);
                    MessageBox::Show("JSON 訊息已傳送", "資訊",
                        MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("傳送 JSON 訊息失敗: " + ex->Message, "錯誤",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

    void Form1::postWebMessageStringToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ stringMessage = ShowInputDialog(
                "請輸入要傳送的字串訊息:",
                "傳送 Web 訊息 (字串)",
                "Hello from host application!");

            if (!System::String::IsNullOrEmpty(stringMessage))
            {
                this->webView->CoreWebView2->PostWebMessageAsString(stringMessage);
                MessageBox::Show("字串訊息已傳送", "資訊",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::subscribeToDevToolsProtocolToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ eventName = ShowInputDialog(
                "請輸入要訂閱的 DevTools Protocol 事件名稱:",
                "訂閱 DevTools Protocol 事件",
                "Runtime.consoleAPICalled");

            if (!System::String::IsNullOrEmpty(eventName))
            {
                try
                {
                    auto task = this->webView->CoreWebView2->GetDevToolsProtocolEventReceiver(eventName);
                    MessageBox::Show("已訂閱事件: " + eventName, "資訊",
                        MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("訂閱事件失敗: " + ex->Message, "錯誤",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

    void Form1::callDevToolsProtocolToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ method = ShowInputDialog(
                "請輸入要呼叫的 DevTools Protocol 方法:",
                "呼叫 DevTools Protocol 方法",
                "Runtime.evaluate");

            if (!System::String::IsNullOrEmpty(method))
            {
                System::String^ parameters = ShowInputDialog(
                    "請輸入方法參數 (JSON 格式):",
                    "方法參數",
                    "{\"expression\": \"console.log('Hello from DevTools Protocol!')\"}");

                if (!System::String::IsNullOrEmpty(parameters))
                {
                    try
                    {
                        auto task = this->webView->CoreWebView2->CallDevToolsProtocolMethodAsync(method, parameters);
                        // 使用傳統的委派方法
                        task->ContinueWith(gcnew System::Action<System::Threading::Tasks::Task<System::String^>^>(
                            this, &Form1::OnDevToolsProtocolMethodCompleted));
                    }
                    catch (System::Exception^ ex)
                    {
                        MessageBox::Show("呼叫 DevTools Protocol 方法失敗: " + ex->Message, "錯誤",
                            MessageBoxButtons::OK, MessageBoxIcon::Error);
                    }
                }
            }
        }
    }

    void Form1::OnDevToolsProtocolMethodCompleted(System::Threading::Tasks::Task<System::String^>^ task)
    {
        if (task->IsCompleted && !task->IsFaulted)
        {
            System::String^ result = task->Result;
            // 使用 Invoke 確保在 UI 線程中顯示結果
            this->Invoke(gcnew System::Action<System::String^>(this, &Form1::ShowDevToolsProtocolResult), result);
        }
        else if (task->IsFaulted)
        {
            System::String^ error = "DevTools Protocol 呼叫失敗";
            if (task->Exception != nullptr)
            {
                error += ": " + task->Exception->GetBaseException()->Message;
            }
            this->Invoke(gcnew System::Action<System::String^>(this, &Form1::ShowDevToolsProtocolResult), error);
        }
    }

    void Form1::ShowDevToolsProtocolResult(System::String^ result)
    {
        MessageBox::Show("DevTools Protocol 呼叫結果:\n" + result, "結果",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
    // Settings 選單事件實現
    void Form1::userAgentToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ currentUA = this->webView->CoreWebView2->Settings->UserAgent;
            if (System::String::IsNullOrEmpty(currentUA))
            {
                currentUA = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36";
            }

            System::String^ newUA = ShowInputDialog(
                "請輸入新的 User Agent:",
                "設定 User Agent",
                currentUA);

            if (!System::String::IsNullOrEmpty(newUA))
            {
                this->webView->CoreWebView2->Settings->UserAgent = newUA;
                MessageBox::Show("User Agent 已更新，重新載入頁面後生效", "資訊",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::cookieManagerToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            MessageBox::Show("Cookie 管理功能需要使用 CoreWebView2 的 CookieManager API\n" +
                "可以通過 webView->CoreWebView2->CookieManager 來管理 Cookie", "資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::clearCacheToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            auto result = MessageBox::Show("確定要清除所有瀏覽資料嗎？", "確認",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question);
            if (result == System::Windows::Forms::DialogResult::Yes)
            {
                try
                {
                    auto kinds = Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds::AllDomStorage |
                        Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds::AllProfile |
                        Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds::BrowsingHistory |
                        Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds::Cookies |
                        Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds::DiskCache;

                    auto task = this->webView->CoreWebView2->Profile->ClearBrowsingDataAsync(kinds);
                    // 使用傳統的委派方法
                    task->ContinueWith(gcnew System::Action<System::Threading::Tasks::Task^>(
                        this, &Form1::OnClearCacheCompleted));

                    this->statusLabel->Text = "正在清除瀏覽資料...";
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("清除瀏覽資料失敗: " + ex->Message, "錯誤",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

    void Form1::OnClearCacheCompleted(System::Threading::Tasks::Task^ task)
    {
        // 使用 Invoke 確保在 UI 線程中執行
        if (this->InvokeRequired)
        {
            this->Invoke(gcnew System::Action<System::Threading::Tasks::Task^>(this, &Form1::OnClearCacheCompleted), task);
            return;
        }

        if (task->IsCompleted && !task->IsFaulted) //task->IsCompletedSuccessfully
        {
            this->statusLabel->Text = "瀏覽資料清除完成";
            MessageBox::Show("瀏覽資料清除完成", "資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else if (task->IsFaulted)
        {
            this->statusLabel->Text = "瀏覽資料清除失敗";
            System::String^ errorMessage = "瀏覽資料清除失敗";
            if (task->Exception != nullptr)
            {
                errorMessage += ": " + task->Exception->GetBaseException()->Message;
            }
            MessageBox::Show(errorMessage, "錯誤",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
    void Form1::domContentLoadedToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // 添加 DOM 內容載入監聽器
            this->webView->CoreWebView2->DOMContentLoaded += gcnew EventHandler<Microsoft::Web::WebView2::Core::CoreWebView2DOMContentLoadedEventArgs^>(
                [this](System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2DOMContentLoadedEventArgs^ e) {
                    this->Invoke(gcnew System::Action([this]() {
                        this->statusLabel->Text = "DOM 內容已載入";
                        MessageBox::Show("DOM 內容載入事件已觸發", "DOM 內容載入",
                            MessageBoxButtons::OK, MessageBoxIcon::Information);
                        }));
                });

            MessageBox::Show("已添加 DOM 內容載入事件監聽器", "資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::webMessagesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // 添加 Web 訊息接收監聽器
            this->webView->CoreWebView2->WebMessageReceived += gcnew EventHandler<Microsoft::Web::WebView2::Core::CoreWebView2WebMessageReceivedEventArgs^>(
                [this](System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2WebMessageReceivedEventArgs^ e) {
                    this->Invoke(gcnew System::Action<System::String^>([this](System::String^ message) {
                        MessageBox::Show("收到 Web 訊息: " + message, "Web 訊息",
                            MessageBoxButtons::OK, MessageBoxIcon::Information);
                        }), e->TryGetWebMessageAsString());
                });

            MessageBox::Show("已添加 Web 訊息接收事件監聽器\n" +
                "網頁可以使用 window.chrome.webview.postMessage() 來傳送訊息", "資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::addHostObjectToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ objectName = ShowInputDialog(
                "請輸入要加入的主機物件名稱:",
                "加入主機物件",
                "hostObject");

            if (!System::String::IsNullOrEmpty(objectName))
            {
                MessageBox::Show("Host Object 功能需要創建自訂類別來實現\n" +
                    "物件名稱: " + objectName + "\n" +
                    "請參考 WebView2 文檔來實現 COM 介面", "資訊",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::webResourceRequestToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // 添加 Web 資源請求監聽器
            this->webView->CoreWebView2->WebResourceRequested += gcnew EventHandler<Microsoft::Web::WebView2::Core::CoreWebView2WebResourceRequestedEventArgs^>(
                [this](System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2WebResourceRequestedEventArgs^ e) {
                    this->Invoke(gcnew System::Action<System::String^>([this](System::String^ uri) {
                        this->statusLabel->Text = "正在載入資源: " + uri;
                        }), e->Request->Uri);
                });

            // 添加過濾器來捕獲所有資源請求
            this->webView->CoreWebView2->AddWebResourceRequestedFilter("*", Microsoft::Web::WebView2::Core::CoreWebView2WebResourceContext::All);

            MessageBox::Show("已添加 Web 資源請求事件監聽器", "資訊",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::customSchemeRegistrationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        MessageBox::Show("自訂協議註冊需要在 WebView2 環境建立前進行\n" +
            "請參考 CoreWebView2CustomSchemeRegistration 類別的文檔", "資訊",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    // Scenario 選單事件實現
    void Form1::webViewEventMonitorToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            MessageBox::Show("WebView 事件監控器功能\n" +
                "可以監控以下事件:\n" +
                "- NavigationStarting\n" +
                "- NavigationCompleted\n" +
                "- DocumentTitleChanged\n" +
                "- SourceChanged\n" +
                "- NewWindowRequested\n" +
                "- WindowCloseRequested\n" +
                "等等...", "WebView 事件監控",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::authenticationToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // 使用傳統的事件處理方法
            this->webView->CoreWebView2->BasicAuthenticationRequested +=
                gcnew EventHandler<Microsoft::Web::WebView2::Core::CoreWebView2BasicAuthenticationRequestedEventArgs^>(
                    this, &Form1::WebView_BasicAuthenticationRequested);

            MessageBox::Show("已添加基本認證事件處理器", "認證",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }
    void Form1::WebView_BasicAuthenticationRequested(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2BasicAuthenticationRequestedEventArgs^ e)
    {
        try
        {
            // 顯示認證資訊
            System::String^ message = System::String::Format(
                "網站 {0} 需要認證\n\n請輸入您的登入資訊：", e->Uri);

            MessageBox::Show(message, "需要認證", MessageBoxButtons::OK, MessageBoxIcon::Information);

            // 要求使用者輸入使用者名稱
            System::String^ username = ShowInputDialog("請輸入使用者名稱:", "基本認證 - " + e->Uri, "");

            if (!System::String::IsNullOrEmpty(username))
            {
                // 要求使用者輸入密碼
                System::String^ password = ShowInputDialog("請輸入密碼:", "基本認證 - " + username, "");

                if (!System::String::IsNullOrEmpty(password))
                {
                    // 提供認證資訊
                    e->Response->UserName = username;
                    e->Response->Password = password;
                    // e->Cancel 預設為 false，所以不需要明確設定

                    this->statusLabel->Text = "已提供基本認證資訊";
                }
                else
                {
                    // 使用者未提供密碼，取消認證
                    e->Cancel = true;
                    this->statusLabel->Text = "基本認證已取消（無密碼）";
                }
            }
            else
            {
                // 使用者未提供使用者名稱，取消認證
                e->Cancel = true;
                this->statusLabel->Text = "基本認證已取消（無使用者名稱）";
            }
        }
        catch (System::Exception^ ex)
        {
            // 發生任何錯誤都取消認證
            e->Cancel = true;
            this->statusLabel->Text = "基本認證處理失敗";
            MessageBox::Show("基本認證處理發生錯誤: " + ex->Message, "錯誤",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
    void Form1::cookieManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // 顯示 Cookie 管理功能
            auto cookieManager = this->webView->CoreWebView2->CookieManager;
            auto task = cookieManager->GetCookiesAsync("");

            task->ContinueWith(gcnew System::Action<System::Threading::Tasks::Task<System::Collections::Generic::IList<Microsoft::Web::WebView2::Core::CoreWebView2Cookie^>^>^>(
                [this](System::Threading::Tasks::Task<System::Collections::Generic::IList<Microsoft::Web::WebView2::Core::CoreWebView2Cookie^>^>^ cookieTask) {
                    if (cookieTask->IsCompleted && !cookieTask->IsFaulted)
                    {
                        auto cookies = cookieTask->Result;
                        System::String^ cookieInfo = "Cookie 數量: " + cookies->Count.ToString() + "\n\n";

                        for each (auto cookie in cookies)
                        {
                            cookieInfo += "名稱: " + cookie->Name + "\n";
                            cookieInfo += "值: " + cookie->Value + "\n";
                            cookieInfo += "網域: " + cookie->Domain + "\n";
                            cookieInfo += "路徑: " + cookie->Path + "\n";
                            cookieInfo += "─────────────────\n";
                        }

                        this->Invoke(gcnew System::Action<System::String^>([this](System::String^ info) {
                            MessageBox::Show(info, "Cookie 管理",
                                MessageBoxButtons::OK, MessageBoxIcon::Information);
                            }), cookieInfo);
                    }
                }));
        }
    }

    void Form1::downloadManagementToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            // 添加下載開始事件
            this->webView->CoreWebView2->DownloadStarting +=
                gcnew EventHandler<Microsoft::Web::WebView2::Core::CoreWebView2DownloadStartingEventArgs^>(
                    this, &Form1::WebView_DownloadStarting);

            MessageBox::Show("已添加下載管理事件處理器\n" +
                "功能包括:\n" +
                "• 下載確認對話框\n" +
                "• 下載狀態顯示\n" +
                "• 下載進度監控",
                "下載管理", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::WebView_DownloadStarting(System::Object^ sender, Microsoft::Web::WebView2::Core::CoreWebView2DownloadStartingEventArgs^ e)
    {
        if (this->InvokeRequired)
        {
            this->Invoke(gcnew System::Action<System::Object^, Microsoft::Web::WebView2::Core::CoreWebView2DownloadStartingEventArgs^>(
                this, &Form1::WebView_DownloadStarting), sender, e);
            return;
        }

        try
        {
            System::String^ fileName = System::IO::Path::GetFileName(e->ResultFilePath);
            if (System::String::IsNullOrEmpty(fileName))
            {
                fileName = "未知檔案";
            }

            // 從 DownloadOperation 取得檔案大小
            System::String^ fileSize = "未知大小";
            if (e->DownloadOperation->TotalBytesToReceive > 0)
            {
                long long totalBytes = e->DownloadOperation->TotalBytesToReceive;
                if (totalBytes > 1024 * 1024) // > 1MB
                {
                    fileSize = (totalBytes / 1024 / 1024).ToString() + " MB";
                }
                else if (totalBytes > 1024) // > 1KB
                {
                    fileSize = (totalBytes / 1024).ToString() + " KB";
                }
                else
                {
                    fileSize = totalBytes.ToString() + " bytes";
                }
            }

            System::String^ message = System::String::Format(
                "下載資訊:\n" +
                "檔案名稱: {0}\n" +
                "檔案大小: {1}\n" +
                "下載位置: {2}\n" +
                "來源 URL: {3}\n\n" +
                "是否允許下載？",
                fileName, fileSize, e->ResultFilePath, e->DownloadOperation->Uri);

            auto result = MessageBox::Show(message, "下載確認",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question);

            if (result == System::Windows::Forms::DialogResult::Yes)
            {
                // 允許下載並添加狀態監控
                this->statusLabel->Text = "開始下載: " + fileName;

                // 添加下載狀態變更事件監控
                e->DownloadOperation->StateChanged +=
                    gcnew EventHandler<System::Object^>(this, &Form1::Download_StateChanged);
            }
            else
            {
                // 取消下載
                e->Cancel = true;
                this->statusLabel->Text = "下載已取消: " + fileName;
            }
        }
        catch (System::Exception^ ex)
        {
            e->Cancel = true;
            MessageBox::Show("下載處理錯誤: " + ex->Message, "錯誤",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
    
    void Form1::Download_StateChanged(System::Object^ sender, System::Object^ e)
    {
        if (this->InvokeRequired)
        {
            this->Invoke(gcnew System::Action<System::Object^, System::Object^>(
                this, &Form1::Download_StateChanged), sender, e);
            return;
        }

        try
        {
            auto downloadOperation = safe_cast<Microsoft::Web::WebView2::Core::CoreWebView2DownloadOperation^>(sender);

            switch (downloadOperation->State)
            {
            case Microsoft::Web::WebView2::Core::CoreWebView2DownloadState::InProgress:
            {
                System::String^ progressText;
                if (downloadOperation->TotalBytesToReceive > 0)
                {
                    double progress = (double)downloadOperation->BytesReceived / downloadOperation->TotalBytesToReceive * 100;
                    long long receivedMB = downloadOperation->BytesReceived / 1024 / 1024;
                    long long totalMB = downloadOperation->TotalBytesToReceive / 1024 / 1024;

                    if (totalMB > 0)
                    {
                        progressText = System::String::Format("下載中: {0:F1}% ({1}/{2} MB)",
                            progress, receivedMB, totalMB);
                    }
                    else
                    {
                        long long receivedKB = downloadOperation->BytesReceived / 1024;
                        long long totalKB = downloadOperation->TotalBytesToReceive / 1024;
                        progressText = System::String::Format("下載中: {0:F1}% ({1}/{2} KB)",
                            progress, receivedKB, totalKB);
                    }
                }
                else
                {
                    long long receivedBytes = downloadOperation->BytesReceived;
                    if (receivedBytes > 1024 * 1024)
                    {
                        progressText = System::String::Format("下載中: {0} MB", receivedBytes / 1024 / 1024);
                    }
                    else if (receivedBytes > 1024)
                    {
                        progressText = System::String::Format("下載中: {0} KB", receivedBytes / 1024);
                    }
                    else
                    {
                        progressText = System::String::Format("下載中: {0} bytes", receivedBytes);
                    }
                }
                this->statusLabel->Text = progressText;
            }
            break;

            case Microsoft::Web::WebView2::Core::CoreWebView2DownloadState::Completed:
            {
                System::String^ fileName = System::IO::Path::GetFileName(downloadOperation->ResultFilePath);
                this->statusLabel->Text = "下載完成: " + fileName;
                MessageBox::Show("檔案下載完成!\n檔案位置: " + downloadOperation->ResultFilePath,
                    "下載管理", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            break;

            case Microsoft::Web::WebView2::Core::CoreWebView2DownloadState::Cancelled:
                this->statusLabel->Text = "下載已取消";
                break;

            case Microsoft::Web::WebView2::Core::CoreWebView2DownloadState::Interrupted:
            {
                System::String^ reason = "未知原因";
                switch (downloadOperation->InterruptReason)
                {
                case Microsoft::Web::WebView2::Core::CoreWebView2DownloadInterruptReason::FileFailed:
                    reason = "檔案錯誤";
                    break;
                case Microsoft::Web::WebView2::Core::CoreWebView2DownloadInterruptReason::FileAccessDenied:
                    reason = "檔案存取被拒絕";
                    break;
                case Microsoft::Web::WebView2::Core::CoreWebView2DownloadInterruptReason::FileNoSpace:
                    reason = "磁碟空間不足";
                    break;
                case Microsoft::Web::WebView2::Core::CoreWebView2DownloadInterruptReason::NetworkFailed:
                    reason = "網路錯誤";
                    break;
                case Microsoft::Web::WebView2::Core::CoreWebView2DownloadInterruptReason::NetworkTimeout:
                    reason = "網路逾時";
                    break;
                }

                this->statusLabel->Text = "下載中斷: " + reason;
                MessageBox::Show("下載過程中發生中斷: " + reason, "下載管理",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
            break;
            }
        }
        catch (System::Exception^ ex)
        {
            this->statusLabel->Text = "下載狀態處理失敗";
        }
    }

    // Audio 選單事件實現
    void Form1::toggleMuteStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            bool currentMute = this->webView->CoreWebView2->IsMuted;
            this->webView->CoreWebView2->IsMuted = !currentMute;

            System::String^ status = currentMute ? "已取消靜音" : "已靜音";
            MessageBox::Show("音訊狀態: " + status, "音訊控制",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::audioStateToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            bool isMuted = this->webView->CoreWebView2->IsMuted;
            bool isDocumentPlayingAudio = this->webView->CoreWebView2->IsDocumentPlayingAudio;

            System::String^ audioInfo = "音訊狀態資訊:\n";
            audioInfo += "靜音狀態: " + (isMuted ? "是" : "否") + "\n";
            audioInfo += "文件正在播放音訊: " + (isDocumentPlayingAudio ? "是" : "否");

            MessageBox::Show(audioInfo, "音訊狀態",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    // Help 選單事件實現
    void Form1::aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            System::String^ aboutInfo = "WebView2 C++/CLI 瀏覽器\n\n";
            aboutInfo += "WebView2 版本: " + this->webView->CoreWebView2->Environment->BrowserVersionString + "\n";
            aboutInfo += "使用者資料夾: " + this->webView->CoreWebView2->Environment->UserDataFolder + "\n";
            aboutInfo += "瀏覽器進程 ID: " + this->webView->CoreWebView2->BrowserProcessId.ToString() + "\n\n";
            aboutInfo += "功能包含:\n";
            aboutInfo += "• 完整的網頁瀏覽功能\n";
            aboutInfo += "• PDF 列印支援\n";
            aboutInfo += "• JavaScript 執行和注入\n";
            aboutInfo += "• 開發者工具整合\n";
            aboutInfo += "• Cookie 和快取管理\n";
            aboutInfo += "• 音訊控制\n";
            aboutInfo += "• 下載管理\n";
            aboutInfo += "• 事件監控\n";

            MessageBox::Show(aboutInfo, "關於 WebView2 瀏覽器",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show("WebView2 C++/CLI 瀏覽器\n\nWebView2 尚未初始化", "關於",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }
}