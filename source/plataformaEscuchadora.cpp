#include "plataformaEscuchadora.h"
#include "ResourceManager.h"

plataformaEscuchadora::plataformaEscuchadora(b2World& world, float x, float y)
    : world(&world)
{
    b2BodyDef def;
    def.type = b2_staticBody;
    def.position.Set(x / SCALE, y / SCALE);
    body = world.CreateBody(&def);

    b2PolygonShape shape;
    shape.SetAsBox((ancho / 2.0f) / SCALE, (alto / 2.0f) / SCALE);

    b2FixtureDef fix;
    fix.shape = &shape;
    fix.friction = 0.8f;
    fix.userData.pointer = reinterpret_cast<uintptr_t>(&miUserData);
    body->CreateFixture(&fix);

    world.SetContactListener(this);
}

plataformaEscuchadora::~plataformaEscuchadora()
{
    if (body && world)
    {
        world->DestroyBody(body);
        body = nullptr;
    }
}

void plataformaEscuchadora::VerificarContacto(b2Contact* contact, bool inicio)
{
    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();

    auto* dataA = reinterpret_cast<UserDataCuerpo*>(fixtureA->GetUserData().pointer);
    auto* dataB = reinterpret_cast<UserDataCuerpo*>(fixtureB->GetUserData().pointer);

    if (!dataA || !dataB) return;

    bool hayPlataforma = (dataA->tipo == TipoCuerpo::PLATAFORMA_ESC || dataB->tipo == TipoCuerpo::PLATAFORMA_ESC);
    bool hayBrazo = (dataA->tipo == TipoCuerpo::BRAZO || dataB->tipo == TipoCuerpo::BRAZO);

    if (hayPlataforma && hayBrazo)
        tocadaPorBrazo = inicio;
}

void plataformaEscuchadora::BeginContact(b2Contact* contact)
{
    VerificarContacto(contact, true);
}

void plataformaEscuchadora::EndContact(b2Contact* contact)
{
    VerificarContacto(contact, false);
}

void plataformaEscuchadora::Update()
{
    color = tocadaPorBrazo ? WHITE : SKYBLUE;
}

void plataformaEscuchadora::Draw()
{
    b2Vec2 pos = body->GetPosition();
    float cx = pos.x * SCALE;
    float cy = pos.y * SCALE;

    Rectangle rect = { 0, 0, 64, 64 };
    Rectangle desti= { cx, cy, 64, 64 };
    Vector2 origin = { 32, 32 };  

    Texture2D& textu = ResourceManager::GetTexture("platafesc");

    //DrawRectanglePro(desti, origin, 0.0f, color);    
    DrawTexturePro(textu, rect, desti, origin, 0.0f, color);

    if (tocadaPorBrazo)
        DrawText("Tocada!", (int)cx - 30, (int)cy - 35, 14, RED);
}
    