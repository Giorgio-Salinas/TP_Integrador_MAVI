#include "Michi.h"
#include "Enemigo.h"


Michi::Michi() {
	Textura = LoadTexture("assets/gato.png");
	SetTextureFilter(Textura, TEXTURE_FILTER_BILINEAR);
	ancho = Textura.width / 3;
	alto = Textura.height / 3;
	escala = 0.70f;
	color = WHITE;
	pos = { 20.0f, 650.0f };
	vel = { 0.0f, 0.0f };
	enSuelo = true;
	saltos = 2;

	cuadroActual = 0;
	tiempoPorCuadro = 0.05f;
	temporizador = 0.0f;

	sonidoSalto = LoadSound("assets/mewJump.mp3");
	

}


void Michi::Actualizar(float dt, Plataforma plataforma[], int n) {


	pos.x += vel.x * dt;
	pos.y += vel.y * dt;

	enSuelo = false;

	Rectangle michiRect = { pos.x, pos.y, ancho * escala, alto * escala };

	//Verifica colisiones con cada plataforma
	for (int i = 0; i < n; i++) {
		Rectangle platRect = plataforma[i].GetRect();

		if (CheckCollisionRecs(michiRect, platRect)) {

			// colisión si Michi cae sobre la plataforma
			if (vel.y > 0 && pos.y + alto * escala >= platRect.y) {

				pos.y = platRect.y - alto * escala;
				vel.y = 0;
				enSuelo = true;
				saltos = 2;
			}
			
		}
		
		
	}
	//limites de la ventana
	if (pos.x < 0) {
		pos.x = 0;
	}
	if (pos.x + ancho * escala > 1080) {
		pos.x = 1080 - ancho * escala;
	}

	if (pos.y < 0) {
		pos.y = 0;
	}
	if (pos.y + alto * escala > 720) {
		pos.y = 720 - alto * escala;
		
	}

}
bool Michi::cayoFueraDePantalla(int screeHeigth ) {
	return (pos.y + alto * escala >= 720);
}

Rectangle Michi::GetRect() {
	return Rectangle{ pos.x, pos.y, ancho * escala, alto * escala };
}
	
void Michi::DrawHitbox(bool siColisiona) {
	if (siColisiona) {
		DrawRectangleLinesEx(GetRect(), 3, RED);
	

	}

}

void Michi::Animar() {
	temporizador += GetFrameTime();
	if (temporizador >= tiempoPorCuadro) {
		cuadroActual++;
		if (cuadroActual >= 9) {
			cuadroActual = 0;
		}
		temporizador = 0.0;	
	}
	
}

void Michi::Dibujar() {

		int frameX = (cuadroActual % 3) * ancho;
		int frameY = (cuadroActual / 3) * alto;

		Rectangle source = { (float)frameX, (float)frameY, (float)ancho, (float)alto };


		Rectangle dest = { pos.x, pos.y, ancho * escala, alto * escala };

		Vector2 origin = { 0.0f, 0.0f };

		DrawTexturePro(Textura, source, dest, origin, 0.0f, color);

		DrawRectangle(0, 0, 300, 150, Color{ 0, 0, 0, 170 });
		DrawText("MICHI", 10, 10, 20, color);
		DrawText(TextFormat("Pos: (%.2f, %.2f)", pos.x, pos.y), 10, 40, 20, color);
		DrawText(TextFormat("Vel: (%.2f, %.2f)", vel.x, vel.y), 10, 70, 20, color);
		
		

	}



void Michi::MoverDerecha() {
	vel.x = 250.0f;
	if (enSuelo) {
		Animar();	
	}
}
void Michi::MoverIzquierda() {
	vel.x = -250.0f;
	if (enSuelo) {
		Animar();
	}
}
void Michi::DetenerX() {
	    vel.x = 0.0f;
}


void Michi::Saltar() {
	
	PlaySound(sonidoSalto);
	if (enSuelo || saltos > 0) {
		vel.y -= 550.0f;
		
	}
	if (!enSuelo) {
		saltos--;
	}
		enSuelo = false;
	
	
}


void Michi::Gravedad() {
	if (!enSuelo) {
		vel.y += 20.0f;
	}

}

void Michi::Unload() {
	UnloadTexture(Textura);
	UnloadSound(sonidoSalto);
	
}
