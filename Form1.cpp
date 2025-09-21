#include "Form1.h"

namespace WebView2CppCliBrowser {

    // InputDialog 實現
    InputDialog::InputDialog(String^ prompt, String^ title, String^ defaultValue)
    {
        InitializeComponents(prompt, title, defaultValue);
    }

    void InputDialog::InitializeComponents(String^ prompt, String^ title, String^ defaultValue)
    {
        this->Text = title;
        this->Size = System::Drawing::Size(400, 150);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        this->MaximizeBox = false;
        this->MinimizeBox = false;
        this->StartPosition = FormStartPosition::CenterParent;

        // 建立控制項
        promptLabel = gcnew Label();
        promptLabel->Text = prompt;
        promptLabel->Location = Point(12, 15);
        promptLabel->Size = System::Drawing::Size(360, 20);

        textBox = gcnew TextBox();
        textBox->Text = defaultValue;
        textBox->Location = Point(12, 40);
        textBox->Size = System::Drawing::Size(360, 23);

        okButton = gcnew Button();
        okButton->Text = "確定";
        okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
        okButton->Location = Point(217, 75);
        okButton->Size = System::Drawing::Size(75, 23);

        cancelButton = gcnew Button();
        cancelButton->Text = "取消";
        cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        cancelButton->Location = Point(297, 75);
        cancelButton->Size = System::Drawing::Size(75, 23);

        // 加入控制項到表單
        this->Controls->Add(promptLabel);
        this->Controls->Add(textBox);
        this->Controls->Add(okButton);
        this->Controls->Add(cancelButton);

        // 設定預設按鈕
        this->AcceptButton = okButton;
        this->CancelButton = cancelButton;

        // 事件處理
        okButton->Click += gcnew EventHandler(this, &InputDialog::okButton_Click);
        cancelButton->Click += gcnew EventHandler(this, &InputDialog::cancelButton_Click);
    }

