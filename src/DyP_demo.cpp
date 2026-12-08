// Equipo desarrollador
// Juego
// Fecha de inicio
// retos semanales - Semana 2
#include "gamelib.h"

// Prototipos
void inicio(sTband *band, int textoActual, float transicion, Texture2D historia[]);
void pasarDatos(sTband *band, sTplayer *jugador, sTajuste *ajustes, sTmapa *map, sTguard datos);
void guardarDatos(sTband band, sTplayer jugador, sTajuste ajustes, sTmapa map, sTguard *datos);
void menu_principal(Vector2 *posf, sTband *band, Color green, Texture2D flecha, Texture2D background);
void creditos(int textoActual, float *duracion, float transicion);
void menu_ajustes(sTajuste *ajustes, int *pausa);
void menu_interno(sTband *band, Texture2D menu, Texture2D flecha);
void refugio(sTband *band, sTplayer *jugador, sTmapa *map, Color green, Texture2D fondoRefugio);
void inventario(sTplayer *jugador, sTband *band, Texture2D inv, Texture2D cuadrito, EstadoBatalla *estado);
void nivel1(sTband *band, sTplayer *jugador, Color green, sTmapa *map, sTenemy depredador[], int *depred);
void nivel2(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred);
void nivel3(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred);
void nivel4(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred);
void nivel5(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred);

