#pragma once

#include "raylib.h"
#include <box2d.h>

extern const float SCALE;


class Ground
{
public:
    b2Body* body;
    int screenWidth;
    int screenHeight;

    Ground(b2World& world, int screenWidth, int screenHeight, Color col)
        : screenWidth(screenWidth), screenHeight(screenHeight)
    {
        // Piso
        body = CrearBorde(world,
            screenWidth / 2.0f, screenHeight - 20.0f, screenWidth / 2.0f, 20.0f);

        // Pared izquierda
        CrearBorde(world,
            0.0f, screenHeight / 2.0f, 10.0f, screenHeight / 2.0f);

        // Pared derecha
        CrearBorde(world,
            screenWidth , screenHeight / 2.0f, 10.0f, screenHeight / 2.0f);

        // Techo
        CrearBorde(world,
            screenWidth / 2.0f, 10.0f, screenWidth / 2.0f, 10.0f);
    }

    void Draw()
    {
        float y = sinf(GetTime()) + 2.0f;
        for (int i = 1; i < 1000; i += 20) {
            DrawCircle(i, screenHeight - 60, 20 * y, Fade(BLACK, 0.05f));
        }

       
    }

private:
   
    b2Body* CrearBorde(b2World& world, float cx, float cy, float hw, float hh)
    {
        b2BodyDef bd;
        bd.type = b2_staticBody;
        bd.position.Set(cx / SCALE, cy / SCALE);

        b2Body* borde = world.CreateBody(&bd);

        b2PolygonShape shape;
        shape.SetAsBox(hw / SCALE, hh / SCALE);
        borde->CreateFixture(&shape, 0.0f);

        return borde;
    }
};