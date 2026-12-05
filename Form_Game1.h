#pragma once
#include "Controladora.h"

namespace Multiverse {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de Form_Game1
	/// </summary>
	public ref class Form_Game1 : public System::Windows::Forms::Form
	{
	public:
		Form_Game1(void)
		{
			InitializeComponent();

			controladora = gcnew Controladora();

			controladora->crear_shuriken(this->ClientSize.Width, this->ClientSize.Height);
			controladora->crear_shuriken(this->ClientSize.Width, this->ClientSize.Height);

			timer1->Start();
		}

	protected:
		virtual bool ProcessCmdKey(System::Windows::Forms::Message% msg, System::Windows::Forms::Keys keyData) override
		{
			if (keyData == Keys::Up)
			{
				controladora->direccion_ninja(Direccion::Arriba);
				return true;
			}
			else if (keyData == Keys::Down)
			{
				controladora->direccion_ninja(Direccion::Abajo);
				return true;
			}
			else if (keyData == Keys::Left)
			{
				controladora->direccion_ninja(Direccion::Izquierda);
				return true;
			}
			else if (keyData == Keys::Right)
			{
				controladora->direccion_ninja(Direccion::Derecha);
				return true;
			}

			return Form::ProcessCmdKey(msg, keyData);
		}


		/// <summary>
		/// Limpiar los recursos que se est n usando.
		/// </summary>
		~Form_Game1()
		{
			if (components)
			{
				delete components;
			}

			delete controladora;
		}

	private:
		Controladora^ controladora;
		System::Windows::Forms::Timer^ timer1;
	private: System::Windows::Forms::Button^ button1;
	private: System::ComponentModel::IContainer^ components;

		   /// <summary>
		   /// Variable del dise ador necesaria.
		   /// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// M todo necesario para admitir el Dise ador. No se puede modificar
		/// el contenido de este m todo con el editor de c digo.
		/// </summary>
		   void InitializeComponent(void)
		   {
			   this->components = (gcnew System::ComponentModel::Container());
			   System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Form_Game1::typeid));
			   this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			   this->button1 = (gcnew System::Windows::Forms::Button());
			   this->SuspendLayout();
			   // 
			   // timer1
			   // 
			   this->timer1->Interval = 50;
			   this->timer1->Tick += gcnew System::EventHandler(this, &Form_Game1::timer1_Tick);
			   // 
			   // button1
			   // 
			   this->button1->BackColor = System::Drawing::Color::Khaki;
			   this->button1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->button1->Location = System::Drawing::Point(365, 493);
			   this->button1->Name = L"button1";
			   this->button1->Size = System::Drawing::Size(132, 48);
			   this->button1->TabIndex = 0;
			   this->button1->Text = L"Back";
			   this->button1->UseVisualStyleBackColor = false;
			   this->button1->Click += gcnew System::EventHandler(this, &Form_Game1::button1_Click);
			   // 
			   // Form_Game1
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"$this.BackgroundImage")));
			   this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			   this->ClientSize = System::Drawing::Size(882, 553);
			   this->Controls->Add(this->button1);
			   this->DoubleBuffered = true;
			   this->KeyPreview = true;
			   this->MaximizeBox = false;
			   this->Name = L"Form_Game1";
			   this->Text = L"Form_Game1";
			   this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form_Game1::Form_Game1_Paint);
			   this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Game1::Form_Game1_KeyDown);
			   this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Game1::Form_Game1_KeyUp);
			   this->ResumeLayout(false);

		   }
#pragma endregion

	private:
		System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e)
		{
			controladora->mover(this->ClientSize.Width, this->ClientSize.Height);
			controladora->revisar_colisiones(this->ClientSize.Width, this->ClientSize.Height);

			this->Invalidate();     // Pide volver a dibujar

			if (controladora->juego_terminado())
			{
				timer1->Stop();
			}
		}

		System::Void Form_Game1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
		{
			controladora->dibujar(e->Graphics);
		}

		System::Void Form_Game1_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
		{
			if (e->KeyCode == Keys::Up)
			{
				controladora->direccion_ninja(Direccion::Arriba);
			}

			else if (e->KeyCode == Keys::Down)
			{
				controladora->direccion_ninja(Direccion::Abajo);
			}

			else if (e->KeyCode == Keys::Left)
			{
				controladora->direccion_ninja(Direccion::Izquierda);
			}

			else if (e->KeyCode == Keys::Right)
			{
				controladora->direccion_ninja(Direccion::Derecha);
			}

			else
			{
				controladora->direccion_ninja(Direccion::Ninguna);
			}
		}

		System::Void Form_Game1_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
		{
			controladora->direccion_ninja(Direccion::Ninguna);
		}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->Close();
	}
	};
}