int main()
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    int i;

    // Pantalla completa - Inicio
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(0, 0, "DyP: Depredadores y Presas");
    InitAudioDevice();
    SetTargetFPS(60);

    // Animaciones de armas *****************************************
    sTframesBat animaciones[3];
    EstadoBatalla estado = BATALLA_MENU;

    animaciones[0] = (sTframesBat){
        .sheet = LoadTexture("sprites/cuchillo_fx_sheet.png"),
        .totalFrames = 8,
        .frameActual = 0,
        .tiempoXframe = 0.04f,
        .timer = 0.0f,
        .activo = false};

    animaciones[1] = (sTframesBat){
        .sheet = LoadTexture("sprites/shot_fx_sheet.png"),
        .totalFrames = 8,
        .frameActual = 0,
        .tiempoXframe = 0.04f,
        .timer = 0.0f,
        .activo = false};

    animaciones[2] = (sTframesBat){
        .sheet = LoadTexture("sprites/punch_fx_sheet.png"),
        .totalFrames = 8,
        .frameActual = 0,
        .tiempoXframe = 0.04f,
        .timer = 0.0f,
        .activo = false};

    // Inicialización de banderas ************************************
    sTband band;
    band.main = 0;
    band.menu = 1;
    band.nivel = 0;
    band.refugio = 0;
    band.batalla = 0;
    band.pausa = 0;
    band.inv = 0;

    // Inicialización de robot-jugador *******************************
    sTplayer jugador;
    // -> iniciar con 1450x y 730y, -> salir 1600x y 845y, -> creditos 1520x y 948y
    jugador.pos.x = 1450.0f;
    jugador.pos.y = 730.0f;
    jugador.progreso = 0;
    jugador.arma_actv = 1;
    jugador.vida_max = 30;
    jugador.vida = 30;
    jugador.nivel = 1;
    jugador.exp = 0;
    jugador.dinero = 0;
    jugador.timerDano = 0.0f;
    jugador.timerAtaque = 0.0f;

    // Carga de texturas para el jugador
    jugador.player = LoadTexture("sprites/player.PNG");
    jugador.barra = LoadTexture("sprites/barra.png");
    jugador.relleno = LoadTexture("sprites/relleno_barra.png");
    jugador.bolsa_m = LoadTexture("sprites/bolsa_monedas.png");

    // Efectos de sonido
    jugador.refug = LoadSound("sounds/Entrada_Refugio.mp3");
    jugador.municion = LoadSound("sounds/Abre_municiones.mp3");
    jugador.dep_hit = LoadSound("sounds/Zombie_hit.mp3");

    // Inicialización y carga de sonidos ******************************
    sTsnd snd;

    // Inicialización de ajustes generales ****************************
    sTajuste ajustes = {0.8f, 1.0f, 1};
    SetMasterVolume(ajustes.volumen);
    Color green = {20, 160, 133, 255};
    Vector2 posf;

    ajustes.ajustes = LoadTexture("sprites/ajustes.png");
    ajustes.vol = LoadTexture("sprites/vol.png");
    ajustes.brillo = LoadTexture("sprites/brillo.png");
    snd.zom_corre = LoadMusicStream("sounds/Correr_zombies_nivel.mp3");
    snd.menu = LoadMusicStream("sounds/Menu.mp3");
    snd.refugio_m = LoadMusicStream("sounds/Refugio_Seguro.mp3");

    // Inicialización
    SetSoundVolume(jugador.dep_hit, 0.8f);
    SetSoundVolume(jugador.refug, 0.8f);
    SetSoundVolume(jugador.municion, 0.8f);
    SetMusicVolume(snd.menu, 0.5f);
    SetMusicVolume(snd.refugio_m, 0.5f);
    SetMusicVolume(snd.zom_corre, 0.5f);
    PlayMusicStream(snd.menu);
    PlayMusicStream(snd.refugio_m);
    PlayMusicStream(snd.zom_corre);
    PauseMusicStream(snd.refugio_m);
    PauseMusicStream(snd.zom_corre);

    // Inicialización y carga de mapa *********************************
    sTmapa map;
    map.mParedes = 4;
    map.mSalidas = 4;

    map.paredes[0] = (Rectangle){0.0f, 0.0f, w * 0.375f, h * 0.39f};           // Arriba a la izquierda
    map.paredes[1] = (Rectangle){w * 0.63f, 0.0f, w * 0.375f, h * 0.39f};      // Arriba a la derecha
    map.paredes[2] = (Rectangle){0.0f, h * 0.58f, w * 0.375f, h * 0.42f};      // Abajo a la izquierda
    map.paredes[3] = (Rectangle){w * 0.63f, h * 0.58f, w * 0.375f, h * 0.45f}; // Abajo a la derecha

    map.salidas[0] = (Rectangle){w * 0.37f, 0.0f, w * 0.26f, h * 0.03f};      // Arriba
    map.salidas[1] = (Rectangle){w * 0.37f, h * 0.97f, w * 0.26f, h * 0.03f}; // Abajo
    map.salidas[2] = (Rectangle){0.0f, h * 0.385f, w * 0.02f, h * 0.2f};      // Izquierda
    map.salidas[3] = (Rectangle){w * 0.98f, h * 0.385f, w * 0.02f, h * 0.2f}; // Derecha

    map.fondo = LoadTexture("sprites/basefondo.png");
    map.menu_int = LoadTexture("sprites/menu_int.png");
    map.flecha = LoadTexture("sprites/flecha.png");
    Texture2D fondoRefugio = LoadTexture("sprites/REFUGIO_FINAL.png");
    Texture2D back_menu = LoadTexture("sprites/back_menu.png");
    map.camion = LoadTexture("sprites/camion.png");
    map.carro = LoadTexture("sprites/carro.png");
    map.grieta = LoadTexture("sprites/grieta2.png");
    // Obstáculos de mapa
    Texture2D obst[5];
    obst[0] = LoadTexture("sprites/latas.png");
    obst[1] = LoadTexture("sprites/llantas.png");
    obst[2] = LoadTexture("sprites/piedras.png");
    obst[3] = LoadTexture("sprites/PIEDRA.png");
    obst[4] = LoadTexture("sprites/moneda.png");

    map.msbloq = 4;
    map.sBloq[0] = (Rectangle){0.0f, h * 0.388f, (float)map.carro.width * 4, (float)map.carro.height * 4};        // Carro
    map.sBloq[1] = (Rectangle){w * 0.85f, h * 0.385f, (float)map.grieta.width * 3, (float)map.grieta.height * 3}; // Grieta
    map.sBloq[2] = (Rectangle){w * 0.38f, h * 0.75f, (float)map.camion.width * 7, (float)map.camion.height * 7};  // Camion inf
    map.sBloq[3] = (Rectangle){w * 0.38f, h * 0.0f, (float)map.camion.width * 7, (float)map.camion.height * 7};   // Camion sup

    map.obstc[0] = (Rectangle){w * 0.25f, h * 0.4f, (float)obst[0].width * 2, (float)obst[0].height * 2}; // latas
    map.obstc[1] = (Rectangle){w * 0.70f, h * 0.5f, (float)obst[1].width * 3, (float)obst[1].height * 3}; // llantas
    map.obstc[2] = (Rectangle){w * 0.4f, h * 0.65f, (float)obst[2].width * 3, (float)obst[2].height * 3}; // piedras
    map.obstc[3] = (Rectangle){w * 0.45f, h * 0.2f, (float)obst[3].width * 3, (float)obst[3].height * 3}; // piedra
    map.obstc[4] = (Rectangle){w * 0.6f, h * 0.55f, (float)obst[4].width * 2, (float)obst[4].height * 2}; // moneda

    // Inicialización de inventario y objetos (items) ************************************
    char mon[15];
    Texture2D inv = LoadTexture("sprites/inventario.png");
    Texture2D cofre = LoadTexture("sprites/COFRE_INVENTARIO.png");
    Texture2D cuadrito = LoadTexture("sprites/cuadrito.png");

    // Carga de items
    jugador.item[CUCH] = LoadTexture("sprites/cuchillo1.png");
    jugador.item[MAG] = LoadTexture("sprites/magnum.png");
    jugador.item[MAU] = LoadTexture("sprites/mauser_c96.png");
    jugador.item[ESCP1] = LoadTexture("sprites/escopeta_1.png");
    jugador.item[ESCP2] = LoadTexture("sprites/escopeta_tactica.png");
    jugador.item[TMP] = LoadTexture("sprites/tmp.png");
    jugador.item[RIFLE] = LoadTexture("sprites/rifle.png");
    jugador.item[BOTI] = LoadTexture("sprites/botiquin.png");
    jugador.item[CARMAG] = LoadTexture("sprites/CAR_AM.png");
    jugador.item[CARMAU] = LoadTexture("sprites/CAR_C.png");
    jugador.item[CARESC1] = LoadTexture("sprites/CAR_N.png");
    jugador.item[CARESC2] = LoadTexture("sprites/CAR_R.png");
    jugador.item[CARTMP] = LoadTexture("sprites/CAR_AZ.png");
    jugador.item[CARRIF] = LoadTexture("sprites/CAR_V.png");

    // Ajustes e inicialización de inventario
    for (int r = 0; r < 5; r++)
    {
        band.obst[r] = 1;
        jugador.niveles[r] = 0;
    }
    for (int n = 0; n < 16; n++)
    {
        jugador.mochila[n] = 0;
    }

    // Carga de historia/contexto inicial *****************************
    Texture historia[3];
    historia[0] = LoadTexture("sprites/ahis1.png");
    historia[1] = LoadTexture("sprites/ahis2.png");
    historia[2] = LoadTexture("sprites/ahis3.png");

    // Inicialización de armas *****************************************
    sTitem armas[9];

    // cuchillo 1
    armas[0].icono = LoadTexture("sprites/cuchillo_1.png");
    armas[0].sprite = LoadTexture("sprites/cuchillo_sprite.png");
    armas[0].ataque = 3;
    armas[0].capacidad = 1;
    // cuchillo 2
    armas[1].icono = LoadTexture("sprites/cuchillo_1.png");
    armas[1].sprite = LoadTexture("sprites/cuchillo_sprite.png");
    armas[1].ataque = 3;
    armas[1].capacidad = 1;
    // pistola 1
    armas[2].icono = LoadTexture("sprites/mauser_c96.png");
    armas[2].sprite = LoadTexture("sprites/c96_sprite.png");
    armas[2].ataque = 8;
    armas[2].capacidad = 15;
    // pistola 2
    armas[3].icono = LoadTexture("sprites/mauser_c96.png");
    armas[3].sprite = LoadTexture("sprites/c96_sprite.png");
    armas[3].ataque = 8;
    armas[3].capacidad = 15;

    // pistola 3
    armas[4].icono = LoadTexture("sprites/magnum.png");
    armas[4].sprite = LoadTexture("sprites/magnum_sprite.png");
    armas[4].ataque = 10;
    armas[4].capacidad = 20;
    // tmp
    armas[5].icono = LoadTexture("sprites/tmp.png");
    armas[5].sprite = LoadTexture("sprites/tmp_sprite.png");
    armas[5].ataque = 3;
    armas[5].capacidad = 50;
    // escopeta 1
    armas[6].icono = LoadTexture("sprites/escopeta_1.png");
    armas[6].sprite = LoadTexture("sprites/escopeta_sprite.png");
    armas[6].ataque = 12;
    armas[6].capacidad = 5;
    // escopeta 2
    armas[7].icono = LoadTexture("sprites/escopeta_tactica.png");
    armas[7].sprite = LoadTexture("sprites/escopeta_t_sprite.png");
    armas[7].ataque = 19;
    armas[7].capacidad = 5;
    // rifle
    armas[8].icono = LoadTexture("sprites/rifle.png");
    armas[8].sprite = LoadTexture("sprites/rifle_sprite.png");
    armas[8].ataque = 35;
    armas[8].capacidad = 15;

    // Armas de fuego (1 a 8)
    for (int k = 0; k <= 8; k++)
    {
        armas[k].carga = armas[k].capacidad; // Llena el cargador inicial
        if (k < 2)
        {
            armas[k].animacion_b_indice = 0;
        }
        else
        {
            armas[k].animacion_b_indice = 1; // shot_fx_sheet.png
        }
    }

    // Carga de pantalla de combate y recursos **********************************
    sTpcombate pant_combate;
    pant_combate.fondo = LoadTexture("sprites/f_bat.png");
    pant_combate.menu = LoadTexture("sprites/menu_combate.png");
    pant_combate.bloque = LoadTexture("sprites/block.png");

    // Inicialización de enemigos por vectores **********************************
    int depred = 0;
    sTenemy dep1[6];
    sTenemy dep2[6];
    sTenemy dep3[6];
    sTenemy dep4[7]; // El índice extra corresponde al Jefe Final.

    for (i = 0; i < 6; i++)
    {
        dep1[i].status = 1;
        dep2[i].status = 1;
        dep3[i].status = 1;
        dep4[i].status = 1;

        dep1[i].zom = LoadTexture("sprites/dep1_sheet.png");
        dep1[i].sprite = LoadTexture("sprites/dep1.png");
        dep1[i].muerto = LoadTexture("sprites/ZOMBIE_1_MUERTO.png");
        dep1[i].vida = 20;
        dep1[i].vida_max = 20;
        dep1[i].ataque = 5;
        dep1[i].timerDano = 0.0f;

        dep2[i].zom = LoadTexture("sprites/dep2_sheet.png");
        dep2[i].sprite = LoadTexture("sprites/dep2.png");
        dep2[i].muerto = LoadTexture("sprites/ZOMBIE_2_MUERTO.png");
        dep2[i].vida = 30;
        dep2[i].vida_max = 30;
        dep2[i].ataque = 7;
        dep2[i].timerDano = 0.0f;

        dep3[i].zom = LoadTexture("sprites/dep3_sheet.png");
        dep3[i].sprite = LoadTexture("sprites/dep3.png");
        dep3[i].muerto = LoadTexture("sprites/ZOMBIE_3_MUERTO.png");
        dep3[i].vida = 40;
        dep3[i].vida_max = 40;
        dep3[i].ataque = 9;
        dep3[i].timerDano = 0.0f;

        dep4[i].zom = LoadTexture("sprites/dep4_sheet.png");
        dep4[i].sprite = LoadTexture("sprites/dep4.png");
        dep4[i].muerto = LoadTexture("sprites/ZOMBIE_4_MUERTO.png");
        dep4[i].vida = 50;
        dep4[i].vida_max = 50;
        dep4[i].ataque = 10;
        dep4[i].timerDano = 0.0f;

        // Zombie nivel 1 sprites
        dep1[i].pos.x = GetScreenWidth() / 2.0f;
        dep1[i].pos.y = (GetScreenHeight() / 2.0f) - 250.0f;
        // animacion inicio //
        dep1[i].anim.total_frames = 4;
        dep1[i].timer = 0.0f;
        dep1[i].anim.frame_actual = GetRandomValue(0, 3);
        dep1[i].anim.timer = 0.0f;
        dep1[i].anim.velAnim = 0.15f;
        // recortes del spritesheet //
        float anchoFrame = (float)dep1[i].zom.width / 4;
        dep1[i].anim.frameRec = (Rectangle){
            dep1[i].anim.frame_actual * anchoFrame,
            0.0f, anchoFrame, (float)dep1[i].zom.height};

        // Zombie nivel 2 sprites
        dep2[i].pos.x = GetScreenWidth() / 2.0f;
        dep2[i].pos.y = (GetScreenHeight() / 2.0f) - 250.0f;
        // animacion inicio //
        dep2[i].anim.total_frames = 4;
        dep2[i].timer = 0.0f;
        dep2[i].anim.frame_actual = GetRandomValue(0, 3);
        dep2[i].anim.timer = 0.0f;
        dep2[i].anim.velAnim = 0.15f;
        // recortes del spritesheet //
        float anchoF2 = (float)dep2[i].zom.width / 4;
        dep2[i].anim.frameRec = (Rectangle){
            dep2[i].anim.frame_actual * anchoF2,
            0.0f, anchoF2, (float)dep2[i].zom.height};

        // Zombies nivel 3 sprites
        dep3[i].pos.x = GetScreenWidth() / 2.0f;
        dep3[i].pos.y = (GetScreenHeight() / 2.0f) - 250.0f;
        // animacion inicio //
        dep3[i].anim.total_frames = 4;
        dep3[i].timer = 0.0f;
        dep3[i].anim.frame_actual = GetRandomValue(0, 3);
        dep3[i].anim.timer = 0.0f;
        dep3[i].anim.velAnim = 0.15f;
        // recortes del spritesheet //
        float anchoF3 = (float)dep3[i].zom.width / 4;
        dep3[i].anim.frameRec = (Rectangle){
            dep3[i].anim.frame_actual * anchoF3,
            0.0f, anchoF3, (float)dep3[i].zom.height};

        // Zombie nivel 4 sprites
        dep4[i].pos.x = GetScreenWidth() / 2.0f;
        dep4[i].pos.y = (GetScreenHeight() / 2.0f) - 250.0f;
        // animacion inicio //
        dep4[i].anim.total_frames = 4;
        dep4[i].timer = 0.0f;
        dep4[i].anim.frame_actual = GetRandomValue(0, 3);
        dep4[i].anim.timer = 0.0f;
        dep4[i].anim.velAnim = 0.15f;
        // recortes del spritesheet //
        float anchoF4 = (float)dep4[i].zom.width / 4;
        dep4[i].anim.frameRec = (Rectangle){
            dep4[i].anim.frame_actual * anchoF4,
            0.0f, anchoF4, (float)dep4[i].zom.height};
    }

    // Inicializacion de Jefe Final.
    dep4[6].sprite = LoadTexture("sprites/jefe.png");
    dep4[6].muerto = LoadTexture("sprites/JEFE_MUERTO.png");
    dep4[6].status = 1;
    dep4[6].vida = 150;
    dep4[6].vida_max = 150;
    dep4[6].ataque = 12;
    dep4[6].pos.x = GetScreenWidth() / 2.0f;
    dep4[6].pos.y = GetScreenHeight() / 6.0f;
    dep4[6].timerDano = 0.0f;

    // Inicialización de posiciones de depredadores ************************************
    init_depredadores(dep1, 6, map);
    init_depredadores(dep2, 6, map);
    init_depredadores(dep3, 6, map);
    init_depredadores(dep4, 6, map);

    // Inicialización para créditos. ***************************************************
    Texture2D credits = LoadTexture("sprites/CREDITOS.png");
    int textoActual = 1;
    float reloj = 0.0f;      // Cuenta cuántos segundos lleva el texto actual en pantalla
    float duracion = 3.5f;   // Cada texto durará 1.5 segundos en total
    float tiempoFade = 0.8f; // Tardará 0.4s en aparecer y 0.4s en desaparecer
    float tiempoQueFalta;
    float transicion;

    // Loop principal con estados
    estadoCiclo opcion = MENU_PRINCIPAL;
    while (!WindowShouldClose() && opcion != SALIR)
    {
        switch (band.main)
        {
        case 0:
            opcion = MENU_PRINCIPAL;
            break;
        case 1:
            opcion = CARGA_PARTIDA;
            break;
        case 2:
            opcion = CONTINUAR;
            break;
        case 3:
            opcion = CREDITOS;
            break;
        case 4:
            opcion = FIN_JUEGO;
            break;
        case 5:
            opcion = HISTORIA_INICIAL;
            break;
        case 6:
            opcion = SALIR;
            break;
        }
        BeginDrawing();
        ClearBackground(BLACK);
        if (opcion == MENU_PRINCIPAL) // Menu principal
        {
            PauseMusicStream(snd.refugio_m);
            PauseMusicStream(snd.zom_corre);
            ResumeMusicStream(snd.menu);
            UpdateMusicStream(snd.menu);
            menu_principal(&posf, &band, green, map.flecha, back_menu);
            jugador.pos.x = w / 2.0f;
            jugador.pos.y = h / 2.0f;
            textoActual = 1;
            duracion = 3.5;
        }
        else
        {
            if (opcion == CARGA_PARTIDA)
            {
                FILE *arch1, *arch2;
                sTguard datos1, datos2;
                datos1.nivel = 0;
                datos2.nivel = 0;

                // DIBUJO CUADRO DE FONDO y PARA TEXTOS
                Rectangle sourceBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
                Rectangle destBlock1 = {w * 0.200f, h * 0.45f, 450.0f, 350.0f};
                Rectangle destBlock2 = {w * 0.550f, h * 0.45f, 450.0f, 350.0f};

                DrawTexturePro(credits, (Rectangle){0, 0, (float)credits.width, (float)credits.height},
                               (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, WHITE);
                DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock1, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock2, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

                // Chequeo de archivos
                DrawText("Seleccione la partida a cargar:", (int)w * 0.15, (int)h * 0.15, 70, WHITE);

                arch1 = fopen("partida1.dll", "rb");
                if (arch1)
                {
                    fread(&datos1, sizeof(sTguard), 1, arch1);
                    DrawText(TextFormat("Nivel: %d\nVida: %d\nMonedas: %d\nProgreso: %d%%", datos1.nivel, datos1.vida, datos1.dinero, datos1.progreso), (int)w * 0.219, (int)h * 0.52, 50, WHITE);
                    fclose(arch1);
                }
                else
                {
                    DrawText(" Nueva\nPartida", (int)w * 0.219, (int)h * 0.52, 100, WHITE);
                }

                arch2 = fopen("partida2.dll", "rb");
                if (arch2)
                {
                    fread(&datos2, sizeof(sTguard), 1, arch2);
                    DrawText(TextFormat("Nivel: %d\nVida: %d\nMonedas: %d\nProgreso: %d%%", datos2.nivel, datos2.vida, datos2.dinero, datos2.progreso), (int)w * 0.570, (int)h * 0.52, 50, WHITE);
                    fclose(arch2);
                }
                else
                {
                    DrawText(" Nueva\nPartida", (int)w * 0.570, (int)h * 0.52, 100, WHITE);
                }
                DrawText("Presione (<-) o (->)", (int)w * 0.15, (int)h * 0.80, 70, WHITE);

                if (IsKeyPressed(KEY_LEFT))
                {
                    if (datos1.nivel != 0)
                    {
                        pasarDatos(&band, &jugador, &ajustes, &map, datos1);
                        SetMasterVolume(ajustes.volumen);
                    }
                    else
                    {
                        band.main = 5;
                    }
                }
                else
                {
                    if (IsKeyPressed(KEY_RIGHT))
                    {
                        if (datos2.nivel != 0)
                        {
                            pasarDatos(&band, &jugador, &ajustes, &map, datos2);
                            SetMasterVolume(ajustes.volumen);
                        }
                        else
                        {
                            band.main = 5;
                        }
                    }
                }
            }
            else
            {
                if (opcion == HISTORIA_INICIAL)
                {
                    reloj += GetFrameTime();
                    transicion = 1.0f;

                    // Si el reloj ya llegó a 1.5 segundos
                    if (reloj >= duracion)
                    {
                        reloj = 0.0f;  // Reiniciamos el reloj a cero
                        textoActual++; // Pasamos al siguiente texto (de 1 a 2, o de 2 a 3, ...)
                    }

                    if (reloj < tiempoFade)
                    {
                        // FASE DE ENTRADA (0.0s a 0.4s): va subiendo de 0.0 a 1.0
                        transicion = reloj / tiempoFade;
                    }
                    else
                    {
                        if (reloj > (duracion - tiempoFade))
                        {
                            // FASE DE SALIDA (1.1s a 1.5s): va bajando de 1.0 a 0.0
                            tiempoQueFalta = duracion - reloj;
                            transicion = tiempoQueFalta / tiempoFade;
                        }
                    }
                    inicio(&band, textoActual, transicion, historia);
                }
                else
                {
                    if (opcion == CREDITOS) // Creditos
                    {
                        if (IsKeyPressed(KEY_TAB))
                        {
                            opcion = MENU_PRINCIPAL;
                        }

                        PauseMusicStream(snd.zom_corre);
                        PlayMusicStream(snd.refugio_m);
                        PauseMusicStream(snd.menu);
                        reloj += GetFrameTime();
                        transicion = 1.0f;

                        // Si el reloj ya llegó a 1.5 segundos
                        if (reloj >= duracion)
                        {
                            reloj = 0.0f;  // Reiniciamos el reloj a cero
                            textoActual++; // Pasamos al siguiente texto (de 1 a 2, o de 2 a 3, ...)
                        }

                        if (reloj < tiempoFade)
                        {
                            // FASE DE ENTRADA (0.0s a 0.4s): va subiendo de 0.0 a 1.0
                            transicion = reloj / tiempoFade;
                        }
                        else
                        {
                            if (reloj > (duracion - tiempoFade))
                            {
                                // FASE DE SALIDA (1.1s a 1.5s): va bajando de 1.0 a 0.0
                                tiempoQueFalta = duracion - reloj;
                                transicion = tiempoQueFalta / tiempoFade;
                            }
                        }
                        DrawTexturePro(credits, (Rectangle){0, 0, (float)credits.width, (float)credits.height},
                                       (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, WHITE);
                        creditos(textoActual, &duracion, transicion);
                    }
                    else
                    {
                        if (opcion == FIN_JUEGO)
                        {
                            // --- ESTADO: GAME OVER ---
                            PauseMusicStream(snd.zom_corre);
                            PauseMusicStream(snd.refugio_m);

                            // PRIMERO SE DIBUJA EL FONDO
                            DrawTexturePro(map.fondo, (Rectangle){0, 0, (float)map.fondo.width, (float)map.fondo.height},
                                           (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, WHITE);

                            // CAPA ROJA SEMITRANSPARENTE
                            DrawRectangle(0, 0, (int)w, (int)h, Fade(RED, 0.6f));
                            DrawText("GAME OVER", (int)(w * 0.28f), (int)(h * 0.38f), 150, BLACK);
                            DrawText("PRESIONE ENTER PARA CONTINUAR", (int)(w * 0.115f), (int)(h * 0.75f), 80, BLACK);

                            if (IsKeyPressed(KEY_ENTER))
                            {
                                dep4[6].vida = 150;
                                opcion = MENU_PRINCIPAL;
                                band.nivel = 1; // SE REINICIA EL JUEGO
                            }
                        }
                        else
                        {

                            if (band.refugio)
                            {
                                PauseMusicStream(snd.menu);
                                PauseMusicStream(snd.zom_corre);
                                ResumeMusicStream(snd.refugio_m);
                                UpdateMusicStream(snd.refugio_m);
                                refugio(&band, &jugador, &map, green, fondoRefugio);
                            }
                            else
                            {
                                PauseMusicStream(snd.menu);
                                PauseMusicStream(snd.refugio_m);
                                ResumeMusicStream(snd.zom_corre);
                                UpdateMusicStream(snd.zom_corre);
                                switch (band.nivel)
                                {
                                case 1:

                                    if (band.batalla)
                                    {
                                        batalla(&posf, &band, green, map.flecha, &jugador, armas, dep1, &depred, pant_combate, &estado, animaciones);
                                    }
                                    else
                                    {
                                        nivel1(&band, &jugador, green, &map, dep1, &depred);
                                    }
                                    break;
                                case 2:
                                    if (band.batalla)
                                    {
                                        batalla(&posf, &band, green, map.flecha, &jugador, armas, dep2, &depred, pant_combate, &estado, animaciones);
                                    }
                                    else
                                    {
                                        nivel2(&band, &jugador, green, map, dep2, &depred);
                                    }
                                    break;
                                case 3:
                                    if (band.batalla)
                                    {
                                        batalla(&posf, &band, green, map.flecha, &jugador, armas, dep3, &depred, pant_combate, &estado, animaciones);
                                    }
                                    else
                                    {
                                        nivel3(&band, &jugador, green, map, dep3, &depred);
                                    }
                                    break;
                                case 4:
                                    if (band.batalla)
                                    {
                                        batalla(&posf, &band, green, map.flecha, &jugador, armas, dep4, &depred, pant_combate, &estado, animaciones);
                                    }
                                    else
                                    {
                                        nivel4(&band, &jugador, green, map, dep4, &depred);
                                    }
                                    break;
                                case 5:
                                    if (band.batalla)
                                    {
                                        batalla(&posf, &band, green, map.flecha, &jugador, armas, dep4, &depred, pant_combate, &estado, animaciones);
                                    }
                                    else
                                    {
                                        nivel5(&band, &jugador, green, map, dep4, &depred);
                                    }
                                    break;
                                }
                                if (band.batalla == 0)
                                {
                                    Rectangle lata = {0.0f, 0.0f, (float)obst[0].width, (float)obst[0].height};   // Latas
                                    Rectangle llanta = {0.0f, 0.0f, (float)obst[1].width, (float)obst[1].height}; // Llanta
                                    Rectangle Pies = {0.0f, 0.0f, (float)obst[2].width, (float)obst[2].height};   // Piedras
                                    Rectangle Pie = {0.0f, 0.0f, (float)obst[3].width, (float)obst[3].height};    // Piedra
                                    Rectangle Mon = {0.0f, 0.0f, (float)obst[4].width, (float)obst[4].height};    // Moneda

                                    DrawTexturePro(obst[0], lata, map.obstc[0], Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                                    DrawTexturePro(obst[1], llanta, map.obstc[1], Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                                    DrawTexturePro(obst[2], Pies, map.obstc[2], Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                                    DrawTexturePro(obst[3], Pie, map.obstc[3], Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                                    DrawTexturePro(obst[4], Mon, map.obstc[4], Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                                }
                            }
                            if (IsKeyPressed(KEY_A))
                            {
                                if (jugador.arma_actv != 1)
                                {
                                    if (jugador.arma_actv == 0)
                                    {
                                        jugador.arma_actv += 2;
                                    }
                                    else
                                    {
                                        if (jugador.arma_actv == 2)
                                        {
                                            jugador.arma_actv += 2;
                                        }
                                        else
                                        {
                                            jugador.arma_actv += 1;
                                        }
                                    }
                                }
                                if (jugador.arma_actv > 8)
                                {
                                    jugador.arma_actv = 0;
                                }
                            }
                            DrawText(TextFormat("NIVEL %d", band.nivel), w * 0.89, 10, 50, WHITE);
                            // DIBUJO DE BARRA DE VIDA CON RELLENO
                            Rectangle source = {0.0f, 0.0f, (float)jugador.barra.width, (float)jugador.barra.height};
                            Rectangle destin = {20.0f, 20.0f, (float)jugador.barra.width * 3.0f, (float)jugador.barra.height * 3.0f};
                            Rectangle ini = {0.0f, 0.0f, (float)jugador.relleno.width, (float)jugador.relleno.height};
                            Rectangle fin = {116.5f, 20.0f, ((float)jugador.relleno.width * ((jugador.vida * 3.0f) / jugador.vida_max)), (float)jugador.relleno.height * 3.0f};
                            // DIBUJO BOLSA X CANTIDAD DE DINERO
                            Rectangle emp = {0.0f, 0.0f, (float)jugador.bolsa_m.width, (float)jugador.bolsa_m.height};
                            Rectangle term = {25.0f, 110.0f, (float)jugador.bolsa_m.width * 2.0f, (float)jugador.bolsa_m.height * 2.0f};
                            // DIBUJO CUADRO DE FONDO PARA ARMA
                            Rectangle sourceBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
                            Rectangle destBlock = {w * 0.89f, 90.0f, (float)armas[jugador.arma_actv].icono.width * 5.0f, (float)armas[jugador.arma_actv].icono.height * 2.5f};
                            // DIBUJO ARMA ACTIVA
                            Rectangle sourceArma = {0.0f, 0.0f, (float)armas[jugador.arma_actv].icono.width, (float)armas[jugador.arma_actv].icono.height};
                            Rectangle destinArma = {w * 0.9f, 60.0f, (float)armas[jugador.arma_actv].icono.width * 4.0f, (float)armas[jugador.arma_actv].icono.height * 4.0f};

                            DrawTexturePro(jugador.barra, source, destin, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                            DrawTexturePro(jugador.relleno, ini, fin, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                            DrawTexturePro(jugador.bolsa_m, emp, term, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                            DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                            if (jugador.arma_actv != 1)
                            {
                                DrawTexturePro(armas[jugador.arma_actv].icono, sourceArma, destinArma, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                            }
                            sprintf(mon, "X %d", jugador.dinero);
                            DrawText(mon, 110, 120, 45, WHITE);
                            DrawText("Tecla A para cambiar de arma.", w * 0.70, h * 0.95, 35, WHITE);
                        }

                        if (band.inv == 1) // Acceder al inventario personal (Capacidad local)
                        {
                            // Rectangle sBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
                            // Rectangle dBlock = {w * 0.75f, h * 75.0f, (float)inv.width * 4, (float)inv.height * 4};
                            // DrawTexturePro(pant_combate.bloque, sBlock, dBlock, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                            inventario(&jugador, &band, inv, cuadrito, &estado);
                        }
                        else
                        {
                            if (band.inv == 2) // Acceder al inventario fijo (Capacidad global)
                            {
                                // Rectangle sBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
                                // Rectangle dBlock = {w * 0.75f, h * 0.75f, (w * 0.10f), (w * 0.10f)};
                                // DrawTexturePro(pant_combate.bloque, sBlock, dBlock, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                                inventario(&jugador, &band, cofre, cuadrito, &estado);
                            }
                        }
                        // Bandera de inventario y pausa anidadas.
                        if (band.inv != 0)
                        {
                            if (IsKeyPressed(KEY_TAB)) // Se cierra el inventario y desactiva modo pausa.
                            {
                                if (band.inv == 2)
                                {
                                    jugador.pos.x -= 25.0f;
                                }
                                band.inv = 0;
                                band.pausa = 0;
                                band.menu = 1;
                            }
                        }
                        else
                        {
                            if (band.pausa) // Pausa activa
                            {
                                if (band.pausa == 1) // Abre menu de pausa
                                {
                                    menu_interno(&band, map.menu_int, map.flecha);
                                }
                                else // Abre menu de ajustes
                                {
                                    menu_ajustes(&ajustes, &band.pausa);
                                }
                            }
                            else
                            {
                                if (IsKeyPressed(KEY_TAB)) // Solo abre menu_interno
                                {
                                    band.pausa = 1;
                                }
                            }
                        }
                        if (ajustes.brill < 1.0f)
                        {
                            DrawRectangle(0, 0, (int)w, (int)h, Fade(BLACK, 1.0f - ajustes.brill));
                        }
                    }
                }
            }
        }
        EndDrawing();
    }

    sTguard datos;
    guardarDatos(band, jugador, ajustes, map, &datos);
    band.main = 0;

    while (!WindowShouldClose() && band.main != 5)
    {
        BeginDrawing();
        ClearBackground(BLACK);

        // DIBUJO CUADRO DE FONDO PARA TEXTOS
        Rectangle sourceBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
        Rectangle destBlock1 = {w * 0.200f, h * 0.45f, 450.0f, 350.0f};
        Rectangle destBlock2 = {w * 0.550f, h * 0.45f, 450.0f, 350.0f};

        DrawTexturePro(credits, (Rectangle){0, 0, (float)credits.width, (float)credits.height},
                       (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, WHITE);
        DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock1, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock2, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

        if (band.main == 2)
        {
            FILE *arch1, *arch2;
            sTguard datos1, datos2;

            DrawText("Seleccione dónde guardar la partida:", (int)w * 0.15, (int)h * 0.15, 70, WHITE);

            // Chequeo de archivos
            arch1 = fopen("partida1.dll", "rb");
            if (arch1)
            {
                fread(&datos1, sizeof(sTguard), 1, arch1);
                DrawText(TextFormat("Nivel: %d\nVida: %d\nMonedas: %d\nProgreso: %d%%", datos1.nivel, datos1.vida, datos1.dinero, datos1.progreso), (int)w * 0.219, (int)h * 0.52, 50, WHITE);
                fclose(arch1);
            }
            else
            {
                DrawText(" Nueva\nPartida", (int)w * 0.219, (int)h * 0.52, 100, WHITE);
            }

            arch2 = fopen("partida2.dll", "rb");
            if (arch2)
            {
                fread(&datos2, sizeof(sTguard), 1, arch2);
                DrawText(TextFormat("Nivel: %d\nVida: %d\nMonedas: %d\nProgreso: %d%%", datos2.nivel, datos2.vida, datos2.dinero, datos2.progreso), (int)w * 0.570, (int)h * 0.52, 50, WHITE);
                fclose(arch2);
            }
            else
            {
                DrawText(" Nueva\nPartida", (int)w * 0.570, (int)h * 0.52, 100, WHITE);
            }

            if (IsKeyPressed(KEY_LEFT))
            {
                arch1 = fopen("partida1.dll", "wb");
                if (arch1)
                {
                    fwrite(&datos, sizeof(sTguard), 1, arch1);
                    fclose(arch1);
                }
                band.main = 5;
            }
            else
            {
                if (IsKeyPressed(KEY_RIGHT))
                {
                    arch2 = fopen("partida2.dll", "wb");
                    if (arch2)
                    {
                        fwrite(&datos, sizeof(sTguard), 1, arch2);
                        fclose(arch2);
                    }
                    band.main = 5;
                }
            }
        }
        else
        {
            DrawText("¿Desea guardar la partida?", (int)w * 0.125, (int)h * 0.15, 100, WHITE);
            DrawText("Sí", (int)w * 0.28, (int)h * 0.55, 150, WHITE);
            DrawText("No", (int)w * 0.625, (int)h * 0.55, 150, WHITE);
            if (IsKeyPressed(KEY_LEFT))
            {
                band.main = 2;
            }
            else
            {
                if (IsKeyPressed(KEY_RIGHT))
                {
                    band.main = 5;
                }
            }
        }
        DrawText("Presione (<-) o (->) para elegir", (int)w * 0.2, (int)h * 0.80, 70, WHITE);

        EndDrawing();
    }

    // Descarga de texturas
    UnloadTexture(jugador.player);
    UnloadTexture(jugador.bolsa_m);
    UnloadTexture(jugador.relleno);
    UnloadTexture(jugador.barra);
    UnloadSound(jugador.municion);
    UnloadSound(jugador.refug);
    UnloadSound(jugador.dep_hit);

    for (int i = 1; i < 15; i++)
    {
        UnloadTexture(jugador.item[i]);
    }

    UnloadTexture(map.flecha);
    UnloadTexture(map.menu_int);
    UnloadTexture(map.camion);
    UnloadTexture(map.carro);
    UnloadTexture(map.grieta);
    UnloadTexture(inv);
    UnloadTexture(cofre);
    UnloadTexture(cuadrito);
    UnloadTexture(ajustes.ajustes);
    UnloadTexture(ajustes.brillo);
    UnloadTexture(ajustes.vol);
    UnloadTexture(back_menu);
    UnloadTexture(map.fondo);
    UnloadTexture(credits);
    UnloadMusicStream(snd.menu);
    UnloadMusicStream(snd.refugio_m);
    UnloadMusicStream(snd.zom_corre);

    UnloadTexture(dep4[6].zom);
    UnloadTexture(dep4[6].sprite);
    UnloadTexture(dep4[6].muerto);

    for (i = 0; i < 3; i++)
    {
        UnloadTexture(animaciones[i].sheet);
        UnloadTexture(obst[i]);
        UnloadTexture(historia[i]);
    }
    UnloadTexture(obst[3]);
    UnloadTexture(obst[4]);

    for (i = 0; i < 6; i++)
    {
        UnloadTexture(dep1[i].zom);
        UnloadTexture(dep1[i].sprite);
        UnloadTexture(dep1[i].muerto);
        UnloadTexture(dep2[i].zom);
        UnloadTexture(dep2[i].sprite);
        UnloadTexture(dep2[i].muerto);
        UnloadTexture(dep3[i].zom);
        UnloadTexture(dep3[i].sprite);
        UnloadTexture(dep3[i].muerto);
        UnloadTexture(dep4[i].zom);
        UnloadTexture(dep4[i].sprite);
        UnloadTexture(dep4[i].muerto);
    }

    for (i = 0; i < 9; i++)
    {
        UnloadTexture(armas[i].icono);
        UnloadTexture(armas[i].sprite);
    }
    UnloadTexture(fondoRefugio);
    UnloadTexture(pant_combate.fondo);
    UnloadTexture(pant_combate.menu);
    UnloadTexture(pant_combate.bloque);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
//*********************************************************************
void inicio(sTband *band, int textoActual, float transicion, Texture2D historia[])
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    switch (textoActual)
    {
    case 1:
        DrawTexturePro(historia[0], (Rectangle){0, 0, (float)historia[0].width, (float)historia[0].height},
                       (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, Fade(WHITE, transicion));
        break;
    case 2:
        DrawTexturePro(historia[1], (Rectangle){0, 0, (float)historia[1].width, (float)historia[1].height},
                       (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, Fade(WHITE, transicion));
        break;
    case 3:
        DrawTexturePro(historia[2], (Rectangle){0, 0, (float)historia[2].width, (float)historia[2].height},
                       (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, Fade(WHITE, transicion));
        break;
    case 4:
        DrawText("Dead Pixel", (int)w * 0.20, (int)h * 0.40, 145, Fade(WHITE, transicion));
        break;
    default:
        band->nivel = 1;
        band->main = 2;
        break;
    }
}
//*********************************************************************
void pasarDatos(sTband *band, sTplayer *jugador, sTajuste *ajustes, sTmapa *map, sTguard datos)
{
    jugador->vida_max = datos.vida_max;
    jugador->vida = datos.vida;
    jugador->nivel = datos.nivelP;
    jugador->exp = datos.exp;
    jugador->arma_actv = datos.arma_actv;
    jugador->dinero = datos.dinero;
    jugador->progreso = datos.progreso;
    for (int i = 0; i < 5; i++)
    {
        jugador->niveles[i] = datos.niveles[i];
        band->obst[i] = datos.obst[i];
    }
    for (int i = 0; i < 16; i++)
    {
        jugador->mochila[i] = datos.mochila[i];
    }
    for (int i = 0; i < 24; i++)
    {
        jugador->cofre[i] = datos.cofre[i];
    }
    ajustes->volumen = datos.volumen;
    ajustes->brill = datos.brill;
    band->main = datos.main;
    band->nivel = datos.nivel;
    band->refugio = datos.refugio;
    band->batalla = datos.batalla;
    band->menu = datos.menu;
    band->inv = datos.inv;
    map->msbloq = datos.msbloq;
}
//*********************************************************************
void guardarDatos(sTband band, sTplayer jugador, sTajuste ajustes, sTmapa map, sTguard *datos)
{
    datos->vida_max = jugador.vida_max;
    datos->vida = jugador.vida;
    datos->nivelP = jugador.nivel;
    datos->exp = jugador.exp;
    datos->arma_actv = jugador.arma_actv;
    datos->dinero = jugador.dinero;
    datos->progreso = jugador.progreso;

    for (int i = 0; i < 5; i++)
    {
        datos->niveles[i] = jugador.niveles[i];
        datos->obst[i] = band.obst[i];
    }
    for (int i = 0; i < 16; i++)
    {
        datos->mochila[i] = jugador.mochila[i];
    }
    for (int i = 0; i < 24; i++)
    {
        datos->cofre[i] = jugador.cofre[i];
    }

    datos->volumen = ajustes.volumen;
    datos->brill = ajustes.brill;

    datos->main = 2;
    datos->pausa = 0;
    datos->nivel = band.nivel;
    datos->refugio = band.refugio;
    datos->batalla = band.batalla;
    datos->menu = band.menu;
    datos->inv = 0;
    datos->msbloq = map.msbloq;
}
//*********************************************************************
void menu_principal(Vector2 *posf, sTband *band, Color green, Texture2D flecha, Texture2D background)
{
    float anchoFlecha = (float)GetScreenWidth() * 0.03f;
    float altoFlecha = (float)GetScreenHeight() * 0.06f;

    // Movimiento de seleccionador
    mov_flechita(posf, band);

    // Inicia el dibujado
    Rectangle sourceRec = {0.0f, 0.0f, (float)flecha.width, (float)flecha.height};

    Rectangle destRec = {posf->x, posf->y, anchoFlecha, altoFlecha};

    // 1. Origen: Tomamos la imagen de fondo completa
    Rectangle sourceBackground = {0.0f, 0.0f, (float)background.width, (float)background.height};

    // 2. Destino: Forzamos que se dibuje desde la esquina (0,0) con un tamaño de 800x800
    Rectangle destBackground = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};

    // 3. Origen de rotación (esquina superior izquierda)
    Vector2 bgOrigin = {0.0f, 0.0f};

    // 4. Dibujar el fondo estirado/ajustado a 800x800
    DrawTexturePro(background, sourceBackground, destBackground, bgOrigin, 0.0f, WHITE);

    // Dibujar el sprite usando DrawTextureRec en lugar de DrawCircle
    Vector2 origin = {0.0f, 0.0f};
    DrawTexturePro(flecha, sourceRec, destRec, origin, 0.0f, WHITE);
}
//*********************************************************************
void creditos(int textoActual, float *duracion, float transicion)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    DrawText("Créditos", (int)w * 0.35, (int)h * 0.15, 150, WHITE);
    switch (textoActual)
    {
    case 1:
        DrawText("Dead Pixel", (int)w * 0.35, (int)h * 0.45, 125, Fade(WHITE, transicion));
        *duracion = 2.5f;
        break;
    case 2:
        DrawText("Dirección e Ilustración", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nValdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 3:
        DrawText("Arte Conceptual y Escenarios", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 4:
        DrawText("Diseño de Personajes y Sprites", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nHiguera Santiago Paola Berenice", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 5:
        DrawText("Fondos e Interfaz", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nHiguera Santiago Paola Berenice", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 6:
        DrawText("Escritura, Guiones y Diálogos", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nValdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 7:
        DrawText("Diseño, Programación y Mecánicas", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nValdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 8:
        DrawText("Diseño de Niveles y Sistemas", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Valdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 9:
        DrawText("Animación y Efectos Visuales", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 10:
        DrawText("Música y Efectos de Sonido", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Gómez Gutiérrez Diana Laura\nValdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 11:
        DrawText("Control de Calidad y Pruebas", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Valdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 12:
        DrawText("Documentación y Soporte", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Gómez Gutiérrez Diana Laura\nHiguera Santiago Paola Berenice", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 13:
        DrawText("Agradecimientos especiales a soporte emocional", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Lic. Michiberto\nBibi\nPaty\nManzana Avi\nNasus", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 14:
        DrawText("Agradecimientos especiales a testers", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Fimbres Michelle\nFragoso Allan\nValdez Set\nVelasco Susana", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 15:
        DrawText("Agradecimientos especiales por soporte técnico", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nHiguera Santiago Paola Berenice\nValdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    case 16:
        DrawText("Desarrolladores principales", (int)w * 0.20, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText("Cervantes Ávila Héctor\nHiguera Santiago Paola Berenice\nValdez Salgado Derek Samuel", (int)w * 0.23, (int)h * 0.48, 75, Fade(WHITE, transicion));
        *duracion = 4.5f;
        break;
    case 17:
        DrawText("Muchas gracias por jugar nuestro juego", (int)w * 0.23, (int)h * 0.40, 45, Fade(WHITE, transicion));
        DrawText(":)", (int)w * 0.48, (int)h * 0.48, 75, Fade(WHITE, transicion));
        break;
    default:
        DrawText("Presione TAB para salir.", (int)w * 0.23, (int)h * 0.40, 45, Fade(WHITE, transicion));
        break;
    }
}
//*********************************************************************
void menu_ajustes(sTajuste *ajustes, int *pausa)
{
    static int frames = 0;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    bool encendida = (frames / 20) % 2 == 0;
    Color tinteParpadeo = !encendida ? Fade(WHITE, 0.3f) : WHITE;
    frames++;
    Color colorVol = (ajustes->opc == 1) ? tinteParpadeo : WHITE;
    Color colorBrillo = (ajustes->opc == 2) ? tinteParpadeo : WHITE;

    if (IsKeyPressed(KEY_TAB))
    {
        *pausa = 1;
    }

    if (IsKeyPressed(KEY_UP))
    {
        ajustes->opc = 1;
    }
    else
    {
        if (IsKeyPressed(KEY_DOWN))
        {
            ajustes->opc = 2;
        }
    }

    if (ajustes->opc == 1)
    {
        if (IsKeyDown(KEY_RIGHT))
        {
            if (ajustes->volumen < 1.0f)
            {
                ajustes->volumen += 0.01f;
            }
        }
        else
        {
            if (IsKeyDown(KEY_LEFT))
            {
                if (ajustes->volumen > 0.0f)
                {
                    ajustes->volumen -= 0.01f;
                }
            }
        }
    }
    else
    {
        if (IsKeyDown(KEY_RIGHT))
        {
            if (ajustes->brill < 1.0f)
            {
                ajustes->brill += 0.01f;
            }
        }
        else
        {
            if (IsKeyDown(KEY_LEFT))
            {
                if (ajustes->brill > 0.21f)
                {
                    ajustes->brill -= 0.01f;
                }
            }
        }
    }

    SetMasterVolume(ajustes->volumen);
    float rielW = w * 0.145f;

    // --- BOLITA DE VOLUMEN ---
    float posVolX = (w * 0.35f) - ((1.0f - ajustes->volumen) * rielW);

    // --- BOLITA DE BRILLO ---
    float pctBrillo = (ajustes->brill - 0.20f) / 0.80f;
    float posBriX = (w * 0.35f) - ((1.0f - pctBrillo) * rielW);

    // Flecha vol sprites
    Rectangle sourceVol = {0.0f, 0.0f, (float)ajustes->vol.width, (float)ajustes->vol.height};
    Rectangle destVol = {posVolX, h * 0.10f, w * 0.35f, h * 0.8f};

    // Flecha brillo sprites
    Rectangle sourceBrillo = {0.0f, 0.0f, (float)ajustes->brillo.width, (float)ajustes->brillo.height};
    Rectangle destBrillo = {posBriX, h * 0.10f, w * 0.35f, h * 0.8f};

    // Menu sprites
    Rectangle sourceBackground = {0.0f, 0.0f, (float)ajustes->ajustes.width, (float)ajustes->ajustes.height};
    Rectangle destBackground = {w * 0.35f, h * 0.10f, w * 0.35f, h * 0.8f};

    Vector2 origin = {0.0f, 0.0f};
    // 4. Dibujar el fondo estirado/ajustado a 800x800
    DrawTexturePro(ajustes->ajustes, sourceBackground, destBackground, origin, 0.0f, WHITE);
    DrawTexturePro(ajustes->vol, sourceVol, destVol, origin, 0.0f, colorVol);
    DrawTexturePro(ajustes->brillo, sourceBrillo, destBrillo, origin, 0.0f, colorBrillo);
    DrawText(TextFormat("%d%%", (int)(ajustes->volumen * 100)), (int)(w * 0.65), (int)(h * 0.474f), 35, WHITE);
    DrawText(TextFormat("%d%%", (int)(ajustes->brill * 100)), (int)(w * 0.648), (int)(h * 0.621f), 35, WHITE);
}
//*********************************************************************
void menu_interno(sTband *band, Texture2D menu, Texture2D flecha)
{
    float anch = (float)GetScreenWidth();
    float alt = (float)GetScreenHeight();
    static Vector2 pos;

    if (IsKeyPressed(KEY_UP))
    {
        (band->menu)--;
        if (band->menu < 1)
        {
            (band->menu) = 4;
        }
    }
    else
    {
        if (IsKeyPressed(KEY_DOWN))
        {
            (band->menu)++;
            if (band->menu > 4)
            {
                (band->menu) = 1;
            }
        }
    }

    if (band->menu == 1)
    {
        pos.x = anch * 0.375f;
        pos.y = alt * 0.355f;
    }
    else
    {
        if (band->menu == 2)
        {
            pos.x = anch * 0.375f;
            pos.y = alt * 0.46f;
        }
        else
        {
            if (band->menu == 3)
            {
                pos.x = anch * 0.375f;
                pos.y = alt * 0.56f;
            }
            else
            {
                pos.x = anch * 0.375f;
                pos.y = alt * 0.67f;
            }
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (band->menu == 1)
        {
            // CONTINUAR
            band->pausa = 0;
        }
        else
        {
            if (band->menu == 2)
            {
                // INVENTARIO
                band->inv = 1;
                band->pausa = 0;
            }
            else
            {
                if (band->menu == 3)
                {
                    // AJUSTES
                    band->pausa = 2;
                }
                else
                {
                    // MENU PRINCIPAL
                    band->main = 0;
                    band->pausa = 0;
                }
            }
        }
    }
    if (IsKeyPressed(KEY_TAB))
    {
        band->pausa = 0;
    }

    // Flecha sprites
    Rectangle sourceRec = {0.0f, 0.0f, (float)flecha.width, (float)flecha.height};
    Rectangle destRec = {pos.x, pos.y, anch * 0.03f, alt * 0.06f};

    // Menu sprites
    Rectangle sourceBackground = {0.0f, 0.0f, (float)menu.width, (float)menu.height};
    Rectangle destBackground = {anch * 0.35f, alt * 0.10f, anch * 0.35f, alt * 0.8f};

    Vector2 origin = {0.0f, 0.0f};
    // 4. Dibujar el fondo estirado/ajustado a 800x800
    if (band->inv == 0)
    {
        DrawTexturePro(menu, sourceBackground, destBackground, origin, 0.0f, WHITE);
        DrawTexturePro(flecha, sourceRec, destRec, origin, 0.0f, WHITE);
    }
}
//*********************************************************************
void refugio(sTband *band, sTplayer *jugador, sTmapa *map, Color green, Texture2D fondoRefugio)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float anchoJ = 50.0f;
    float altoJ = 80.0f;

    map->msbloq = 2;

    if (!band->pausa)
    {
        if (!band->inv)
        {
            mov_jugador_colision(&(jugador->pos), map->paredes, map->mParedes, map->sBloq, 0);
        }
    }

    // 2. Zona de salida en la parte inferior para regresar a la calle (Nivel 1)
    Rectangle entradaRefugio = {w * 0.36f, h * 0.97f, w * 0.27f, h * 0.03f};
    Rectangle salidaRefugio = {w * 0.36f, 0.0f, w * 0.27f, h * 0.03f};
    Rectangle tienda = {w * 0.285f, h * 0.385f, w * 0.08f, h * 0.2f};
    Rectangle inventario = {w * 0.628f, h * 0.385f, w * 0.12f, h * 0.2f};
    Rectangle destRec = {jugador->pos.x, jugador->pos.y, anchoJ, altoJ};

    if (CheckCollisionRecs(destRec, entradaRefugio))
    {
        band->nivel -= 1;
        band->refugio = 0;
        jugador->pos.y = h * 0.06f;
    }
    else
    {
        if (CheckCollisionRecs(destRec, salidaRefugio))
        {
            band->refugio = 0;
            jugador->pos.y = h * 0.85f;
        }
        else
        {
            if (CheckCollisionRecs(destRec, tienda))
            {
                // band->main = 5;
            }
            else
            {
                if (CheckCollisionRecs(destRec, inventario))
                {
                    band->inv = 2;
                }
            }
        }
    }

    // 3. Dibujado del refugio
    Rectangle sourceBg = {0.0f, 0.0f, (float)fondoRefugio.width, (float)fondoRefugio.height};
    Rectangle destBg = {0.0f, 0.0f, w, h};
    DrawTexturePro(fondoRefugio, sourceBg, destBg, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

    // Dibujar al jugador
    Rectangle sourceRec = {0.0f, 0.0f, (float)jugador->player.width, (float)jugador->player.height};
    DrawTexturePro(jugador->player, sourceRec, destRec, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

    DrawText("ZONA SEGURA - REFUGIO", 30, h * 0.95, 30, GREEN);
}
//*********************************************************************
void inventario(sTplayer *jugador, sTband *band, Texture2D inv, Texture2D cuadrito, EstadoBatalla *estado)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    Vector2 pos = {0.0f, 0.0f};
    int esp = 0;

    Rectangle sourceBackground = {0.0f, 0.0f, (float)inv.width, (float)inv.height};
    Rectangle destBackground = {w * 0.22f, 0.0f, (float)inv.width * 5, (float)inv.height * 5};
    Rectangle sourceC;
    Rectangle destC;

    if (band->inv == 1)
    {
        sourceBackground = {0.0f, 0.0f, (float)inv.width, (float)inv.height};
        destBackground = {w * 0.28f, 0.0f, (float)inv.width * 5, (float)inv.height * 5};
        mov_cuadrito_moch(band);
        sourceC = {0.0f, 0.0f, (float)cuadrito.width, (float)cuadrito.height};
        destC = {w * 0.360f + ((band->menu % 4) * 155.5f), h * 0.170f + ((band->menu / 4) * 155.5f), 138.50f, 138.50f};

        if (IsKeyPressed(KEY_ENTER))
        {
            if (jugador->mochila[band->menu] != 0)
            {
                if (jugador->mochila[band->menu] == 8)
                {
                    if (jugador->vida < (jugador->vida_max - 25))
                    {
                        jugador->vida += 25;
                    }
                    else
                    {
                        if (jugador->vida < jugador->vida_max)
                        {
                            jugador->vida = jugador->vida_max;
                        }
                    }
                    jugador->mochila[band->menu] = 0;
                }
                if (band->batalla != 0)
                {
                    band->inv = 0;
                    *estado = BATALLA_ANIM_ENEMIGO;
                }
            }
        }
    }
    else
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            if (jugador->cofre[band->menu] != 0)
            {
                if (jugador->cofre[band->menu] == 8)
                {
                    if (jugador->vida < (jugador->vida_max - 15))
                    {
                        jugador->vida += 15;
                    }
                    else
                    {
                        if (jugador->vida < jugador->vida_max)
                        {
                            jugador->vida = jugador->vida_max;
                        }
                    }
                    jugador->cofre[band->menu] = 0;
                }
            }
        }
        mov_cuadrito_cof(band); // Mov otros cuadritos de inv fijoooo falta editar
        sourceC = {0.0f, 0.0f, (float)cuadrito.width, (float)cuadrito.height};
        destC = {w * 0.270f + ((band->menu % 6) * 155.5f), h * 0.170f + ((band->menu / 6) * 155.5f), 138.50f, 138.50f};
    }

    Vector2 origen = {0.0f, 0.0f};
    DrawTexturePro(inv, sourceBackground, destBackground, origen, 0.0f, WHITE);

    for (int i = 0; i < 4; i++)
    {
        if (band->inv == 2)
        {
            for (int j = 0; j < 6; j++)
            {
                Rectangle block = {w * 0.273f + pos.x, h * 0.175f + pos.y, 126.50f, 126.50f};
                DrawRectangleLinesEx(block, 3.0f, GREEN);
                if (jugador->cofre[esp] != 0)
                {
                    Rectangle iniItem = {0.0f, 0.0f, (float)jugador->item[jugador->cofre[esp]].width, (float)jugador->item[jugador->cofre[esp]].height};
                    DrawTexturePro(jugador->item[jugador->cofre[esp]], iniItem, block, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                }
                pos.x += 155.50f;
                esp++;
            }
        }
        else
        {
            for (int j = 0; j < 4; j++)
            {
                Rectangle block = {w * 0.363f + pos.x, h * 0.175f + pos.y, 126.50f, 126.50f};
                if (jugador->mochila[esp] != 0)
                {
                    Rectangle iniItem = {0.0f, 0.0f, (float)jugador->item[jugador->mochila[esp]].width, (float)jugador->item[jugador->mochila[esp]].height};
                    DrawTexturePro(jugador->item[jugador->mochila[esp]], iniItem, block, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
                }
                pos.x += 155.50f;
                esp++;
            }
        }
        pos.x = 0;
        pos.y += 155.50f;
    }
    DrawTexturePro(cuadrito, sourceC, destC, origen, 0.0f, WHITE);
    // DrawText("PRESIONE TAB\nPARA SALIR", (int)(w * 0.75f), (int)(h * 0.75f), 45, BLACK);
}
//*********************************************************************
void nivel1(sTband *band, sTplayer *jugador, Color green, sTmapa *map, sTenemy depredador[], int *depred)
{
    Rectangle ab = {0.0f, 0.0f, (float)map->camion.width, (float)map->camion.height};

    map->msbloq = nivel_general(band, jugador, green, *map, depredador, depred);

    if (!jugador->niveles[0])
    {
        jugador->progreso += 20;
        jugador->niveles[0] = 1;
        for (int r = 0; r < 5; r++)
        {
            band->obst[r] = 1;
        }
    }

    if (map->msbloq == 4)
    {
        DrawTexturePro(map->camion, ab, map->sBloq[3], Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }

    DrawTexturePro(map->camion, ab, map->sBloq[2], Vector2{0.0f, 0.0f}, 0.0f, WHITE);

    DrawText("MISION: ENCUENTRA EL ARMA", 30, GetScreenHeight() * 0.95, 30, WHITE);
}
//*********************************************************************
void nivel2(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred)
{
    if (!jugador->niveles[1])
    {
        jugador->progreso += 20;
        jugador->niveles[1] = 1;
        for (int r = 0; r < 5; r++)
        {
            band->obst[r] = 1;
        }
    }

    nivel_general(band, jugador, green, map, depredador, depred);
}
//*********************************************************************
void nivel3(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred)
{
    if (!jugador->niveles[2])
    {
        jugador->progreso += 20;
        jugador->niveles[2] = 1;
        for (int r = 0; r < 5; r++)
        {
            band->obst[r] = 1;
        }
    }

    nivel_general(band, jugador, green, map, depredador, depred);
}
//*********************************************************************
void nivel4(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred)
{
    if (!jugador->niveles[3])
    {
        jugador->progreso += 20;
        jugador->niveles[3] = 1;
        for (int r = 0; r < 5; r++)
        {
            band->obst[r] = 1;
        }
    }

    nivel_general(band, jugador, green, map, depredador, depred);

    DrawText("MISION: SOBREVIVE", 30, GetScreenHeight() * 0.95, 30, WHITE);
}
//*********************************************************************
void nivel5(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy depredador[], int *depred)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    if (!jugador->niveles[4])
    {
        jugador->progreso += 20;
        jugador->niveles[4] = 1;
        for (int r = 0; r < 5; r++)
        {
            band->obst[r] = 1;
        }
    }

    if (!band->pausa)
    {
        // Movimientos de jugador y zombis
        mov_jugador_colision(&(jugador->pos), map.paredes, map.mParedes, map.sBloq, map.msbloq);

        for (int i = 0; i < 6; i++)
        {
            mov_depred_colision(&depredador[i], 1.0f, map.paredes, map.mParedes);
        }
    }

    Rectangle sourceRec = {0.0f, 0.0f, (float)jugador->player.width, (float)jugador->player.height};
    Rectangle sourceJef = {0.0f, 0.0f, (float)depredador[6].sprite.width, (float)depredador[6].sprite.height};

    float nuevoAncho = 50.0f;
    float nuevoAlto = 80.0f;
    Rectangle destRec = {jugador->pos.x, jugador->pos.y, nuevoAncho, nuevoAlto};
    Rectangle ab = {0.0f, 0.0f, (float)map.camion.width, (float)map.camion.height};

    Rectangle sourceBackground = {0.0f, 0.0f, (float)map.fondo.width, (float)map.fondo.height};
    Rectangle destBackground = {0.0f, 0.0f, w, h};
    Vector2 origen = {0.0f, 0.0f};

    // 1. PRIMERO se dibujan el fondo y el jugador
    DrawTexturePro(map.fondo, sourceBackground, destBackground, origen, 0.0f, WHITE);
    DrawTexturePro(jugador->player, sourceRec, destRec, origen, 0.0f, WHITE);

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
            }
            DrawTexturePro(depredador[j].zom, depredador[j].anim.frameRec, destinoRec, origen, 0.0f, WHITE);
        }
    }

    Rectangle destinoJefe = {depredador[6].pos.x, depredador[6].pos.y, 110.0f, 130.0f};

    if (CheckCollisionRecs(destRec, destinoJefe))
    {
        band->batalla = 1;
        *depred = 6;
    }

    DrawTexturePro(depredador[6].sprite, sourceJef, destinoJefe, origen, 0.0f, WHITE);

    // Si toca la salida de arriba (índice 0), entra al refugio
    if (CheckCollisionRecs(destRec, map.salidas[0]))
    {
        // band->nivel += 1;
        // band->refugio = 1;
        // pos->y = h * 0.80f; // Aparece en la parte de abajo del refugio
        DrawText("NIVEL FINAL", 250, 20, 30, WHITE);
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
                // band->nivel -= 1;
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
                    jugador->pos.x = w * 0.06f;
                    band->refugio = 1;
                }
            }
        }
    }

    DrawTexturePro(map.camion, ab, map.sBloq[3], Vector2{0.0f, 0.0f}, 0.0f, WHITE);

    DrawText("MISION: SOBREVIVE AL JEFE", 30, h * 0.95, 30, WHITE);
}
//*********************************************************************