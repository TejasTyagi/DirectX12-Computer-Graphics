#pragma once

namespace ToolsGUI
{
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class ToolsForm :
        public System::Windows::Forms::Form
    {
    public:
        ToolsForm(void)
        {
            InitializeComponent();
        }

    protected:
        ~ToolsForm()
        {
            if (components)
            {
                delete components;
            }
        }

    public:
        System::Windows::Forms::CheckBox^ checkBoxBackground;
        System::Windows::Forms::CheckBox^ checkBoxSpotlights;

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

        void InitializeComponent(void)
        {
            this->checkBoxBackground =
                (gcnew System::Windows::Forms::CheckBox());

            this->checkBoxSpotlights =
                (gcnew System::Windows::Forms::CheckBox());

            this->SuspendLayout();

            this->checkBoxBackground->AutoSize = true;
            this->checkBoxBackground->Location =
                System::Drawing::Point(12, 15);
            this->checkBoxBackground->Name =
                L"checkBoxBackground";
            this->checkBoxBackground->TabIndex = 0;
            this->checkBoxBackground->Text =
                L"Render Background";
            this->checkBoxBackground->UseVisualStyleBackColor =
                true;

            this->checkBoxSpotlights->AutoSize = true;
            this->checkBoxSpotlights->Location =
                System::Drawing::Point(12, 43);
            this->checkBoxSpotlights->Name =
                L"checkBoxSpotlights";
            this->checkBoxSpotlights->TabIndex = 1;
            this->checkBoxSpotlights->Text =
                L"Render Spotlights";
            this->checkBoxSpotlights->UseVisualStyleBackColor =
                true;

            this->AutoScaleDimensions =
                System::Drawing::SizeF(6, 13);

            this->AutoScaleMode =
                System::Windows::Forms::AutoScaleMode::Font;

            this->ClientSize =
                System::Drawing::Size(190, 200);

            this->ControlBox = false;

            this->Controls->Add(
                this->checkBoxBackground
            );

            this->Controls->Add(
                this->checkBoxSpotlights
            );

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedToolWindow;

            this->StartPosition =
                System::Windows::Forms::FormStartPosition::Manual;

            this->Location =
                System::Drawing::Point(24, 64);

            this->Name = L"ToolsForm";
            this->Text = L"ToolsForm";
            this->TopMost = true;
            this->ShowInTaskbar = true;

            this->ResumeLayout(false);
            this->PerformLayout();
        }

#pragma endregion
    };
}