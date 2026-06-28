#pragma once

#include "raylib.h"
#include <box2d.h>

extern const float SCALE;

class Personaje
{
public:
    b2Body* body = nullptr;

    float radius = 25.0f;
    Color color = WHITE;

    //  carga de impulso
    float fuerzaActual = 0.0f;
    static constexpr float IMPULSO_MAXIMO = 80.0f;

    // Ángulo del impulso (0° = derecha, 90° = arriba)
    float anguloImpulso = 45.0f;  // default 45°

    Personaje(b2World& world, float x, float y, Color col);
    ~Personaje();

    void HandleInput();
    void Update();
    void Draw();

    b2Vec2 GetPosition() const;

private:
    b2World* world = nullptr;

    // Parámetros físicos
    const float fuerzaMovimiento = 80.0f;
    const float velocidadMax = 100.0f;

    void DibujarIndicadorAngulo(float cx, float cy);
    void DibujarBarraCarga(float cx, float cy);
};