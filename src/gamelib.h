// Equipo desarrollador - fundador
// Juego
// Viernes 07 de noviembre de 2026
// VERSIÓN 1.0
// ACTUALIZACIONES:
// 07-11-2026 -> Se creó la librería y se probaron funciones útiles.
// 20-11-2026 -> Se borraron las funciones y se optó por agregar sólo reutilizables.
// 25-11-2026 -> Se agregaron estructuras, funciones de colisión y movimiento.

#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

// structs y enums
typedef enum objetos
{
    LIBRE = 0,
    HOJA = 1,
    RAMITA = 2,
    ENSALADA = 3,
    CARNE1 = 4,
    CARNE2 = 5,
    CARNE3 = 6,
    MATDESC = 7,
    PILA1 = 8,
    PILA2 = 9
} objeto;

typedef enum _estados
{
    BATALLA_MENU,         // Esperando instrucción del jugador
    BATALLA_ANIM_JUGADOR, // Animación de ataque del jugador
    BATALLA_ANIM_ENEMIGO, // Animación de ataque del enemigo
    BATALLA_VICTORIA      // Secuencia de mensajes al derrotar al zombi
} EstadoBatalla;

typedef enum _estadosWhile
{
    MENU_PRINCIPAL,   // 0
    CARGA_PARTIDA,    // 1
    CONTINUAR,        // 2
    CREDITOS,         // 3
    FIN_JUEGO,        // 4
    HISTORIA_INICIAL, // 5
    SALIR,            // 6
    MANUAL            // 7
} estadoCiclo;

typedef struct
{
    Texture2D sheet;
    int totalFrames;
    int frameActual;
    float tiempoXframe;
    float timer;
    bool activo;
} sTframesBat;

typedef struct _banderas
{
    int main;
    int nivel;
    int refugio;
    int batalla;
    int menu;
    int inv;
    int pausa;
    int obst[5];
    int carga;
} sTband;

typedef struct _frames
{
    int frame_actual;
    int total_frames;
    float velAnim;
    Rectangle frameRec;
    float timer;
} sTframes;

typedef struct _items
{
    // contenendor generico ; falta decidir funcionamiento y otras cosas
    // aqui se contendran las propiedades de cada item
    int ataque;
    int capacidad;
    int carga;
    Texture2D icono;
    Texture2D sprite;
    int animacion_b_indice;
} sTitem;

typedef struct _inv
{
    sTitem bolsa[8];
    // sTitem almacenamiento[16];
} sTinv;

typedef struct _sonidos
{
    Music menu;
    Music b_corre;
    Music refugio_m;
} sTsnd;

typedef struct _ajustes
{
    float volumen;
    float brill;
    int opc;
    Texture2D ajustes;
    Texture2D vol;
    Texture2D brillo;
} sTajuste;

typedef struct _pantalla_combate
{
    Texture2D fondo;
    Texture2D menu;
    Texture2D bloque;

} sTpcombate;

typedef struct _player
{
    int vida_max;
    int vida;
    int efectivo;
    int nivel;
    int exp;
    int arma_actv;
    int dinero;
    int progreso;
    int niveles[5];
    float timerDano;
    float timerAtaque;
    int mochila[16];
    int cofre[24];
    sTinv inventario;
    Vector2 pos;
    Texture2D player;
    Texture2D barra;
    Texture2D relleno;
    Texture2D bolsa_m;
    Texture2D item[10];
    Sound dep_hit;
    Sound refug;
    Sound i;
    sTframes anim;
} sTplayer;

typedef struct _enemy
{
    int status;
    int vida_max;
    int vida;
    int ataque;
    int tipo;
    float timer;
    float timerDano;
    Vector2 pos;
    Vector2 dir;
    Texture2D sprite;
    Texture2D dep;
    Texture2D barra[3];
    sTframes anim;
} sTenemy;

typedef struct _mapa
{
    int mParedes;
    int mSalidas;
    int msbloq;
    int destSalida[4];
    Texture2D fondo;
    Texture2D menu_int;
    Texture2D flecha;
    Texture2D piedra2;
    Texture2D piedra;
    Texture2D piedron;
    Rectangle sBloq[4];
    Rectangle obstc[5];
    Rectangle paredes[4];
    Rectangle salidas[4];

} sTmapa;

typedef struct _guardado
{
    int vida_max;
    int vida;
    int nivelP;
    int exp;
    int arma_actv;
    int dinero;
    int progreso;
    int niveles[5];
    int mochila[16];
    int cofre[24]; // sTplayer jugador
    float volumen;
    float brill; // sTajuste ajustes
    int main;
    int nivel;
    int refugio;
    int batalla;
    int menu;
    int inv;
    int pausa;
    int obst[5]; // sTband band
    int msbloq;  // sTmapa map
    int dep1s[6];
    int dep2s[6];
    int dep3s[6];
    int dep4s[6];
    int dep5s[7];
} sTguard;

