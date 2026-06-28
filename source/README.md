# MAVI II - TP 4

**Gomez Viera Emilio Leandro**

## Escenografía
Una  escena de plataformas con triggers. Una acción habilita la próxima. Al final, nos dejamos llevar por las apariencias..

## Controles
Flechas ARRIBA ABAJO: mueven el angulo de impulso
A y D: rotan el OJO ( con torque)
SPACEBAR: carga el impulso
R: reinicia 



 
##Bodies:

pivote          — estático, punto de rotación del brazo (centro de pantalla)
brazo.body      — dinámico
personaje.body  — dinámico, circular
plataforma.body — kinematic
plataEsc.body   — estático
ground.body     — estático (piso + paredes + techo, 4 fixtures)

Total: 6 bodies

##Joints:

brazo.joint — b2RevoluteJoint entre pivote y brazo



## ESTRUCTURA

main.cpp
├── Init::InitVentana()
├── Init::InitAudio()
├── ResourceManager::Init()         → texturas, sonidos, fuentes
├── while(reiniciar)                → loop de reinicio (tecla R)
│   ├── b2World                     → gravedad (0, 9.8)
│   ├── b2Body* pivote              → estático, centro de pantalla
│   ├── Ground                      → estático, piso + paredes + techo
│   ├── Brazo                       → dinámico, joint al pivote
│   ├── Personaje                   → dinámico, bola con impulso
│   ├── Plataforma                  → kinematic, portal móvil
│   ├── plataformaEscuchadora       → estático, b2ContactListener
│   └── LoopDeJuego::Run()          → devuelve bool (true=reiniciar)
├── ResourceManager::Unload()
├── Init::CerrarAudio()
└── Init::Cerrar()

Init (namespace)
├── InitVentana()                   → InitWindow + SetTargetFPS
├── InitAudio()                     → InitAudioDevice
├── CerrarAudio()                   → CloseAudioDevice
└── Cerrar()                        → CloseWindow

Personaje
├── b2Body*                         → dinámico, circular
├── float anguloImpulso             → flechas arriba/abajo
├── float fuerzaActual              → se acumula con SPACE
├── HandleInput()
│   ├── KEY_A / KEY_D               → ApplyTorque (rodar)
│   ├── KEY_UP / KEY_DOWN           → ajusta ángulo de impulso
│   └── KEY_SPACE hold/release      → acumula fuerza / suelta impulso
├── Update()                        → clampeo de velocidad horizontal
└── Draw()
    ├── DrawTexturePro("Ojo")
    ├── DibujarIndicadorAngulo()    → sprite "dedo" rotado
    └── DibujarBarraCarga()         → barra rojo/amarillo

Brazo
├── b2Body*                         → dinámico
├── b2RevoluteJoint*                → anclado al pivote estático
├── UserDataCuerpo{ TipoCuerpo::BRAZO }
└── Draw()                          → DrawTexturePro("brazo")

Plataforma
├── b2Body*                         → kinematic
├── float alpha                     → opacidad, controlada desde LoopDeJuego
├── Texture2D* texOverride          → cambia a "trampa" en estado Final
├── Update(personajeBody)
│   ├── TocaPersonaje()             → detiene movimiento si hay contacto
│   └── movimiento horizontal       → rebota en rango
└── Draw()
    └── animación de frames         → alterna 2 celdas del spritesheet

plataformaEscuchadora (b2ContactListener)
├── b2Body*                         → estático
├── bool tocadaPorBrazo
├── UserDataCuerpo{ TipoCuerpo::PLATAFORMA_ESC }
├── BeginContact() / EndContact()   → llaman a VerificarContacto()
├── VerificarContacto()             → chequea UserData de ambos fixtures
├── Update()                        → cambia color según tocadaPorBrazo
└── Draw()                          → DrawTexturePro("platafesc")

Ground
├── b2Body*                         → estático (piso)
├── CrearBorde()                    → piso, paredes y techo
└── Draw()                          → círculos animados decorativos

LoopDeJuego
├── EstadoPlataforma estadoJuego    → máquina de estados
│   ├── Esperando
│   ├── BrazoTocando                → requiere 5s de contacto
│   ├── PortalVisible               → fade-in de Plataforma (alpha 0→255)
│   └── Final                       → shader + pantalla de fin
├── Run()                           → loop principal, devuelve bool
│   ├── world.Step()
│   ├── UpdateMusicStream()
│   ├── HandleInput()
│   ├── ActualizarEstados()
│   ├── Draw()
│   └── KEY_R                       → reiniciar
├── HandleInput()                   → delega a personaje.HandleInput()
├── ActualizarEstados()             → transiciones entre estados
└── Draw()
    ├── DrawTexture("fondo")
    ├── ground / brazo / personaje / plataforma / plataformaEscuchadora
    ├── HUD (controles, estado actual, FPS)
    └── pantalla final con un shadercito


## Problemas que surgieron
- Sigo sin entender del todo como funcionan los contactListeners.
- Reestructuré 2 veces el trabajo en general y la lógica de eventos a medida que lo hacía porque me iba dando cuenta de que esquivaba cosas de las consignas. Al final quedó funcionando y bastante legible, pero quedan algunas inconsistencias semánticas y de nomenclatura de variables  funciones.


##Notas

El fondo y los sprites los dibujé a todos con aplicaciones de celular. La música y los SFX los reciclé del trabajo anterior. Me voy permitiendo indagar en la estética visual a medida que pasan los TPs. Empiezo a ver la programación como una materialidad mas de creación en si misma (aunque se piense en general como algo abstracto y "funcional al arte". Por esto mismo me tomé la libertad de crear un shader muy simple para el final y la tipografía casera ( que me perdonen la falta de legibilidad)






