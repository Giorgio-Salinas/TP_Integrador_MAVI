#include "Boton.h"

Boton::Boton() {
	textura = LoadTexture("assets/botonJugar.png");
	SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
	pos = { 400.0f, 200.0f };
	escala = 0.50f;
	ancho = textura.width * escala;
	alto = textura.height * escala;
	color = WHITE;
	pos.x = GetScreenWidth() / 2 - ancho / 2;
	pos.y = GetScreenHeight()  / 2 - alto / 2;
	pos.y -= 100;
	sonidoBoton = LoadSound("assets/sonidoBoton.mp3");
	clickBoton = false;
}


void Boton::Dibujar() {
	DrawTextureEx(textura, pos, 0.0f, escala, color);
}

Rectangle Boton::GetRect() {
	return Rectangle{ pos.x, pos.y, ancho, alto};
}
void Boton::clickB() {
	clickBoton = true;
	PlaySound(sonidoBoton);
	
}

void Boton::Unload() {
	UnloadTexture(textura);
	UnloadSound(sonidoBoton);
}