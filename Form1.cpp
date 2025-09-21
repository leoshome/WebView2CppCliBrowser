#include "Form1.h"

namespace WebView2CppCliBrowser {

    Form1::Form1(void)
    {
        InitializeComponent();
        InitializeAsync();

        this->webView->CoreWebView2InitializationCompleted += gcnew EventHandler<CoreWebView2InitializationCompletedEventArgs^>(this, &Form1::WebView_CoreWebView2InitializationCompleted);
        this->webView->NavigationStarting += gcnew EventHandler<CoreWebView2NavigationStartingEventArgs^>(this, &Form1::WebView_NavigationStarting);
        this->webView->NavigationCompleted += gcnew EventHandler<CoreWebView2NavigationCompletedEventArgs^>(this, &Form1::WebView_NavigationCompleted);
        this->webView->SourceChanged += gcnew EventHandler<CoreWebView2SourceChangedEventArgs^>(this, &Form1::WebView_SourceChanged);

        this->btnBack->Click += gcnew EventHandler(this, &Form1::btnBack_Click);
        this->btnForward->Click += gcnew EventHandler(this, &Form1::btnForward_Click);
        this->btnReload->Click += gcnew EventHandler(this, &Form1::btnReload_Click);
        this->btnStop->Click += gcnew EventHandler(this, &Form1::btnStop_Click);
        this->btnGo->Click += gcnew EventHandler(this, &Form1::btnGo_Click);
        this->txtAddress->KeyDown += gcnew KeyEventHandler(this, &Form1::txtAddress_KeyDown);

        // 新增選單項目的事件處理函式
        this->exitToolStripMenuItem->Click += gcnew EventHandler(this, &Form1::exitToolStripMenuItem_Click);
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
        // 舊有的程式碼
        this->components = (gcnew System::ComponentModel::Container());
        this->webView = (gcnew Microsoft::Web::WebView2::WinForms::WebView2());
        this->toolStrip1 = (gcnew System::Windows::Forms::ToolStrip());
        this->btnBack = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnForward = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnReload = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnStop = (gcnew System::Windows::Forms::ToolStripButton());
        this->txtAddress = (gcnew System::Windows::Forms::ToolStripTextBox());
        this->btnGo = (gcnew System::Windows::Forms::ToolStripButton());

        // 新增的選單列程式碼
        this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
        this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
        this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());