// PROTOTIPOS
// Búsqueda
int met_busc_sec(int vect[], int m, int num);
// Jugador
void mov_jugador(Vector2 *pos);
bool chocaConParedes(Rectangle hitbox, Rectangle paredes[], int totalParedes);
void mov_jugador_colision(Vector2 *pos, Rectangle paredes[], int totalParedes, Rectangle sBlock[], int mblocks);
// Menú
void mov_flechita(Vector2 *posf, sTband *band);
// Inventario
void mov_cuadrito_moch(sTband *band);
// Batalla
void an_batalla(sTframesBat *anim);
bool reproducir_animacion(sTframesBat *anim, Rectangle destino);
int mov_flecha_batalla(Vector2 *posf, sTband *band);
void ataque_jugador(sTplayer *jugador, sTenemy *depredador, sTitem armas[]);
void ataque_enemigo(sTplayer *jugador, sTenemy *depredador, float *flash);
void batalla(Vector2 *posf, sTband *band, Color green, Texture2D flecha, sTplayer *jugador, sTitem armas[], sTenemy depredador[],
             int *dep_actv, sTpcombate pant_combate, EstadoBatalla *estado, sTframesBat animaciones[]);
// Zombies
void init_depredadores(sTenemy depredador[], int total, sTmapa map);
void mov_depred_colision(sTenemy *depredador, float velocidad, Rectangle paredes[], int totalParedes);
// Animaciones generales
void animacion(sTframes *z);
// Niveles en particular
void registrar_Manual(int carga, const char *rol, const char *dieta, const char *dentadura);
int nivel_general(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred);

// No hay main.

// DESARROLLO DE FUNCIONES
//*********************************************************
// Buscar un valor dentro de un vector con método secuencial
int met_busc_sec(int vect[], int m, int num)
{
    int band = -1;

    for (int i = 0; i < m; i++)
    {
        if (num == (vect[i]))
        {
            band = i;
            break;
        }
    }
    return band;
}
//*********************************************************
// Funciones para jugador principal
//*********************************************************
void mov_jugador(Vector2 *pos)
{
    if (IsKeyDown(KEY_RIGHT))
    {
        pos->x += 3.0f;
    }
    else
    {
        if (IsKeyDown(KEY_LEFT))
        {
            pos->x -= 3.0f;
        }
        else
        {
            if (IsKeyDown(KEY_UP))
            {
                pos->y -= 3.0f;
            }
            else
            {
                if (IsKeyDown(KEY_DOWN))
                {
                    pos->y += 3.0f;
                }
            }
        }
    }
}
//*********************************************************
bool chocaConParedes(Rectangle hitbox, Rectangle paredes[], int totalParedes)
{
    for (int i = 0; i < totalParedes; i++)
    {
        if (CheckCollisionRecs(hitbox, paredes[i]))
        {
            return true;
        }
    }
    return false;
}
//*********************************************************
void mov_jugador_colision(Vector2 *pos, Rectangle paredes[], int totalParedes, Rectangle sBlock[], int mblocks)
{
    float ancho = 50.0f;
    float alto = 80.0f;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float prevX = pos->x;
    float prevY = pos->y;

    mov_jugador(pos);

    // Se acomoda la hitbox del personaje para que esté en sus piernas.
    Rectangle hitboxX = {pos->x + 10.0f, pos->y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};
    // Se acomoda la hitbox en la cabeza del jugador.
    Rectangle hitboxY = {pos->x + 10.0f, pos->y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};

    // 1. Movimiento en Eje X
    if (chocaConParedes(hitboxX, paredes, totalParedes))
    {
        pos->x = prevX; // Cancela el movimiento en X si choca, regresando a su estado previo.
    }
    else
    {
        if (pos->x > w - ancho)
        {
            pos->x = prevX;
        }
        else
        {
            if (pos->x < 0)
            {
                pos->x = prevX;
            }
        }
    }

    if (chocaConParedes(hitboxX, sBlock, mblocks))
    {
        pos->x = prevX; // Cancela el movimiento en X si choca, regresando a su estado previo.
    }

    // 2. Movimiento en Eje Y
    if (chocaConParedes(hitboxY, paredes, totalParedes))
    {
        pos->y = prevY; // Cancela el movimiento en Y si choca, regresando a su estado previo.
    }
    else
    {
        if (pos->y > h - alto)
        {
            pos->y = prevY;
        }
        else
        {
            if (pos->y < 0)
            {
                pos->y = prevY;
            }
        }
    }
    if (chocaConParedes(hitboxY, sBlock, mblocks))
    {
        pos->y = prevY; // Cancela el movimiento en Y si choca, regresando a su estado previo.
    }
}

