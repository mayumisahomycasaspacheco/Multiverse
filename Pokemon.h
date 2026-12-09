#pragma once
using namespace System;
using namespace System::Drawing;

//El pikachu: se mueve solo y al azar por toda la ventana
ref class Pokemon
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
	bool capturado;
	Bitmap^ sprite;
	Random^ azar;
public:
	Pokemon(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite);
	~Pokemon();

	void dibujar_pokemon(Graphics^ graphics);
	void mover_pokemon(int ancho_ventana, int alto_ventana);
	void capturar();
	void reaparecer(int ancho_ventana, int alto_ventana);
	bool esta_capturado();

	Rectangle area_colision();
private:
	void elegir_direccion();
	void aplicar_direccion();
};

Pokemon::Pokemon(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite)
{
	this->sprite = sprite;
	this->azar = azar;
	escala = 3;
	ancho = sprite->Width / 3;
	alto = sprite->Height / 6;
	velocidad = azar->Next(3, 6);
	indice_columnas = 0;
	contador = 0;
	capturado = false;

	x = azar->Next(0, ancho_ventana - ancho * escala);
	y = azar->Next(0, alto_ventana - alto * escala);

	elegir_direccion();
}

Pokemon::~Pokemon()
{
	//Destructor vacio
}

void Pokemon::elegir_direccion()
{
	direccion = azar->Next(0, 4);
	ticks_cambio = azar->Next(20, 60);
	aplicar_direccion();
}

void Pokemon::aplicar_direccion()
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

void Pokemon::dibujar_pokemon(Graphics^ graphics)
{
	if (capturado)
	{
		return;
	}

	Rectangle origen = Rectangle(indice_columnas * ancho, indice_filas * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(sprite, destino, origen, GraphicsUnit::Pixel);
}

void Pokemon::mover_pokemon(int ancho_ventana, int alto_ventana)
{
	if (capturado)
	{
		return;
	}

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

	if (contador >= 6)
	{
		contador = 0;
		indice_columnas = indice_columnas + 1;

		if (indice_columnas > 2)
		{
			indice_columnas = 0;
		}
	}
}

void Pokemon::capturar()
{
	capturado = true;
}

void Pokemon::reaparecer(int ancho_ventana, int alto_ventana)
{
	capturado = false;

	x = azar->Next(0, ancho_ventana - ancho * escala);
	y = azar->Next(0, alto_ventana - alto * escala);

	elegir_direccion();
}

bool Pokemon::esta_capturado()
{
	return capturado;
}

Rectangle Pokemon::area_colision()
{
	return Rectangle(x + 4, y + 4, ancho * escala - 8, alto * escala - 8);
}