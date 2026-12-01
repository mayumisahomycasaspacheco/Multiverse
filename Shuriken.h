#pragma once
using namespace System;
using namespace System::Drawing;

ref class Shuriken
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int escala;
	int cuadro;
	int contador;
	Bitmap^ sprite;
public:
	Shuriken(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite);
	~Shuriken();

	void dibujar_shuriken(Graphics^ graphics);
	void mover_shuriken(int ancho_ventana, int alto_ventana);

	Rectangle area_colision();
};

Shuriken::Shuriken(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite)
{
	this->sprite = sprite;
	escala = 1;
	ancho = sprite->Width / 3;
	alto = sprite->Height / 4;
	cuadro = 0;
	contador = 0;

	x = azar->Next(0, ancho_ventana - ancho * escala);
	y = azar->Next(0, ancho_ventana - alto * escala);

	dx = azar->Next(2, 5);

	if (azar->Next(0, 2) == 0)
	{
		dx = -dx;
	}

	dy = azar->Next(2, 5);

	if (azar->Next(0, 2) == 0)
	{
		dy = -dy;
	}
}

Shuriken::~Shuriken()
{
	//Destructor vacio
}

void Shuriken::dibujar_shuriken(Graphics^ graphics)
{
	int fila = cuadro / 3;
	int columna = cuadro % 3;

	Rectangle origen = Rectangle(columna * ancho, fila * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->DrawImage(sprite, destino, origen, GraphicsUnit::Pixel);
}

void Shuriken::mover_shuriken(int ancho_ventana, int alto_ventana)
{
	x = x + dx;
	y = y + dy;

	if (x < 0)
	{
		x = 0;
		dx = -dx;
	}

	if (x + ancho * escala > ancho_ventana)
	{
		x = ancho_ventana - ancho * escala;
		dx = -dx;
	}

	if (y < 0)
	{
		y = 0;
		dy = -dy;
	}

	if (y + alto * escala > alto_ventana)
	{
		y = alto_ventana - alto * escala;
		dy = -dy;
	}

	contador = contador + 1;

	if (contador >= 2)
	{
		contador = 0;
		cuadro = cuadro + 1;

		if (cuadro > 11)
		{
			cuadro = 0;
		}
	}
}

Rectangle Shuriken::area_colision()
{
	return Rectangle(x + 5, y + 5, ancho * escala - 10, alto * escala - 10);
}