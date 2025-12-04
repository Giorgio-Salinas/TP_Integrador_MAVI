#pragma once
#include "raylib.h"
#include "Boton.h"

class Menu{

private:
	Texture2D fondo;
	Color color;
	int ancho;
	int alto;
	

public:

	Menu();
	void Dibujar();
	void Unload();
};

