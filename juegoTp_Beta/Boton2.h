#pragma once
#include "raylib.h"

class Boton2 {

private:
    Texture2D textura;
    Vector2 pos;
    float escala;
    float alto;
    float ancho;
    Color color;
    Sound sonidoBoton2;



public:
    Boton2();
    void Dibujar();
    void clickB2();
    bool clickBoton2;
    Rectangle GetRect();
    void Unload();
};


