#pragma once
#include "stego.h"
#include <msclr\marshal_cppstd.h>
#include <Windows.h>
#include <string>
#include <fstream>

using namespace std;


namespace Lab1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace msclr::interop;

	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			InitializeComponent();	
		}

	protected:
		~Form1()
		{
			if (components)
			{
				delete components;
			}
		}

	protected:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBox1;


	private: System::Windows::Forms::TextBox^ cons;


	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::Button^ encrypt_button;
	private: System::Windows::Forms::CheckBox^ psp_chbox;
	private: System::Windows::Forms::CheckBox^ layer_chbox;
	private: System::Windows::Forms::CheckBox^ compress_chbox;



	private: System::Windows::Forms::RadioButton^ radioButton1;
	private: System::Windows::Forms::RadioButton^ radioButton2;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ textBox2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::ComboBox^ comboBox1;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::Label^ label5;


	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code

		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Form1::typeid));
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->cons = (gcnew System::Windows::Forms::TextBox());
			this->encrypt_button = (gcnew System::Windows::Forms::Button());
			this->psp_chbox = (gcnew System::Windows::Forms::CheckBox());
			this->layer_chbox = (gcnew System::Windows::Forms::CheckBox());
			this->compress_chbox = (gcnew System::Windows::Forms::CheckBox());
			this->radioButton1 = (gcnew System::Windows::Forms::RadioButton());
			this->radioButton2 = (gcnew System::Windows::Forms::RadioButton());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->comboBox1 = (gcnew System::Windows::Forms::ComboBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->label5 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(413, 322);
			this->button1->Margin = System::Windows::Forms::Padding(2);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(72, 22);
			this->button1->TabIndex = 9;
			this->button1->Text = L"Обзор";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &Form1::button1_Click);
			// 
			// textBox1
			// 
			this->textBox1->Enabled = false;
			this->textBox1->Location = System::Drawing::Point(11, 322);
			this->textBox1->Margin = System::Windows::Forms::Padding(2);
			this->textBox1->Multiline = true;
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(398, 22);
			this->textBox1->TabIndex = 7;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(8, 307);
			this->label1->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(89, 13);
			this->label1->TabIndex = 3;
			this->label1->Text = L"Выберите файл:";
			this->label1->Click += gcnew System::EventHandler(this, &Form1::label1_Click);
			// 
			// cons
			// 
			this->cons->Location = System::Drawing::Point(11, 191);
			this->cons->Margin = System::Windows::Forms::Padding(2);
			this->cons->Multiline = true;
			this->cons->Name = L"cons";
			this->cons->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->cons->Size = System::Drawing::Size(398, 103);
			this->cons->TabIndex = 0;
			this->cons->Text = L"Hello world";
			this->cons->TextChanged += gcnew System::EventHandler(this, &Form1::cons_TextChanged);
			// 
			// encrypt_button
			// 
			this->encrypt_button->Enabled = false;
			this->encrypt_button->Location = System::Drawing::Point(489, 322);
			this->encrypt_button->Margin = System::Windows::Forms::Padding(2);
			this->encrypt_button->Name = L"encrypt_button";
			this->encrypt_button->Size = System::Drawing::Size(148, 22);
			this->encrypt_button->TabIndex = 0;
			this->encrypt_button->Text = L"Выполнить";
			this->encrypt_button->UseVisualStyleBackColor = true;
			this->encrypt_button->Click += gcnew System::EventHandler(this, &Form1::encrypt_button_Click);
			// 
			// psp_chbox
			// 
			this->psp_chbox->AutoSize = true;
			this->psp_chbox->Location = System::Drawing::Point(205, 12);
			this->psp_chbox->Name = L"psp_chbox";
			this->psp_chbox->Size = System::Drawing::Size(160, 17);
			this->psp_chbox->TabIndex = 10;
			this->psp_chbox->Text = L"Случайное распределение";
			this->psp_chbox->UseVisualStyleBackColor = true;
			this->psp_chbox->CheckedChanged += gcnew System::EventHandler(this, &Form1::checkBox1_CheckedChanged);
			// 
			// layer_chbox
			// 
			this->layer_chbox->AutoSize = true;
			this->layer_chbox->Location = System::Drawing::Point(12, 12);
			this->layer_chbox->Name = L"layer_chbox";
			this->layer_chbox->Size = System::Drawing::Size(166, 17);
			this->layer_chbox->TabIndex = 11;
			this->layer_chbox->Text = L"Распределение по уровням";
			this->layer_chbox->UseVisualStyleBackColor = true;
			this->layer_chbox->CheckedChanged += gcnew System::EventHandler(this, &Form1::checkBox2_CheckedChanged);
			// 
			// compress_chbox
			// 
			this->compress_chbox->AutoSize = true;
			this->compress_chbox->Location = System::Drawing::Point(387, 12);
			this->compress_chbox->Name = L"compress_chbox";
			this->compress_chbox->Size = System::Drawing::Size(89, 17);
			this->compress_chbox->TabIndex = 12;
			this->compress_chbox->Text = L"Компрессия";
			this->compress_chbox->UseVisualStyleBackColor = true;
			this->compress_chbox->CheckedChanged += gcnew System::EventHandler(this, &Form1::checkBox3_CheckedChanged);
			// 
			// radioButton1
			// 
			this->radioButton1->AutoSize = true;
			this->radioButton1->Checked = true;
			this->radioButton1->Location = System::Drawing::Point(489, 268);
			this->radioButton1->Name = L"radioButton1";
			this->radioButton1->Size = System::Drawing::Size(75, 17);
			this->radioButton1->TabIndex = 13;
			this->radioButton1->TabStop = true;
			this->radioButton1->Text = L"Сокрытие";
			this->radioButton1->UseVisualStyleBackColor = true;
			this->radioButton1->CheckedChanged += gcnew System::EventHandler(this, &Form1::radioButton1_CheckedChanged_1);
			// 
			// radioButton2
			// 
			this->radioButton2->AutoSize = true;
			this->radioButton2->Location = System::Drawing::Point(489, 291);
			this->radioButton2->Name = L"radioButton2";
			this->radioButton2->Size = System::Drawing::Size(86, 17);
			this->radioButton2->TabIndex = 14;
			this->radioButton2->Text = L"Извлечение";
			this->radioButton2->UseVisualStyleBackColor = true;
			this->radioButton2->CheckedChanged += gcnew System::EventHandler(this, &Form1::radioButton2_CheckedChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(8, 176);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(142, 13);
			this->label2->TabIndex = 15;
			this->label2->Text = L"Скрываемая информация:";
			// 
			// textBox2
			// 
			this->textBox2->Enabled = false;
			this->textBox2->ImeMode = System::Windows::Forms::ImeMode::NoControl;
			this->textBox2->Location = System::Drawing::Point(205, 49);
			this->textBox2->Name = L"textBox2";
			this->textBox2->Size = System::Drawing::Size(162, 20);
			this->textBox2->TabIndex = 16;
			this->textBox2->Text = L"12345";
			this->textBox2->TextChanged += gcnew System::EventHandler(this, &Form1::textBox2_TextChanged);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(206, 33);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(41, 13);
			this->label3->TabIndex = 17;
			this->label3->Text = L"Зерно:";
			this->label3->Click += gcnew System::EventHandler(this, &Form1::label3_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AllowUserToResizeColumns = false;
			this->dataGridView1->AllowUserToResizeRows = false;
			this->dataGridView1->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->ColumnHeadersVisible = false;
			this->dataGridView1->Enabled = false;
			this->dataGridView1->Location = System::Drawing::Point(15, 54);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->Size = System::Drawing::Size(123, 115);
			this->dataGridView1->TabIndex = 18;
			// 
			// comboBox1
			// 
			this->comboBox1->Enabled = false;
			this->comboBox1->FormattingEnabled = true;
			this->comboBox1->Items->AddRange(gcnew cli::array< System::Object^  >(5) { L"1", L"2", L"3", L"4", L"5" });
			this->comboBox1->Location = System::Drawing::Point(143, 29);
			this->comboBox1->Name = L"comboBox1";
			this->comboBox1->Size = System::Drawing::Size(35, 21);
			this->comboBox1->TabIndex = 19;
			this->comboBox1->SelectedIndexChanged += gcnew System::EventHandler(this, &Form1::comboBox1_SelectedIndexChanged);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(12, 32);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(129, 13);
			this->label4->TabIndex = 20;
			this->label4->Text = L"Уровни распределиния:";
			// 
			// textBox3
			// 
			this->textBox3->Location = System::Drawing::Point(8, 378);
			this->textBox3->Multiline = true;
			this->textBox3->Name = L"textBox3";
			this->textBox3->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBox3->Size = System::Drawing::Size(629, 108);
			this->textBox3->TabIndex = 21;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(12, 362);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(43, 13);
			this->label5->TabIndex = 22;
			this->label5->Text = L"Вывод:";
			// 
			// Form1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(648, 498);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->textBox3);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->comboBox1);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->textBox2);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->radioButton2);
			this->Controls->Add(this->radioButton1);
			this->Controls->Add(this->compress_chbox);
			this->Controls->Add(this->layer_chbox);
			this->Controls->Add(this->psp_chbox);
			this->Controls->Add(this->cons);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->encrypt_button);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->textBox1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Margin = System::Windows::Forms::Padding(2);
			this->Name = L"Form1";
			this->Text = L"3D Steganography";
			this->Load += gcnew System::EventHandler(this, &Form1::Form1_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void groupBox1_Enter(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void radioButton1_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	}

private: System::Void encrypt_button_Click(System::Object^ sender, System::EventArgs^ e) {
	STLSteganography stl;

	// Получаем seed
	String^ textValue = textBox2->Text;
	int seed;
	bool success = Int32::TryParse(textValue, seed);
	if (!success) {
		seed = 12345; // значение по умолчанию
	}

	// Получаем путь к файлу
	textValue = textBox1->Text;
	if (String::IsNullOrEmpty(textValue)) {
		MessageBox::Show("Укажите путь к файлу!");
		return;
	}

	string inputFile = marshal_as<std::string>(textValue);
	string outputFile = inputFile.substr(0, inputFile.length() - 4) + "_output.stl";

	// Режим внедрения (embedding)
	if (radioButton1->Checked) {
		textValue = cons->Text;
		if (String::IsNullOrEmpty(textValue)) {
			MessageBox::Show("Введите сообщение для внедрения!");
			return;
		}
		string message = marshal_as<std::string>(textValue);

		// 1. Простая LSB (без уровней, без случайности, без сжатия)
		if (!layer_chbox->Checked && !psp_chbox->Checked && !compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				stl.printCapacity();
				if (stl.embedMessage(message)) {
					stl.writeSTL(outputFile);
					textBox3->Text += "Сообщение успешно внедрено (простой LSB)" + Environment::NewLine;
					MessageBox::Show("Сообщение внедрено (простой LSB)");
				}
			}
		}

		// 2. LSB со сжатием (без уровней, без случайности, со сжатием)
		else if (!layer_chbox->Checked && !psp_chbox->Checked && compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				stl.printCapacity();
				if (stl.embedMessageCompressed(message, Z_BEST_COMPRESSION)) {
					stl.writeSTL(outputFile);
					textBox3->Text += "Сообщение успешно внедрено со сжатием" + Environment::NewLine;
					MessageBox::Show("Сообщение внедрено со сжатием");
				}
			}
		}

		// 3. Случайное распределение (без уровней, со случайностью, без сжатия)
		else if (!layer_chbox->Checked && psp_chbox->Checked && !compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				stl.printCapacity();
				if (stl.embedMessageRandom(message, false, seed)) {
					stl.writeSTL(outputFile);
					textBox3->Text += "Сообщение успешно внедрено со случайным распределением" + Environment::NewLine;
					MessageBox::Show("Сообщение внедрено со случайным распределением");
				}
			}
		}

		// 4. Случайное распределение со сжатием (без уровней, со случайностью, со сжатием)
		else if (!layer_chbox->Checked && psp_chbox->Checked && compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				stl.printCapacity();
				if (stl.embedMessageRandomCompressed(message, false, seed, Z_BEST_COMPRESSION)) {
					stl.writeSTL(outputFile);
					textBox3->Text += "Сообщение успешно внедрено со случайным распределением и сжатием" + Environment::NewLine;
					MessageBox::Show("Сообщение внедрено со случайным распределением и сжатием");
				}
			}
		}

		if (layer_chbox->Checked) {
			int levels;
			success = Int32::TryParse(comboBox1->Text, levels);
			if (!success) {
				MessageBox::Show("Ошибка выбора количества уровней");
				return;
			}

			if (stl.readSTL(inputFile)) {
				stl.analyzeZLevels();  // Анализируем Z-координаты

				std::vector<bool> levelMask(levels, false);
				for (int i = 0; i < levels; i++) {
					levelMask[i] = GetCheckBoxValue(i);
				}

				stl.setLevelDistribution(levels, levelMask);
				stl.printLevelCapacity();

				bool embedSuccess = false;

				// Определяем, какой метод использовать
				if (!psp_chbox->Checked && !compress_chbox->Checked) {
					embedSuccess = stl.embedMessageWithLevels(message);
				}
				else if (!psp_chbox->Checked && compress_chbox->Checked) {
					embedSuccess = stl.embedMessageCompressedWithLevels(message, Z_BEST_COMPRESSION);
				}
				else if (psp_chbox->Checked && !compress_chbox->Checked) {
					embedSuccess = stl.embedMessageRandom(message, true, seed);
				}
				else if (psp_chbox->Checked && compress_chbox->Checked) {
					embedSuccess = stl.embedMessageRandomCompressedWithLevels(message, seed, Z_BEST_COMPRESSION);
				}

				if (embedSuccess) {
					stl.writeSTL(outputFile);
					String^ status = "";
					if (psp_chbox->Checked) status += "со случайным распределением ";
					if (compress_chbox->Checked) status += "со сжатием ";
					if (layer_chbox->Checked) status += "по уровням";

					textBox3->Text += "Сообщение успешно внедрено " + status + Environment::NewLine;
					MessageBox::Show("Сообщение внедрено " + status);
				}
				else {
					MessageBox::Show("Ошибка при внедрении сообщения");
				}
			}
		}
		

		

			
		
	}

	// Режим извлечения (extracting)
	else if (radioButton2->Checked) {
		// Простая LSB (без уровней, без случайности, без сжатия)
		if (!layer_chbox->Checked && !psp_chbox->Checked && !compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				std::string extractedMessage = stl.extractMessage();
				String^ extracted = gcnew String(extractedMessage.c_str());
				cons->Text = extracted;
				textBox3->Text += "Сообщение успешно извлечено (простой LSB)" + Environment::NewLine;
				MessageBox::Show("Сообщение извлечено (простой LSB)");
			}
		}

		// LSB со сжатием (без уровней, без случайности, со сжатием)
		else if (!layer_chbox->Checked && !psp_chbox->Checked && compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				std::string extractedMessage = stl.extractMessageCompressed();
				String^ extracted = gcnew String(extractedMessage.c_str());
				cons->Text = extracted;
				textBox3->Text += "Сообщение успешно извлечено со сжатием" + Environment::NewLine;
				MessageBox::Show("Сообщение извлечено со сжатием");
			}
		}

		// Случайное распределение (без уровней, со случайностью, без сжатия)
		else if (!layer_chbox->Checked && psp_chbox->Checked && !compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				std::string extractedMessage = stl.extractMessageRandom(false, seed);
				String^ extracted = gcnew String(extractedMessage.c_str());
				cons->Text = extracted;
				textBox3->Text += "Сообщение успешно извлечено со случайным распределением" + Environment::NewLine;
				MessageBox::Show("Сообщение извлечено со случайным распределением");
			}
		}

		// Случайное распределение со сжатием (без уровней, со случайностью, со сжатием)
		else if (!layer_chbox->Checked && psp_chbox->Checked && compress_chbox->Checked) {
			if (stl.readSTL(inputFile)) {
				std::string extractedMessage = stl.extractMessageRandomCompressed(false, seed);
				String^ extracted = gcnew String(extractedMessage.c_str());
				cons->Text = extracted;
				textBox3->Text += "Сообщение успешно извлечено со случайным распределением и сжатием" + Environment::NewLine;
				MessageBox::Show("Сообщение извлечено со случайным распределением и сжатием");
			}
		}

		if (layer_chbox->Checked) {
			int levels;
			success = Int32::TryParse(comboBox1->Text, levels);
			if (!success) {
				MessageBox::Show("Ошибка выбора количества уровней");
				return;
			}

			if (stl.readSTL(inputFile)) {
				stl.analyzeZLevels();  // Анализируем Z-координаты

				std::vector<bool> levelMask(levels, false);
				for (int i = 0; i < levels; i++) {
					levelMask[i] = GetCheckBoxValue(i);
				}

				stl.setLevelDistribution(levels, levelMask);

				string extractedMessage = "";
				bool extractSuccess = false;

				// Определяем, какой метод использовать
				if (!psp_chbox->Checked && !compress_chbox->Checked) {
					extractedMessage = stl.extractMessageWithLevels();
					extractSuccess = !extractedMessage.empty();
				}
				else if (!psp_chbox->Checked && compress_chbox->Checked) {
					extractedMessage = stl.extractMessageCompressedWithLevels();
					extractSuccess = !extractedMessage.empty();
				}
				else if (psp_chbox->Checked && !compress_chbox->Checked) {
					extractedMessage = stl.extractMessageRandom(true, seed);
					extractSuccess = !extractedMessage.empty();
				}
				else if (psp_chbox->Checked && compress_chbox->Checked) {
					extractedMessage = stl.extractMessageRandomCompressedWithLevels(seed);
					extractSuccess = !extractedMessage.empty();
				}

				if (extractSuccess) {
					String^ extracted = gcnew String(extractedMessage.c_str());
					cons->Text = extracted;

					String^ status = "";
					if (psp_chbox->Checked) status += "со случайным распределением ";
					if (compress_chbox->Checked) status += "со сжатием ";
					if (layer_chbox->Checked) status += "по уровням";

					textBox3->Text += "Сообщение успешно извлечено " + status + Environment::NewLine;
					MessageBox::Show("Сообщение извлечено " + status);
				}
				else {
					MessageBox::Show("Не удалось извлечь сообщение. Проверьте параметры.");
				}
			}
		}
	}
}