        // 表單設定
        this->SuspendLayout();
        //
        // webView
        //
        this->webView->AllowExternalDrop = true;
        this->webView->CreationProperties = nullptr;
        this->webView->DefaultBackgroundColor = System::Drawing::Color::White;
        this->webView->Dock = System::Windows::Forms::DockStyle::Fill;
        this->webView->Location = System::Drawing::Point(0, 0);
        this->webView->Name = L"webView";
        this->webView->Size = System::Drawing::Size(1000, 800);
        this->webView->TabIndex = 0;
        this->webView->ZoomFactor = 1;
        //
        // toolStrip1
        //
        this->toolStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(6) {
            this->btnBack, this->btnForward,
                this->btnReload, this->btnStop, this->txtAddress, this->btnGo
        });
        this->toolStrip1->Location = System::Drawing::Point(0, 24); // 新增選單列後，這裡要下移24點
        this->toolStrip1->Name = L"toolStrip1";
        this->toolStrip1->Size = System::Drawing::Size(1000, 25);
        this->toolStrip1->TabIndex = 1;
        this->toolStrip1->Text = L"toolStrip1";
        //
        // btnBack
        //
        this->btnBack->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnBack->ImageTransparentColor = System::Drawing::Color::Magenta;
        this->btnBack->Name = L"btnBack";
        this->btnBack->Size = System::Drawing::Size(23, 22);
        this->btnBack->Text = L"<--";
        //
        // btnForward
        //
        this->btnForward->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnForward->ImageTransparentColor = System::Drawing::Color::Magenta;
        this->btnForward->Name = L"btnForward";
        this->btnForward->Size = System::Drawing::Size(23, 22);
        this->btnForward->Text = L"-->";
        //
        // btnReload
        //
        this->btnReload->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnReload->ImageTransparentColor = System::Drawing::Color::Magenta;
        this->btnReload->Name = L"btnReload";
        this->btnReload->Size = System::Drawing::Size(23, 22);
        this->btnReload->Text = L"Reload";
        //
        // btnStop
        //
        this->btnStop->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnStop->ImageTransparentColor = System::Drawing::Color::Magenta;
        this->btnStop->Name = L"btnStop";
        this->btnStop->Size = System::Drawing::Size(23, 22);
        this->btnStop->Text = L"Stop";
        //
        // txtAddress
        //
        this->txtAddress->Name = L"txtAddress";
        this->txtAddress->Size = System::Drawing::Size(500, 25);
        //
        // btnGo
        //
        this->btnGo->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
        this->btnGo->ImageTransparentColor = System::Drawing::Color::Magenta;
        this->btnGo->Name = L"btnGo";
        this->btnGo->Size = System::Drawing::Size(23, 22);
        this->btnGo->Text = L"Go";
        //
        // menuStrip1
        //
        this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->fileToolStripMenuItem });
        this->menuStrip1->Location = System::Drawing::Point(0, 0);
        this->menuStrip1->Name = L"menuStrip1";
        this->menuStrip1->Size = System::Drawing::Size(1000, 24);
        this->menuStrip1->TabIndex = 2;
        this->menuStrip1->Text = L"menuStrip1";
        //
        // fileToolStripMenuItem
        //
        this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->exitToolStripMenuItem });
        this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
        this->fileToolStripMenuItem->Size = System::Drawing::Size(43, 20);
        this->fileToolStripMenuItem->Text = L"檔案";
        //
        // exitToolStripMenuItem
        //
        this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
        this->exitToolStripMenuItem->Size = System::Drawing::Size(100, 22);
        this->exitToolStripMenuItem->Text = L"離開";
        //
        // Form1
        //
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 12);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(1000, 800);
        this->Controls->Add(this->webView);
        this->Controls->Add(this->toolStrip1);
        this->Controls->Add(this->menuStrip1);
        this->Name = L"Form1";
        this->Text = L"WebView2 Browser";
        this->ResumeLayout(false);
        this->PerformLayout();

        this->webView->Dock = System::Windows::Forms::DockStyle::Fill;
        this->toolStrip1->Dock = System::Windows::Forms::DockStyle::Top;
        this->menuStrip1->Dock = System::Windows::Forms::DockStyle::Top;

        // 確保工具列在選單列下方
        this->toolStrip1->BringToFront();
    }

    void Form1::InitializeAsync()
    {
        // ... (其他程式碼維持不變)
    }

    void Form1::OnWebViewInitialized(Task^ task)
    {
        // ... (其他程式碼維持不變)
    }

    void Form1::UpdateNavButtons()
    {
        // ... (其他程式碼維持不變)
    }

    void Form1::WebView_CoreWebView2InitializationCompleted(Object^ sender, CoreWebView2InitializationCompletedEventArgs^ e)
    {
        // ... (其他程式碼維持不變)
    }

    void Form1::WebView_NavigationStarting(Object^ sender, CoreWebView2NavigationStartingEventArgs^ e)
    {
        // ... (其他程式碼維持不變)
    }

    void Form1::WebView_NavigationCompleted(Object^ sender, CoreWebView2NavigationCompletedEventArgs^ e)
    {
        // ... (其他程式碼維持不變)
    }

    void Form1::WebView_SourceChanged(Object^ sender, CoreWebView2SourceChangedEventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->txtAddress->Text = this->webView->Source->AbsoluteUri;
        }
    }

    void Form1::btnBack_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
        {
            this->webView->CoreWebView2->GoBack();
        }
    }

    void Form1::btnForward_Click(Object^ sender, EventArgs^ e)
    {
        if (this->webView->CoreWebView2 != nullptr)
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
            String^ url = this->txtAddress->Text;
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

    void Form1::exitToolStripMenuItem_Click(Object^ sender, EventArgs^ e)
    {
        Application::Exit();
    }
}