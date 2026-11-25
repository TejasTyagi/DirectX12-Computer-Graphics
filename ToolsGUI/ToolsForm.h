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
	public: System::Windows::Forms::CheckBox^ checkBoxBlue;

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
			this->checkBoxBlue = (gcnew System::Windows::Forms::CheckBox());
			this->SuspendLayout();
			// 
			// checkBoxRed
			// 
			this->checkBoxRed->AutoSize = true;
			this->checkBoxRed->Location = System::Drawing::Point(69, 60);
			this->checkBoxRed->Name = L"Red";
			this->checkBoxRed->Size = System::Drawing::Size(177, 29);
			this->checkBoxRed->TabIndex = 0;
			this->checkBoxRed->Text = L"Red";
			this->checkBoxRed->UseVisualStyleBackColor = true;
			this->checkBoxRed->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::checkBoxRed_CheckedChanged);
			// 
			// checkBoxGreen
			// 
			this->checkBoxGreen->AutoSize = true;
			this->checkBoxGreen->Location = System::Drawing::Point(69, 108);
			this->checkBoxGreen->Name = L"Green";
			this->checkBoxGreen->Size = System::Drawing::Size(197, 29);
			this->checkBoxGreen->TabIndex = 1;
			this->checkBoxGreen->Text = L"Green";
			this->checkBoxGreen->UseVisualStyleBackColor = true;
			this->checkBoxGreen->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::checkBoxGreen_CheckedChanged);
			// 
			// checkBoxBlue
			// 
			this->checkBoxBlue->AutoSize = true;
			this->checkBoxBlue->Location = System::Drawing::Point(69, 159);
			this->checkBoxBlue->Name = L"Blue";
			this->checkBoxBlue->Size = System::Drawing::Size(181, 29);
			this->checkBoxBlue->TabIndex = 2;
			this->checkBoxBlue->Text = L"Blue";
			this->checkBoxBlue->UseVisualStyleBackColor = true;
			this->checkBoxBlue->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::checkBoxBlue_CheckedChanged);
			// 
			// ToolsForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(834, 466);
			this->ControlBox = false;
			this->Controls->Add(this->checkBoxBlue);
			this->Controls->Add(this->checkBoxGreen);
			this->Controls->Add(this->checkBoxRed);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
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
	private: System::Void checkBoxBlue_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {}
	};
}
