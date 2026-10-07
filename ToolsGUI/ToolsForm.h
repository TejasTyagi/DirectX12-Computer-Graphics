#pragma once

namespace ToolsGUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class ToolsForm : public System::Windows::Forms::Form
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
		System::Windows::Forms::TrackBar^ trackBarY;
		System::Windows::Forms::TrackBar^ trackBarU;
		System::Windows::Forms::TrackBar^ trackBarV;

		System::Windows::Forms::Label^ labelYValue;
		System::Windows::Forms::Label^ labelUValue;
		System::Windows::Forms::Label^ labelVValue;

		System::Windows::Forms::CheckBox^ checkBoxInvert;

	private:
		System::Windows::Forms::Label^ labelY;
		System::Windows::Forms::Label^ labelU;
		System::Windows::Forms::Label^ labelV;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

		void InitializeComponent(void)
		{
			this->trackBarY = (gcnew System::Windows::Forms::TrackBar());
			this->trackBarU = (gcnew System::Windows::Forms::TrackBar());
			this->trackBarV = (gcnew System::Windows::Forms::TrackBar());

			this->labelY = (gcnew System::Windows::Forms::Label());
			this->labelU = (gcnew System::Windows::Forms::Label());
			this->labelV = (gcnew System::Windows::Forms::Label());

			this->labelYValue = (gcnew System::Windows::Forms::Label());
			this->labelUValue = (gcnew System::Windows::Forms::Label());
			this->labelVValue = (gcnew System::Windows::Forms::Label());

			this->checkBoxInvert = (gcnew System::Windows::Forms::CheckBox());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->trackBarY))->BeginInit();

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->trackBarU))->BeginInit();

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->trackBarV))->BeginInit();

			this->SuspendLayout();

			this->trackBarY->AutoSize = false;
			this->trackBarY->Location = System::Drawing::Point(75, 25);
			this->trackBarY->Maximum = 200;
			this->trackBarY->Minimum = 0;
			this->trackBarY->Name = L"trackBarY";
			this->trackBarY->Size = System::Drawing::Size(500, 45);
			this->trackBarY->TabIndex = 0;
			this->trackBarY->TickStyle =
				System::Windows::Forms::TickStyle::None;
			this->trackBarY->Value = 100;
			this->trackBarY->Scroll +=
				gcnew System::EventHandler(
					this,
					&ToolsForm::trackBarY_Scroll
				);

			this->trackBarU->AutoSize = false;
			this->trackBarU->Location = System::Drawing::Point(75, 95);
			this->trackBarU->Maximum = 200;
			this->trackBarU->Minimum = 0;
			this->trackBarU->Name = L"trackBarU";
			this->trackBarU->Size = System::Drawing::Size(500, 45);
			this->trackBarU->TabIndex = 1;
			this->trackBarU->TickStyle =
				System::Windows::Forms::TickStyle::None;
			this->trackBarU->Value = 100;
			this->trackBarU->Scroll +=
				gcnew System::EventHandler(
					this,
					&ToolsForm::trackBarU_Scroll
				);

			this->trackBarV->AutoSize = false;
			this->trackBarV->Location = System::Drawing::Point(75, 165);
			this->trackBarV->Maximum = 200;
			this->trackBarV->Minimum = 0;
			this->trackBarV->Name = L"trackBarV";
			this->trackBarV->Size = System::Drawing::Size(500, 45);
			this->trackBarV->TabIndex = 2;
			this->trackBarV->TickStyle =
				System::Windows::Forms::TickStyle::None;
			this->trackBarV->Value = 100;
			this->trackBarV->Scroll +=
				gcnew System::EventHandler(
					this,
					&ToolsForm::trackBarV_Scroll
				);

			this->labelY->AutoSize = true;
			this->labelY->Location = System::Drawing::Point(35, 35);
			this->labelY->Name = L"labelY";
			this->labelY->Size = System::Drawing::Size(27, 25);
			this->labelY->TabIndex = 3;
			this->labelY->Text = L"Y";

			this->labelU->AutoSize = true;
			this->labelU->Location = System::Drawing::Point(35, 105);
			this->labelU->Name = L"labelU";
			this->labelU->Size = System::Drawing::Size(27, 25);
			this->labelU->TabIndex = 4;
			this->labelU->Text = L"U";

			this->labelV->AutoSize = true;
			this->labelV->Location = System::Drawing::Point(35, 175);
			this->labelV->Name = L"labelV";
			this->labelV->Size = System::Drawing::Size(26, 25);
			this->labelV->TabIndex = 5;
			this->labelV->Text = L"V";

			this->labelYValue->AutoSize = true;
			this->labelYValue->Location =
				System::Drawing::Point(590, 35);
			this->labelYValue->Name = L"labelYValue";
			this->labelYValue->Size =
				System::Drawing::Size(67, 25);
			this->labelYValue->TabIndex = 6;
			this->labelYValue->Text = L"100%";

			this->labelUValue->AutoSize = true;
			this->labelUValue->Location =
				System::Drawing::Point(590, 105);
			this->labelUValue->Name = L"labelUValue";
			this->labelUValue->Size =
				System::Drawing::Size(67, 25);
			this->labelUValue->TabIndex = 7;
			this->labelUValue->Text = L"100%";

			this->labelVValue->AutoSize = true;
			this->labelVValue->Location =
				System::Drawing::Point(590, 175);
			this->labelVValue->Name = L"labelVValue";
			this->labelVValue->Size =
				System::Drawing::Size(67, 25);
			this->labelVValue->TabIndex = 8;
			this->labelVValue->Text = L"100%";

			this->checkBoxInvert->AutoSize = true;
			this->checkBoxInvert->Location =
				System::Drawing::Point(40, 235);
			this->checkBoxInvert->Name = L"checkBoxInvert";
			this->checkBoxInvert->Size =
				System::Drawing::Size(165, 29);
			this->checkBoxInvert->TabIndex = 9;
			this->checkBoxInvert->Text = L"Invert Colors";
			this->checkBoxInvert->UseVisualStyleBackColor = true;

			this->AutoScaleDimensions =
				System::Drawing::SizeF(12, 25);

			this->AutoScaleMode =
				System::Windows::Forms::AutoScaleMode::Font;

			this->ClientSize =
				System::Drawing::Size(700, 290);

			this->ControlBox = false;

			this->Controls->Add(this->labelY);
			this->Controls->Add(this->trackBarY);
			this->Controls->Add(this->labelYValue);

			this->Controls->Add(this->labelU);
			this->Controls->Add(this->trackBarU);
			this->Controls->Add(this->labelUValue);

			this->Controls->Add(this->labelV);
			this->Controls->Add(this->trackBarV);
			this->Controls->Add(this->labelVValue);

			this->Controls->Add(this->checkBoxInvert);

			this->FormBorderStyle =
				System::Windows::Forms::FormBorderStyle::FixedToolWindow;

			this->Name = L"ToolsForm";
			this->Text = L"ToolsForm";
			this->TopMost = true;

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->trackBarY))->EndInit();

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->trackBarU))->EndInit();

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
				this->trackBarV))->EndInit();

			this->ResumeLayout(false);
			this->PerformLayout();
		}

#pragma endregion

	private:

		System::Void trackBarY_Scroll(
			System::Object^ sender,
			System::EventArgs^ e)
		{
			labelYValue->Text =
				trackBarY->Value.ToString() + "%";
		}

		System::Void trackBarU_Scroll(
			System::Object^ sender,
			System::EventArgs^ e)
		{
			labelUValue->Text =
				trackBarU->Value.ToString() + "%";
		}

		System::Void trackBarV_Scroll(
			System::Object^ sender,
			System::EventArgs^ e)
		{
			labelVValue->Text =
				trackBarV->Value.ToString() + "%";
		}
	};
}