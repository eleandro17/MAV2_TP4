#include "Plataforma.h"
#include "ResourceManager.h"

Plataforma::Plataforma(b2World& world, float x, float y)
    : world(&world), centroX(x)
{
    b2BodyDef def;
    def.type = b2_kinematicBody;  // Se mueve por código
    def.position.Set(x / SCALE, y / SCALE);
    body = world.CreateBody(&def);

    b2PolygonShape shape;
    shape.SetAsBox((ancho / 2.0f) / SCALE, (alto / 2.0f) / SCALE);

    b2FixtureDef fix;
    fix.shape = &shape;
    fix.friction = 0.8f;
    body->CreateFixture(&fix);
}

Plataforma::~Plataforma()
{
    if (body && world)
    {
        world->DestroyBody(body);
        body = nullptr;
    }
}

bool Plataforma::TocaPersonaje(b2Body* personajeBody) const
{
    for (b2ContactEdge* ce = body->GetContactList(); ce; ce = ce->next)
    {
        b2Contact* c = ce->contact;
        if (c->IsTouching())
        {
            b2Body* bodyA = c->GetFixtureA()->GetBody();
            b2Body* bodyB = c->GetFixtureB()->GetBody();

            if (bodyA == personajeBody || bodyB == personajeBody)
                return true;
        }
    }
    return false;
}

void Plataforma::Update(b2Body* personajeBody)
{
    if (TocaPersonaje(personajeBody))
    {
        // Se detiene
        body->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
        color = ORANGE;  
        return;
    }
    color = WHITE;
    
    // recorrido
    b2Vec2 pos = body->GetPosition();
    float pixelX = pos.x * SCALE;

    // Cambiar dirección si llega al límite
    if (pixelX > centroX + rango / 2.0f)
        direccion = -1.0f;
    else if (pixelX < centroX - rango / 2.0f)
        direccion = 1.0f;

    body->SetLinearVelocity(b2Vec2(direccion * velocidad, 0.0f));
}

void Plataforma::Draw()
{
    b2Vec2 pos = body->GetPosition();
    float angle = body->GetAngle();

    float cx = pos.x * SCALE;
    float cy = pos.y * SCALE;

    Rectangle rect = {
        cx,
        cy,
        ancho,
        alto
    };

    Vector2 origin = { ancho / 2.0f, alto / 2.0f };

    
    Texture2D& tex = texOverride ? *texOverride : ResourceManager::GetTexture("portal");

    //Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
    timerFrame += GetFrameTime();
    if (timerFrame >= velocidadAnim)
    {
        timerFrame = 0.0f;
        frameActual = (frameActual + 1) % 2;  // alterna entre 0 y 1
    }

    Rectangle source = { frameActual * 64.0f, 0, 64, 64 };
    
    Rectangle dest = { cx, cy, ancho*2 , alto*2 };
    Vector2   origin2 = { ancho, alto };

   
    Color colorConAlpha = { color.r, color.g, color.b, alpha }; // los componentes r,g y b los dejo modificables
    
    DrawTexturePro(tex, source, dest, origin2, 0.0f, colorConAlpha);

   
}