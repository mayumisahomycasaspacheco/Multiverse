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
	escala = 2;
	velocidad = 4;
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