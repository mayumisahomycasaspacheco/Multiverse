#pragma once
#include "Ninja.h"
#include "Shuriken.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora
{
private:
	Ninja^ ninja;
	List<Shuriken^>^ shurikens;
	Bitmap^ sprite_shuriken;

	Random^ azar;

	int vidas;
	int tiempo_total;
	int segundos_restantes;
	DateTime inicio;
	int estado;
	int contador_creacion;
public:
	Controladora();
	~Controladora();

	void crear_shuriken(int ancho_ventana, int alto_ventana);
	void direccion_ninja(Direccion nueva_direccion);
	void mover(int ancho_ventana, int alto_ventana);
	void revisar_colisiones(int ancho_ventana, int alto_ventana);
	void dibujar(Graphics^ graphics);

	bool juego_terminado();
};