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
	ancho = sprite_jugador->Width / 4;
	alto = sprite_jugador->Height / 4;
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