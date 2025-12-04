#include "Enemigo.h"


Enemigo::Enemigo() {
	pos = { 20, 500 };
	escala = 0.08f;;
	ancho = 500;
	alto = 500;
	color = WHITE;
	vel = { 400.0f, 0.0f };
	textura = LoadTexture("assets/enemigo.png");
	SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
}
Enemigo::Enemigo(float x, float y) {
	pos = { x, y };
	escala = 0.08f;;
	ancho = 500;
	alto = 500;
	color = WHITE;
	vel = { 400.0f, 0.0f };
	textura = LoadTexture("assets/enemigo.png");
	SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
}
// cambia la velocidad del enemigo
void Enemigo::setVelX(float nuevaVelX) {
	vel.x = nuevaVelX;
}
// devuelve el rectangulo de colision 
Rectangle Enemigo::GetRect() {
	return Rectangle{ pos.x, pos.y, ancho * escala, alto * escala };
}
//dibuja el contorno del hitbox 
void Enemigo::DrawHitbox(bool siHayColision) {
	if (siHayColision) {
		DrawRectangleLinesEx(GetRect(), 3, RED);
	}
}


void Enemigo::Dibujar() {
	DrawTextureEx(textura, pos, 0.0f, escala, color);
}

void Enemigo::Actualizar(float dt) {
	float deltaTime = GetFrameTime();
	pos.x += vel.x * dt;
	float ancho = textura.width * escala;
	if (pos.x <= 0 || pos.x + textura.width * escala >= 1080) {
		vel.x *= -1;


	}
}



void Enemigo::Unload(){
	UnloadTexture(textura);
}
