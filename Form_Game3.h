#pragma once
#include "Controladora3.h"

namespace Multiverse {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de Form_Game3
	/// </summary>
	public ref class Form_Game3 : public System::Windows::Forms::Form
	{
	public:
		Form_Game3(void)
		{
			InitializeComponent();

			controladora = gcnew Controladora3(this->ClientSize.Width, this->ClientSize.Height);

			tecla_arriba = false;
			tecla_abajo = false;
			tecla_izquierda = false;
			tecla_derecha = false;

			timer1->Start();
		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se esten usando.
		/// </summary>
		~Form_Game3()
		{
			if (components)
			{
				delete components;
			}

			delete controladora;
		}

	private:
		Controladora3^ controladora;
		System::Windows::Forms::Timer^ timer1;
		System::Windows::Forms::Button^ button1;
	private: System::ComponentModel::IContainer^ components;


		bool tecla_arriba, tecla_abajo, tecla_izquierda, tecla_derecha;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Metodo necesario para admitir el Disenador. No se puede modificar
		/// el contenido de este metodo con el editor de codigo.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Form_Game3::typeid));
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// timer1
			// 
			this->timer1->Interval = 50;
			this->timer1->Tick += gcnew System::EventHandler(this, &Form_Game3::timer1_Tick);
			// 
			// button1
			// 
			this->button1->BackColor = System::Drawing::Color::Khaki;
			this->button1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->button1->Location = System::Drawing::Point(760, 540);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(132, 48);
			this->button1->TabIndex = 0;
			this->button1->TabStop = false;
			this->button1->Text = L"Back";
			this->button1->UseVisualStyleBackColor = false;
			this->button1->Click += gcnew System::EventHandler(this, &Form_Game3::button1_Click);
			this->button1->PreviewKeyDown += gcnew System::Windows::Forms::PreviewKeyDownEventHandler(this, &Form_Game3::button1_PreviewKeyDown);
			// 
			// Form_Game3
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"$this.BackgroundImage")));
			this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			this->ClientSize = System::Drawing::Size(900, 600);
			this->Controls->Add(this->button1);
			this->DoubleBuffered = true;
			this->KeyPreview = true;
			this->MaximizeBox = false;
			this->Name = L"Form_Game3";
			this->Text = L"Form_Game3";
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form_Game3::Form_Game3_Paint);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Game3::Form_Game3_KeyDown);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Game3::Form_Game3_KeyUp);
			this->ResumeLayout(false);

		}
#pragma endregion

	private:

		void actualizar_direccion()
		{
			if (tecla_izquierda)
			{
				controladora->direccion_jugador(Direccion::Izquierda);
			}

			else if (tecla_derecha)
			{
				controladora->direccion_jugador(Direccion::Derecha);
			}

			else if (tecla_arriba)
			{
				controladora->direccion_jugador(Direccion::Arriba);
			}

			else if (tecla_abajo)
			{
				controladora->direccion_jugador(Direccion::Abajo);
			}

			else
			{
				controladora->direccion_jugador(Direccion::Ninguna);
			}
		}

		System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e)
		{
			controladora->mover();
			controladora->revisar_colisiones();

			this->Invalidate();

			if (controladora->juego_terminado())
			{
				timer1->Stop();
			}
		}

		System::Void Form_Game3_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
		{
			controladora->dibujar(e->Graphics);
		}

		System::Void Form_Game3_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
		{
			if (e->KeyCode == Keys::Up)
			{
				tecla_arriba = true;
			}

			else if (e->KeyCode == Keys::Down)
			{
				tecla_abajo = true;
			}

			else if (e->KeyCode == Keys::Left)
			{
				tecla_izquierda = true;
			}

			else if (e->KeyCode == Keys::Right)
			{
				tecla_derecha = true;
			}

			else if (e->KeyCode == Keys::Space)
			{
				controladora->lanzar_pokeball();
				e->Handled = true;
			}

			actualizar_direccion();
		}

		System::Void Form_Game3_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
		{
			if (e->KeyCode == Keys::Up)
			{
				tecla_arriba = false;
			}

			else if (e->KeyCode == Keys::Down)
			{
				tecla_abajo = false;
			}

			else if (e->KeyCode == Keys::Left)
			{
				tecla_izquierda = false;
			}

			else if (e->KeyCode == Keys::Right)
			{
				tecla_derecha = false;
			}

			actualizar_direccion();
		}

		System::Void button1_PreviewKeyDown(System::Object^ sender, System::Windows::Forms::PreviewKeyDownEventArgs^ e)
		{
			e->IsInputKey = true;
		}

		System::Void button1_Click(System::Object^ sender, System::EventArgs^ e)
		{
			this->Close();
		}
	};
}