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
	vidas = 5;
	tiempo_total = 20;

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

void Controladora3::revisar_colisiones()
{
	if (estado != 0 || pokeball == nullptr)
	{
		return;
	}

	if (pokeball->esta_volando())
	{
		if (pokeball->area_colision().IntersectsWith(pokemon->area_colision()))
		{
			pokeball->atrapar();
			pokemon->capturar();
			capturas = capturas + 1;
		}

		else if (pokeball->salio_de_ventana(ancho_ventana, alto_ventana))
		{
			quitar_pokeball();
			perder_vida();
		}
	}

	else if (pokeball->termino_captura())
	{
		quitar_pokeball();
		pokemon->reaparecer(ancho_ventana, alto_ventana);
	}
}

void Controladora3::quitar_pokeball()
{
	delete pokeball;
	pokeball = nullptr;
}

void Controladora3::perder_vida()
{
	vidas = vidas - 1;
	jugador->regresar_inicio();

	if (vidas <= 0)
	{
		vidas = 0;
		estado = 2;
	}
}

void Controladora3::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	pokemon->dibujar_pokemon(graphics);

	if (pokeball != nullptr)
	{
		pokeball->dibujar_pokeball(graphics);
	}

	jugador->dibujar_jugador(graphics);

	System::Drawing::Font^ fuente = gcnew System::Drawing::Font("Arial", 14);
	graphics->DrawString("Vidas: " + vidas + "     Tiempo: " + segundos_restantes + "     Capturas: " + capturas, fuente, Brushes::White, 10, 10);

	if (estado == 1)
	{
		System::Drawing::Font^ fuente_grande = gcnew System::Drawing::Font("Arial", 40);
		graphics->DrawString("GANASTE", fuente_grande, Brushes::Gold, (float)(ancho_ventana / 2 - 130), (float)(alto_ventana / 2 - 40));
	}

	else if (estado == 2)
	{
		System::Drawing::Font^ fuente_grande = gcnew System::Drawing::Font("Arial", 40);
		graphics->DrawString("PERDISTE", fuente_grande, Brushes::Red, (float)(ancho_ventana / 2 - 140), (float)(alto_ventana / 2 - 40));
	}
}

bool Controladora3::juego_terminado()
{
	return estado != 0;
}