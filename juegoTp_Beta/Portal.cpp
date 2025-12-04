#include "Portal.h"

Portal::Portal() {
	textura = LoadTexture("assets/portal.png");
	SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
	pos = { 950.0f, 210.0f };
	ancho = textura.width;
	alto = textura.height;
	escala = 0.3f;
	color = WHITE;
	sonidoGanar = LoadSound("assets/portal.mp3");
	clickPortal = false;
	

}

void Portal::clickP() {
	clickPortal = true;
	PlaySound(sonidoGanar);
	
}

void Portal::Dibujar() {

		Color portalColor = clickPortal ? GREEN : WHITE;
		DrawTextureEx(textura, pos, 0.0f, escala, portalColor);

	}


Rectangle Portal::GetRect() {
	return Rectangle{ pos.x, pos.y, ancho * escala, alto * escala };
}

void Portal::DrawHitbox(bool siColision) {
	if (siColision) {
		DrawRectangleLinesEx(GetRect(), 3, RED);
	}
}

void Portal::Unload() {
	UnloadTexture(textura);
	UnloadSound(sonidoGanar);
}