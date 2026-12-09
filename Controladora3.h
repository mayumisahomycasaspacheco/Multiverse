#pragma once
#include "Jugador.h"
#include "Pokemon.h"
#include "Pokeball.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora3
{
private:
	Jugador^ jugador;
	Pokemon^ pokemon;
	Pokeball^ pokeball;

	Bitmap^ fondo;
	Bitmap^ sprite_pokemon;

	Random^ azar;

	int ancho_ventana;
	int alto_ventana;

	int x_inicial;
	int y_inicial;
	int vidas;
	int tiempo_total;
	int segundos_restantes;
	DateTime inicio;

	int capturas;
	int estado;
public:
	Controladora3(int ancho_ventana, int alto_ventana);
	~Controladora3();

	void dibujar(Graphics^ graphics);

private:

};

Controladora3::Controladora3(int ancho_ventana, int alto_ventana)
{
	this->ancho_ventana = ancho_ventana;
	this->alto_ventana = alto_ventana;

	x_inicial = 200;
	y_inicial = 300;
	vidas = 10;
	tiempo_total = 20;

	fondo = gcnew Bitmap("sprites/Sprite-0003.png");
	sprite_pokemon = gcnew Bitmap("sprites/Sprite-0007.png");

	azar = gcnew Random();

	jugador = gcnew Jugador(x_inicial, y_inicial);
	jugador->cargar_jugador("sprites/Sprite-0006.png");
	pokemon = gcnew Pokemon(ancho_ventana, alto_ventana, azar, sprite_pokemon);
	pokeball = nullptr;

	segundos_restantes = tiempo_total;
	inicio = DateTime::Now;

	capturas = 0;
	estado = 0;
}

Controladora3::~Controladora3()
{
	delete pokeball;
	delete jugador;
	delete pokemon;

	delete fondo;
}

void Controladora3::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(fondo, 0, 0, ancho_ventana, alto_ventana);

	pokemon->dibujar_pokemon(graphics);

	if (pokeball != nullptr)
	{
		pokeball->dibujar_pokeball(graphics);
	}

	jugador->dibujar_jugador(graphics);
}