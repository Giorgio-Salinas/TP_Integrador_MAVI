#pragma once
#include "raylib.h"
class Enemigo{
private:
	Vector2 pos;
	Vector2 vel;
	int ancho;
	int alto;
	float escala;
	Color color;
	Texture2D textura;

public:
	Enemigo();
	Enemigo(float x, float y);
	void Actualizar(float dt);
	void Dibujar();
	void Unload();
	Rectangle GetRect();
	void DrawHitbox(bool siHayColision);
	void setVelX(float nuevaVelX);
};

