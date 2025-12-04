#pragma once
#include "raylib.h"
class Plataforma{
private:
	Vector2 pos;
	Vector2 tamaño;
	Color color;


public:
	Plataforma(float x, float y, float width, float height, Color col = GRAY);
	Rectangle GetRect();
	void Dibujar();
	
};


