#pragma once

#include "raylib.h"
#include <box2d.h>

extern const float SCALE;

enum class TipoCuerpo {
    PLATAFORMA_ESC,
    BRAZO,
    OTRO
};

struct UserDataCuerpo {
    TipoCuerpo tipo;
};


class plataformaEscuchadora : public b2ContactListener
{
public:
    b2Body* body = nullptr;
    
    bool tocadaPorBrazo = false;

    float ancho = 64.0f;
    float alto = 32.0f;
    Color color = WHITE;

    UserDataCuerpo miUserData{ TipoCuerpo::PLATAFORMA_ESC };

    plataformaEscuchadora(b2World& world, float x, float y);
    ~plataformaEscuchadora();

    void BeginContact(b2Contact* contact) override;
    void EndContact(b2Contact* contact) override;

    void Update();
    void Draw();

private:
    b2World* world = nullptr;
    void VerificarContacto(b2Contact* contact, bool inicio);
};