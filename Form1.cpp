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

    // NewWindowOptionsDialog 實現
    NewWindowOptionsDialog::NewWindowOptionsDialog()
    {
        InitializeComponents();
    }

    void NewWindowOptionsDialog::InitializeComponents()
    {
        this->Text = "New Window Options";
        this->Size = System::Drawing::Size(400, 250);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        this->MaximizeBox = false;
        this->StartPosition = FormStartPosition::CenterParent;

        // 控制項
        inPrivateCheckBox = gcnew CheckBox();
        inPrivateCheckBox->Text = "InPrivate";
        inPrivateCheckBox->Location = Point(12, 12);

        Label^ userDataLabel = gcnew Label();
        userDataLabel->Text = "User Data Folder (empty for default):";
        userDataLabel->Location = Point(12, 40);
        userDataLabel->AutoSize = true;

        userDataFolderTextBox = gcnew TextBox();
        userDataFolderTextBox->Location = Point(12, 60);
        userDataFolderTextBox->Size = System::Drawing::Size(280, 20);

        selectFolderButton = gcnew Button();
        selectFolderButton->Text = "...";
        selectFolderButton->Location = Point(300, 59);
        selectFolderButton->Size = System::Drawing::Size(30, 23);

        Label^ langLabel = gcnew Label();
        langLabel->Text = "Language:";
        langLabel->Location = Point(12, 90);
        languageTextBox = gcnew TextBox();
        languageTextBox->Location = Point(100, 90);

        Label^ profileLabel = gcnew Label();
        profileLabel->Text = "Profile Name:";
        profileLabel->Location = Point(12, 120);
        profileNameTextBox = gcnew TextBox();
        profileNameTextBox->Location = Point(100, 120);

        okButton = gcnew Button();
        okButton->Text = "OK";
        okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
        okButton->Location = Point(217, 170);

        cancelButton = gcnew Button();
        cancelButton->Text = "Cancel";
        cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        cancelButton->Location = Point(297, 170);

        // 加入控制項
        this->Controls->AddRange(gcnew array<Control^>{ inPrivateCheckBox, userDataLabel, userDataFolderTextBox, selectFolderButton, langLabel, languageTextBox, profileLabel, profileNameTextBox, okButton, cancelButton });
        this->AcceptButton = okButton;
        this->CancelButton = cancelButton;

        // 事件
        okButton->Click += gcnew EventHandler(this, &NewWindowOptionsDialog::okButton_Click);
        cancelButton->Click += gcnew EventHandler(this, &NewWindowOptionsDialog::cancelButton_Click);
        selectFolderButton->Click += gcnew EventHandler(this, &NewWindowOptionsDialog::selectFolderButton_Click);
    }

    void NewWindowOptionsDialog::okButton_Click(Object^ sender, EventArgs^ e)
    {
        this->IsInPrivate = inPrivateCheckBox->Checked;
        this->UserDataFolder = userDataFolderTextBox->Text;
        this->Language = languageTextBox->Text;
        this->ProfileName = profileNameTextBox->Text;
        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    void NewWindowOptionsDialog::cancelButton_Click(Object^ sender, EventArgs^ e)
    {
        this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->Close();
    }

    void NewWindowOptionsDialog::selectFolderButton_Click(Object^ sender, EventArgs^ e)
    {
        FolderBrowserDialog^ dialog = gcnew FolderBrowserDialog();
        if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
        {
            userDataFolderTextBox->Text = dialog->SelectedPath;
        }
    }

    // FrameScriptInjector 實現
    void FrameScriptInjector::OnGetFrameTreeCompleted(Task<String^>^ completedTask)
    {
        // 使用 BeginInvoke 將操作封送到 UI 執行緒，並將 completedTask 作為參數傳遞
        parentForm->BeginInvoke(
            gcnew Action<Object^>(this, &FrameScriptInjector::InvokeShowFrameInjectionResult),
            completedTask
        );
    }

    void FrameScriptInjector::InvokeShowFrameInjectionResult(Object^ taskObject)
    {
        Task<String^>^ completedTask = safe_cast<Task<String^>^>(taskObject);

        if (completedTask->IsFaulted)
        {
            MessageBox::Show(parentForm, "Failed to get frames: " + completedTask->Exception->GetBaseException()->Message, "Error");
            return;
        }

        String^ frameTreeJson = completedTask->Result;

        // 簡易解析 JSON 以找到第一個子框架的 ID
        // 注意：這是一個非常基礎的解析，僅用於演示。
        // 一個更完整的實現會彈出一個對話框讓使用者選擇。
        String^ frameId = nullptr;
        int childFramesIndex = frameTreeJson->IndexOf("\"childFrames\":[");
        if (childFramesIndex != -1)
        {
            // 尋找第一個 "id"
            int idIndex = frameTreeJson->IndexOf("\"id\":\"", childFramesIndex);
            if (idIndex != -1)
            {
                int idStartIndex = idIndex + 6; // Skip over "\"id\":\""
                int idEndIndex = frameTreeJson->IndexOf("\"", idStartIndex);
                if (idEndIndex != -1)
                {
                    frameId = frameTreeJson->Substring(idStartIndex, idEndIndex - idStartIndex);

                    if (parentForm->WebViewControl != nullptr && parentForm->WebViewControl->CoreWebView2 != nullptr)
                    {
                        // 準備 DevTools Protocol 的參數
                        // 我們需要使用 Runtime.evaluate 方法
                        // JSON 參數格式: {"expression":"<script>", "contextId":<contextId>}
                        // 為了簡化，我們假設 frameId 就是 contextId，這在很多情況下成立，但並非總是如此。
                        // 一個更嚴謹的作法是先用 Page.getFrameTree 取得 frameId，再用 Runtime.executionContextCreated 事件或相關方法取得 contextId。
                        // 這裡我們直接使用 frameId 作為 contextId 進行演示。

                        // 轉義腳本中的引號和反斜線
                        String^ escapedScript = scriptToInject->Replace("\\", "\\\\")->Replace("\"", "\\\"");

                        // 建立 JSON 參數字串
                        String^ paramsAsJson = "{\"expression\":\"" + escapedScript + "\", \"uniqueContextId\":\"" + frameId + "\"}";

                        // 呼叫 DevTools Protocol 方法
                        parentForm->WebViewControl->CoreWebView2->CallDevToolsProtocolMethodAsync("Runtime.evaluate", paramsAsJson);
                        MessageBox::Show(parentForm, "Attempted to inject script into frame context: " + frameId, "Success");
                    }
                }
                else { MessageBox::Show(parentForm, "Could not find a child frame to inject script into.", "Info"); }
            }
            else { MessageBox::Show(parentForm, "Could not find a child frame to inject script into.", "Info"); }
        }
        else
        {
            MessageBox::Show(parentForm, "No child frames found on the page.", "Info");
        }
    }

    // Form1 實現
    Form1::Form1(void)
    {
        m_isCustomCertificateHandlingEnabled = false;
        m_creationProperties = nullptr;
        InitializeComponent();
        InitializeAsync();
        // 創建主機物件實例
        //hostObject = gcnew HostObject();

        // 初始化 WebView2
        //InitializeWebView2();

        // WebView 事件
        this->webView2Control->CoreWebView2InitializationCompleted += gcnew EventHandler<CoreWebView2InitializationCompletedEventArgs^>(this, &Form1::WebView_CoreWebView2InitializationCompleted);
        this->webView2Control->NavigationStarting += gcnew EventHandler<CoreWebView2NavigationStartingEventArgs^>(this, &Form1::WebView_NavigationStarting);
        this->webView2Control->NavigationCompleted += gcnew EventHandler<CoreWebView2NavigationCompletedEventArgs^>(this, &Form1::WebView_NavigationCompleted);
        this->webView2Control->SourceChanged += gcnew EventHandler<CoreWebView2SourceChangedEventArgs^>(this, &Form1::WebView_SourceChanged);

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
        // Window 選單事件
        this->closeWebViewToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::closeWebViewToolStripMenuItem_Click);
        this->newWindowWithOptionsToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::newWindowWithOptionsToolStripMenuItem_Click);
        this->createNewThreadToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::createNewThreadToolStripMenuItem_Click);
        this->createWebViewToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::createWebViewToolStripMenuItem_Click);

        this->printToPDFPortraitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFPortraitToolStripMenuItem_Click);
        this->printToPDFLandscapeToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::printToPDFLandscapeToolStripMenuItem_Click);
        this->getDocumentTitleToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::getDocumentTitleToolStripMenuItem_Click);
        this->getUserDataFolderToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::getUserDataFolderToolStripMenuItem_Click);

        // Control 選單事件
        this->acceleratorKeysToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::acceleratorKeysToolStripMenuItem_Click);
        this->allowExternalDropMenuItem->Click += gcnew EventHandler(this, &Form1::allowExternalDropMenuItem_Click);
        this->toggleDefaultScriptDialogsMenuItem->Click += gcnew EventHandler(this, &Form1::toggleDefaultScriptDialogsMenuItem_Click);
        this->toggleCustomServerCertificateSupportMenuItem->Click += gcnew EventHandler(this, &Form1::toggleCustomServerCertificateSupportMenuItem_Click);
        this->clearServerCertificateErrorActionsMenuItem->Click += gcnew EventHandler(this, &Form1::clearServerCertificateErrorActionsToolStripMenuItem_Click);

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
        // injectScriptMenuItem
        this->injectScriptMenuItem->Click += gcnew EventHandler(this, &Form1::injectScriptMenuItem_Click);
        this->injectScriptIntoFrameMenuItem->Click += gcnew EventHandler(this, &Form1::injectScriptIntoFrameMenuItem_Click);
        this->addHostObjectToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::addHostObjectToolStripMenuItem_Click);

        // Settings 選單事件
        this->setUsersAgentMenuItem->Click += gcnew EventHandler(this, &Form1::setUsersAgentMenuItem_Click);
        this->cookieManagerToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::cookieManagerToolStripMenuItem_Click);
        this->clearCacheToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clearCacheToolStripMenuItem_Click);
        // View 選單事件 (在現有 View 選單事件後新增)
        this->toggleVisibilityToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::toggleVisibilityToolStripMenuItem_Click);

        // Scenario 選單事件
        this->AuthenticationMenuItem->Click += gcnew EventHandler(this, &Form1::authenticationToolStripMenuItem_Click);
        this->clearBrowsingDataToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clearBrowsingDataToolStripMenuItem_Click);
        this->clientCertificateRequestToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::clientCertificateRequestToolStripMenuItem_Click);
        this->cookieManagementToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::cookieManagementToolStripMenuItem_Click);
        this->addRemoteObjectToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::addRemoteObjectToolStripMenuItem_Click);
        this->domContentLoadedToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::domContentLoadedToolStripMenuItem_Click);
        this->navigateWithWebResourceRequestToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::navigateWithWebResourceRequestToolStripMenuItem_Click);
        this->webMessageToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::webMessageToolStripMenuItem_Click);
        // Audio 選單事件
        this->toggleMuteStateStripMenuItem->Click += gcnew EventHandler(this, &Form1::toggleMuteStateToolStripMenuItem_Click);

        // Help 選單事件
        this->aboutToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::aboutToolStripMenuItem_Click);
        this->openWebView2DevToolsToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::openWebView2DevToolsToolStripMenuItem_Click);

        // Process 選單事件
        this->showBrowserProcessInfoMenuItem->Click += gcnew EventHandler(this, &Form1::showBrowserProcessInfoToolStripMenuItem_Click);
        this->crashBrowserProcessMenuItem->Click += gcnew EventHandler(this, &Form1::crashBrowserProcessToolStripMenuItem_Click);
        this->crashRendererProcessMenuItem->Click += gcnew EventHandler(this, &Form1::crashRendererProcessToolStripMenuItem_Click);
        this->showPerformanceInfoMenuItem->Click += gcnew EventHandler(this, &Form1::showPerformanceInfoToolStripMenuItem_Click);
    }

    void Form1::RunNewFormInThread()
    {
        Application::EnableVisualStyles();
        Application::SetCompatibleTextRenderingDefault(false);
        Application::Run(gcnew Form1());
    }

    Form1::Form1(CoreWebView2CreationProperties^ creationProperties)
    {
        m_creationProperties = creationProperties;
        InitializeComponent();
        InitializeAsync();
    }

    Form1::~Form1()
    {
        if (components)
        {
            delete components;
        }
    }
    // 新增的 Settings 選單事件處理方法
    void Form1::toggleDefaultScriptDialogsMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            bool isEnabled = this->toggleDefaultScriptDialogsMenuItem->Checked;
            this->webView2Control->CoreWebView2->Settings->AreDefaultScriptDialogsEnabled = isEnabled;

            MessageBox::Show(
                String::Format("Default Script Dialogs {0}", isEnabled ? "Enabled" : "Disabled"),
                "Settings Update",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
    }

    void Form1::toggleCustomServerCertificateSupportMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control != nullptr && this->webView2Control->CoreWebView2 != nullptr)
        {
            m_isCustomCertificateHandlingEnabled = toggleCustomServerCertificateSupportMenuItem->Checked;

            if (m_isCustomCertificateHandlingEnabled)
            {
                this->webView2Control->CoreWebView2->ServerCertificateErrorDetected += gcnew EventHandler<CoreWebView2ServerCertificateErrorDetectedEventArgs^>(this, &Form1::WebView_ServerCertificateErrorDetected);
            }
            else
            {
                this->webView2Control->CoreWebView2->ServerCertificateErrorDetected -= gcnew EventHandler<CoreWebView2ServerCertificateErrorDetectedEventArgs^>(this, &Form1::WebView_ServerCertificateErrorDetected);
            }

            MessageBox::Show(this,
                "Custom certificate handling is now " + (m_isCustomCertificateHandlingEnabled ? "enabled." : "disabled."),
                "Server Certificate Error Handling");
        }
    }

    void Form1::clearServerCertificateErrorActionsToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            try
            {
                auto task = this->webView2Control->CoreWebView2->ClearServerCertificateErrorActionsAsync();                
                task->ContinueWith(gcnew Action<Task^>(this, &Form1::OnClearServerCertificateErrorActionsCompleted));
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Failed to clear server certificate error actions: " + ex->Message, "Error");
            }
        }
    }

    void Form1::OnClearServerCertificateErrorActionsCompleted(Task^ completedTask)
    {
        // 使用 BeginInvoke 將操作封送到 UI 執行緒，並將 completedTask 作為參數傳遞
        this->BeginInvoke(
            gcnew Action<Object^>(this, &Form1::InvokeShowClearServerCertificateActionsResult),
            completedTask
        );
    }

    void Form1::InvokeShowClearServerCertificateActionsResult(Object^ taskObject)
    {
        Task^ completedTask = safe_cast<Task^>(taskObject);
        if (completedTask->IsFaulted)
        {
            MessageBox::Show("Clearing server certificate error actions failed: " + completedTask->Exception->GetBaseException()->Message, "Error");
        }
        else
        {
            MessageBox::Show("Server certificate error actions cleared.", "Success");
        }
    }

    void Form1::InitializeComponent(void)
    {
        this->components = (gcnew System::ComponentModel::Container());
        this->webView2Control = (gcnew Microsoft::Web::WebView2::WinForms::WebView2());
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
        this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
        this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->processToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->showBrowserProcessInfoMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->crashBrowserProcessMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->crashRendererProcessMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->showPerformanceInfoMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->windowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->newWindowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->closeWebViewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->createWebViewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->newWindowWithOptionsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->createNewThreadToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->settingsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->viewToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->scriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->scenarioToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->audioToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->helpToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->aboutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->openWebView2DevToolsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->newWindowToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFPortraitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->printToPDFLandscapeToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->getDocumentTitleToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->getUserDataFolderToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->toggleMuteStateStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->controlToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->acceleratorKeysToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->allowExternalDropMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->toggleDefaultScriptDialogsMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->serverCertificateErrorToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->toggleCustomServerCertificateSupportMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clearServerCertificateErrorActionsMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->toggleCustomServerCertificateSupportMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clearServerCertificateErrorActionsMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->setUsersAgentMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->cookieManagerToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clearCacheToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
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
        this->toggleVisibilityToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->injectScriptIntoFrameMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->injectScriptMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->addHostObjectToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->SuspendLayout();
        this->webView2Control->AllowExternalDrop = true;
        this->webView2Control->CreationProperties = nullptr;
        this->webView2Control->DefaultBackgroundColor = System::Drawing::Color::White;
        this->webView2Control->Dock = System::Windows::Forms::DockStyle::Fill;
        this->webView2Control->Location = System::Drawing::Point(0, 49);
        this->webView2Control->Name = L"webView";
        this->webView2Control->Size = System::Drawing::Size(1000, 728);
        this->webView2Control->TabIndex = 0;
        this->webView2Control->ZoomFactor = 1;
        this->toolStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(6) {
            this->btnBack, this->btnForward,
                this->btnReload, this->btnStop, this->txtAddress, this->btnGo
        });
        this->toolStrip1->Location = System::Drawing::Point(0, 24);
        this->toolStrip1->Name = L"toolStrip1";
        this->toolStrip1->Size = System::Drawing::Size(1000, 125);
        this->toolStrip1->TabIndex = 1;
        this->btnBack->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnBack->Name = L"btnBack";
        this->btnBack->Size = System::Drawing::Size(35, 22);
        this->btnBack->Text = L"Back";
        this->btnForward->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnForward->Name = L"btnForward";
        this->btnForward->Size = System::Drawing::Size(35, 22);
        this->btnForward->Text = L"Forward";
        this->btnReload->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnReload->Name = L"btnReload";
        this->btnReload->Size = System::Drawing::Size(50, 22);
        this->btnReload->Text = L"Reload";
        this->btnStop->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnStop->Name = L"btnStop";
        this->btnStop->Size = System::Drawing::Size(35, 22);
        this->btnStop->Text = L"Cancel";
        this->txtAddress->Name = L"txtAddress";
        this->txtAddress->Size = System::Drawing::Size(500, 25);
        this->btnGo->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnGo->Name = L"btnGo";
        this->btnGo->Size = System::Drawing::Size(35, 22);
        this->btnGo->Text = L"Go";
        this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) { this->statusLabel, this->progressBar });
        this->statusStrip1->Location = System::Drawing::Point(0, 777);
        this->statusStrip1->Name = L"statusStrip1";
        this->statusStrip1->Size = System::Drawing::Size(1000, 23);
        this->statusStrip1->TabIndex = 3;
        this->statusLabel->Name = L"statusLabel";
        this->statusLabel->Size = System::Drawing::Size(43, 18);
        this->statusLabel->Text = L"Ready";
        this->progressBar->Name = L"progressBar";
        this->progressBar->Size = System::Drawing::Size(200, 17);
        this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(9) {
            this->fileToolStripMenuItem,
                this->processToolStripMenuItem, this->windowToolStripMenuItem, this->settingsToolStripMenuItem, this->viewToolStripMenuItem,
                this->scriptToolStripMenuItem, this->scenarioToolStripMenuItem, this->audioToolStripMenuItem, this->helpToolStripMenuItem
        });
        this->menuStrip1->Location = System::Drawing::Point(0, 0);
        this->menuStrip1->Name = L"menuStrip1";
        this->menuStrip1->Size = System::Drawing::Size(1000, 24);
        this->menuStrip1->TabIndex = 2;
        this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->printToPDFToolStripMenuItem,
                this->getDocumentTitleToolStripMenuItem, this->getUserDataFolderToolStripMenuItem, (gcnew System::Windows::Forms::ToolStripSeparator()),
                this->exitToolStripMenuItem
        });
        this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
        this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
        this->fileToolStripMenuItem->Text = L"File";
        this->printToPDFToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->printToPDFPortraitToolStripMenuItem,
                this->printToPDFLandscapeToolStripMenuItem
        });
        this->printToPDFToolStripMenuItem->Name = L"printToPDFToolStripMenuItem";
        this->printToPDFToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->printToPDFToolStripMenuItem->Text = L"Print to PDF";
        this->printToPDFPortraitToolStripMenuItem->Name = L"printToPDFPortraitToolStripMenuItem";
        this->printToPDFPortraitToolStripMenuItem->Size = System::Drawing::Size(130, 22);
        this->printToPDFPortraitToolStripMenuItem->Text = L"Portrait";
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
        //
        // processToolStripMenuItem
        //
        this->processToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
            this->showBrowserProcessInfoMenuItem,
            this->crashBrowserProcessMenuItem, 
            this->crashRendererProcessMenuItem, 
            this->showPerformanceInfoMenuItem
        });
        this->processToolStripMenuItem->Name = L"processToolStripMenuItem";
        this->processToolStripMenuItem->Text = L"Process";
        //
        // showBrowserProcessInfoMenuItem
        //
        this->showBrowserProcessInfoMenuItem->Name = L"showBrowserProcessInfoToolStripMenuItem";
        this->showBrowserProcessInfoMenuItem->Text = L"Show Browser Process Info";
        //
        // crashBrowserProcessMenuItem
        //
        this->crashBrowserProcessMenuItem->Name = L"crashBrowserProcessToolStripMenuItem";
        this->crashBrowserProcessMenuItem->Text = L"Crash Browser Process";
        //
        // crashRendererProcessMenuItem
        //
        this->crashRendererProcessMenuItem->Name = L"crashRendererProcessToolStripMenuItem";
        this->crashRendererProcessMenuItem->Text = L"Crash Renderer Process";
        //
        // showPerformanceInfoMenuItem
        //
        this->showPerformanceInfoMenuItem->Name = L"showPerformanceInfoToolStripMenuItem";
        this->showPerformanceInfoMenuItem->Text = L"Show Performance Info";
        // 
        // windowToolStripMenuItem
        // 
        this->windowToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->closeWebViewToolStripMenuItem,
            this->createWebViewToolStripMenuItem,
            this->newWindowToolStripMenuItem,
            this->newWindowWithOptionsToolStripMenuItem,
            this->createNewThreadToolStripMenuItem
        });
        this->windowToolStripMenuItem->Name = L"windowToolStripMenuItem";
        this->windowToolStripMenuItem->Size = System::Drawing::Size(63, 20);
        this->windowToolStripMenuItem->Text = L"Window";
        // 
        // newWindowToolStripMenuItem
        // 
        this->newWindowToolStripMenuItem->Name = L"newWindowToolStripMenuItem";
        this->newWindowToolStripMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::N));
        this->newWindowToolStripMenuItem->Text = L"Create new window";
        // 
        // closeWebViewToolStripMenuItem
        // 
        this->closeWebViewToolStripMenuItem->Name = L"closeWebViewToolStripMenuItem";
        this->closeWebViewToolStripMenuItem->Text = L"Close WebView";
        // 
        // createWebViewToolStripMenuItem
        // 
        this->createWebViewToolStripMenuItem->Name = L"CreateWebViewToolStripMenuItem";
        this->createWebViewToolStripMenuItem->Text = L"Create WebView";
        this->createWebViewToolStripMenuItem->Enabled = false;
        // 
        // newWindowWithOptionsToolStripMenuItem
        // 
        this->newWindowWithOptionsToolStripMenuItem->Name = L"newWindowWithOptionsToolStripMenuItem";
        this->newWindowWithOptionsToolStripMenuItem->Text = L"Create New Window With Options";
        // 
        // createNewThreadToolStripMenuItem
        // 
        this->createNewThreadToolStripMenuItem->Name = L"createNewThreadToolStripMenuItem";
        this->createNewThreadToolStripMenuItem->Text = L"Create New Thread";
        //
        // controlToolStripMenuItem
        //
        this->settingsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->controlToolStripMenuItem,
            this->setUsersAgentMenuItem, 
            this->cookieManagerToolStripMenuItem, 
            this->clearCacheToolStripMenuItem, 
            (gcnew System::Windows::Forms::ToolStripSeparator())
        });
        this->settingsToolStripMenuItem->Name = L"settingsToolStripMenuItem";
        this->settingsToolStripMenuItem->Size = System::Drawing::Size(61, 20);
        this->settingsToolStripMenuItem->Text = L"Settings";
        this->controlToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->acceleratorKeysToolStripMenuItem,
            this->allowExternalDropMenuItem, 
            (gcnew System::Windows::Forms::ToolStripSeparator()),
            this->serverCertificateErrorToolStripMenuItem,
            this->toggleDefaultScriptDialogsMenuItem
        });
        this->controlToolStripMenuItem->Name = L"controlToolStripMenuItem";
        this->controlToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->controlToolStripMenuItem->Text = L"Settings";
        // 
        // acceleratorKeysToolStripMenuItem
        // 
        this->acceleratorKeysToolStripMenuItem->CheckOnClick = true;
        this->acceleratorKeysToolStripMenuItem->Checked = true;
        this->acceleratorKeysToolStripMenuItem->Name = L"acceleratorKeysToolStripMenuItem";
        this->acceleratorKeysToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->acceleratorKeysToolStripMenuItem->Text = L"Accelerator Keys";
        //
        // allowExternalDropMenuItem
        //
        this->allowExternalDropMenuItem->Name = L"allowExternalDropMenuItem";
        this->allowExternalDropMenuItem->Text = L"Toggle AllowExternalDrop";
        this->allowExternalDropMenuItem->Checked = true;
        this->allowExternalDropMenuItem->CheckOnClick = true;

        // 
        // serverCertificateErrorToolStripMenuItem
        // 
        this->serverCertificateErrorToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
            this->toggleCustomServerCertificateSupportMenuItem, 
            this->clearServerCertificateErrorActionsMenuItem
        });
        this->serverCertificateErrorToolStripMenuItem->Name = L"serverCertificateErrorToolStripMenuItem";
        this->serverCertificateErrorToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->serverCertificateErrorToolStripMenuItem->Text = L"Server Certificate Error";
        // 
        // toggleCustomServerCertificateSupportMenuItem
        // 
        this->toggleCustomServerCertificateSupportMenuItem->Name = L"toggleCustomServerCertificateSupportMenuItem";
        this->toggleCustomServerCertificateSupportMenuItem->Text = L"Toggle Custom Server Certificate Support";
        this->toggleCustomServerCertificateSupportMenuItem->CheckOnClick = true;
        // 
        // clearServerCertificateErrorActionsToolStripMenuItem
        // 
        this->clearServerCertificateErrorActionsMenuItem->Name = L"clearServerCertificateErrorActionsToolStripMenuItem";
        this->clearServerCertificateErrorActionsMenuItem->Text = L"Clear Server Certificate Error Actions";
        //
        // setUsersAgentMenuItem
        //
        this->setUsersAgentMenuItem->Name = L"setUsersAgentMenuItem";
        this->setUsersAgentMenuItem->Text = L"Set Users Agent";  
        //
        // toggleDefaultScriptDialogsMenuItem
        //        
        this->toggleDefaultScriptDialogsMenuItem->Name = L"toggleDefaultScriptDialogsMenuItem";
        this->toggleDefaultScriptDialogsMenuItem->Text = L"Toggle Default Script Dialogs";
        this->toggleDefaultScriptDialogsMenuItem->Checked = true;
        this->toggleDefaultScriptDialogsMenuItem->CheckOnClick = true;



        this->cookieManagerToolStripMenuItem->Name = L"cookieManagerToolStripMenuItem";
        this->cookieManagerToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->cookieManagerToolStripMenuItem->Text = L"Cookie Manager";
        this->clearCacheToolStripMenuItem->Name = L"clearCacheToolStripMenuItem";
        this->clearCacheToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->clearCacheToolStripMenuItem->Text = L"Clear Cache";
        this->viewToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
            this->toggleVisibilityToolStripMenuItem,
                this->zoomToolStripMenuItem, this->backgroundColorToolStripMenuItem, this->devToolsToolStripMenuItem, this->viewSourceToolStripMenuItem
        });
        this->viewToolStripMenuItem->Name = L"viewToolStripMenuItem";
        this->viewToolStripMenuItem->Size = System::Drawing::Size(44, 20);
        this->viewToolStripMenuItem->Text = L"View";
        this->zoomToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(9) {
            this->zoomInToolStripMenuItem,
                this->zoomOutToolStripMenuItem, this->zoomResetToolStripMenuItem, (gcnew System::Windows::Forms::ToolStripSeparator()), this->zoom50ToolStripMenuItem,
                this->zoom75ToolStripMenuItem, this->zoom100ToolStripMenuItem, this->zoom125ToolStripMenuItem, this->zoom150ToolStripMenuItem
        });
        this->zoomToolStripMenuItem->Name = L"zoomToolStripMenuItem";
        this->zoomToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomToolStripMenuItem->Text = L"Zoom";
        this->zoomInToolStripMenuItem->Name = L"zoomInToolStripMenuItem";
        this->zoomInToolStripMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::Oemplus));
        this->zoomInToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomInToolStripMenuItem->Text = L"Zoom In";
        this->zoomOutToolStripMenuItem->Name = L"zoomOutToolStripMenuItem";
        this->zoomOutToolStripMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::OemMinus));
        this->zoomOutToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoomOutToolStripMenuItem->Text = L"Zoom Out";
        this->zoomResetToolStripMenuItem->Name = L"zoomResetToolStripMenuItem";
        this->zoomResetToolStripMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::D0));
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
        this->zoom100ToolStripMenuItem->Tag = 1;
        this->zoom125ToolStripMenuItem->Name = L"zoom125ToolStripMenuItem";
        this->zoom125ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom125ToolStripMenuItem->Text = L"125%";
        this->zoom125ToolStripMenuItem->Tag = 1.25;
        this->zoom150ToolStripMenuItem->Name = L"zoom150ToolStripMenuItem";
        this->zoom150ToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->zoom150ToolStripMenuItem->Text = L"150%";
        this->zoom150ToolStripMenuItem->Tag = 1.5;
        this->backgroundColorToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
            this->whiteBackgroundToolStripMenuItem,
                this->blackBackgroundToolStripMenuItem, this->blueBackgroundToolStripMenuItem, this->transparentBackgroundToolStripMenuItem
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
        this->toggleVisibilityToolStripMenuItem->CheckOnClick = true;
        this->toggleVisibilityToolStripMenuItem->Checked = true;
        this->toggleVisibilityToolStripMenuItem->Name = L"toggleVisibilityToolStripMenuItem";
        this->toggleVisibilityToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->toggleVisibilityToolStripMenuItem->Text = L"Toggle Visibility";
        this->viewSourceToolStripMenuItem->Name = L"viewSourceToolStripMenuItem";
        this->viewSourceToolStripMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::U));
        this->viewSourceToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->viewSourceToolStripMenuItem->Text = L"View Source";
        //
        // scriptToolStripMenuItem
        //        
        this->scriptToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
            this->injectScriptMenuItem, this->injectScriptIntoFrameMenuItem, this->addHostObjectToolStripMenuItem
        });
        this->scriptToolStripMenuItem->Name = L"scriptToolStripMenuItem";
        this->scriptToolStripMenuItem->Size = System::Drawing::Size(49, 20);
        this->scriptToolStripMenuItem->Text = L"Script";
        // 
        // injectScriptMenuItem
        // 
        this->injectScriptMenuItem->Name = L"injectScriptMenuItem";
        this->injectScriptMenuItem->Size = System::Drawing::Size(207, 22);
        this->injectScriptMenuItem->Text = L"Inject Script";
        // 
        // injectScriptIntoFrameMenuItem
        // 
        this->injectScriptIntoFrameMenuItem->Name = L"injectScriptIntoFrameMenuItem";
        this->injectScriptIntoFrameMenuItem->Size = System::Drawing::Size(207, 22);
        this->injectScriptIntoFrameMenuItem->Text = L"Inject Script Into Frame";
        this->addHostObjectToolStripMenuItem->Name = L"addHostObjectToolStripMenuItem";
        this->addHostObjectToolStripMenuItem->Size = System::Drawing::Size(180, 22);
        this->addHostObjectToolStripMenuItem->Text = L"Add Host Object";
        this->scenarioToolStripMenuItem->Name = L"scenarioToolStripMenuItem";
        this->scenarioToolStripMenuItem->Size = System::Drawing::Size(64, 20);
        this->scenarioToolStripMenuItem->Text = L"Scenario";
        // 建立 Scenario 子選單項目
        this->AuthenticationMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clearBrowsingDataToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->clientCertificateRequestToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->cookieManagementToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->addRemoteObjectToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->domContentLoadedToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->navigateWithWebResourceRequestToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->webMessageToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // 設定 Scenario 選單項目
        this->scenarioToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^ >(8) {
            this->AuthenticationMenuItem,
                this->clearBrowsingDataToolStripMenuItem,
                this->clientCertificateRequestToolStripMenuItem,
                this->cookieManagementToolStripMenuItem,
                this->addRemoteObjectToolStripMenuItem,
                this->domContentLoadedToolStripMenuItem,
                this->navigateWithWebResourceRequestToolStripMenuItem,
                this->webMessageToolStripMenuItem
        });

        // Clear Browsing Data
        this->clearBrowsingDataToolStripMenuItem->Name = L"clearBrowsingDataToolStripMenuItem";
        this->clearBrowsingDataToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->clearBrowsingDataToolStripMenuItem->Text = L"Clear Browsing Data";

        // Client Certificate Request
        this->clientCertificateRequestToolStripMenuItem->Name = L"clientCertificateRequestToolStripMenuItem";
        this->clientCertificateRequestToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->clientCertificateRequestToolStripMenuItem->Text = L"Client Certificate Request";

        // Cookie Management
        this->cookieManagementToolStripMenuItem->Name = L"cookieManagementToolStripMenuItem";
        this->cookieManagementToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->cookieManagementToolStripMenuItem->Text = L"Cookie Management";

        // Add Remote Object
        this->addRemoteObjectToolStripMenuItem->Name = L"addRemoteObjectToolStripMenuItem";
        this->addRemoteObjectToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->addRemoteObjectToolStripMenuItem->Text = L"Add Remote Object";

        // DOM Content Loaded
        this->domContentLoadedToolStripMenuItem->Name = L"domContentLoadedToolStripMenuItem";
        this->domContentLoadedToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->domContentLoadedToolStripMenuItem->Text = L"DOM Content Loaded";

        // Navigate with WebResourceRequest
        this->navigateWithWebResourceRequestToolStripMenuItem->Name = L"navigateWithWebResourceRequestToolStripMenuItem";
        this->navigateWithWebResourceRequestToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->navigateWithWebResourceRequestToolStripMenuItem->Text = L"Navigate with WebResourceRequest";

        // Web Message
        this->webMessageToolStripMenuItem->Name = L"webMessageToolStripMenuItem";
        this->webMessageToolStripMenuItem->Size = System::Drawing::Size(280, 22);
        this->webMessageToolStripMenuItem->Text = L"Web Message";


        //
        // audioToolStripMenuItem
        //
        this->audioToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^ >(1) {
            this->toggleMuteStateStripMenuItem
        });
        this->audioToolStripMenuItem->Name = L"audioToolStripMenuItem";
        this->audioToolStripMenuItem->Text = L"Audio";
        //
        // toggleMuteStateStripMenuItem
        //
        this->toggleMuteStateStripMenuItem->Name = L"toggleMuteStateToolStripMenuItem";
        this->toggleMuteStateStripMenuItem->Text = L"Toggle Mute State";
        this->toggleMuteStateStripMenuItem->Checked = true;
        this->toggleMuteStateStripMenuItem->CheckOnClick = true;
        //
        // helpToolStripMenuItem
        //
        this->helpToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
            this->aboutToolStripMenuItem,
                (gcnew System::Windows::Forms::ToolStripSeparator()), this->openWebView2DevToolsToolStripMenuItem
        });
        this->helpToolStripMenuItem->Name = L"helpToolStripMenuItem";
        this->helpToolStripMenuItem->Text = L"Help";
        //
        // aboutToolStripMenuItem
        //
        this->aboutToolStripMenuItem->Name = L"aboutToolStripMenuItem";
        this->aboutToolStripMenuItem->Text = L"About";
        //
        // AuthenticationMenuItem
        //
        this->AuthenticationMenuItem->Name = L"authenticationToolStripMenuItem";
        this->AuthenticationMenuItem->Text = L"Authentication";



        this->openWebView2DevToolsToolStripMenuItem->Name = L"openWebView2DevToolsToolStripMenuItem";
        this->openWebView2DevToolsToolStripMenuItem->Size = System::Drawing::Size(200, 22);
        this->openWebView2DevToolsToolStripMenuItem->Text = L"Open WebView2 DevTools";
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 12);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(1000, 800);
        this->Controls->Add(this->webView2Control);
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
        if (this->webView2Control != nullptr)
        {
            try
            {
                this->webView2Control->EnsureCoreWebView2Async(nullptr, nullptr);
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
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            UpdateNavButtons();
        }
    }

    void Form1::UpdateNavButtons()
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->btnBack->Enabled = this->webView2Control->CoreWebView2->CanGoBack;
            this->btnForward->Enabled = this->webView2Control->CoreWebView2->CanGoForward;
        }
    }

    void Form1::WebView_CoreWebView2InitializationCompleted(Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e)
    {
        if (e->IsSuccess)
        {
            // 註冊額外事件
            this->webView2Control->CoreWebView2->DocumentTitleChanged += gcnew EventHandler<Object^>(this, &Form1::WebView_DocumentTitleChanged);
            this->webView2Control->CoreWebView2->WindowCloseRequested += gcnew EventHandler<Object^>(this, &Form1::WebView_WindowCloseRequested);
            this->webView2Control->CoreWebView2->NewWindowRequested += gcnew EventHandler<CoreWebView2NewWindowRequestedEventArgs^>(this, &Form1::WebView_NewWindowRequested);

            // 導航到預設頁面
            this->webView2Control->CoreWebView2->Navigate("https://appassets.example/AppStartPage.html");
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

    void Form1::WebView_ServerCertificateErrorDetected(Object^ sender, CoreWebView2ServerCertificateErrorDetectedEventArgs^ e)
    {
        if (m_isCustomCertificateHandlingEnabled)
        {
            auto deferral = e->GetDeferral();

            String^ message = "The server's certificate is not trusted.\n";
            message += "Error status: " + e->ErrorStatus.ToString() + "\n";
            message += "Request URI: " + e->RequestUri + "\n\n";
            message += "Do you want to allow the connection?";

            auto result = MessageBox::Show(this, message, "Certificate Error", MessageBoxButtons::YesNoCancel, MessageBoxIcon::Warning);

            if (result == System::Windows::Forms::DialogResult::Yes)
            {
                e->Action = safe_cast<Microsoft::Web::WebView2::Core::CoreWebView2ServerCertificateErrorAction>(1); // Allow
            }
            else if (result == System::Windows::Forms::DialogResult::No)
            {
                e->Action = safe_cast<Microsoft::Web::WebView2::Core::CoreWebView2ServerCertificateErrorAction>(2); // Cancel
            }
            else // Cancel
            {
                e->Action = safe_cast<Microsoft::Web::WebView2::Core::CoreWebView2ServerCertificateErrorAction>(0); // Default
            }

            deferral->Complete();
        }
        // If m_isCustomCertificateHandlingEnabled is false, we do nothing,
        // and the default behavior (blocking the navigation) will occur.
    }



    void Form1::WebView_SourceChanged(Object^ sender, CoreWebView2SourceChangedEventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->txtAddress->Text = this->webView2Control->Source->AbsoluteUri;
        }
    }

    void Form1::WebView_DocumentTitleChanged(Object^ sender, Object^ e)
    {
        this->Text = this->webView2Control->CoreWebView2->DocumentTitle;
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
        e->NewWindow = newForm->webView2Control->CoreWebView2;
    }

    // 導航按鈕事件
    void Form1::btnBack_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr && this->webView2Control->CoreWebView2->CanGoBack)
        {
            this->webView2Control->CoreWebView2->GoBack();
        }
    }

    void Form1::btnForward_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr && this->webView2Control->CoreWebView2->CanGoForward)
        {
            this->webView2Control->CoreWebView2->GoForward();
        }
    }

    void Form1::btnReload_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->Reload();
        }
    }

    void Form1::btnStop_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->Stop();
        }
    }

    void Form1::btnGo_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr && !String::IsNullOrEmpty(this->txtAddress->Text))
        {
            String^ url = this->txtAddress->Text->Trim();
            if (!url->StartsWith("http://") && !url->StartsWith("https://"))
            {
                url = "https://" + url;
            }
            this->webView2Control->CoreWebView2->Navigate(url);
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

    void Form1::closeWebViewToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control != nullptr)
        {
            this->Controls->Remove(this->webView2Control);
            delete this->webView2Control;
            this->webView2Control = nullptr;
            this->createWebViewToolStripMenuItem->Enabled = true;
        }
    }

    void Form1::createWebViewToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        // 1. 如果已經存在 WebView2，先清理舊的
        if (this->webView2Control != nullptr && this->webView2Control->CoreWebView2 != nullptr)
        {
            try
            {
                // 獲取瀏覽器進程 ID
                unsigned int processId = this->webView2Control->CoreWebView2->BrowserProcessId;

                // 移除並釋放控制項
                this->Controls->Remove(this->webView2Control);
                delete this->webView2Control;  // 相當於 Dispose()
                this->webView2Control = nullptr;

                // 強制關閉瀏覽器進程
                EnsureProcessIsClose(processId);
            }
            catch (System::Exception^ ex)
            {
                System::Diagnostics::Debug::WriteLine("Error cleaning up WebView2: " + ex->Message);
            }
        }

        // 2. 建立新的 WebView2 控制項
        this->webView2Control = gcnew Microsoft::Web::WebView2::WinForms::WebView2();
        this->webView2Control->AllowExternalDrop = true;
        this->webView2Control->CreationProperties = nullptr;
        this->webView2Control->DefaultBackgroundColor = System::Drawing::Color::Transparent;  // 注意：透明背景
        this->webView2Control->Dock = System::Windows::Forms::DockStyle::Fill;
        this->webView2Control->Location = System::Drawing::Point(0, 49);
        this->webView2Control->Name = L"webView";
        this->webView2Control->Size = System::Drawing::Size(1000, 728);
        this->webView2Control->TabIndex = 0;
        this->webView2Control->ZoomFactor = 1;

        // 3. 加入到表單並初始化
        this->Controls->Add(this->webView2Control);
        this->webView2Control->BringToFront();

        // 4. 重新初始化和調整大小
        InitializeAsync();
        HandleResize();  // 需要實作這個方法

        this->createWebViewToolStripMenuItem->Enabled = false;
    }

    void Form1::newWindowWithOptionsToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        NewWindowOptionsDialog^ dialog = gcnew NewWindowOptionsDialog();
        if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            CoreWebView2CreationProperties^ creationProperties = gcnew CoreWebView2CreationProperties();
            creationProperties->IsInPrivateModeEnabled = dialog->IsInPrivate;

            if (!String::IsNullOrEmpty(dialog->UserDataFolder))
            {
                creationProperties->UserDataFolder = dialog->UserDataFolder;
            }
            if (!String::IsNullOrEmpty(dialog->Language))
            {
                creationProperties->Language = dialog->Language;
            }
            if (!String::IsNullOrEmpty(dialog->ProfileName))
            {
                creationProperties->ProfileName = dialog->ProfileName;
            }

            // 使用新的建構函式建立 Form1
            Form1^ newForm = gcnew Form1(creationProperties);
            newForm->Show();
        }
    }

    void Form1::createNewThreadToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        // 在新執行緒中建立並執行新表單
        System::Threading::Thread^ newThread = gcnew System::Threading::Thread(gcnew System::Threading::ThreadStart(&Form1::RunNewFormInThread));
        newThread->SetApartmentState(System::Threading::ApartmentState::STA); // 對於 WinForms 必須是單一執行緒公寓
        newThread->Start();
    }


    // 輔助方法：強制關閉進程
    void Form1::EnsureProcessIsClose(unsigned int pid)
    {
        try
        {
            System::Diagnostics::Process^ process = System::Diagnostics::Process::GetProcessById((int)pid);
            process->Kill();
            process->WaitForExit(3000);  // 等待 3 秒
        }
        catch (System::ArgumentException^)
        {
            // 進程已經退出
        }
        catch (System::Exception^ ex)
        {
            System::Diagnostics::Debug::WriteLine("Failed to kill process: " + ex->Message);
        }
    }

    void Form1::HandleResize()
    {
        if (this->webView2Control == nullptr)
            return;

        // 調整 WebView2 的大小
        // C#: webView2Control.Size = this.ClientSize - new System.Drawing.Size(webView2Control.Location);
        System::Drawing::Size newSize = System::Drawing::Size(
            this->ClientSize.Width - this->webView2Control->Location.X,
            this->ClientSize.Height - this->webView2Control->Location.Y
        );
        this->webView2Control->Size = newSize;

        // 移動 Events 按鈕 (如果有的話)
        //if (this->btnEvents != nullptr)
        //{
        //    this->btnEvents->Left = this->ClientSize.Width - this->btnEvents->Width;
        //}

        // 移動 Go 按鈕
        //if (this->btnGo != nullptr && this->btnEvents != nullptr)
        //{
        //    this->btnGo->Left = this->btnEvents->Left - this->btnGo->Size.Width;
        //}

        //// 調整 URL 文字框的寬度
        //if (this->txtAddress != nullptr && this->btnGo != nullptr)
        //{
        //    this->txtAddress->Width = this->btnGo->Left - this->txtAddress->Left;
        //}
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
        if (this->webView2Control->CoreWebView2 != nullptr)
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
                    auto printSettings = this->webView2Control->CoreWebView2->Environment->CreatePrintSettings();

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
                    auto task = this->webView2Control->CoreWebView2->PrintToPdfAsync(saveDialog->FileName, printSettings);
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

    void Form1::OnPrintToPdfCompleted(Task<bool>^ task)
    {
        bool success = false;
        String^ message;

        try
        {
            success = task->Result;
            message = success ? "PDF saved successfully!" : "Failed to save PDF.";
        }
        catch (System::Exception^ ex)
        {
            message = "Error saving PDF: " + ex->Message;
        }

        // 在 UI 執行緒中顯示結果
        this->Invoke(gcnew Action<String^>(this, &Form1::ShowPdfResult), message);
    }

    // Get Document Title 功能實現
    void Form1::getDocumentTitleToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            String^ title = this->webView2Control->CoreWebView2->DocumentTitle;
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
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            String^ userDataFolder = this->webView2Control->CoreWebView2->Environment->UserDataFolder;
            MessageBox::Show("User Data Folder: " + userDataFolder, "Get User Data Folder",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show("WebView2 is not initialized.", "Error",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    // Process 選單事件
    void Form1::showBrowserProcessInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            //this->webView->CoreWebView2->OpenBrowserProcessTaskManager();
            //var browserInfo = this.webView2Control.CoreWebView2.BrowserProcessId;
            //MessageBox.Show(this, "Browser ID: " + browserInfo.ToString(), "Process ID");
            System::UInt32 browserInfo = this->webView2Control->CoreWebView2->BrowserProcessId;
            MessageBox::Show("Browser ID: " + browserInfo, "Process ID");
        }
    }

    void Form1::crashBrowserProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->Navigate("edge://inducebrowsercrashforrealz");
        }
    }

    void Form1::crashRendererProcessToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->CallDevToolsProtocolMethodAsync("Page.crash", "{}");
        }
    }

    void Form1::showPerformanceInfoToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            //System::UInt32 processId = WebViewEnvironment->GetProcessInfos();
            auto processInfoList = this->webView2Control->CoreWebView2->Environment->GetProcessInfos();
            System::UInt32 processListCount = processInfoList->Count;
            String^ message;
            if (processListCount == 0)
            {
                message = gcnew String("No process found.");
            }
            else
            {
                message = gcnew String(processListCount.ToString() + " processes found:\n\n");
                for (int i = 0; i < processListCount; ++i)
                {
                    int processId = safe_cast<int>(processInfoList[i]->ProcessId);
                    CoreWebView2ProcessKind processKind = processInfoList[i]->Kind;
                    System::Diagnostics::Process^ proc = System::Diagnostics::Process::GetProcessById(processId);
                    __int64 memoryInBytes = proc->PrivateMemorySize64;
                    __int64 b2kb = memoryInBytes / 1024;
                    
                    message = String::Concat(message, 
                        "Process ID: ", processId.ToString(), 
                        ", Process Kind: ", processKind.ToString(),
                        ", Memory Usage: ", b2kb.ToString(), " KB\n");
                }
            }
            MessageBox::Show(message, "Process Info");

            // 這裡可以根據需求顯示性能資訊，例如使用 DevTools Protocol 獲取
            // 由於沒有直接的 API 顯示性能視窗，這裡可以開啟 DevTools 或顯示一個訊息
            //MessageBox::Show("Performance information can be viewed in Developer Tools (F12).", "Performance Info",
            //    MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    // Control 選單事件
    void Form1::acceleratorKeysToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            bool enabled = this->acceleratorKeysToolStripMenuItem->Checked;
            // 設定快速鍵啟用狀態
            this->webView2Control->CoreWebView2->Settings->AreDefaultContextMenusEnabled = enabled;
            this->webView2Control->CoreWebView2->Settings->AreDevToolsEnabled = enabled;
        }
    }

    void Form1::allowExternalDropMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        this->webView2Control->AllowExternalDrop = this->allowExternalDropMenuItem->Checked;
    }

    // View 選單事件
    void Form1::zoomInToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            double currentZoom = this->webView2Control->ZoomFactor;
            SetZoomLevel(Math::Min(currentZoom * 1.25, 3.0));
        }
    }

    void Form1::zoomOutToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            double currentZoom = this->webView2Control->ZoomFactor;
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

    // Clear Browsing Data 功能
    void Form1::clearBrowsingDataToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            //try
            //{
            //    // 使用完整的命名空間
            //    Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds dataKinds = 
            //        Microsoft::Web::WebView2::Core::CoreWebView2BrowsingDataKinds::All;
            //    
            //    auto profile = this->webView->CoreWebView2->Profile;
            //    auto task = profile->ClearBrowsingDataAsync(dataKinds);
            //    
            //    task->ContinueWith(gcnew Action<Task^>(this, &Form1::OnClearBrowsingDataCompleted));
            //}
            //catch (System::Exception^ ex)
            //{
            //    MessageBox::Show("Failed to clear browsing data: " + ex->Message, 
            //                   "Error", 
            //                   MessageBoxButtons::OK, 
            //                   MessageBoxIcon::Error);
            //}
        }
    }



    void Form1::OnClearBrowsingDataCompleted(Task^ task)
    {
        this->BeginInvoke(gcnew MethodInvoker(this, &Form1::InvokeShowBrowsingDataClearComplete));
    }
    void Form1::InvokeShowBrowsingDataClearComplete()
    {
        MessageBox::Show("Browsing data has been cleared successfully.",
            "Clear Browsing Data",
            MessageBoxButtons::OK,
            MessageBoxIcon::Information);
    }


    // DOM Content Loaded 功能
    void Form1::WebView_DOMContentLoaded(Object^ sender, CoreWebView2DOMContentLoadedEventArgs^ e)
    {
        this->BeginInvoke(gcnew MethodInvoker(this, &Form1::InvokeShowDOMContentLoaded));
    }

    void Form1::InvokeShowDOMContentLoaded()
    {
        this->statusLabel->Text = "DOM Content Loaded for: " + this->webView2Control->Source->Host;
    }

    // Web Message 功能
    void Form1::WebView_WebMessageReceived(Object^ sender, CoreWebView2WebMessageReceivedEventArgs^ e)
    {
        String^ message = e->TryGetWebMessageAsString();
        this->BeginInvoke(gcnew Action<String^>(this, &Form1::InvokeShowWebMessage), message);
    }

    void Form1::InvokeShowWebMessage(String^ message)
    {
        MessageBox::Show("Received message from web page:\n\n" + message,
            "Web Message Received",
            MessageBoxButtons::OK,
            MessageBoxIcon::Information);
    }

    // Authentication 功能
    void Form1::authenticationToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            // 註冊基本驗證事件
            this->webView2Control->CoreWebView2->BasicAuthenticationRequested += gcnew EventHandler<CoreWebView2BasicAuthenticationRequestedEventArgs^>(this, &Form1::WebView_BasicAuthenticationRequested);

            MessageBox::Show(
                "Basic Authentication handler has been registered.\n" +
                "Navigate to a site requiring authentication to test this feature.",
                "Authentication",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
    }

    void Form1::WebView_BasicAuthenticationRequested(Object^ sender, CoreWebView2BasicAuthenticationRequestedEventArgs^ e)
    {
        // 顯示認證對話框
        String^ prompt = "Please enter credentials for: " + e->Uri + "\nRealm: " + e->Challenge;
        String^ username = ShowInputDialog("Username:", "Authentication Required", "");

        if (!String::IsNullOrEmpty(username))
        {
            String^ password = ShowInputDialog("Password:", "Authentication Required", "");
            if (!String::IsNullOrEmpty(password))
            {
                e->Response->UserName = username;
                e->Response->Password = password;
            }
        }
    }

    // Client Certificate Request 功能
    void Form1::clientCertificateRequestToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            // 註冊客戶端證書請求事件
            this->webView2Control->CoreWebView2->ClientCertificateRequested += gcnew EventHandler<CoreWebView2ClientCertificateRequestedEventArgs^>(this, &Form1::WebView_ClientCertificateRequested);

            MessageBox::Show(
                "Client Certificate handler has been registered.\n" +
                "Navigate to a site requiring client certificates to test this feature.",
                "Client Certificate Request",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
    }

    void Form1::WebView_ClientCertificateRequested(Object^ sender, CoreWebView2ClientCertificateRequestedEventArgs^ e)
    {
        auto certificateList = e->MutuallyTrustedCertificates;

        if (certificateList->Count > 0)
        {
            // 簡單選擇第一個可用證書
            e->SelectedCertificate = certificateList[0];
            e->Handled = true;

            String^ certInfo = "Using certificate: " + certificateList[0]->Subject;
            MessageBox::Show(certInfo, "Client Certificate Selected",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
        else
        {
            e->Handled = true;
            MessageBox::Show("No client certificates available.",
                "Client Certificate Request",
                MessageBoxButtons::OK,
                MessageBoxIcon::Warning);
        }
    }

    // Add Remote Object 功能
// 使用 Dictionary 作為主機物件
    void Form1::addRemoteObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            try
            {
                // 創建字典作為主機物件
                auto hostDict = gcnew System::Collections::Generic::Dictionary<String^, Object^>();
                hostDict["Initialized"] = System::DateTime::Now.ToString();
                hostDict["MessageCount"] = 0;

                // 添加到 WebView2
                this->webView2Control->CoreWebView2->AddHostObjectToScript("hostData", hostDict);

                String^ script =
                    "try {" +
                    "  console.log('Host data dictionary available');" +
                    "  console.log('Initialized: ' + hostData.Initialized);" +
                    "  window.incrementMessageCount = function() {" +
                    "    hostData.MessageCount = (hostData.MessageCount || 0) + 1;" +
                    "    console.log('Message count: ' + hostData.MessageCount);" +
                    "    return hostData.MessageCount;" +
                    "  };" +
                    "} catch (e) {" +
                    "  console.error('Error with host data:', e);" +
                    "}";

                this->webView2Control->CoreWebView2->ExecuteScriptAsync(script);

                MessageBox::Show(
                    "Host data dictionary has been added to the script context.\n" +
                    "Available as 'hostData' with properties:\n" +
                    " - Initialized\n" +
                    " - MessageCount\n\n" +
                    "Also available: window.incrementMessageCount() function",
                    "Add Remote Object",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Information);
            }
            catch (System::Exception^ ex)
            {
                MessageBox::Show("Failed to add host object: " + ex->Message,
                    "Add Remote Object",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error);
            }
        }
    }

    // DOM Content Loaded 功能
    void Form1::domContentLoadedToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            // 註冊 DOM 載入完成事件
            this->webView2Control->CoreWebView2->DOMContentLoaded += gcnew EventHandler<CoreWebView2DOMContentLoadedEventArgs^>(this, &Form1::WebView_DOMContentLoaded);

            MessageBox::Show(
                "DOM Content Loaded handler has been registered.\n" +
                "Navigate to see when DOM loading completes.",
                "DOM Content Loaded",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
    }

    // Navigate with WebResourceRequest 功能
