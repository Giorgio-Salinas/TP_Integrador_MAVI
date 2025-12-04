#pragma once
#include "raylib.h"

class Boton{

   private:
       Texture2D textura;
       Vector2 pos;
       float escala;
       float alto;
       float ancho;
       Color color;
       Sound sonidoBoton;
       

    public:
        Boton();
        void Dibujar();
        Rectangle GetRect();
        void clickB();
        bool clickBoton;
        void Unload();
    };


