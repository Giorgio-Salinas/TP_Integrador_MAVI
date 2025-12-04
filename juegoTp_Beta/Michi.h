#pragma once
#include "raylib.h"
#include "Plataforma.h"
#include "Enemigo.h"
class Michi{
private:

	//atributos graficos
	Texture2D Textura;
	int ancho;
	int alto;
	float escala;
	Color color;

	//atributos de movimiento y posicion
	Vector2 pos;
	Vector2 vel;
	bool enSuelo;
	int saltos;
	
	//atributos de animacion
	int cuadroActual;
	float tiempoPorCuadro;
	float temporizador;

	//atributos de sonido
	Sound sonidoSalto;
	
	
public:
	Michi();
	void MoverDerecha();
	void MoverIzquierda();
	void DetenerX();
	void Saltar();
	void Gravedad();
	//   plataforma[]: arreglo con todas las plataformas del nivel para detectar colisiones
//   n: cantidad de plataformas en el arreglo
	void Actualizar(float dt, Plataforma plataforma[], int n);
	void Dibujar();
	void Animar();
	void Unload();
	bool cayoFueraDePantalla(int screenHeigth = 720);
	Rectangle GetRect();
	void DrawHitbox(bool siColisiona);
};

