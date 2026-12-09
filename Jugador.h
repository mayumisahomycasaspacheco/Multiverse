#pragma once
using namespace System;
using namespace System::Drawing;

#include "Direccion.h"

ref class Jugador
{
private:
	int x, y;
	int x_inicial, y_inicial;
	int dx, dy;
	int ancho, alto;
	int escala;
	int velocidad;
	int indice_filas;
	int indice_columnas;
	int contador;
	Bitmap^ sprite_jugador;
	Direccion direccion;
	Direccion mirando;
public:
	Jugador(int x_inicial, int y_inicial);
	~Jugador();

	void cargar_jugador(String^ ruta_sprite_jugador);
	void dibujar_jugador(Graphics^ graphics);
	void mover_jugador(int ancho_ventana, int alto_ventana);
	void cambiar_direccion(Direccion cambiar_direccion);
	void regresar_inicio();

	Direccion direccion_mirando();
	int centro_x();
	int centro_y();

	Rectangle area_colision();
};

Jugador::Jugador(int x_inicial, int y_inicial)
{
	this->x_inicial = x_inicial;
	this->y_inicial = y_inicial;
	x = x_inicial;
	y = y_inicial;
	dx = 0;
	dy = 0;
	escala = 3;
	velocidad = 8;
	indice_filas = 0;
	indice_columnas = 0;
	contador = 0;
	direccion = Direccion::Ninguna;
	mirando = Direccion::Abajo;
}

Jugador::~Jugador()
{
	delete sprite_jugador;
}

void Jugador::cargar_jugador(String^ ruta_sprite_jugador)
{
	sprite_jugador = gcnew Bitmap(ruta_sprite_jugador);
	ancho = sprite_jugador->Width / 3;
	alto = sprite_jugador->Height / 4;
}

void Jugador::dibujar_jugador(Graphics^ graphics)
{
	Rectangle origen = Rectangle(indice_columnas * ancho, indice_filas * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(sprite_jugador, destino, origen, GraphicsUnit::Pixel);
}

void Jugador::cambiar_direccion(Direccion nueva_direccion)
{
	direccion = nueva_direccion;

	if (direccion == Direccion::Arriba)
	{
		dx = 0;
		dy = -velocidad;
		indice_filas = 3;
		mirando = direccion;
	}

	else if (direccion == Direccion::Abajo)
	{
		dx = 0;
		dy = velocidad;
		indice_filas = 0;
		mirando = direccion;
	}

	else if (direccion == Direccion::Izquierda)
	{
		dx = -velocidad;
		dy = 0;
		indice_filas = 1;
		mirando = direccion;
	}

	else if (direccion == Direccion::Derecha)
	{
		dx = velocidad;
		dy = 0;
		indice_filas = 2;
		mirando = direccion;
	}

	else
	{
		dx = 0;
		dy = 0;
	}
}

void Jugador::mover_jugador(int ancho_ventana, int alto_ventana)
{
	x = x + dx;
	y = y + dy;

	if (x < 0)
	{
		x = 0;
	}

	if (x + ancho * escala > ancho_ventana)
	{
		x = ancho_ventana - ancho * escala;
	}

	if (y < 0)
	{
		y = 0;
	}

	if (y + alto * escala > alto_ventana)
	{
		y = alto_ventana - alto * escala;
	}

	if (dx != 0 || dy != 0)
	{
		contador = contador + 1;

		if (contador >= 5)
		{
			contador = 0;

			indice_columnas = indice_columnas + 1;

			if (indice_columnas > 2)
			{
				indice_columnas = 0;
			}
		}
	}

	else
	{
		contador = 0;
		indice_columnas = 0;
	}
}

void Jugador::regresar_inicio()
{
	x = x_inicial;
	y = y_inicial;
	dx = 0;
	dy = 0;
	direccion = Direccion::Ninguna;
	indice_columnas = 0;
	contador = 0;
}

Direccion Jugador::direccion_mirando()
{
	return mirando;
}

int Jugador::centro_x()
{
	return x + (ancho * escala) / 2;
}

int Jugador::centro_y()
{
	return y + (alto * escala) / 2;
}

Rectangle Jugador::area_colision()
{
	return Rectangle(x + 4, y + 4, ancho * escala - 8, alto * escala - 8);
}