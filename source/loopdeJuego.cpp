#include "loopdeJuego.h"
#include "ResourceManager.h"
#include <algorithm>

LoopDeJuego::LoopDeJuego(int screenWidth, int screenHeight)
    : screenWidth(screenWidth), screenHeight(screenHeight)
{
    Music& music = ResourceManager::GetMusic("fondomusic");
    PlayMusicStream(music);

    shaderFinal = LoadShader(0, "shaderrapido.fs");
    targetFinal = LoadRenderTexture(screenWidth, screenHeight);
    timeLoc = GetShaderLocation(shaderFinal, "time");
}

LoopDeJuego::~LoopDeJuego()
{
    StopMusicStream(ResourceManager::GetMusic("fondomusic"));

    UnloadShader(shaderFinal);
    UnloadRenderTexture(targetFinal);
}

bool LoopDeJuego::Run(b2World& world, Ground& ground, Brazo& brazo, Personaje& personaje, Plataforma& plataforma, plataformaEscuchadora& platafEsc)
{
    while (!WindowShouldClose())
    {
        world.Step(1.0f / 60.0f, 8, 3);
        UpdateMusicStream(ResourceManager::GetMusic("fondomusic"));

        HandleInput(brazo, world, personaje);
        personaje.Update();
        plataforma.Update(personaje.body);
        platafEsc.Update();
        ActualizarEstados(plataforma, personaje, platafEsc, ground);
        Draw(ground, brazo, personaje, plataforma, platafEsc);

        if (IsKeyPressed(KEY_R))
            return true;
    }
    return false;
}

void LoopDeJuego::HandleInput(Brazo& brazo, b2World& world, Personaje& personaje)
{
    personaje.HandleInput();
}

void LoopDeJuego::ActualizarEstados(Plataforma& plataforma, Personaje& personaje, plataformaEscuchadora& platafEsc, Ground& ground)
{
    switch (estadoJuego)
    {
    case EstadoPlataforma::Esperando:
        if (platafEsc.tocadaPorBrazo)
        {
            estadoJuego = EstadoPlataforma::BrazoTocando;
            tiempoTocando = 0.0f;
        }
        break;

    case EstadoPlataforma::BrazoTocando:
        if (!platafEsc.tocadaPorBrazo)
        {
            estadoJuego = EstadoPlataforma::Esperando;
            tiempoTocando = 0.0f;
            break;
        }
        tiempoTocando += GetFrameTime();
        if (tiempoTocando >= 5.0f)
            estadoJuego = EstadoPlataforma::PortalVisible;
        break;

    case EstadoPlataforma::PortalVisible:
        if (!portalCompleto)
        {
            alphaAcumulado += 100.0f * GetFrameTime();
            plataforma.alpha = (unsigned char)std::min((int)alphaAcumulado, 255);
            if (plataforma.alpha >= 255)
                portalCompleto = true;
        }
        else
        {
            b2Vec2 pp = personaje.body->GetPosition();
            b2Vec2 pt = plataforma.body->GetPosition();
            float dx = std::abs(pp.x - pt.x);
            float dy = std::abs(pp.y - pt.y);
            float mitadAncho = (plataforma.ancho / 2.0f) / SCALE;
            float mitadAlto = (plataforma.alto / 2.0f) / SCALE;
            float radio = 25.0f / SCALE;

            if (dx < mitadAncho && dy < (mitadAlto + radio + 0.1f))
            {
                tiempoEnPortal += GetFrameTime();
                if (tiempoEnPortal >= 3.0f)
                    estadoJuego = EstadoPlataforma::Final;
            }
            else
            {
                tiempoEnPortal = 0.0f;
            }
        }
        break;

    case EstadoPlataforma::Final:
        if (!finalActivado)
        {
            finalActivado = true;
            for (b2Fixture* f = plataforma.body->GetFixtureList(); f; f = f->GetNext())//
                f->SetSensor(true);//pierde la colision el portal
            for (b2Fixture* f = ground.body->GetFixtureList(); f; f = f->GetNext())
                f->SetSensor(true);//pierde la colision el body
            plataforma.texOverride = &ResourceManager::GetTexture("trampa");
        }
        tiempoFinal += GetFrameTime();  // acumula siempre, no solo la primera vez
        break;
    }
}

void LoopDeJuego::Draw(Ground& ground, Brazo& brazo, Personaje& personaje, Plataforma& plataforma, plataformaEscuchadora& platafEsc)
{
    BeginDrawing();
    Texture2D& tex = ResourceManager::GetTexture("fondo");
    DrawTexture(tex, 0, 0, { 200, 200, 200, 65 });

    ground.Draw();
    brazo.Draw();
    personaje.Draw();
    plataforma.Draw();
    platafEsc.Draw();

    // HUD
    //DrawRectangleGradientV(0, 0, 830, 90, Fade(BLACK, 0.3f), BLANK);
    DrawTextEx(ResourceManager::GetFont("mifuente"), " TP4 * Escenografia *", { 30, 18 }, 40, 1, SKYBLUE);
    
    DrawTextEx(ResourceManager::GetFont("mifuente"), " $  % cambian angulo de impulso ! ESPACIO: cargar impulso", { 60, 80 }, 16, 1, YELLOW);
    DrawTextEx(ResourceManager::GetFont("mifuente"), " A / D rodar ", { 30, 60 }, 16, 1, YELLOW);
        
    DrawTextEx(ResourceManager::GetFont("mifuente"), "         (R)einiciar       ", { 230, 60 }, 16, 1, MAGENTA);
        
    DrawText(u8"  ¿ Que orden de acciones deberé tomar ? ", 30, 580, 16, WHITE);

    // Estados del loopdejuego
    const char* textoEstado = "";
    Color colorEstado = WHITE;
    switch (estadoJuego)
    {
    case EstadoPlataforma::Esperando:
        textoEstado = "Estado: ESPERANDO";      colorEstado = GRAY;   break;
    case EstadoPlataforma::BrazoTocando:
        textoEstado = TextFormat("Estado: BRAZO TOCANDO  %.1fs / 5.0s", tiempoTocando);
        colorEstado = YELLOW; break;
    case EstadoPlataforma::PortalVisible:
        textoEstado = "PORTAL DISPONIBLE";      colorEstado = GREEN;  break;
    case EstadoPlataforma::Final:
        textoEstado = "ADIOS";                  colorEstado = WHITE;  break;
    }
    DrawText(textoEstado, 580, 120, 18, colorEstado);

    

    Rectangle rect = { screenWidth - 100.0f, 10.0f, 100, 80 };
    DrawRectangleGradientEx(rect, Fade(DARKPURPLE, 0.3f), BLANK, BLACK, Fade(BLUE, 0.2f));
    DrawFPS(screenWidth - 80, 20);

     
    if (estadoJuego == EstadoPlataforma::Final && tiempoFinal >= TIEMPO_PANTALLA_FINAL)
    {
        Texture2D& fondo = ResourceManager::GetTexture("fondo");

        float t = (float)GetTime();
        SetShaderValue(shaderFinal, timeLoc, &t, SHADER_UNIFORM_FLOAT);

        BeginShaderMode(shaderFinal);
        DrawTexture(fondo, 0, 0, SKYBLUE);
        EndShaderMode();
           
        DrawTextEx(ResourceManager::GetFont("mifuente"), "FIN", { 500, 300 }, 100, 2, WHITE);
        DrawTextEx(ResourceManager::GetFont("mifuente"), "   (R)einiciar   ", { 500, 380 }, 33, 2, MAGENTA);
        
    }
    EndDrawing();
}