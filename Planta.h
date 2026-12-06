#pragma once
using namespace System;
using namespace System::Drawing;

ref class Planta
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int escala;
	int velocidad;
	int direccion;
	int ticks_cambio;
	int indice_filas;
	int indice_columnas;
	int contador;
	Bitmap^ sprite;
	Random^ azar;
public:
	Planta(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite);
	~Planta();

	void dibujar_planta(Graphics^ graphics);
	void mover_planta(int ancho_ventana, int alto_ventana);

	Rectangle area_colision();
private:
	void elegir_direccion();
	void aplicar_direccion();
};

Planta::Planta(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite)
{
	this->sprite = sprite;
	this->azar = azar;
	escala = 1;
	ancho = sprite->Width / 3;
	alto = sprite->Height / 4;
	velocidad = azar->Next(2, 5);
	indice_columnas = 0;
	contador = 0;

	x = azar->Next(0, ancho_ventana - ancho * escala);
	y = azar->Next(0, alto_ventana - alto * escala);

	elegir_direccion();
}

Planta::~Planta()
{
	//Destructor vacio
}

void Planta::elegir_direccion()
{
	direccion = azar->Next(0, 4);
	ticks_cambio = azar->Next(20, 60);
	aplicar_direccion();
}

void Planta::aplicar_direccion()
{
	if (direccion == 0)
	{
		dx = 0;
		dy = velocidad;
		indice_filas = 0;
	}

	else if (direccion == 1)
	{
		dx = -velocidad;
		dy = 0;
		indice_filas = 1;
	}

	else if (direccion == 2)
	{
		dx = velocidad;
		dy = 0;
		indice_filas = 2;
	}

	else
	{
		dx = 0;
		dy = -velocidad;
		indice_filas = 3;
	}
}

void Planta::dibujar_planta(Graphics^ graphics)
{
	Rectangle origen = Rectangle(indice_columnas * ancho, indice_filas * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(sprite, destino, origen, GraphicsUnit::Pixel);
}

void Planta::mover_planta(int ancho_ventana, int alto_ventana)
{
	x = x + dx;
	y = y + dy;

	if (x < 0)
	{
		x = 0;
		direccion = 3 - direccion;
		aplicar_direccion();
	}

	if (x + ancho * escala > ancho_ventana)
	{
		x = ancho_ventana - ancho * escala;
		direccion = 3 - direccion;
		aplicar_direccion();
	}

	if (y < 0)
	{
		y = 0;
		direccion = 3 - direccion;
		aplicar_direccion();
	}

	if (y + alto * escala > alto_ventana)
	{
		y = alto_ventana - alto * escala;
		direccion = 3 - direccion;
		aplicar_direccion();
	}

	ticks_cambio = ticks_cambio - 1;

	if (ticks_cambio <= 0)
	{
		elegir_direccion();
	}

	contador = contador + 1;

	if (contador > 5)
	{
		contador = 0;
		indice_columnas = indice_columnas + 1;

		if (indice_columnas > 2)
		{
			indice_columnas = 0;
		}
	}
}

Rectangle Planta::area_colision()
{
	return Rectangle(x + 4, y + 4, ancho * escala - 8, alto * escala - 8);
}

