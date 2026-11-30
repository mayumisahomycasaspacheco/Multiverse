#pragma once
using namespace System;
using namespace System::Drawing;

enum class Direccion {Arriba, Abajo, Izquierda, Derecha};

ref class Ninja
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int indice_filas;
	int indice_columnas;
	Direccion direccion;
public:
	Ninja();
	~Ninja();

	void cargar_ninja();
	void dibujar_ninja();
	void mover_ninja();
	void direccion_ninja();
};

Ninja::Ninja()
{
	x = 200;
	y = 300;
	dx = 0;
	dy = 0;
	indice_filas = 0;
	indice_columnas = 0;
}

Ninja::Ninja()
{
	//Destructor vacio
}