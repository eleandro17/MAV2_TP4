#pragma once

#include "raylib.h"
#include <box2d.h>

extern const float SCALE;

class Plataforma
{
public:
    b2Body* body = nullptr;

    float ancho = 64.0f;
    float alto = 64.0f;
    unsigned char alpha = 0;  // lo modifica plataformaEscuchadora

    float velocidad = 2.0f;
    float rango = 400.0f;
    float centroX = 0.0f;

    Color color = WHITE;  // sin el alpha

    Plataforma(b2World& world, float x, float y);
    ~Plataforma();

    void Update(b2Body* personajeBody);
    void Draw();

    bool TocaPersonaje(b2Body* personajeBody) const;

    Texture2D* texOverride = nullptr; // pntero para cambiar la textura
    
    // para la animacion
    float timerFrame = 0.0f;
    int frameActual = 0;
    float velocidadAnim = 0.8f;  

private:
    b2World* world = nullptr;
    bool moviendose = true;
    float direccion = 1.0f;
   
    
    
};