#include "Menu.h"


Menu::Menu() {

	fondo = LoadTexture("assets/fondoMenu.png");
	SetTextureFilter(fondo, TEXTURE_FILTER_BILINEAR);
	ancho = 0;
	alto = 0;
	color = WHITE;

}

void Menu::Dibujar() {
	DrawTexture(fondo, ancho, alto, color);
	const char* texto = "MICHI CARAVAN";
	int fontSize = 80;

	int textW = MeasureText(texto, fontSize);
	int alturaY = -250;
	int x = GetScreenWidth() / 2 - textW / 2;
	int y = GetScreenHeight() / 2 - fontSize / 2 + alturaY;
	DrawText(texto, x, y, fontSize, DARKBLUE);
	
	
}


void Menu::Unload() {

	UnloadTexture(fondo);
	SetTextureFilter(fondo, TEXTURE_FILTER_BILINEAR);
}

