#pragma once
using namespace System;
using namespace System::Drawing;

enum class Direccion {Ninguna, Arriba, Abajo, Izquierda, Derecha};

ref class Ninja
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int escala;
	int velocidad;
	int indice_filas;
	int indice_columnas;
	int contador;
	Bitmap^ sprite_ninja;
	Direccion direccion;
public:
	Ninja();
	~Ninja();

	void cargar_ninja(String^ ruta_sprite_ninja);
	void dibujar_ninja(Graphics^ graphics);
	void mover_ninja(int ancho_ventana, int alto_ventana);
	void cambiar_direccion(Direccion cambiar_direccion);
	void regresar_inicio();

	Rectangle area_colision();
};

Ninja::Ninja()
{
	x = 200;
	y = 300;
	dx = 0;
	dy = 0;
	escala = 3;
	velocidad = 12;
	indice_filas = 0;
	indice_columnas = 0;
	contador = 0;
	direccion = Direccion::Ninguna;
}

Ninja::~Ninja()
{
	delete sprite_ninja;
}

void Ninja::cargar_ninja(String^ ruta_sprite_ninja)
{
	sprite_ninja = gcnew Bitmap(ruta_sprite_ninja);
	ancho = sprite_ninja->Width / 3;
	alto = sprite_ninja->Height / 4;
}

void Ninja::dibujar_ninja(Graphics^ graphics)
{
	Rectangle origen = Rectangle(indice_columnas * ancho, indice_filas * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(sprite_ninja, destino, origen, GraphicsUnit::Pixel);
}

void Ninja::cambiar_direccion(Direccion nueva_direccion)
{
	direccion = nueva_direccion;

	if (direccion == Direccion::Arriba)
	{
		dx = 0;
		dy = -velocidad;
		indice_filas = 3;
	}

	else if (direccion == Direccion::Abajo)
	{
		dx = 0;
		dy = velocidad;
		indice_filas = 0;
	}

	else if (direccion == Direccion::Izquierda)
	{
		dx = -velocidad;
		dy = 0;
		indice_filas = 1;
	}

	else if (direccion == Direccion::Derecha)
	{
		dx = velocidad;
		dy = 0;
		indice_filas = 2;
	}

	else
	{
		dx = 0;
		dy = 0;
	}
}

void Ninja::mover_ninja(int ancho_ventana, int alto_ventana)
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

void Ninja::regresar_inicio()
{
	x = 200;
	y = 300;
	dx = 0;
	dy = 0;
	direccion = Direccion::Ninguna;
	indice_columnas = 0;
	contador = 0;
}

Rectangle Ninja::area_colision()
{
	return Rectangle(x + 4, y + 4, ancho * escala - 8, alto * escala - 8);
}