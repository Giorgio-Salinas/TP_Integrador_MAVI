#include "Plataforma.h"

Plataforma::Plataforma(float x, float y, float width, float height, Color col){	

	
	pos = { x, y };
	tamaño = { width, height };
	color = col;
}

Rectangle Plataforma::GetRect(){
	return Rectangle{ pos.x, pos.y, tamaño.x, tamaño.y };
}
void Plataforma::Dibujar()
{
	DrawRectangleRec(GetRect(), color);
	DrawRectangleLinesEx(GetRect(), 3, GREEN);
	
}
