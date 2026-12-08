#pragma once
using namespace System;
using namespace System::Drawing;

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

	void elegir_direccion();
	void aplicar_direccion();
public:
	Pokemon(int ancho_ventana, int alto_ventana, Random^ azar, Bitmap^ sprite);
	~Pokemon();

	void dibujar_pokemon(Graphics^ graphics);
	void mover_pokemon(int ancho_ventana, int alto_ventana);
	void capturar();
	void reaparecer(int ancho_ventana, int alto_ventana);
	bool esta_capturado();

	Rectangle area_colision();
};