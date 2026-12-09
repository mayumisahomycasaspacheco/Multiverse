#pragma once
using namespace System;
using namespace System::Drawing;

#include "Direccion.h"

//La pokeball que lanza el jugador
ref class Pokeball
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int escala;
	int velocidad;
	int estado;			//0 = volando, 1 = atrapando al pokemon
	int ticks_captura;
	int cuadro;
	int contador;
	Bitmap^ sprite;
public:
	Pokeball(int centro_x, int centro_y, Direccion direccion, Bitmap^ sprite);
	~Pokeball();

	void dibujar_pokeball(Graphics^ graphics);
	void mover_pokeball();
	void atrapar();
	bool esta_volando();
	bool salio_de_ventana(int ancho_ventana, int alto_ventana);
	bool termino_captura();

	Rectangle area_colision();
};

Pokeball::Pokeball(int centro_x, int centro_y, Direccion direccion, Bitmap^ sprite)
{
	this->sprite = sprite;
	escala = 2;
	ancho = sprite->Width / 3;
	alto = sprite->Height / 6;	//la pokeball usa las filas 4 (volando) y 5 (atrapando)
	velocidad = 16;
	estado = 0;
	ticks_captura = 0;
	cuadro = 0;
	contador = 0;

	x = centro_x - (ancho * escala) / 2;
	y = centro_y - (alto * escala) / 2;

	if (direccion == Direccion::Arriba)
	{
		dx = 0;
		dy = -velocidad;
	}

	else if (direccion == Direccion::Abajo)
	{
		dx = 0;
		dy = velocidad;
	}

	else if (direccion == Direccion::Izquierda)
	{
		dx = -velocidad;
		dy = 0;
	}

	else
	{
		dx = velocidad;
		dy = 0;
	}
}

Pokeball::~Pokeball()
{
	//Destructor vacio
}

void Pokeball::dibujar_pokeball(Graphics^ graphics)
{
	int fila = 4;

	if (estado == 1)
	{
		fila = 5;
	}

	Rectangle origen = Rectangle(cuadro * ancho, fila * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(sprite, destino, origen, GraphicsUnit::Pixel);
}

void Pokeball::mover_pokeball()
{
	int ticks_animacion = 2;

	if (estado == 0)
	{
		x = x + dx;
		y = y + dy;
	}

	else
	{
		ticks_captura = ticks_captura + 1;
		ticks_animacion = 6;
	}

	contador = contador + 1;

	if (contador >= ticks_animacion)
	{
		contador = 0;
		cuadro = cuadro + 1;

		if (cuadro > 2)
		{
			cuadro = 0;
		}
	}
}

void Pokeball::atrapar()
{
	estado = 1;
	ticks_captura = 0;
	dx = 0;
	dy = 0;
}

bool Pokeball::esta_volando()
{
	return estado == 0;
}

bool Pokeball::salio_de_ventana(int ancho_ventana, int alto_ventana)
{
	return x + ancho * escala < 0 || x > ancho_ventana || y + alto * escala < 0 || y > alto_ventana;
}

bool Pokeball::termino_captura()
{
	return estado == 1 && ticks_captura >= 30;
}

Rectangle Pokeball::area_colision()
{
	return Rectangle(x + 2, y + 2, ancho * escala - 4, alto * escala - 4);
}