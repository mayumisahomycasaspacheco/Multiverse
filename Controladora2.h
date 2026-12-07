#pragma once
#include "Zombie.h"
#include "Planta.h"
#include "Ficha.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora2
{
private:
	Zombie^ zombie;
	List<Planta^>^ plantas;
	Ficha^ ficha;

	Bitmap^ fondo;
	Bitmap^ sprite_planta;

	Random^ azar;

	int ancho_ventana;
	int alto_ventana;
	Rectangle meta;

	int vidas;
	int estado;

	bool inmune;
	int tiempo_inmunidad;
	int segundos_inmune;
	DateTime inicio_inmunidad;

	int contador_ficha;
public:
	Controladora2(int ancho_ventana, int alto_ventana);
	~Controladora2();

	void direccion_zombie(Direccion nueva_direccion);
	void mover();
	void revisar_colisiones();
	void dibujar(Graphics^ graphics);

	bool juego_terminado();
};

Controladora2::Controladora2(int ancho_ventana, int alto_ventana)
{
	this->ancho_ventana = ancho_ventana;
	this->alto_ventana = alto_ventana;

	fondo = gcnew Bitmap("sprites/Sprite-0003.png");
	sprite_planta = gcnew Bitmap("sprites/Sprite-0005.png");

	zombie = gcnew Zombie();
	zombie->cargar_zombie("sprites/Sprite-0004.png");

	azar = gcnew Random();

	plantas = gcnew List<Planta^>();
	int cantidad_plantas = azar->Next(5, 9);

	for (int i = 0; i < cantidad_plantas; i++)
	{
		plantas->Add(gcnew Planta(ancho_ventana, alto_ventana, azar, sprite_planta));
	}

	ficha = nullptr;
	contador_ficha = 0;

	meta = Rectangle(ancho_ventana - 60, 0, 60, alto_ventana);

	vidas = azar->Next(5, 11);
	estado = 0;

	inmune = false;
	tiempo_inmunidad = 0;
	segundos_inmune = 0;
}

Controladora2::~Controladora2()
{
	delete fondo;
	delete sprite_planta;
	delete zombie;
}

void Controladora2::direccion_zombie(Direccion nueva_direccion)
{
	zombie->cambiar_direccion(nueva_direccion);
}

void Controladora2::mover()
{
	if (estado != 0)
	{
		return;
	}

	zombie->mover_zombie(ancho_ventana, alto_ventana);

	for (int i = 0; i < plantas->Count; i++)
	{
		plantas[i]->mover_planta(ancho_ventana, alto_ventana);
	}

	if (ficha == nullptr && !inmune)
	{
		contador_ficha = contador_ficha + 1;

		if (contador_ficha >= 100)
		{
			contador_ficha = 0;
			ficha = gcnew Ficha(ancho_ventana, alto_ventana, azar);
		}
	}

	if (inmune)
	{
		int transcurrido = (int)(DateTime::Now - inicio_inmunidad).TotalSeconds;
		segundos_inmune = tiempo_inmunidad - transcurrido;

		if (segundos_inmune <= 0)
		{
			segundos_inmune = 0;
			inmune = false;
		}
	}
}

void Controladora2::revisar_colisiones()
{
	if (estado != 0)
	{
		return;
	}

	if (!inmune)
	{
		for (int i = 0; i < plantas->Count; i++)
		{
			if (zombie->area_colision().IntersectsWith(plantas[i]->area_colision()))
			{
				vidas = vidas - 1;
				zombie->regresar_inicio();

				if (vidas <= 0)
				{
					vidas = 0;
					estado = 2;
					return;
				}

				break;
			}
		}
	}

	if (ficha != nullptr)
	{
		if (zombie->area_colision().IntersectsWith(ficha->area_colision()))
		{
			ficha = nullptr;

			inmune = true;
			tiempo_inmunidad = azar->Next(10, 16);
			segundos_inmune = tiempo_inmunidad;
			inicio_inmunidad = DateTime::Now;
		}
	}

	if (zombie->area_colision().IntersectsWith(meta))
	{
		estado = 1;
	}
}

void Controladora2::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(fondo, 0, 0, ancho_ventana, alto_ventana);

	graphics->FillRectangle(gcnew SolidBrush(Color::FromArgb(110, 80, 200, 90)), meta);
	graphics->DrawString("GOAL", gcnew System::Drawing::Font("Arial", 12), Brushes::Black, (float)(meta.X + 6), 10.0f);

	for (int i = 0; i < plantas->Count; i++)
	{
		plantas[i]->dibujar_planta(graphics);
	}

	if (ficha != nullptr)
	{
		ficha->dibujar_ficha(graphics);
	}

	zombie->dibujar_zombie(graphics);

	if (inmune)
	{
		Rectangle area = zombie->area_colision();
		graphics->DrawEllipse(gcnew Pen(Color::Cyan, 3), area.X - 8, area.Y - 8, area.Width + 16, area.Height + 16);
	}

	System::Drawing::Font^ fuente = gcnew System::Drawing::Font("Arial", 14);
	String^ texto = "Lives: " + vidas;

	if (inmune)
	{
		texto = texto + "       Inmune: " + segundos_inmune;
	}

	graphics->DrawString(texto, fuente, Brushes::Black, 10, 10);

	if (estado == 1)
	{
		System::Drawing::Font^ fuente_grande = gcnew System::Drawing::Font("Arial", 40);
		graphics->DrawString("YOU WIN", fuente_grande, Brushes::Green, 150, 150);
	}

	else if (estado == 2)
	{
		System::Drawing::Font^ fuente_grande = gcnew System::Drawing::Font("Arial", 40);
		graphics->DrawString("YOU LOST", fuente_grande, Brushes::Red, 150, 150);
	}
}

bool Controladora2::juego_terminado()
{
	return estado != 0;
}