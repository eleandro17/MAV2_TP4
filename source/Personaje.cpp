#include "Personaje.h"
#include "ResourceManager.h"
#include <cmath>

Personaje::Personaje(b2World& world, float x, float y, Color col)
    : world(&world), color(col)
{
    b2BodyDef def;
    def.type = b2_dynamicBody;
    def.position.Set(x / SCALE, y / SCALE);
    def.fixedRotation = false;  // RUEDA libremente
    def.angularDamping = 0.5f;   // Fricción de rotación
    body = world.CreateBody(&def);

    b2CircleShape shape;
    shape.m_radius = radius / SCALE;

    b2FixtureDef fix;
    fix.shape = &shape;
    fix.density = radius / 10.0f;
    fix.friction = 0.5f;       // la dejo medio alta para que no sea tan injugable
    fix.restitution = 0.4f;    
    body->CreateFixture(&fix);
}

Personaje::~Personaje()
{
    if (body && world)
    {
        world->DestroyBody(body);
        body = nullptr;
    }
}

void Personaje::HandleInput()
{
    // A/D (torque para rodar)
    if (IsKeyDown(KEY_D)) 
    {
        body->ApplyTorque(25.0f, true);  
    }
    if (IsKeyDown(KEY_A))
    {
        body->ApplyTorque(-25.0f, true); // torque sentido antihorario
    }

    // ángulo del impulso con flechitas 
    if ( IsKeyDown(KEY_UP))
    {
        anguloImpulso += 2.5f;
        if (anguloImpulso > 180.0f) anguloImpulso = 180.0f;
    }
    if (IsKeyDown(KEY_DOWN))
    {
        anguloImpulso -= 1.5f;
        if (anguloImpulso < 0.0f) anguloImpulso = 0.0f;
    }

    // Carga de impulso con SPACEBAR
    if (IsKeyDown(KEY_SPACE))
    {
        fuerzaActual += 3.0f;
        fuerzaActual = fminf(fuerzaActual, IMPULSO_MAXIMO);

        unsigned char g = (unsigned char)(255 * (1.0f - fuerzaActual / IMPULSO_MAXIMO));
        color = { 255, g, g, 255 };
    }

    // Soltar impulso cargado
    if (IsKeyReleased(KEY_SPACE))
    {
        float rad = anguloImpulso * PI / 180.0f;
        float ix = cosf(rad) * fuerzaActual;   // componente X
        float iy = -sinf(rad) * fuerzaActual;  // componente Y (negativo = arriba)

        body->ApplyLinearImpulseToCenter(b2Vec2(ix, iy), true);

        fuerzaActual = 0.0f;
        color = WHITE;

        PlaySound(ResourceManager::GetSound("impulso"));
    }
}

void Personaje::Update()
{
    // Clampeo velocidad horizontal
    b2Vec2 vel = body->GetLinearVelocity();
    if (vel.x > velocidadMax)
    {
        vel.x = velocidadMax;
        body->SetLinearVelocity(vel);
    }
    else if (vel.x < -velocidadMax)
    {
        vel.x = -velocidadMax;
        body->SetLinearVelocity(vel);
    }
}

void Personaje::Draw()
{
    b2Vec2 pos = body->GetPosition();
    float angle = body->GetAngle();
    float cx = pos.x * SCALE;
    float cy = pos.y * SCALE;
      
        
    // Indicador de ángulo de impulso
    DibujarIndicadorAngulo(cx, cy);

    // Barra de carga
    if (fuerzaActual > 0.0f)
    {
        DibujarBarraCarga(cx, cy);
    }
    //sprite
    Texture2D& tex = ResourceManager::GetTexture("Ojo");

    Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle dest = { cx, cy, radius * 2, radius * 2 };
    Vector2   origin = { radius, radius };

    DrawTexturePro(tex, source, dest, origin, cx-angle, color);
}

void Personaje::DibujarIndicadorAngulo(float cx, float cy)
{
    
    //Sprite  del indicador (el brazo-dedo)

    Texture2D& tex2 = ResourceManager::GetTexture("dedo");
    float spriteAncho = 64.0f;   
    float spriteAlto = 64.0f; 

    Rectangle source2 = { 0, 0, (float)tex2.width, (float)tex2.height };
    Rectangle dest2 = { cx, cy, spriteAncho, spriteAlto };  
    Vector2 origen = { 0, 64 };  // origen lo desplazo un poco
    // DrawRectanglePro(dest2, origen, -anguloImpulso + 45.0f, Fade(GREEN,.1f));

    DrawTexturePro(tex2, source2, dest2, origen, -anguloImpulso + 45.0f, color);
    
    // Texto del ángulo
    char anguloText[16];
    snprintf(anguloText, sizeof(anguloText), u8"%.0f°", anguloImpulso);
    DrawText(anguloText, (int)cx + 15, (int)cy - radius - 35, 12, WHITE);
}

void Personaje::DibujarBarraCarga(float cx, float cy)
{
    float barraAncho = 60.0f;
    float barraAlto = 8.0f;
    float porcentaje = fuerzaActual / IMPULSO_MAXIMO;

    float bx = cx - barraAncho / 2;
    float by = cy - radius - 20;
      
    Rectangle relleno = { bx, by, barraAncho * porcentaje, barraAlto };
    Color barraColor = { 255, (unsigned char)(255 * (1.0f - porcentaje)), 0, 255 };
    DrawRectangleRec(relleno, barraColor);
    
}

b2Vec2 Personaje::GetPosition() const
{
    return body->GetPosition();
}