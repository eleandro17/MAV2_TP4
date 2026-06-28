#pragma once

#include "raylib.h"
#include <box2d.h>
#include "ground.h"
#include "Brazo.h"
#include "Personaje.h"
#include "Plataforma.h"
#include "plataformaEscuchadora.h"
#include "estados.h"


class LoopDeJuego
{
public:
    LoopDeJuego(int screenWidth, int screenHeight);
    ~LoopDeJuego();

    bool Run(b2World& world, Ground& ground, Brazo& brazo, Personaje& personaje, Plataforma& plataforma, plataformaEscuchadora& plataEsc);

private:
    int screenWidth;
    int screenHeight;

    // Estados
    EstadoPlataforma estadoJuego = EstadoPlataforma::Esperando;

    // Timers y acumuladores
    float tiempoTocando = 0.0f;
    float tiempoEnPortal = 0.0f;
    float alphaAcumulado = 0.0f;
    bool  portalCompleto = false;

    bool finalActivado = false; //para el final

    //para  la ultima pantalla

    float tiempoFinal = 0.0f;
    static constexpr float TIEMPO_PANTALLA_FINAL = 3.0f;

    //para elshader
    Shader shaderFinal;
    RenderTexture2D targetFinal;
    int timeLoc;

    void HandleInput(Brazo& brazo, b2World& world, Personaje& personaje);
    void ActualizarEstados(Plataforma& plataforma, Personaje& personaje, plataformaEscuchadora& platafEsc, Ground& ground);
    void Draw(Ground& ground, Brazo& brazo, Personaje& personaje, Plataforma& plataforma, plataformaEscuchadora& platafEsc);
};