//*********************************************************
// Funciones de menú
//*********************************************************
void mov_flechita(Vector2 *posf, sTband *band)
{
    float anchoPantalla = (float)GetScreenWidth();
    float altoPantalla = (float)GetScreenHeight();

    if (IsKeyPressed(KEY_UP))
    {
        (band->menu)--;
        if (band->menu < 1)
        {
            (band->menu) = 3;
        }
        else
        {
            if (band->menu > 3)
            {
                (band->menu) = 1;
            }
        }
    }
    else
    {
        if (IsKeyPressed(KEY_DOWN))
        {
            (band->menu)++;
            if (band->menu > 3)
            {
                (band->menu) = 1;
            }
            else
            {
                if (band->menu < 1)
                {
                    (band->menu) = 3;
                }
            }
        }
    }

    if (band->menu == 1)
    {
        posf->x = anchoPantalla * 0.74f;
        posf->y = altoPantalla * 0.676f;
    }
    else
    {
        if (band->menu == 2)
        {
            posf->x = anchoPantalla * 0.82f;
            posf->y = altoPantalla * 0.775f;
        }
        else
        {
            posf->x = anchoPantalla * 0.78f;
            posf->y = altoPantalla * 0.870f;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (band->menu == 1)
        {
            if (band->nivel == 0)
            {
                band->main = 1;
            }
            else
            {
                band->main = 2;
            }

            band->refugio = 0; // Por si regresaste al menú estando dentro del refugio
            band->batalla = 0; // Por si regresaste estando en batalla
            band->pausa = 0;
        }
        else
        {
            if (band->menu == 2)
            {
                band->main = 6; // Salir de juego
            }
            else
            {
                band->main = 3; // Creditos
            }
        }
    }
}
//*********************************************************
// Funciones de inventario
//*********************************************************
void mov_cuadrito_moch(sTband *band)
{
    if (IsKeyPressed(KEY_UP))
    {
        if (band->menu <= 3)
        {
            band->menu += 12;
        }
        else
        {
            band->menu -= 4;
        }
    }
    else
    {
        if (IsKeyPressed(KEY_DOWN))
        {
            if (band->menu >= 12)
            {
                band->menu -= 12;
            }
            else
            {
                band->menu += 4;
            }
        }
        else
        {
            if (IsKeyPressed(KEY_LEFT))
            {
                if (band->menu == 0)
                {
                    band->menu += 3;
                }
                else
                {
                    if ((band->menu % 4) == 0)
                    {
                        band->menu += 3;
                    }
                    else
                    {
                        band->menu -= 1;
                    }
                }
            }
            else
            {
                if (IsKeyPressed(KEY_RIGHT))
                {
                    switch (band->menu)
                    {
                    case 3:
                    case 7:
                    case 11:
                    case 15:
                        band->menu -= 3;
                        break;
                    default:
                        band->menu += 1;
                        break;
                    }
                }
            }
        }
    }
}
//*********************************************************
// Funciones de ataques
//*********************************************************
int mov_flecha_batalla(Vector2 *posf, sTband *band)
{
    if (IsKeyPressed(KEY_RIGHT))
    {
        band->menu++;
        if (band->menu > 3)
        {
            band->menu = 1;
        }
    }
    else if (IsKeyPressed(KEY_LEFT))
    {
        band->menu--;
        if (band->menu < 1)
        {
            band->menu = 3;
        }
    }

    if (band->menu == 1) // Atacar
    {
        posf->x = 30.0f;
        posf->y = 890.0f;
    }
    else
    {
        if (band->menu == 2) // Inventario
        {
            posf->x = 410.0f;
            posf->y = 890.0f;
        }
        else // Escapar
        {
            posf->x = 790.0f;
            posf->y = 890.0f;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        return band->menu;
    }
    return 0;
}
//********************************************************
void ataque_jugador(sTplayer *jugador, sTenemy *depredador, sTitem armas[])
{
    sTitem *arma = &armas[jugador->arma_actv];
    int dano = 0;
    jugador->efectivo = 0;

    if (depredador->tipo == 1)
    {
        if (jugador->arma_actv == 6)
        {
            dano = arma->ataque + GetRandomValue(10, 15);
            jugador->efectivo = 1;
        }
    }
    else
    {
        if (depredador->tipo == 2)
        {
            if (jugador->arma_actv > 0)
            {
                if (jugador->arma_actv <= 2)
                {
                    dano = arma->ataque + GetRandomValue(10, 15);
                    jugador->efectivo = 1;
                }
            }
        }
        else
        {
            if (depredador->tipo == 3)
            {
                if (jugador->arma_actv > 2)
                {
                    if (jugador->arma_actv <= 5)
                    {
                        dano = arma->ataque + GetRandomValue(10, 15);
                        jugador->efectivo = 1;
                    }
                }
            }
            else
            {
                if (depredador->tipo == 4)
                {
                    if (jugador->arma_actv > 2)
                    {
                        if (jugador->arma_actv <= 5)
                        {
                            dano = arma->ataque + GetRandomValue(10, 15);
                            jugador->efectivo = 1;
                        }
                    }
                }
                else
                {
                    if (depredador->tipo == 5)
                    {
                        if (jugador->arma_actv == 6)
                        {

                            dano = arma->ataque + GetRandomValue(10, 15);
                            jugador->efectivo = 1;
                        }
                    }
                }
            }
        }
    }

    depredador->vida -= dano;
    if (dano > 0)
    {
        depredador->timerDano = 0.45f; // activa la animacion de parpadeo
    }
}
//*********************************************************
void ataque_enemigo(sTplayer *jugador, sTenemy *depredador, float *flash)
{
    int dano;
    dano = depredador->ataque + GetRandomValue(0, 5);
    jugador->vida -= dano;
    PlaySound(jugador->dep_hit);
    jugador->timerDano = 0.45f; // activa parpadero
    *flash = 0.6f;
}
//*********************************************************
// batalla
void batalla(Vector2 *posf, sTband *band, Color green, Texture2D flecha, sTplayer *jugador, sTitem armas[], sTenemy depredador[],
             int *dep_actv, sTpcombate pant_combate, EstadoBatalla *estado, sTframesBat animaciones[])
{
    static int i = 0, cont = 0;
    int anim_arma, accion;
    static float flash = 0.0f;
    static float timerContraataque = 0.0f;
    static int decision_enemigo = -1;
    float anchoFlecha = (float)GetScreenWidth() * 0.03f;
    float altoFlecha = (float)GetScreenHeight() * 0.06f;
    float dt = GetFrameTime();
    char msj[40];

    sTenemy *enemigo = &depredador[*dep_actv];
    Texture2D arma_activa = armas[jugador->arma_actv].icono;
    Texture2D arma_sprite = armas[jugador->arma_actv].sprite;
    anim_arma = armas[jugador->arma_actv].animacion_b_indice;

    // --- RECTÁNGULOS DE DESTINO Y ORIGEN ---
    // Pantalla de combate
    Rectangle sourceBackground = {0.0f, 0.0f, (float)pant_combate.fondo.width, (float)pant_combate.fondo.height};
    Rectangle destBackground = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};

    // Barra de menu
    Rectangle sourceMenu = {0.0f, 0.0f, (float)pant_combate.menu.width, (float)pant_combate.menu.height};
    Rectangle destMenu = {0.0f, ((float)GetScreenHeight() * 0.7f), (float)GetScreenWidth(), (float)pant_combate.menu.height * 10.0f};

    // Arma o Item Activo
    Rectangle sourceItem = {0.0f, 0.0f, (float)arma_activa.width, (float)arma_activa.height};
    Rectangle destItem = {100.0f, 785.0f, 256.0f, 256.0f};

    // Sprite de arma
    Rectangle sourceSprite = {0.0f, 0.0f, (float)arma_sprite.width, (float)arma_sprite.height};
    Rectangle destSprite = {300.0f, 340.0f, 512.0f, 512.0f};

    // Sprite de enemigo con ajuste del jefe final
    Rectangle sourceEnemy = {0.0f, 0.0f, (float)enemigo->sprite.width, (float)enemigo->sprite.height};
    Rectangle destEnemy = {1375.0f, 80.0f, ((float)enemigo->sprite.width * 7.5f), ((float)enemigo->sprite.height * 7.5f)};
    if (*dep_actv == 6)
    {
        destEnemy.x = 1100.0f;
    }

    // Barra de vida del zombie
    float posXBarra = destEnemy.x + (destEnemy.width / 2.0f) - 160.0f;
    float posYBarra = destEnemy.y - 80.0f;
    float porcentajeVida = ((float)enemigo->vida_max - (float)enemigo->vida) / (float)enemigo->vida_max;
    if (porcentajeVida < 0.0f)
    {
        porcentajeVida = 0.0f;
    }

    Rectangle sourceBarra = {0.0f, 0.0f, (float)jugador->barra.width, (float)jugador->barra.height};
    Rectangle destinBarra = {posXBarra, posYBarra, (float)jugador->barra.width * 3.0f, (float)jugador->barra.height * 3.0f};
    Rectangle ini = {0.0f, 0.0f, (float)jugador->relleno.width, (float)jugador->relleno.height};
    Rectangle fin = {posXBarra + 96.2f, posYBarra, ((float)jugador->relleno.width * 3.0f) * porcentajeVida, (float)jugador->relleno.height * 3.0f};

    Rectangle sourceBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
    Rectangle destBlock = {840.0f, 820.0f, 330.0f, 180.0f};
    Rectangle destinMsjBlock = {GetScreenWidth() * 0.625f, GetScreenHeight() * 0.70f, 715.0f, 320.0f};

    Rectangle rectJugador = {250.0f, 340.0f, 512.0f, 512.0f};
    Rectangle rectEnemigo = {1150.0f, 80.0f, 512.0f, 512.0f};

    // --- EFECTOS VISUALES ---
    Vector2 bgOrigin = {0.0f, 0.0f};
    // Vector2 bgz = {-100.0f, 200.0f};
    Color colorJugador = WHITE;
    Color colorEnemigo = WHITE;

    if (jugador->timerAtaque > 0.0f)
    {
        jugador->timerAtaque -= dt;
        destSprite.x += 45.0f;
        destSprite.y -= 30.0f;
    }
    if (jugador->timerDano > 0.0f)
    {
        jugador->timerDano -= dt;
        if ((int)(jugador->timerDano * 20.0f) % 2 == 0)
        {
            colorJugador = RED;
        }
        destSprite.x += (float)GetRandomValue(-10, 10);
        destSprite.y += (float)GetRandomValue(-6, 6);
    }

    if (enemigo->timerDano > 0.0f)
    {
        enemigo->timerDano -= dt;
        if ((int)(enemigo->timerDano * 20.0f) % 2 == 0)
            colorEnemigo = RED;
        destEnemy.x += (float)GetRandomValue(-10, 10);
        destEnemy.y += (float)GetRandomValue(-6, 6);
    }

    DrawTexturePro(pant_combate.fondo, sourceBackground, destBackground, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(arma_sprite, sourceSprite, destSprite, bgOrigin, 0.0f, colorJugador);
    DrawTexturePro(pant_combate.menu, sourceMenu, destMenu, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(arma_activa, sourceItem, destItem, bgOrigin, 0.0f, WHITE);

    DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(pant_combate.bloque, sourceBlock, destinMsjBlock, bgOrigin, 0.0f, WHITE);

    DrawTexturePro(enemigo->barra[cont], sourceBarra, destinBarra, bgOrigin, 0.0f, WHITE);

    DrawText("Inventario", 500, 900, 40, BROWN);
    DrawText("Escapar", 880, 900, 40, BROWN);

    if (enemigo->vida <= 0)
    {
        cont = 2;
    }
    else
    {
        DrawTexturePro(enemigo->sprite, sourceEnemy, destEnemy, bgOrigin, 0.0f, colorEnemigo);
        DrawTexturePro(jugador->relleno, ini, fin, bgOrigin, 0.0f, WHITE);
        if (enemigo->vida < (enemigo->vida_max / 2))
        {
            cont = 1;
        }
    }

    if (band->pausa != 0)
    {
        return;
    }
    else
    {
        if (band->inv != 0)
        {
            return;
        }
    }

    switch (*estado)
    {
    case BATALLA_MENU:
    {
        i = 0;
        timerContraataque = 0.0f;
        accion = mov_flecha_batalla(posf, band);

        // Flecha de menu de opciones
        Rectangle sourceflecha = {0.0f, 0.0f, (float)flecha.width, (float)flecha.height};
        Rectangle destflecha = {posf->x, posf->y, anchoFlecha, altoFlecha};
        // Solo dibujar la flecha si es el turno del jugador y el enemigo sigue vivo
        DrawTexturePro(flecha, sourceflecha, destflecha, bgOrigin, 0.0f, WHITE);

        if (accion == 1) // Atacar
        {
            jugador->timerAtaque = 0.25f;
            an_batalla(&animaciones[anim_arma]);
            *estado = BATALLA_ANIM_JUGADOR;
        }
        else
        {
            if (accion == 2) // Inventario
            {
                band->inv = 1;
            }
            else // Escapar
            {
                if (accion == 3)
                {
                    *estado = BATALLA_MENU;
                    band->batalla = 0;
                    flash = 0.0f;
                    enemigo->pos.x = GetScreenWidth() / 2.0f;
                    enemigo->pos.y = GetScreenHeight() / 4.0f;
                }
            }
        }
        DrawText("¡Descubre la comida que necesita!", GetScreenWidth() * 0.60, GetScreenHeight() * 0.55, 35, WHITE);
        break;
    }
    case BATALLA_ANIM_JUGADOR:
    {
        if (reproducir_animacion(&animaciones[anim_arma], rectEnemigo))
        {
            ataque_jugador(jugador, enemigo, armas);

            if (enemigo->vida <= 0)
            {
                i = 0;
                *estado = BATALLA_VICTORIA;
            }
            else
            {
                timerContraataque = 0.0f;
                decision_enemigo = -1;
                *estado = BATALLA_ANIM_ENEMIGO;
            }
        }
        break;
    }
    case BATALLA_ANIM_ENEMIGO:
    {
        if (decision_enemigo == -1)
        {
            decision_enemigo = GetRandomValue(0, 1);
        }

        if (*dep_actv > 6)
        {
            if (decision_enemigo)
            {
                if (timerContraataque < 0.6f)
                {
                    timerContraataque += dt;
                    if (timerContraataque >= 0.6f)
                    {
                        an_batalla(&animaciones[2]); // Arranca la animación del zarpazo/mordida
                    }
                }
                else
                {
                    if (reproducir_animacion(&animaciones[2], rectJugador))
                    {
                        ataque_enemigo(jugador, enemigo, &flash);
                        timerContraataque = 0.0f;

                        if (jugador->vida <= 0)
                        {
                            jugador->vida = jugador->vida_max;
                            jugador->timerDano = 0.0f;
                            jugador->timerAtaque = 0.0f;
                            flash = 0.0f;
                            band->main = 4;    // Pantalla Game Over
                            band->batalla = 0; // Fin de batalla
                            band->pausa = 0;   // Sin pausa
                            jugador->pos.x = GetScreenWidth() / 2.0f;
                            jugador->pos.y = GetScreenHeight() / 2.0f;
                            *estado = BATALLA_MENU;
                        }
                        else
                        {
                            *estado = BATALLA_MENU;
                        }
                    }
                }
            }
            else
            {
                enemigo->vida += 25;
                *estado = BATALLA_MENU;
            }
        }
        else
        {
            if (timerContraataque < 0.6f)
            {
                timerContraataque += dt;
                if (timerContraataque >= 0.6f)
                {
                    an_batalla(&animaciones[2]); // Arranca la animación del zarpazo/mordida
                }
            }
            else
            {
                if (reproducir_animacion(&animaciones[2], rectJugador))
                {
                    ataque_enemigo(jugador, enemigo, &flash);
                    timerContraataque = 0.0f;

                    if (jugador->vida <= 0)
                    {
                        jugador->vida = jugador->vida_max;
                        jugador->timerDano = 0.0f;
                        jugador->timerAtaque = 0.0f;
                        flash = 0.0f;
                        band->main = 4;    // Pantalla Game Over
                        band->batalla = 0; // Fin de batalla
                        band->pausa = 0;   // Sin pausa
                        jugador->pos.x = GetScreenWidth() / 2.0f;
                        jugador->pos.y = GetScreenHeight() / 2.0f;
                        *estado = BATALLA_MENU;
                    }
                    else
                    {
                        *estado = BATALLA_MENU;
                    }
                }
            }
        }
        break;
    }
    case BATALLA_VICTORIA:
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            i++;
            if (i > 3)
            {
                if (*dep_actv < 6)
                {
                    enemigo->status = 0;
                    enemigo->timerDano = 0.0f;
                    flash = 0.0f;
                    band->batalla = 0;
                    jugador->dinero += 5;
                    jugador->exp += 25;
                    if (jugador->exp >= 100)
                    {
                        jugador->nivel += 1;
                        jugador->vida_max += 10;
                        jugador->exp = 0;
                    }
                    i = 0;
                    *estado = BATALLA_MENU;
                }
                else
                {
                    enemigo->status = 0;
                    enemigo->timerDano = 0.0f;
                    flash = 0.0f;
                    // jugador->pos.x = GetScreenWidth() / 2.0f;
                    // jugador->pos.y = GetScreenHeight() / 2.0f;
                    band->batalla = 0;
                    jugador->dinero += 25;
                    jugador->exp += 50;
                    if (jugador->exp >= 100)
                    {
                        jugador->nivel += 1;
                        jugador->vida_max += 20;
                        jugador->exp = 0;
                    }
                    i = 0;
                    *estado = BATALLA_MENU;
                    band->main = 3;
                }
            }
        }

        if (i >= 0)
        {
            DrawText(TextFormat("Tu nivel es %d", jugador->nivel), GetScreenWidth() * 0.65f, GetScreenHeight() * 0.65f, 35, WHITE);
            if (jugador->exp == 75)
            {
                DrawText("¡Subiste de nivel!", GetScreenWidth() * 0.82f, GetScreenHeight() * 0.65f, 35, WHITE);
            }
            if (*dep_actv < 6)
            {
                if (i >= 1)
                {
                    DrawText("Derrotaste a tu enemigo.", GetScreenWidth() * 0.65f, GetScreenHeight() * 0.75f, 35, WHITE);
                    sprintf(msj, "Obtienes %d monedas.", 5);
                    DrawText(msj, GetScreenWidth() * 0.65f, GetScreenHeight() * 0.80f, 35, GOLD);
                    if (i >= 2)
                    {
                        sprintf(msj, "Obtienes %d puntos de experiencia.", 25);
                        DrawText(msj, GetScreenWidth() * 0.65f, GetScreenHeight() * 0.85f, 35, SKYBLUE);
                        if (i >= 3)
                        {
                            DrawText("Presione ENTER para continuar.", GetScreenWidth() * 0.65f, GetScreenHeight() * 0.90f, 35, GREEN);
                        }
                    }
                }
            }
            else
            {
                if (i >= 1)
                {
                    sprintf(msj, "Obtienes %d monedas.", 25);
                    DrawText(msj, GetScreenWidth() * 0.65f, GetScreenHeight() * 0.80f, 35, GOLD);
                    if (i >= 2)
                    {
                        sprintf(msj, "Obtienes %d puntos de experiencia.", 50);
                        DrawText(msj, GetScreenWidth() * 0.65f, GetScreenHeight() * 0.85f, 35, SKYBLUE);
                        if (i >= 3)
                        {
                            DrawText("Presione ENTER para continuar.", GetScreenWidth() * 0.65f, GetScreenHeight() * 0.90f, 35, GREEN);
                        }
                    }
                }
            }
        }
        break;
    }
    }

    // Flash al recibir daño
    if (flash > 0.0f)
    {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, flash));
        flash -= dt * 1.2f;
        if (flash < 0.0f)
        {
            flash = 0.0f;
        }
    }
}