    void InputDialog::okButton_Click(Object^ sender, EventArgs^ e)
    {
        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    void InputDialog::cancelButton_Click(Object^ sender, EventArgs^ e)
    {
        this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->Close();
    }

    // Form1 實現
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
        this->printToPDFPortraitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFPortraitToolStripMenuItem_Click);
        this->printToPDFLandscapeToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFLandscapeToolStripMenuItem_Click);
        this->getDocumentTitleToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::getDocumentTitleToolStripMenuItem_Click);
        this->getUserDataFolderToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::getUserDataFolderToolStripMenuItem_Click);

        // Process 選單事件 (新增)
        this->browserProcessInfoToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::browserProcessInfoToolStripMenuItem_Click);
        this->crashBrowserProcessToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::crashBrowserProcessToolStripMenuItem_Click);
        this->crashRenderProcessToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::crashRenderProcessToolStripMenuItem_Click);
        this->performanceInfoToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::performanceInfoToolStripMenuItem_Click);
        this->taskManagerToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::taskManagerToolStripMenuItem_Click);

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

        // 主選單項目
        this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->processToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->windowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->settingsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->viewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->scriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->scenarioToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->audioToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->helpToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // File 選單項目
        this->newWindowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFPortraitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFLandscapeToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->getDocumentTitleToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->getUserDataFolderToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // Process 選單項目 (新增完整定義)
        this->browserProcessInfoToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->crashBrowserProcessToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->crashRenderProcessToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->performanceInfoToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->taskManagerToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        this->controlToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->acceleratorKeysToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->allowExternalDropToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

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

        this->injectScriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->executeJavaScriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->addHostObjectToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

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
        this->btnReload->Text = L"⟳";

        this->btnStop->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnStop->Name = L"btnStop";
        this->btnStop->Size = System::Drawing::Size(35, 22);
        this->btnStop->Text = L"×";

        this->txtAddress->Name = L"txtAddress";
        this->txtAddress->Size = System::Drawing::Size(500, 25);

        this->btnGo->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnGo->Name = L"btnGo";
        this->btnGo->Size = System::Drawing::Size(35, 22);
        this->btnGo->Text = L"Go";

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
        this->statusLabel->Text = L"Ready";

        this->progressBar->Name = L"progressBar";
        this->progressBar->Size = System::Drawing::Size(200, 17);

        // 主選單設定
        this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(9) {
            this->fileToolStripMenuItem, this->processToolStripMenuItem, this->windowToolStripMenuItem,
            this->settingsToolStripMenuItem, this->viewToolStripMenuItem, this->scriptToolStripMenuItem,
            this->scenarioToolStripMenuItem, this->audioToolStripMenuItem, this->helpToolStripMenuItem
        });
        this->menuStrip1->Location = System::Drawing::Point(0, 0);
        this->menuStrip1->Name = L"menuStrip1";
        this->menuStrip1->Size = System::Drawing::Size(1000, 24);
        this->menuStrip1->TabIndex = 2;

        // File 選單設定 - 修正版本
        this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(7) {
            this->newWindowToolStripMenuItem,
            gcnew System::Windows::Forms::ToolStripSeparator(),
            this->printToPDFToolStripMenuItem,
            this->getDocumentTitleToolStripMenuItem,
            this->getUserDataFolderToolStripMenuItem,
            gcnew System::Windows::Forms::ToolStripSeparator(),
            this->exitToolStripMenuItem
        });
        this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
        this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
        this->fileToolStripMenuItem->Text = L"File";

        this->newWindowToolStripMenuItem->Name = L"newWindowToolStripMenuItem";
        this->newWindowToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->newWindowToolStripMenuItem->Text = L"New Window";

        // Print to PDF 主選單項目 - 含子選單
        this->printToPDFToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->printToPDFPortraitToolStripMenuItem, this->printToPDFLandscapeToolStripMenuItem
        });
        this->printToPDFToolStripMenuItem->Name = L"printToPDFToolStripMenuItem";
        this->printToPDFToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->printToPDFToolStripMenuItem->Text = L"Print to PDF";

        // Portrait 子選單項目
        this->printToPDFPortraitToolStripMenuItem->Name = L"printToPDFPortraitToolStripMenuItem";
        this->printToPDFPortraitToolStripMenuItem->Size = System::Drawing::Size(130, 22);
        this->printToPDFPortraitToolStripMenuItem->Text = L"Portrait";

        // Landscape 子選單項目  
        this->printToPDFLandscapeToolStripMenuItem->Name = L"printToPDFLandscapeToolStripMenuItem";
        this->printToPDFLandscapeToolStripMenuItem->Size = System::Drawing::Size(130, 22);
        this->printToPDFLandscapeToolStripMenuItem->Text = L"Landscape";

        this->getDocumentTitleToolStripMenuItem->Name = L"getDocumentTitleToolStripMenuItem";
        this->getDocumentTitleToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->getDocumentTitleToolStripMenuItem->Text = L"Get Document Title";

        this->getUserDataFolderToolStripMenuItem->Name = L"getUserDataFolderToolStripMenuItem";
        this->getUserDataFolderToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->getUserDataFolderToolStripMenuItem->Text = L"Get User Data Folder";

        this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
        this->exitToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->exitToolStripMenuItem->Text = L"Exit";

        // Process 選單設定 - 完整功能
        this->processToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(7) {
            this->browserProcessInfoToolStripMenuItem,
            gcnew System::Windows::Forms::ToolStripSeparator(),
            this->crashBrowserProcessToolStripMenuItem,
            this->crashRenderProcessToolStripMenuItem,
            gcnew System::Windows::Forms::ToolStripSeparator(),
            this->performanceInfoToolStripMenuItem,
            this->taskManagerToolStripMenuItem
        });
        this->processToolStripMenuItem->Name = L"processToolStripMenuItem";
        this->processToolStripMenuItem->Size = System::Drawing::Size(59, 20);
        this->processToolStripMenuItem->Text = L"Process";

        // Browser Process Info
        this->browserProcessInfoToolStripMenuItem->Name = L"browserProcessInfoToolStripMenuItem";
        this->browserProcessInfoToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->browserProcessInfoToolStripMenuItem->Text = L"Browser Process Info";

        // Crash Browser Process
        this->crashBrowserProcessToolStripMenuItem->Name = L"crashBrowserProcessToolStripMenuItem";
        this->crashBrowserProcessToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->crashBrowserProcessToolStripMenuItem->Text = L"Crash Browser Process";

        // Crash Render Process
        this->crashRenderProcessToolStripMenuItem->Name = L"crashRenderProcessToolStripMenuItem";
        this->crashRenderProcessToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->crashRenderProcessToolStripMenuItem->Text = L"Crash Render Process";

        // Performance Info
        this->performanceInfoToolStripMenuItem->Name = L"performanceInfoToolStripMenuItem";
        this->performanceInfoToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->performanceInfoToolStripMenuItem->Text = L"Performance Info";

        // Task Manager
        this->taskManagerToolStripMenuItem->Name = L"taskManagerToolStripMenuItem";
        this->taskManagerToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->taskManagerToolStripMenuItem->Text = L"Task Manager";

        // Window 選單
        this->windowToolStripMenuItem->Name = L"windowToolStripMenuItem";
        this->windowToolStripMenuItem->Size = System::Drawing::Size(63, 20);
        this->windowToolStripMenuItem->Text = L"Window";

        // Settings 選單
        this->settingsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->controlToolStripMenuItem, this->userAgentToolStripMenuItem,
            this->cookieManagerToolStripMenuItem, this->clearCacheToolStripMenuItem,
            gcnew System::Windows::Forms::ToolStripSeparator()
        });
        this->settingsToolStripMenuItem->Name = L"settingsToolStripMenuItem";
        this->settingsToolStripMenuItem->Size = System::Drawing::Size(61, 20);
        this->settingsToolStripMenuItem->Text = L"Settings";

        // Control 子選單
        this->controlToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->acceleratorKeysToolStripMenuItem, this->allowExternalDropToolStripMenuItem
        });
        this->controlToolStripMenuItem->Name = L"controlToolStripMenuItem";
        this->controlToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->controlToolStripMenuItem->Text = L"Control";

        this->acceleratorKeysToolStripMenuItem->CheckOnClick = true;
        this->acceleratorKeysToolStripMenuItem->Checked = true;
        this->acceleratorKeysToolStripMenuItem->Name = L"acceleratorKeysToolStripMenuItem";
        this->acceleratorKeysToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->acceleratorKeysToolStripMenuItem->Text = L"Accelerator Keys";

        this->allowExternalDropToolStripMenuItem->CheckOnClick = true;
        this->allowExternalDropToolStripMenuItem->Checked = true;
        this->allowExternalDropToolStripMenuItem->Name = L"allowExternalDropToolStripMenuItem";
        this->allowExternalDropToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->allowExternalDropToolStripMenuItem->Text = L"Allow External Drop";

        this->userAgentToolStripMenuItem->Name = L"userAgentToolStripMenuItem";
        this->userAgentToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->userAgentToolStripMenuItem->Text = L"User Agent";

        this->cookieManagerToolStripMenuItem->Name = L"cookieManagerToolStripMenuItem";
        this->cookieManagerToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->cookieManagerToolStripMenuItem->Text = L"Cookie Manager";

        this->clearCacheToolStripMenuItem->Name = L"clearCacheToolStripMenuItem";
        this->clearCacheToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->clearCacheToolStripMenuItem->Text = L"Clear Cache";

        // View 選單
        this->viewToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
            this->zoomToolStripMenuItem, this->backgroundColorToolStripMenuItem,
            this->devToolsToolStripMenuItem, this->viewSourceToolStripMenuItem
        });
        this->viewToolStripMenuItem->Name = L"viewToolStripMenuItem";
        this->viewToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->viewToolStripMenuItem->Text = L"View";

        // Zoom 子選單
        this->zoomToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  > {
            this->zoomInToolStripMenuItem, this->zoomOutToolStripMenuItem, this->zoomResetToolStripMenuItem,
            gcnew System::Windows::Forms::ToolStripSeparator(),
            this->zoom50ToolStripMenuItem, this->zoom75ToolStripMenuItem,
            this->zoom100ToolStripMenuItem, this->zoom125ToolStripMenuItem, this->zoom150ToolStripMenuItem
        });
        this->zoomToolStripMenuItem->Name = L"zoomToolStripMenuItem";
        this->zoomToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomToolStripMenuItem->Text = L"Zoom";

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
        this->zoomResetToolStripMenuItem->Text = L"Reset";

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
        this->backgroundColorToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->backgroundColorToolStripMenuItem->Text = L"Background Color";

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
        this->devToolsToolStripMenuItem->Text = L"Developer Tools";

        this->viewSourceToolStripMenuItem->Name = L"viewSourceToolStripMenuItem";
        this->viewSourceToolStripMenuItem->ShortcutKeys = (System::Windows::Forms::Keys)(System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::U);
        this->viewSourceToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->viewSourceToolStripMenuItem->Text = L"View Source";

        // Script 選單
        this->scriptToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
            this->injectScriptToolStripMenuItem, this->executeJavaScriptToolStripMenuItem, this->addHostObjectToolStripMenuItem
        });
        this->scriptToolStripMenuItem->Name = L"scriptToolStripMenuItem";
        this->scriptToolStripMenuItem->Size = System::Drawing::Size(49, 20);
        this->scriptToolStripMenuItem->Text = L"Script";

        this->injectScriptToolStripMenuItem->Name = L"injectScriptToolStripMenuItem";
        this->injectScriptToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->injectScriptToolStripMenuItem->Text = L"Inject Script";

        this->executeJavaScriptToolStripMenuItem->Name = L"executeJavaScriptToolStripMenuItem";
        this->executeJavaScriptToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->executeJavaScriptToolStripMenuItem->Text = L"Execute JavaScript";

        this->addHostObjectToolStripMenuItem->Name = L"addHostObjectToolStripMenuItem";
        this->addHostObjectToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->addHostObjectToolStripMenuItem->Text = L"Add Host Object";

        // Scenario 選單
        this->scenarioToolStripMenuItem->Name = L"scenarioToolStripMenuItem";
        this->scenarioToolStripMenuItem->Size = System::Drawing::Size(64, 20);
        this->scenarioToolStripMenuItem->Text = L"Scenario";

        // Audio 選單
        this->audioToolStripMenuItem->Name = L"audioToolStripMenuItem";
        this->audioToolStripMenuItem->Size = System::Drawing::Size(51, 20);
        this->audioToolStripMenuItem->Text = L"Audio";

        // Help 選單
        this->helpToolStripMenuItem->Name = L"helpToolStripMenuItem";
        this->helpToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->helpToolStripMenuItem->Text = L"Help";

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
        this->Text = L"WebView2WinFormsBrowser - Microsoft Edge WebView2";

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
            
            // 註冊進程失敗事件 (新增)
            this->webView->CoreWebView2->ProcessFailed += gcnew EventHandler<CoreWebView2ProcessFailedEventArgs^>(this, &Form1::WebView_ProcessFailed);

            // 導航到預設頁面
            this->webView->CoreWebView2->Navigate("https://appassets.example/AppStartPage.html");
            this->statusLabel->Text = "WebView2 initialized successfully";
        }
        else
        {
            MessageBox::Show("WebView2 初始化失敗: " + e->InitializationException->Message,
                "錯誤", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void Form1::WebView_NavigationStarting(Object^ sender, CoreWebView2NavigationStartingEventArgs^ e)
    {
        this->statusLabel->Text = "Loading...";
        this->progressBar->Value = 0;
        this->progressBar->Visible = true;
        UpdateNavButtons();
    }

    void Form1::WebView_NavigationCompleted(Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e)
    {
        this->progressBar->Visible = false;
        if (e->IsSuccess)
        {
            this->statusLabel->Text = "Completed";
        }
        else
        {
            this->statusLabel->Text = "Failed";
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
            this->Text = this->webView->CoreWebView2->DocumentTitle + " - WebView2WinFormsBrowser";
        }
    }

    void Form1::WebView_WindowCloseRequested(Object^ sender, Object^ e)
    {
        this->Close();
    }

    void Form1::WebView_NewWindowRequested(Object^ sender, CoreWebView2NewWindowRequestedEventArgs^ e)
    {
        // 在新視窗中開啟連結
        Form1^ newForm = gcnew Form1();
        newForm->Show();
        e->NewWindow = newForm->webView->CoreWebView2;
    }

    // Process Failed Event Handler - 處理進程失敗事件 (修正版)
    void Form1::WebView_ProcessFailed(Object^ sender, CoreWebView2ProcessFailedEventArgs^ e)
    {
        String^ processKind;
        switch (e->ProcessFailedKind)  // 修正：使用 ProcessFailedKind 而不是 Kind
        {
        case CoreWebView2ProcessFailedKind::BrowserProcessExited:
            processKind = "Browser Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::RenderProcessExited:
            processKind = "Render Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::RenderProcessUnresponsive:
            processKind = "Render Process Unresponsive";
            break;
        case CoreWebView2ProcessFailedKind::FrameRenderProcessExited:
            processKind = "Frame Render Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::UtilityProcessExited:
            processKind = "Utility Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::SandboxHelperProcessExited:
            processKind = "Sandbox Helper Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::GpuProcessExited:
            processKind = "GPU Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::PpapiPluginProcessExited:
            processKind = "PPAPI Plugin Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::PpapiBrokerProcessExited:
            processKind = "PPAPI Broker Process Exited";
            break;
        case CoreWebView2ProcessFailedKind::UnknownProcessExited:
            processKind = "Unknown Process Exited";
            break;
        default:
            processKind = "Unknown Process Failure";
            break;
        }

        String^ message = String::Format(
            "Process Failed Event:\n\n" +
            "Kind: {0}\n" +
            "Process Description: {1}\n" +
            "Exit Code: {2}\n" +
            "Reason: {3}",
            processKind,
            e->ProcessDescription,
            e->ExitCode,
            e->Reason.ToString()  // 新增：顯示失敗原因
        );

        // 在 UI 執行緒中顯示訊息
        this->Invoke(gcnew System::Action<String^>([this](String^ msg) {
            MessageBox::Show(msg, "Process Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }), message);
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

    // File 選單事件實現
    void Form1::exitToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        Application::Exit();
    }

    void Form1::newWindowToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        Form1^ newForm = gcnew Form1();
        newForm->Show();
    }

    // Print to PDF 功能實現 - Portrait 模式
    void Form1::printToPDFPortraitToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        PrintToPDFWithOrientation(false); // Portrait
    }

    // Print to PDF 功能實現 - Landscape 模式
    void Form1::printToPDFLandscapeToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        PrintToPDFWithOrientation(true); // Landscape
    }

    void Form1::PrintToPDFWithOrientation(bool isLandscape)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
            saveDialog->Filter = "PDF Files|*.pdf";
            saveDialog->Title = "Save as PDF";
            saveDialog->FileName = "webpage.pdf";

            if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                try
                {
                    // 建立列印設定
                    auto printSettings = this->webView->CoreWebView2->Environment->CreatePrintSettings();

                    // 設定方向
                    if (isLandscape)
                    {
                        printSettings->Orientation = CoreWebView2PrintOrientation::Landscape;
                    }
                    else
                    {
                        printSettings->Orientation = CoreWebView2PrintOrientation::Portrait;
                    }

                    // 設定其他常用選項
                    printSettings->ShouldPrintBackgrounds = true;
                    printSettings->ShouldPrintHeaderAndFooter = false;
                    printSettings->MarginTop = 0.5;
                    printSettings->MarginBottom = 0.5;
                    printSettings->MarginLeft = 0.5;
                    printSettings->MarginRight = 0.5;

                    // 執行列印到 PDF
                    auto task = this->webView->CoreWebView2->PrintToPdfAsync(saveDialog->FileName, printSettings);
                    task->ContinueWith(gcnew System::Action<Task<bool>^>(this, &Form1::OnPrintToPdfCompleted));
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("Print to PDF failed: " + ex->Message, "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

    // Print to PDF 輔助方法 - 修正版本
    void Form1::PrintToPDFWithOrientation(bool isLandscape)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
            saveDialog->Filter = "PDF Files|*.pdf";
            saveDialog->Title = "Save as PDF";
            saveDialog->FileName = "webpage.pdf";

            if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                try
                {
                    // 建立列印設定
                    auto printSettings = this->webView->CoreWebView2->Environment->CreatePrintSettings();

                    // 設定方向
                    if (isLandscape)
                    {
                        printSettings->Orientation = CoreWebView2PrintOrientation::Landscape;
                    }
                    else
                    {
                        printSettings->Orientation = CoreWebView2PrintOrientation::Portrait;
                    }

                    // 設定其他常用選項
                    printSettings->ShouldPrintBackgrounds = true;
                    printSettings->ShouldPrintHeaderAndFooter = false;
                    printSettings->MarginTop = 0.5;
                    printSettings->MarginBottom = 0.5;
                    printSettings->MarginLeft = 0.5;
                    printSettings->MarginRight = 0.5;

                    // 執行列印到 PDF
                    auto task = this->webView->CoreWebView2->PrintToPdfAsync(saveDialog->FileName, printSettings);
                    task->ContinueWith(gcnew System::Action<Task<bool>^>(this, &Form1::OnPrintToPdfCompleted));
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("Print to PDF failed: " + ex->Message, "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

// Print to PDF 輔助方法 - 修正版本
void Form1::PrintToPDFWithOrientation(bool isLandscape)
{
    if (this->webView->CoreWebView2 != nullptr)
    {
        SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
        saveDialog->Filter = "PDF Files|*.pdf";
        saveDialog->Title = "Save as PDF";
        saveDialog->FileName = "webpage.pdf";

        if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
        {
            try
            {
                // 建立列印設定
                auto printSettings = this->webView->CoreWebView2->Environment->CreatePrintSettings();

                // 設定方向
                if (isLandscape)
                {
                    printSettings->Orientation = CoreWebView2PrintOrientation::Landscape;
                }
                else
                {
                    printSettings->Orientation = CoreWebView2PrintOrientation::Portrait;
                }

                // 設定其他常用選項
                printSettings->ShouldPrintBackgrounds = true;
                printSettings->ShouldPrintHeaderAndFooter = false;
                printSettings->MarginTop = 0.5;
                printSettings->MarginBottom = 0.5;
                printSettings->MarginLeft = 0.5;
                printSettings->MarginRight = 0.5;

                // 執行列印到 PDF
                auto task = this->webView->CoreWebView2->PrintToPdfAsync(saveDialog->FileName, printSettings);
                task->ContinueWith(gcnew System::Action<Task<bool>^>(this, &Form1::OnPrintToPdfCompleted));
            }
            catch (System::Exception^ ex)
            {
                MessageBox::Show("Print to PDF failed: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }
}

    // Get Document Title 功能實現
    void Form1::getDocumentTitleToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ title = this->webView->CoreWebView2->DocumentTitle;
            if (String::IsNullOrEmpty(title))
            {
                title = "(No title)";
            }

            MessageBox::Show("Document Title: " + title, "Get Document Title",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show("WebView2 is not initialized.", "Error",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    // Get User Data Folder 功能實現
    void Form1::getUserDataFolderToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ userDataFolder = this->webView->CoreWebView2->Environment->UserDataFolder;
            MessageBox::Show("User Data Folder: " + userDataFolder, "Get User Data Folder",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show("WebView2 is not initialized.", "Error",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    // Process 選單事件實現 (新增完整功能)
    // Browser Process Info - 顯示瀏覽器進程資訊
    void Form1::browserProcessInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            try
            {
                // 取得進程資訊
                auto processId = this->webView->CoreWebView2->BrowserProcessId;
                auto environment = this->webView->CoreWebView2->Environment;
                
                String^ info = String::Format(
                    "Browser Process Information:\n\n" +
                    "Process ID: {0}\n" +
                    "User Data Folder: {1}\n" +
                    "Browser Version: {2}",
                    processId,
                    environment->UserDataFolder,
                    environment->BrowserVersionString
                );

                MessageBox::Show(info, "Browser Process Info", 
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            catch (System::Exception^ ex)
            {
                MessageBox::Show("Error getting process info: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    // Crash Browser Process - 崩潰瀏覽器進程（測試用）
    void Form1::crashBrowserProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        auto result = MessageBox::Show(
            "This will crash the browser process and may cause data loss.\nAre you sure you want to continue?",
            "Warning", MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
        
        if (result == System::Windows::Forms::DialogResult::Yes)
        {
            if (this->webView->CoreWebView2 != nullptr)
            {
                try
                {
                    // 執行會導致瀏覽器進程崩潰的腳本
                    String^ crashScript = "window.location = 'edge://crash/';";
                    this->webView->CoreWebView2->ExecuteScriptAsync(crashScript);
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("Error: " + ex->Message, "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

    // Crash Render Process - 崩潰渲染進程（測試用）
    void Form1::crashRenderProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        auto result = MessageBox::Show(
            "This will crash the render process.\nAre you sure you want to continue?",
            "Warning", MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
        
        if (result == System::Windows::Forms::DialogResult::Yes)
        {
            if (this->webView->CoreWebView2 != nullptr)
            {
                try
                {
                    // 執行會導致渲染進程崩潰的腳本
                    String^ crashScript = "window.location = 'edge://crash/renderer';";
                    this->webView->CoreWebView2->ExecuteScriptAsync(crashScript);
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("Error: " + ex->Message, "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    }

    // Performance Info - 顯示效能資訊
void Form1::performanceInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
{
    if (this->webView->CoreWeb2 != nullptr)
    {
        String^ script = "..."; // 您的 JS 字串
        auto task = this->webView->CoreWeb2->ExecuteScriptAsync(script);
        task->ContinueWith(gcnew System::Action<Task<String^>^>(this, &Form1::performanceInfoScriptCompleted));
    }
}

    // Task Manager - 開啟工作管理員
    void Form1::taskManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        try
        {
            // 開啟 Windows 工作管理員
            System::Diagnostics::Process::Start("taskmgr.exe");
        }
        catch (System::Exception^ ex)
        {
            MessageBox::Show("Error opening Task Manager: " + ex->Message, "Error",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    // 處理效能資訊回傳 (新增)
    void Form1::OnProcessInfoReceived(String^ jsonResult)
    {
        try
        {
            // 簡單解析並顯示效能資訊（實際應用中可以使用 JSON 解析器）
            String^ displayText = "Performance Information:\n\n" + 
                                  jsonResult->Replace("{", "")->Replace("}", "")->Replace(",", "\n")->Replace("\"", "");
            
            MessageBox::Show(displayText, "Performance Info", 
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        catch (System::Exception^ ex)
        {
            MessageBox::Show("Error processing performance data: " + ex->Message, "Error",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    // Control 選單事件
    void Form1::acceleratorKeysToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            bool enabled = this->acceleratorKeysToolStripMenuItem->Checked;
            // 設定快速鍵啟用狀態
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

    // Script 選單事件
    void Form1::injectScriptToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ script = ShowInputDialog(
                "Enter JavaScript code to inject:",
                "Inject Script",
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
                "Enter JavaScript to execute:",
                "Execute JavaScript",
                "document.title");

            if (!String::IsNullOrEmpty(script))
            {
                // 執行腳本並處理結果
                auto task = this->webView->CoreWebView2->ExecuteScriptAsync(script);
                task->ContinueWith(gcnew System::Action<Task<String^>^>(this, &Form1::OnScriptExecuted));
            }
        }
    }

    void Form1::addHostObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            String^ objectName = ShowInputDialog(
                "Enter host object name:",
                "Add Host Object",
                "hostObject");

            if (!String::IsNullOrEmpty(objectName))
            {
                MessageBox::Show("Host Object functionality requires custom class implementation\nObject name: " + objectName,
                    "Information", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    // Settings 選單事件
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
                "Enter new User Agent:",
                "Set User Agent",
                currentUA);

            if (!String::IsNullOrEmpty(newUA))
            {
                this->webView->CoreWebView2->Settings->UserAgent = newUA;
                MessageBox::Show("User Agent updated. Reload page to take effect.", "Information",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::cookieManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            MessageBox::Show("Cookie management functionality requires CookieManager API implementation", "Information",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::clearCacheToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            auto result = MessageBox::Show("Are you sure you want to clear all browsing data?", "Confirm",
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
                MessageBox::Show("Browsing data cleared successfully", "Information",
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

    String^ Form1::ShowInputDialog(String^ prompt, String^ title, String^ defaultValue)
    {
        InputDialog^ dialog = gcnew InputDialog(prompt, title, defaultValue);
        if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            return dialog->InputText;
        }
        return nullptr;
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
    void Form1::performanceInfoScriptCompleted(Task<String^>^ t)
    {
        if (t->IsCompleted && !t->IsFaulted)
        {
            this->Invoke(gcnew Action<String^>(this, &Form1::OnPerformanceInfoReceived), t->Result);
        }
    }

    void Form1::ShowScriptResult(String^ result)
    {
        MessageBox::Show("Script execution result:\n" + result, "JavaScript Result",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
}
