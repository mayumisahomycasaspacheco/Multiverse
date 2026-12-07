#pragma once
#include "Zombie.h"
#include "Planta.h"
#include "Ficha.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora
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
	Controladora(int ancho_ventana, int alto_ventana);
	~Controladora();

	void direccion_zombie(Direccion nueva_direccion);
	void mover();
	void revisar_colisiones();
	void dibujar(Graphics^ graphics);

	bool juego_terminado;
};

Controladora::Controladora(int ancho_ventana, int alto_ventana)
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

Controladora::~Controladora()
{
	delete fondo;
	delete sprite_planta;
	delete zombie;
}

void Controladora::direccion_zombie(Direccion nueva_direccion)
{
	zombie->cambiar_direccion(nueva_direccion);
}

void Controladora::mover()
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

