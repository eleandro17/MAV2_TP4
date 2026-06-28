#ifndef NDEBUG
//#include <vld.h>
#endif

#include "raylib.h"
#include <box2d.h>

#include "ground.h"
#include "Brazo.h"
#include "Init.h"
#include "loopdeJuego.h"
#include "ResourceManager.h"
#include "Personaje.h"
#include "Plataforma.h"
#include "plataformaEscuchadora.h"

const float SCALE = 30.0f;

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 600;

    Init::InitVentana(screenWidth, screenHeight,
        "MAVII - TP 4. Gomez Viera Emilio Leandro", 60);
    Init::InitAudio();
    ResourceManager::Init();

    bool reiniciar = true;
    while (reiniciar)
    {
        b2Vec2 gravity(0.0f, 9.8f);
        b2World world(gravity);

        Ground ground(world, screenWidth, screenHeight, Fade(DARKGREEN, 0.7f));

        b2BodyDef pivoteDef;
        pivoteDef.type = b2_staticBody;
        pivoteDef.position.Set((screenWidth / 2.0f) / SCALE, (screenHeight / 2.0f) / SCALE);
        b2Body* pivote = world.CreateBody(&pivoteDef);

        Brazo brazo(world, pivote, 260, screenHeight / 2.0f, WHITE);

        // Personaje en el suelo
        float groundY = screenHeight - 60.0f - 50.0f;  // screenHeight - ground - radio
        Personaje personaje(world, 200.0f, groundY, WHITE);
        
        // plataforma que se mueve. SIn contact listener. futuro Portal

        Plataforma plataforma(world, 700.0f, screenHeight - 150.0f);

        plataformaEscuchadora plataformaEscuchadora(world, 290.0f, 400.0f);
              
        LoopDeJuego loop(screenWidth, screenHeight);
              
        reiniciar = loop.Run(world, ground, brazo, personaje, plataforma, plataformaEscuchadora);
    }

    ResourceManager::Unload();
    Init::CerrarAudio();
    Init::Cerrar();

    return 0;
}