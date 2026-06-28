#pragma once

#include "raylib.h"
#include <box2d.h>
#include "plataformaEscuchadora.h" 


extern const float SCALE;

class Brazo
{
public:
    b2Body* body;
    b2RevoluteJoint* joint;//

    float halfW;   // mitad del largo en pixels
    float halfH;   // mitad del alto en pixels
    Color color;

    int direction; // +1 derecha(sentido horario seria), -1 izquierda 

    UserDataCuerpo miUserData{ TipoCuerpo::BRAZO };


    Brazo(b2World& world, b2Body* pivoteBody, float centerX, float centerY, Color col);

    /*void HandleInput(b2World& world);*/
    void Draw();
 

   
};
