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

	void direccion_jugador(Direccion nueva_direccion);
	void lanzar_pokeball();
	void mover();
	void revisar_colisiones();
	void dibujar(Graphics^ graphics);

	bool juego_terminado();
private:
	void quitar_pokeball();
	void perder_vida();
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
	delete sprite_pokemon;
}

void Controladora3::direccion_jugador(Direccion nueva_direccion)
{
	jugador->cambiar_direccion(nueva_direccion);
}

void Controladora3::lanzar_pokeball()
{
	if (estado != 0 || pokeball != nullptr)
	{
		return;
	}

	if (pokemon->esta_capturado())
	{
		return;
	}

	pokeball = gcnew Pokeball(jugador->centro_x(), jugador->centro_y(), jugador->direccion_mirando(), sprite_pokemon);
}

void Controladora3::mover()
{
	if (estado != 0)
	{
		return;
	}

	jugador->mover_jugador(ancho_ventana, alto_ventana);
	pokemon->mover_pokemon(ancho_ventana, alto_ventana);

	if (pokeball != nullptr)
	{
		pokeball->mover_pokeball();
	}

	int transcurrido = (int)(DateTime::Now - inicio).TotalSeconds;
	segundos_restantes = tiempo_total - transcurrido;

	if (segundos_restantes <= 0)
	{
		segundos_restantes = 0;
		estado = 1;
	}
}

bool Controladora3::juego_terminado()
{
	return estado != 0;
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