//*********************************************************
// Funciones para depredadores
//*********************************************************
void init_depredadores(sTenemy depredador[], int total, sTmapa map)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float ancho = 50.0f;
    float alto = 80.0f;

    // Zona segura en el centro (donde aparece el jugador indicado desde mov_flechita)
    Rectangle zonaJugador = {(w / 2.0f) - 140.0f, (h / 2.0f) - 140.0f, 330.0f, 360.0f};

    for (int i = 0; i < total; i++)
    {
        depredador[i].timer = (float)GetRandomValue(0, 15) / 10.0f; // Desfase inicial para que no giren todos al mismo tiempo
        depredador[i].dir.x = (float)GetRandomValue(-1, 1);
        depredador[i].dir.y = (float)GetRandomValue(-1, 1);

        bool valida = false;
        int intentos = 0;

        while (!valida && intentos < 500)
        {
            intentos++;

            // Repartir entre calle vertical (pares) y calle horizontal (impares)
            if (i % 2 == 0)
            {
                depredador[i].pos.x = (float)GetRandomValue((int)(w * 0.37f), (int)(w * 0.58f));
                depredador[i].pos.y = (float)GetRandomValue((int)(h * 0.06f), (int)(h * 0.88f));
            }
            else
            {
                depredador[i].pos.x = (float)GetRandomValue((int)(w * 0.04f), (int)(w * 0.90f));
                depredador[i].pos.y = (float)GetRandomValue((int)(h * 0.39f), (int)(h * 0.48f));
            }

            Rectangle rectDep = {depredador[i].pos.x, depredador[i].pos.y, ancho, alto};
            valida = true;

            // 1. Verificar que esté lejos del personaje principal
            if (CheckCollisionRecs(rectDep, zonaJugador))
            {
                valida = false;
            }

            // 2. Verificar que no toque ninguna pared
            if (chocaConParedes(rectDep, map.paredes, map.mParedes))
            {
                if (valida)
                {
                    valida = false;
                }
            }

            // 3. Verificar que no aparezca encima de otro animal ya colocado
            for (int j = 0; j < i && valida; j++)
            {
                Rectangle otroZom = {depredador[j].pos.x, depredador[j].pos.y, ancho, alto};
                if (CheckCollisionRecs(rectDep, otroZom))
                {
                    valida = false;
                }
            }
        }
    }
}
//*********************************************************
void mov_depred_colision(sTenemy *depredador, float velocidad, Rectangle paredes[], int totalParedes)
{
    depredador->timer += GetFrameTime();

    float ancho = 50.0f;
    float alto = 80.0f;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    // Mover en X y rebotar si toca pared o borde
    float prevX = depredador->pos.x;
    depredador->pos.x += depredador->dir.x * velocidad;
    Rectangle hitboxX = {depredador->pos.x + 10.0f, depredador->pos.y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};

    // Mover en Y y rebotar si toca pared o borde
    float prevY = depredador->pos.y;
    depredador->pos.y += depredador->dir.y * velocidad;
    Rectangle hitboxY = {depredador->pos.x + 10.0f, depredador->pos.y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};

    // Tiempo del depredador
    if (depredador->timer >= 1.5f)
    {
        depredador->dir.x = (float)GetRandomValue(-1, 1);
        depredador->dir.y = (float)GetRandomValue(-1, 1);

        // Evita que se quede completamente detenido
        if (depredador->dir.y == 0.0f)
        {
            if (depredador->dir.x == 0.0f)
            {
                depredador->dir.x = 1.0f;
            }
        }

        depredador->timer = 0.0f;
    }

    // Choque en X
    if (chocaConParedes(hitboxX, paredes, totalParedes))
    {
        depredador->pos.x = prevX;
        depredador->dir.x *= -1.0f;
    }
    else
    {
        if (depredador->pos.x > w - ancho)
        {
            depredador->pos.x = prevX;
            depredador->dir.x *= -1.0f;
        }
        else
        {
            if (depredador->pos.x < 0)
            {
                depredador->pos.x = prevX;
                depredador->dir.x *= -1.0f;
            }
        }
    }

    // Choque en Y
    if (chocaConParedes(hitboxY, paredes, totalParedes))
    {
        depredador->pos.y = prevY;
        depredador->dir.y *= -1.0f;
    }
    else
    {
        if (depredador->pos.y > h - alto)
        {
            depredador->pos.y = prevY;
            depredador->dir.y *= -1.0f;
        }
        else
        {
            if (depredador->pos.y < 0)
            {
                depredador->pos.y = prevY;
                depredador->dir.y *= -1.0f;
            }
        }
    }
}
//*********************************************************
// Funciones para animacion
//*********************************************************
void animacion(sTframes *z)
{
    z->timer += GetFrameTime();

    if (z->timer >= z->velAnim)
    {
        z->timer = 0.0f;
        z->frame_actual++;

        if (z->frame_actual >= z->total_frames)
        {
            // Hace el bucle de la animación.
            z->frame_actual = 0;
        }

        // Actualiza la posición X del rectángulo de recorte.
        z->frameRec.x = (float)z->frame_actual * z->frameRec.width;
    }
}
//*********************************************************
void an_batalla(sTframesBat *anim)
{
    anim->frameActual = 0;
    anim->timer = 0.0f;
    anim->activo = true;
}
//*********************************************************
bool reproducir_animacion(sTframesBat *anim, Rectangle destino)
{
    if (!anim->activo)
    {
        return true;
    }

    anim->timer += GetFrameTime();
    if (anim->timer >= anim->tiempoXframe)
    {
        anim->timer = 0.0f;
        anim->frameActual++;

        if (anim->frameActual >= anim->totalFrames)
        {
            anim->activo = false;
            return true;
        }
    }

    float anchoFrame = (float)anim->sheet.width / anim->totalFrames;
    Rectangle origen = {
        anim->frameActual * anchoFrame,
        0.0f,
        anchoFrame,
        (float)anim->sheet.height};

    DrawTexturePro(anim->sheet, origen, destino, (Vector2){0, 0}, 0.0f, WHITE);
    return false;
}
//*********************************************************
// Funciones para niveles
//*********************************************************
void registrar_Manual(int carga, const char *rol, const char *dieta, const char *dentadura)
{
    FILE *arch;
    if (carga == 1)
    {
        arch = fopen("part1.txt", "a");
    }
    else
    {
        arch = fopen("part2.txt", "a");
    }

    if (arch)
    {
        fprintf(arch, "%s %s %s\n", rol, dieta, dentadura);
        fclose(arch);
    }
}

