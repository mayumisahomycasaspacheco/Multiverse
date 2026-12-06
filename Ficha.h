#pragma once
using namespace System;
using namespace System::Drawing;

ref class Ficha
{
private:
	int x, y;
	int tamano;
public:
	Ficha(int ancho_ventana, int alto_ventana, Random^ azar);
	~Ficha();

	void dibujar_ficha(Graphics^ graphics);

	Rectangle area_colision();
};

Ficha::Ficha(int ancho_ventana, int alto_ventana, Random^ azar)
{
	tamano = 24;

	x = azar->Next(0, ancho_ventana - tamano);
	y = azar->Next(0, alto_ventana - tamano);
}

Ficha::~Ficha()
{
	//destructor vacio
}

void Ficha::dibujar_ficha(Graphics^ graphics)
{
	graphics->FillEllipse(Brushes::Gold, x, y, tamano, tamano);
	graphics->DrawEllipse(Pens::DarkGoldenrod, x, y, tamano, tamano);
	graphics->FillEllipse(Brushes::LightYellow, x + 5, y + 4, 6, 6);
}

Rectangle Ficha::area_colision()
{
	return Rectangle(x, y, tamano, tamano);
}