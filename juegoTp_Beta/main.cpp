#include "raylib.h"
#include "Michi.h"
#include "Plataforma.h"
#include "Enemigo.h"
#include "Portal.h"
#include "Menu.h"
#include "Boton.h"
#include "Boton2.h"

int main() {


	// Inicialización
	InitWindow(1080, 720, "TP - Integrador - Beta / Jorge Salinas");
	InitAudioDevice();
	Music musica = LoadMusicStream("assets/Caravan8bits.mp3");
	PlayMusicStream(musica);
	SetTargetFPS(60);

	bool menu = false;
	bool jugar = false;
	bool gameOver = false;
	bool michiVisible = true;
	bool salir = false;
	bool victoria = false;

	Vector2 posMouse = { 0, 0 };


	Menu Menu;
	Boton boton;
	Boton2 boton2;



	Texture2D fondo = LoadTexture("assets/fondo.png");
	SetTextureFilter(fondo, TEXTURE_FILTER_BILINEAR);

	Michi michi;

	// Crea plataformas del juego: posición X, posición Y, ancho, alto
	Plataforma suelo(0.0f, 650.0f, 500.0f, 70.0f);
	Plataforma plat1(900.0f, 300.0f, 200.0f, 20.0f);
	Plataforma plat2(700.0f, 400.0f, 100.0f, 20.0f);
	Plataforma plataforma[] = { suelo, plat1, plat2 };


	Enemigo enemigo;
	// Guarda en un arreglo para poder iterar fácilmente
	Rectangle enemigoRect = enemigo.GetRect();

	// Crea enemigos y obtiene sus rectángulos de colisión
	Enemigo enemigo2(400.0f, 350.0f);
	Rectangle enemigo2Rect = enemigo2.GetRect();

	Enemigo enemigo3(1000.0f, 200.0f);
	enemigo3.setVelX(-400.0f);
	Rectangle enemigo3Rect = enemigo3.GetRect();

	Portal portal;
	Rectangle portalRect = portal.GetRect();


	// Bucle principal
	while (!WindowShouldClose()) {
		UpdateMusicStream(musica);
		posMouse = GetMousePosition();
		// -actualizacion de la posicion del michi
		float dt = GetFrameTime();

		// colision de michi con plataformas
		bool col_enemigo = CheckCollisionRecs(michi.GetRect(), enemigo.GetRect());
		bool col_enemigo2 = CheckCollisionRecs(michi.GetRect(), enemigo2.GetRect());
		bool col_enemigo3 = CheckCollisionRecs(michi.GetRect(), enemigo3.GetRect());
		bool col_portal = CheckCollisionRecs(michi.GetRect(), portal.GetRect());
		bool siColisiona = col_enemigo || col_enemigo2 || col_enemigo3;
		bool gano = col_portal;
		bool cayoFuera = michi.cayoFueraDePantalla();



		if (!gameOver && siColisiona) {
			gameOver = true;
		}

		// colision del mouse con botones del menu
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

			if (CheckCollisionRecs(boton.GetRect(), Rectangle{ posMouse.x, posMouse.y, 1.0f, 1.0f })) {
				boton.clickBoton = true;

				if (boton.clickBoton) {
					boton.clickB();
					jugar = true;

				}

			}

			if (CheckCollisionRecs(boton2.GetRect(), Rectangle{ posMouse.x, posMouse.y, 1.0f, 1.0f })) {
				boton2.clickBoton2 = true;

				if (boton2.clickBoton2) {
					boton2.clickB2();
					jugar = false;
					menu = false;
					salir = true;
					if (salir) {
						WaitTime(0.30f);//da mas tiempo antes de cerrar el juego para que reproduza el sonido del boton2
						break;
					}
				}

			}
		}

		if (jugar) {

			// Movimiento del michi
			if (!gameOver && !gano && !cayoFuera) {
				if (IsKeyDown(KEY_RIGHT)) {
					michi.MoverDerecha();

				}
				else if (IsKeyDown(KEY_LEFT)) {
					michi.MoverIzquierda();

				}
				else {
					michi.DetenerX();
				}



				if (IsKeyPressed(KEY_SPACE)) {
					michi.Saltar();

				}
				else {
					michi.Gravedad();
				}

				michi.Actualizar(dt, plataforma, 3);
				enemigo.Actualizar(dt);
				enemigo2.Actualizar(dt);
				enemigo3.Actualizar(dt);
			}
			else {
				// Reinicia el juego al presionar 'R'
				if (IsKeyPressed(KEY_R) && !gano) {

					// Libera recursos antes de reiniciar
					michi.Unload();
					enemigo.Unload();
					enemigo2.Unload();
					enemigo3.Unload();

					// Reconstruye objetos para reiniciar estado
					michi = Michi();
					enemigo = Enemigo();
					enemigo2 = Enemigo(400.0f, 350.0f);
					enemigo3 = Enemigo(1000.0f, 200.0f);
					gameOver = false;
				}
			}
			//colision del mouse con el portal
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				if (CheckCollisionRecs(portal.GetRect(), Rectangle{ posMouse.x, posMouse.y, 1.0f, 1.0f })) {
					if (CheckCollisionRecs(michi.GetRect(), portal.GetRect())) {
						portal.clickPortal = true;
						if (portal.clickPortal) {
							portal.clickP();
							michiVisible = false;
							victoria = true;
						}

					}
				}
			}

		}
		
			BeginDrawing();


			ClearBackground(WHITE);
			

			if (!jugar) {
				menu = true;
				jugar = false;

				Menu.Dibujar();
				boton.Dibujar();
				boton2.Dibujar();
			}
			else if (jugar) {
				menu = false;
				jugar = true;

				DrawTexture(fondo, 0, 0, WHITE);
				portal.Dibujar();
				suelo.Dibujar();
				plat1.Dibujar();
				plat2.Dibujar();
				if (michiVisible) {
					michi.Dibujar();
				}
				enemigo.Dibujar();
				enemigo2.Dibujar();
				enemigo3.Dibujar();
				portal.DrawHitbox(gano);
				michi.DrawHitbox(siColisiona);
				enemigo.DrawHitbox(col_enemigo);
				enemigo2.DrawHitbox(col_enemigo2);
				enemigo3.DrawHitbox(col_enemigo3);
			}

			if (!gameOver && !menu) {
				DrawText("CONTROLES: -> DER, <- IZQ, SPACE: SALTO", 10, 655, 20, DARKBLUE);
				DrawText("SPACE x 2: DOBLE SALTO ", 10, 680, 20, DARKBLUE);
			}



				if (gameOver || cayoFuera) {
					int fontSize = 60;

					
					int textW = MeasureText("INTENTALO DE NUEVO", fontSize);
					int textH = fontSize;

					int x = GetScreenWidth() / 2 - textW / 2;   // centrar horizontal
					int y = GetScreenHeight() / 2 - textH / 2;  // centrar vertical

					// rectangulo
					int margen = 40;
					int rectW = textW + margen * 2;
					int rectH = textH + margen * 2;

					int rectPosX = x - margen;
					int rectPosY = y - margen;

					// Dibujar fondo semitransparente
					DrawRectangle(rectPosX, rectPosY, rectW, rectH, (Color{ 0, 0, 0, 220 }));

					
					DrawText("INTENTALO DE NUEVO", x, y, fontSize, GREEN);

					
					int fontSize2 = 30;
					int textW2 = MeasureText("Presiona R para Reiniciar", fontSize2);

					
					int x2 = GetScreenWidth() / 2 - textW2 / 2;

					DrawText("Presiona R para Reiniciar", x2, y -30, fontSize2, WHITE);

				}
				
				if (gano && !portal.clickPortal) {
					int fontSize = 60;

					int textW = MeasureText("¡CLICK SOBRE EL PORTAL!", fontSize);
					int textH = fontSize;

					int x = GetScreenWidth() / 2 - textW / 2;
					int y = GetScreenHeight() / 2 - textH / 2;

					int margen = 40;

					DrawRectangle(x - margen, y - margen + 30, textW + margen * 2, textH + margen * 2, (Color { 0, 0, 0, 220 }));
					DrawText("¡CLICK SOBRE EL PORTAL!", x, y, fontSize, YELLOW);


				}

				if (portal.clickPortal) {

					int fontSize = 60;
					int textW = MeasureText("MICHI HA GANADO", fontSize);
					
					int x = GetScreenWidth() / 2 - textW / 2;
					int y = GetScreenHeight() / 2 - fontSize / 2;

					int margen = 40;
					

					DrawRectangle(x - margen, y - margen, textW + margen * 2, fontSize + margen, (Color{ 0, 0, 0, 220 }));
					DrawText("MICHI HA GANADO", x, y - 30, fontSize, GREEN);
				}

				if (victoria) {
					DrawText("Presiona ENTER", 900, 180, 20, RED);

					// Vuelve al menu
					if (IsKeyPressed(KEY_ENTER))
					{
						// reset total
						victoria = false;
						jugar = false;
						menu = true;

						// restaurar Michi
						michi.Unload();
						michi = Michi();
						michiVisible = true;

						// reiniciar portal
						portal.clickPortal = false;
					}
				}

				
			


			EndDrawing();
			
		}

		// Finaliza y libera recursos

		Menu.Unload();
		boton.Unload();
		boton2.Unload();
		UnloadTexture(fondo);
		michi.Unload();
		enemigo2.Unload();
		enemigo3.Unload();
		portal.Unload();
		UnloadMusicStream(musica);
		CloseWindow();
		return 0;
	}