//*********************************************************
int nivel_general(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred)
{
    int busq;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    // =========================================================
    // 1. LÓGICA Y MOVIMIENTO DE JUGADOR Y DEPREDADOR
    // =========================================================
    if (!band->pausa)
    {
        if (!band->inv)
        {
            mov_jugador_colision(&(jugador->pos), map.paredes, map.mParedes, map.sBloq, map.msbloq);

            for (int i = 0; i < 6; i++)
            {
                mov_depred_colision(&depredador[i], 1.0f, map.paredes, map.mParedes);
            }
        }
    }

    // Dibujado
    Rectangle izq = {0.0f, 0.0f, (float)map.piedra.width, (float)map.piedra.height};   // Izquierda sprite
    Rectangle der = {0.0f, 0.0f, (float)map.piedron.width, (float)map.piedron.height}; // Derecha sprite

    float nuevoAncho = 80.0f;
    float nuevoAlto = 100.0f;
    Rectangle sourceRec = {0.0f, 0.0f, (float)jugador->player.width, (float)jugador->player.height};
    Rectangle destRec = {jugador->pos.x, jugador->pos.y, nuevoAncho, nuevoAlto};

    Rectangle sourceBackground = {0.0f, 0.0f, (float)map.fondo.width, (float)map.fondo.height};
    Rectangle destBackground = {0.0f, 0.0f, w, h};
    Vector2 origen = {0.0f, 0.0f};

    // 1. PRIMERO se dibujan el fondo y el jugador
    DrawTexturePro(map.fondo, sourceBackground, destBackground, origen, 0.0f, WHITE);
    DrawTexturePro(jugador->player, sourceRec, destRec, origen, 0.0f, WHITE);
    DrawTexturePro(map.piedron, der, map.sBloq[1], origen, 0.0f, WHITE);
    DrawTexturePro(map.piedra, izq, map.sBloq[0], origen, 0.0f, WHITE);

    // 2. Se dibujan los zombis encima del fondo
    for (int j = 0; j < 6; j++)
    {
        if (depredador[j].status)
        {
            // se llama la funcion para empezar el ciclo de los frames
            animacion(&depredador[j].anim);

            Rectangle destinoRec = {depredador[j].pos.x, depredador[j].pos.y, nuevoAncho, nuevoAlto};

            if (CheckCollisionRecs(destRec, destinoRec))
            {
                band->batalla = 1;
                *depred = j;
                return map.msbloq;
            }
            // toma el frame recortado
            DrawTexturePro(depredador[j].dep, depredador[j].anim.frameRec, destinoRec, origen, 0.0f, WHITE);
        }
    }

    if (CheckCollisionRecs(destRec, map.obstc[0]))
    {
        if (band->obst[0] == 1)
        {
            busq = met_busc_sec(jugador->mochila, 16, 0);
            if (busq != -1)
            {
                jugador->mochila[busq] = PILA2;
                band->obst[0] = 0;
                PlaySound(jugador->i);
            }
        }
    }
    else
    {
        if (CheckCollisionRecs(destRec, map.obstc[1]))
        {
            if (band->obst[1] == 1)
            {
                busq = met_busc_sec(jugador->mochila, 16, 0);
                if (busq != -1)
                {
                    jugador->mochila[busq] = PILA1;
                    band->obst[1] = 0;
                    PlaySound(jugador->i);
                }
            }
        }
        else
        {
            if (CheckCollisionRecs(destRec, map.obstc[2]))
            {

                if (band->obst[2] == 1)
                {
                    busq = met_busc_sec(jugador->mochila, 16, 0);
                    if (busq != -1)
                    {
                        jugador->mochila[busq] = PILA1;
                        band->obst[2] = 0;
                        PlaySound(jugador->i);
                    }
                }
            }
            else
            {
                if (CheckCollisionRecs(destRec, map.obstc[3]))
                {

                    if (band->obst[3] == 1)
                    {
                        busq = met_busc_sec(jugador->mochila, 16, 0);
                        if (busq != -1)
                        {
                            jugador->mochila[busq] = PILA2;
                            band->obst[3] = 0;
                            PlaySound(jugador->i);
                        }
                    }
                }
                else
                {
                    if (CheckCollisionRecs(destRec, map.obstc[4]))
                    {
                        if (band->obst[4] == 1)
                        {
                            jugador->dinero += 5;
                            band->obst[4] = 0;
                        }
                    }
                }
            }
        }
    }

    // Salidas:
    // indice 0 -> Salida al refugio desde el norte a sur
    // indice 1 -> Salida al refugio desde el sur a norte
    // indice 2 -> Salida a la izquierda
    // indice 3 -> Salida a la derecha
    if (CheckCollisionRecs(destRec, map.salidas[0]))
    {
        band->nivel += 1;
        band->refugio = 1;
        jugador->pos.y = h * 0.80f; // Aparece en la parte de abajo del refugio
        PlaySound(jugador->refug);
    }
    else
    {
        if (CheckCollisionRecs(destRec, map.salidas[1]))
        {
            // Pendiente cambio de nivel
            if (band->nivel != 1)
            {
                jugador->pos.y = h * 0.06f;
                band->refugio = 1;
            }
        }
        else
        {
            if (CheckCollisionRecs(destRec, map.salidas[2]))
            {
                // Pendiente cambio de nivel
                jugador->pos.x = w * 0.94f;
            }
            else
            {
                if (CheckCollisionRecs(destRec, map.salidas[3]))
                {
                    // Pendiente cambio de nivel
                    jugador->pos.x = w * 0.06f;
                }
            }
        }
    }
    return map.msbloq;
}