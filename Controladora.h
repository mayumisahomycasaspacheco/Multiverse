#pragma once
#include "Ninja.h"
#include "Shuriken.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora
{
private:
	Ninja^ ninja;
	List<Shuriken^>^ shurikens;
	Bitmap^ sprite_shuriken;

	Random^ azar;

	int vidas;
	int tiempo_total;
	int segundos_restantes;
	DateTime inicio;
	int estado;
	int contador_creacion;
public:
	Controladora();
	~Controladora();

	void crear_shuriken(int ancho_ventana, int alto_ventana);
	void direccion_ninja(Direccion nueva_direccion);
	void mover(int ancho_ventana, int alto_ventana);
	void revisar_colisiones(int ancho_ventana, int alto_ventana);
	void dibujar(Graphics^ graphics);

	bool juego_terminado();
};

Controladora::Controladora()
{
	sprite_shuriken = gcnew Bitmap("sprites/Sprite-0002.png");
	ninja = gcnew Ninja();
	ninja->cargar_ninja("sprites/Sprite-0001.png");
	shurikens = gcnew List<Shuriken^>();
	azar = gcnew Random();

	vidas = 3;
	tiempo_total = 30;
	segundos_restantes = tiempo_total;
	inicio = DateTime::Now;
	estado = 0;
	contador_creacion = 0;
}

Controladora::~Controladora()
{
	delete sprite_shuriken;
	delete ninja;
}

void Controladora::crear_shuriken(int ancho_ventana, int alto_ventana)
{
	shurikens->Add(gcnew Shuriken(ancho_ventana, alto_ventana, azar, sprite_shuriken));
}

void Controladora::direccion_ninja(Direccion nueva_direccion)
{
	ninja->cambiar_direccion(nueva_direccion);
}

void Controladora::mover(int ancho_ventana, int alto_ventana)
{
	if (estado != 0)
	{
		return;
	}

	ninja->mover_ninja(ancho_ventana, alto_ventana);

	for (int i = 0; i < shurikens->Count; i++)
	{
		shurikens[i]->mover_shuriken(ancho_ventana, alto_ventana);
	}

	contador_creacion = contador_creacion + 1;

	if (contador_creacion >= 100)
	{
		contador_creacion = 0;

		if (shurikens->Count < 10)
		{
			shurikens->Add(gcnew Shuriken(ancho_ventana, alto_ventana, azar, sprite_shuriken));
		}
	}

	int transcurrido = (int)(DateTime::Now - inicio).TotalSeconds;
	segundos_restantes = tiempo_total - transcurrido;

	if (segundos_restantes <= 0)
	{
		segundos_restantes = 0;
		estado = 1;
	}
}

void Controladora::revisar_colisiones(int ancho_ventana, int alto_ventana)
{
	if (estado != 0)
	{
		return;
	}

	for (int i = shurikens->Count - 1; i >= 0; i--)
	{
		for (int j = i - 1; j >= 0; j--)
		{
			if (shurikens[i]->area_colision().IntersectsWith(shurikens[j]->area_colision()))
			{
				shurikens->RemoveAt(i);
				shurikens->RemoveAt(j);

				shurikens->Add(gcnew Shuriken(ancho_ventana, alto_ventana, azar, sprite_shuriken));

				return;
			}
		}
	}

	for (int i = 0; i < shurikens->Count; i++)
	{
		if (ninja->area_colision().IntersectsWith(shurikens[i]->area_colision()))
		{
			vidas = vidas - 1;
			ninja->regresar_inicio();

			if (vidas <= 0)
			{
				vidas = 0;
				estado = 2;
			}

			break;
		}
	}
}

void Controladora::dibujar(Graphics^ graphics)
{
	for (int i = 0; i < shurikens->Count; i++)
	{
		shurikens[i]->dibujar_shuriken(graphics);
	}

	ninja->dibujar_ninja(graphics);

	System::Drawing::Font^ fuente = gcnew System::Drawing::Font("Arial", 14);
	graphics->DrawString("Vidas: " + vidas + "     Tiempo: " + segundos_restantes, fuente, Brushes::Black, 10, 10);

	if (estado == 1)
	{
		System::Drawing::Font^ fuente_grande = gcnew System::Drawing::Font("Arial", 40);
		graphics->DrawString("GANASTE", fuente_grande, Brushes::Green, 150, 150);
	}

	else if (estado == 2)
	{
		System::Drawing::Font^ fuente_grande = gcnew System::Drawing::Font("Arial", 40);
		graphics->DrawString("PERDISTE", fuente_grande, Brushes::Red, 150, 150);
	}
}

bool Controladora::juego_terminado()
{
	return estado != 0;
}