// 使用字串格式的額外標頭
    void Form1::navigateWithWebResourceRequestToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            String^ url = ShowInputDialog("Enter URL:", "Navigate with WebResourceRequest", "https://www.microsoft.com");

            if (!String::IsNullOrEmpty(url))
            {
                try
                {
                    // 創建格式化的標頭字串
                    String^ additionalHeaders =
                        "X-Custom-Header: WebView2-Sample\r\n" +
                        "User-Agent: WebView2CppCliBrowser/1.0\r\n" +
                        "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8\r\n" +
                        "Accept-Language: en-US,en;q=0.9";

                    // 將標頭字串提供給 CreateWebResourceRequest
                    auto environment = this->webView2Control->CoreWebView2->Environment;
                    auto request = environment->CreateWebResourceRequest(url, "GET", nullptr, additionalHeaders);

                    this->webView2Control->CoreWebView2->NavigateWithWebResourceRequest(request);
                }
                catch (System::Exception^ ex)
                {
                    MessageBox::Show("Failed to navigate with WebResourceRequest: " + ex->Message,
                        "Navigation Error",
                        MessageBoxButtons::OK,
                        MessageBoxIcon::Error);
                }
            }
        }
    }

    // Cookie Management 功能
    void Form1::cookieManagementToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            try
            {
                // 確保 CookieManager 可用
                if (this->webView2Control->CoreWebView2->CookieManager == nullptr)
                {
                    MessageBox::Show("CookieManager is not available.", 
                                   "Error", 
                                   MessageBoxButtons::OK, 
                                   MessageBoxIcon::Error);
                    return;
                }
                
                // 使用目前的網頁 URI
                System::String^ uri = this->webView2Control->Source->AbsoluteUri;
                if (String::IsNullOrEmpty(uri) || uri->StartsWith("about:"))
                {
                    uri = "https://www.example.com";
                }
                
                // 執行非同步作業並等待結果
                auto task = this->webView2Control->CoreWebView2->CookieManager->GetCookiesAsync(uri);
                
                // 使用 Wait 等待完成後處理
                task->Wait();
                
                if (task->IsCompleted && !task->IsFaulted)
                {
                    auto cookies = task->Result;
                    System::String^ cookieInfo = "Found " + cookies->Count + " cookies:\n\n";
                    
                    for each(auto cookie in cookies)
                    {
                        cookieInfo += "Name: " + cookie->Name + "\n";
                        cookieInfo += "Value: " + (cookie->Value->Length > 50 ? 
                            cookie->Value->Substring(0, 47) + "..." : cookie->Value) + "\n";
                        cookieInfo += "Domain: " + cookie->Domain + "\n";
                        cookieInfo += "Path: " + cookie->Path + "\n\n";
                    }
                    
                    MessageBox::Show(cookieInfo, "Cookie Management", 
                                   MessageBoxButtons::OK, 
                                   MessageBoxIcon::Information);
                }
                else if (task->IsFaulted)
                {
                    MessageBox::Show("Failed to get cookies: " + task->Exception->Message, 
                                   "Error", 
                                   MessageBoxButtons::OK, 
                                   MessageBoxIcon::Error);
                }
            }
            catch (System::Exception^ ex)
            {
                MessageBox::Show("Failed to get cookies: " + ex->Message, 
                               "Cookie Management", 
                               MessageBoxButtons::OK, 
                               MessageBoxIcon::Error);
            }
        }
    }

    // 處理取得 Cookies 的結果
    void Form1::OnGetCookiesCompleted(Task<System::Collections::Generic::IList<Microsoft::Web::WebView2::Core::CoreWebView2Cookie^>^>^ task)
    {
        try
        {
            // 轉到 UI 執行緒
            if (this->InvokeRequired)
            {
                this->BeginInvoke(gcnew Action<Task<System::Collections::Generic::IList<Microsoft::Web::WebView2::Core::CoreWebView2Cookie^>^>^>(this, &Form1::OnGetCookiesCompleted), task);
                return;
            }
            
            // 檢查任務狀態
            if (task->IsFaulted)
            {
                System::Exception^ ex = task->Exception;
                while (ex != nullptr)
                {
                    if (ex->InnerException != nullptr)
                    {
                        ex = ex->InnerException;
                    }
                    else
                    {
                        break;
                    }
                }
                ShowCookieInfo("Failed to get cookies: " + ex->Message);
                return;
            }
            
            if (task->IsCanceled)
            {
                ShowCookieInfo("Get cookies operation was canceled.");
                return;
            }
            
            // 處理成功結果
            auto cookies = task->Result;
            System::String^ cookieInfo = "Found " + cookies->Count + " cookies:\n\n";
            
            for each(Microsoft::Web::WebView2::Core::CoreWebView2Cookie^ cookie in cookies)
            {
                cookieInfo += "Name: " + cookie->Name + "\n";
                cookieInfo += "Value: " + (cookie->Value->Length > 50 ? 
                    cookie->Value->Substring(0, 47) + "..." : cookie->Value) + "\n";
                cookieInfo += "Domain: " + cookie->Domain + "\n";
                cookieInfo += "Path: " + cookie->Path + "\n";
                cookieInfo += "Expires: " +
                    (cookie->Expires == System::DateTime::MinValue ? "Session" : cookie->Expires.ToString()) + "\n";

                cookieInfo += "Is HttpOnly: " + (cookie->IsHttpOnly ? "Yes" : "No") + "\n";
                cookieInfo += "Is Secure: " + (cookie->IsSecure ? "Yes" : "No") + "\n\n";
            }
            
            ShowCookieInfo(cookieInfo);
        }
        catch (System::Exception^ ex)
        {
            ShowCookieInfo("Exception: " + ex->Message);
        }
    }


    // 顯示 Cookie 資訊
    void Form1::ShowCookieInfo(String^ cookieInfo)
    {
        MessageBox::Show(cookieInfo, 
                        "Cookie Management", 
                        MessageBoxButtons::OK, 
                        MessageBoxIcon::Information);
    }

    // Web Message 功能
    void Form1::webMessageToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            // 註冊 Web 訊息接收事件
            this->webView2Control->CoreWebView2->WebMessageReceived += gcnew EventHandler<CoreWebView2WebMessageReceivedEventArgs^>(this, &Form1::WebView_WebMessageReceived);

            // 注入 JavaScript 來設定訊息傳送
            String^ script =
                "if (typeof window.sendMessageToHost === 'undefined') {" +
                "  window.sendMessageToHost = function(message) {" +
                "    window.chrome.webview.postMessage(message);" +
                "  };" +
                "  console.log('sendMessageToHost function added');" +
                "}";

            this->webView2Control->CoreWebView2->AddWebResourceRequestedFilter("*", CoreWebView2WebResourceContext::All);
            this->webView2Control->CoreWebView2->ExecuteScriptAsync(script);

            MessageBox::Show(
                "Web Message handler has been registered.\n" +
                "Use 'sendMessageToHost(message)' in JavaScript to send messages.",
                "Web Message",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
    }

    void Form1::openWebView2DevToolsToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->OpenDevToolsWindow();
        }
    }

    void Form1::devToolsToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->OpenDevToolsWindow();
        }
    }

    void Form1::viewSourceToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            String^ currentUrl = this->webView2Control->Source->AbsoluteUri;
            // 這裡可以選擇在新視窗中開啟原始碼，或者顯示在訊息框中
            // 例如：MessageBox::Show(currentUrl, "View Source", MessageBoxButtons::OK, MessageBoxIcon::Information);
            // 或者在新視窗中導航到 view-source:URL
            if (this->webView2Control->CoreWebView2 != nullptr)
            {
                this->webView2Control->CoreWebView2->Navigate("view-source:" + currentUrl);
            }
        }
    }

    // Help 選單事件實現
    void Form1::aboutToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        MessageBox::Show("WebView2 Cpp CLI Browser Sample\nVersion 1.0\n\n" +
            "This is a sample application demonstrating the use of Microsoft Edge WebView2 in a C++/CLI Windows Forms application.",
            "About WebView2 Cpp CLI Browser", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    // Script 選單事件
    void Form1::injectScriptMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            String^ script = ShowInputDialog(
                "Enter JavaScript code to inject:",
                "Inject Script",
                "alert('Hello from injected script!');");

            if (!String::IsNullOrEmpty(script))
            {
                this->webView2Control->CoreWebView2->ExecuteScriptAsync(script);
            }
        }
    }

    void Form1::injectScriptIntoFrameMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control == nullptr || this->webView2Control->CoreWebView2 == nullptr)
        {
            return;
        }

        String^ scriptToInject = ShowInputDialog(
            "Enter JavaScript code to inject into a frame:",
            "Inject Script Into Frame",
            "alert('Hello from an injected script in a frame!');");

        if (String::IsNullOrEmpty(scriptToInject))
        {
            return;
        }

        // 使用輔助類別來處理非同步回呼
        FrameScriptInjector^ injector = gcnew FrameScriptInjector();
        injector->parentForm = this;
        injector->scriptToInject = scriptToInject;

        auto task = this->webView2Control->CoreWebView2->CallDevToolsProtocolMethodAsync("Page.getFrameTree", "{}");
        task->ContinueWith(gcnew Action<Task<String^>^>(injector, &FrameScriptInjector::OnGetFrameTreeCompleted));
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

    void Form1::addHostObjectToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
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
    void Form1::setUsersAgentMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            String^ currentUA = this->webView2Control->CoreWebView2->Settings->UserAgent;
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
                this->webView2Control->CoreWebView2->Settings->UserAgent = newUA;
                MessageBox::Show("User Agent updated. Reload page to take effect.", "Information",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    void Form1::cookieManagerToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            MessageBox::Show("Cookie management functionality requires CookieManager API implementation", "Information",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void Form1::clearCacheToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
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

                this->webView2Control->CoreWebView2->Profile->ClearBrowsingDataAsync(kinds);
                MessageBox::Show("Browsing data cleared successfully", "Information",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }
    }

    // Toggle Visibility 功能實作
    void Form1::toggleVisibilityToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control != nullptr)
        {
            bool isVisible = this->toggleVisibilityToolStripMenuItem->Checked;

            // 控制 WebView2 的可見性
            this->webView2Control->Visible = isVisible;

            // 更新狀態列訊息
            if (this->statusLabel != nullptr)
            {
                this->statusLabel->Text = String::Format("WebView2 {0}", isVisible ? "Visible" : "Hidden");
            }
        }
    }

    // 輔助方法
    void Form1::SetZoomLevel(double zoomLevel)
    {
        if (this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->ZoomFactor = zoomLevel;
            UpdateZoomMenuItems(zoomLevel);
        }
    }

    void Form1::SetBackgroundColor(System::Drawing::Color color)
    {
        this->webView2Control->DefaultBackgroundColor = color;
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
        WebView2CppCliBrowser::InputDialog^ dialog = gcnew InputDialog(prompt, title, defaultValue);
        if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            return dialog->InputText;
        }
        return nullptr;
    }



    // Audio 選單事件處理
    void Form1::toggleMuteStateToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView2Control != nullptr && this->webView2Control->CoreWebView2 != nullptr)
        {
            this->webView2Control->CoreWebView2->IsMuted = !this->webView2Control->CoreWebView2->IsMuted;

            MessageBox::Show(
                this->webView2Control->CoreWebView2->IsMuted ? "Mute state will be enabled" : "Mute state will be disabled",
                "Mute",
                MessageBoxButtons::OK,
                MessageBoxIcon::Information
            );
        }
    }
    void Form1::ShowScriptResult(String^ result)
    {
        MessageBox::Show("Script execution result:\n" + result, "JavaScript Result",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void WebView2CppCliBrowser::Form1::ShowPdfResult(String^ message)
    {
        MessageBox::Show(message, "Print to PDF", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
}
