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

