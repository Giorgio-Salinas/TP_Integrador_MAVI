#pragma once
#include "raylib.h"

class Portal {
	private:
	Texture2D textura;
	Vector2 pos;
	float ancho;
	float alto;
	float escala;
	Sound sonidoGanar;
	Color color;
	
	public:
		Portal();
		void Dibujar();
		Rectangle GetRect();
		void DrawHitbox(bool siColision);
		void Unload();
		void clickP();
		bool clickPortal;
	
};