private: System::Void decrypt_button_Click(System::Object^ sender, System::EventArgs^ e) {
}

private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
}

private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Threading::ThreadPool::QueueUserWorkItem(gcnew System::Threading::WaitCallback(this, &Form1::OpenFileDialogThread));
	encrypt_button->Enabled = true;
}

private:
	void OpenFileDialogThread(System::Object^ state) {
		OpenFileDialog^ openFileDialog = gcnew OpenFileDialog();

		try {
			openFileDialog->Filter = "STL files (*.stl*)|*.stl*";
			openFileDialog->FilterIndex = 1;
			openFileDialog->RestoreDirectory = true;

			System::Windows::Forms::DialogResult result = openFileDialog->ShowDialog(this);

			if (result == System::Windows::Forms::DialogResult::OK &&
				!String::IsNullOrEmpty(openFileDialog->FileName)) {

				textBox1->Text = openFileDialog->FileName;
			}
		}
		catch (Exception^ ex) {
			cons->AppendText("\r\nОшибка: " + ex->Message);
		}
		finally {
			if (openFileDialog != nullptr) {
				delete openFileDialog;
			}
		}
	}

	void UpdateRowCount(int newCount) {
		if (newCount < 0) return; // Проверка на корректность

		int currentCount = dataGridView1->Rows->Count;

		if (newCount > currentCount) {
			for (int i = currentCount; i < newCount; i++) {
				int rowIndex = dataGridView1->Rows->Add();
				UpdateRowData(rowIndex, i + 1);
			}
		}
		else if (newCount < currentCount) {
			int rowsToRemove = currentCount - newCount;
			for (int i = 0; i < rowsToRemove; i++) {
				dataGridView1->Rows->RemoveAt(dataGridView1->Rows->Count - 1);
			}
			RenumberAllRows();
		}
	}

	void UpdateRowData(int rowIndex, int rowNumber) {
		dataGridView1->Rows[rowIndex]->Cells["Number"]->Value = rowNumber.ToString();
		dataGridView1->Rows[rowIndex]->Cells["Selected"]->Value = false; // По умолчанию не выбрано
		dataGridView1->Rows[rowIndex]->Cells["Data"]->Value = "Строка " + rowNumber.ToString();
	}

	void RenumberAllRows() {
		for (int i = 0; i < dataGridView1->Rows->Count; i++) {
			dataGridView1->Rows[i]->Cells["Number"]->Value = (i + 1).ToString();
			dataGridView1->Rows[i]->Cells["Data"]->Value = "Строка " + (i + 1).ToString();
		}
	}

