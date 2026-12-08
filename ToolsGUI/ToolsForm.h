#pragma once

namespace ToolsGUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for ToolsForm
	/// </summary>
	public ref class ToolsForm : public System::Windows::Forms::Form
	{
	public:
		ToolsForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~ToolsForm()
		{
			if (components)
			{
				delete components;
			}
		}
	public: System::Windows::Forms::CheckBox^ checkBoxRed;
	public: System::Windows::Forms::CheckBox^ checkBoxGreen;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->checkBoxRed = (gcnew System::Windows::Forms::CheckBox());
			this->checkBoxGreen = (gcnew System::Windows::Forms::CheckBox());
			this->SuspendLayout();
			// 
			// checkBoxRed
			// 
			this->checkBoxRed->AutoSize = true;
			this->checkBoxRed->Location = System::Drawing::Point(12, 20);
			this->checkBoxRed->Name = L"checkBoxRed";
			this->checkBoxRed->Size = System::Drawing::Size(645, 29);
			this->checkBoxRed->TabIndex = 0;
			this->checkBoxRed->Text = L"Render 100 instance fighters with Sobel edge detection shader";
			this->checkBoxRed->UseVisualStyleBackColor = true;
			this->checkBoxRed->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::checkBoxRed_CheckedChanged);
			// 
			// checkBoxGreen
			// 
			this->checkBoxGreen->AutoSize = true;
			this->checkBoxGreen->Location = System::Drawing::Point(12, 60);
			this->checkBoxGreen->Name = L"checkBoxGreen";
			this->checkBoxGreen->Size = System::Drawing::Size(228, 29);
			this->checkBoxGreen->TabIndex = 1;
			this->checkBoxGreen->Text = L"Render red window";
			this->checkBoxGreen->UseVisualStyleBackColor = true;
			this->checkBoxGreen->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::checkBoxGreen_CheckedChanged);
			// 
			// 
			// 
			// ToolsForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(800, 143);
			this->ControlBox = false;
			this->Controls->Add(this->checkBoxGreen);
			this->Controls->Add(this->checkBoxRed);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
			this->StartPosition = System::Windows::Forms::FormStartPosition::Manual;
			this->Location = System::Drawing::Point(20, 20);
			this->Name = L"ToolsForm";
			this->Text = L"ToolsForm";
			this->TopMost = false;
			this->Load += gcnew System::EventHandler(this, &ToolsForm::ToolsForm_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void ToolsForm_Load(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void checkBoxRed_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void checkBoxGreen_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {}
	};
}
