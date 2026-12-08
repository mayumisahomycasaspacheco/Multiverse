#pragma once
using namespace System;
using namespace System::Drawing;

#include "Direccion.h"

ref class Pokeball
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int escala;
	int velocidad;
	int estado;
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