private: System::Void checkBox3_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void checkBox2_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	if (layer_chbox->Checked) {
		comboBox1->Enabled = true;
		dataGridView1->Enabled = true;
	}
	else {
		comboBox1->Enabled = false;
		dataGridView1->Enabled = false;
	}
}
private: System::Void checkBox1_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	if (psp_chbox->Checked) {
		textBox2->Enabled = true;
	}
	else {
		textBox2->Enabled = false;
	}
}
private: System::Void textBox2_TextChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void comboBox1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
	if (comboBox1->SelectedItem != nullptr) {
		String^ selectedValue = comboBox1->SelectedItem->ToString();

		int rowCount;
		if (Int32::TryParse(selectedValue, rowCount)) {
			SetDataGridViewRowCount(rowCount);
		}
	}
}
private: System::Void Form1_Load(System::Object^ sender, System::EventArgs^ e) {
	InitializeDataGridViewColumns();
	comboBox1->SelectedIndex = 0;
}

	   void InitializeDataGridViewColumns() {
		   dataGridView1->Columns->Clear();

		   DataGridViewTextBoxColumn^ colNumber = gcnew DataGridViewTextBoxColumn();
		   colNumber->HeaderText = "№";
		   colNumber->Name = "Number";
		   colNumber->Width = 50;
		   colNumber->ReadOnly = true;
		   dataGridView1->Columns->Add(colNumber);

		   DataGridViewCheckBoxColumn^ colCheck = gcnew DataGridViewCheckBoxColumn();
		   colCheck->HeaderText = "Выбрать";
		   colCheck->Name = "Selected";
		   colCheck->Width = 70;
		   dataGridView1->Columns->Add(colCheck);

	   }

	   void SetDataGridViewRowCount(int count) {
		   if (count < 0) return;

		   bool wasAllowUserToAddRows = dataGridView1->AllowUserToAddRows;
		   dataGridView1->AllowUserToAddRows = false;

		   try {
			   dataGridView1->SuspendLayout();

			   int currentRows = dataGridView1->Rows->Count;

			   if (count > currentRows) {
				   for (int i = currentRows; i < count; i++) {
					   if (i >= 0) {
						   int rowIndex = dataGridView1->Rows->Add();
						   InitializeRow(rowIndex);
					   }
				   }
			   }
			   else if (count < currentRows) {
				   int rowsToRemove = currentRows - count;
				   for (int i = 0; i < rowsToRemove; i++) {
					   int indexToRemove = dataGridView1->Rows->Count - 1;
					   if (indexToRemove >= 0 && indexToRemove < dataGridView1->Rows->Count) {
						   dataGridView1->Rows->RemoveAt(indexToRemove);
					   }
				   }
				   RenumberRows();
			   }

			   dataGridView1->ResumeLayout();
		   }
		   finally {
			   dataGridView1->AllowUserToAddRows = wasAllowUserToAddRows;
		   }
	   }

	   void InitializeRow(int rowIndex) {
		   if (rowIndex >= 0 && rowIndex < dataGridView1->Rows->Count) {
			   dataGridView1->Rows[rowIndex]->Cells[0]->Value = (rowIndex + 1).ToString();
			   dataGridView1->Rows[rowIndex]->Cells[1]->Value = false;

			   for (int col = 2; col < dataGridView1->ColumnCount; col++) {
				   dataGridView1->Rows[rowIndex]->Cells[col]->Value =
					   String::Format("Значение {0}-{1}", rowIndex + 1, col + 1);
			   }
		   }
	   }

	   void RenumberRows() {
		   for (int i = 0; i < dataGridView1->Rows->Count; i++) {
			   dataGridView1->Rows[i]->Cells[0]->Value = (i + 1).ToString();
		   }
	   }

	   bool GetCheckBoxValue(int rowIndex) {
		   if (dataGridView1->Rows->Count > rowIndex &&
			   dataGridView1->ColumnCount > 1) {

			   DataGridViewCell^ cell = dataGridView1->Rows[rowIndex]->Cells[1];

			   if (cell->Value != nullptr) {
				   return Convert::ToBoolean(cell->Value);
			   }
		   }
		   return false; // Значение по умолчанию
	   }
private: System::Void cons_TextChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void radioButton2_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	cons->Enabled = false;
}
private: System::Void radioButton1_CheckedChanged_1(System::Object^ sender, System::EventArgs^ e) {
	cons->Enabled = true;

}
};
}
