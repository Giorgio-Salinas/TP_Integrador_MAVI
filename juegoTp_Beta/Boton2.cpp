#include "Boton2.h"

Boton2::Boton2() {
	textura = LoadTexture("assets/botonSalir.png");
	SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
	pos = { 400.0f, 200.0f };
	escala = 0.50f;
	ancho = textura.width * escala;
	alto = textura.height * escala;
	sonidoBoton2 = LoadSound("assets/sonidoBoton.mp3");
	clickBoton2 = false;

	color = WHITE;

	pos.x = GetScreenWidth() / 2 - ancho / 2;
	pos.y = GetScreenHeight() / 2 - alto / 2;
	

}


void Boton2::Dibujar() {
	DrawTextureEx(textura, pos, 0.0f, escala, color);
}

// devuelve rectangulo para colision con el mouse/clicks
Rectangle Boton2::GetRect(){
	return Rectangle{ pos.x, pos.y, ancho, alto };
}

void Boton2::clickB2() {
	clickBoton2 = true;
	PlaySound(sonidoBoton2);
}

void Boton2::Unload() {
	UnloadTexture(textura);
	UnloadSound(sonidoBoton2);
}