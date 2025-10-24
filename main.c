#include "mundo.h"
#include "enemigo.h"
#include "economia.h"
#include "torreta.h"
#include "raylib.h"

#define RUTA_MUSICA "assets/musica/tema_principal.wav"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Tower Defense");
    SetTargetFPS(60);

    InitAudioDevice();
    Music musica = LoadMusicStream(RUTA_MUSICA);
    PlayMusicStream(musica);
    musica.looping = true;

    Juego juego = {0};
    inicializar_juego(&juego);
    if (juego.total_mapas == 0) {
        CloseAudioDevice();
        CloseWindow();
        return 1;
    }

    SistemaEnemigos enemigos = {0};
    InicializarSistemaEnemigos(&enemigos, juego.mapas[juego.mapa_actual], juego.mapa_actual);
    Economia economia;
    InicializarEconomia(&economia);
    Torreta torretas[MAX_TORRETAS];
    InicializarTorretas(torretas);
    Bala balas[MAX_BALAS] = {0};
    Texture2D sprites = LoadTexture(RUTA_TEXTURA);
    int contadorSpawn = 0;
    float deltaTime = 0.0f;

    while (!WindowShouldClose()) {
        deltaTime = GetFrameTime();
        UpdateMusicStream(musica);

        if (enemigos.juegoPerdido || enemigos.juegoGanado) {
            if (IsKeyPressed(KEY_SPACE)) {
                juego.mapa_actual = 0;
                InicializarSistemaEnemigos(&enemigos, juego.mapas[juego.mapa_actual], juego.mapa_actual);
                InicializarTorretas(torretas);
                InicializarEconomia(&economia);
                enemigos.juegoPerdido = false;
                enemigos.juegoGanado = false;
            }
        } else {
            if (juego.mapa_actual == juego.total_mapas - 1 &&
                enemigos.oleadaActual > 5 &&
                !HayEnemigosActivos(enemigos))
            {
                enemigos.juegoGanado = true;
            }

            if (enemigos.oleadaActual > 5 && juego.mapa_actual < juego.total_mapas - 1) {
                juego.mapa_actual++;
                InicializarSistemaEnemigos(&enemigos, juego.mapas[juego.mapa_actual], juego.mapa_actual);
                InicializarTorretas(torretas);
                InicializarEconomia(&economia);
                contadorSpawn = 0;
            }
            if (!HayEnemigosActivos(enemigos) && enemigos.enemigosSpawnedOleada >= enemigos.enemigosPorOleada && enemigos.oleadaActual <= 5) {
                enemigos.oleadaActual++;
                enemigos.enemigosSpawnedOleada = 0;
                enemigos.enemigosPorOleada += 5;
            }
            if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                Vector2 mousePos = GetMousePosition();
                ColocarTorreta(torretas, mousePos, &economia, juego.mapas[juego.mapa_actual]);
            }
            if (contadorSpawn++ % (int)(60 / enemigos.velocidadEnemigos) == 0){
                SpawnEnemigo(&enemigos, juego.mapas[juego.mapa_actual].inicio);
            }
            ActualizarEnemigos(&enemigos, juego.mapas[juego.mapa_actual]);
            ActualizarTorretas(torretas, &enemigos, balas, deltaTime);
            ActualizarBalas(balas, &enemigos, deltaTime);
            ActualizarEconomia(&economia, enemigos.enemigosEliminadosOleada);
            enemigos.enemigosEliminadosOleada = 0;
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
            dibujar_mapa(juego);
            DibujarEnemigos(enemigos, sprites);
            DibujarTorretas(torretas, sprites);
            DibujarBalas(balas, sprites);
            DibujarUI(economia, enemigos, juego.mapa_actual, juego.total_mapas);

            if (enemigos.juegoPerdido) {
                DrawText("PERDISTE! Presiona ESPACIO para reiniciar", 100, 300, 30, BLACK);
            }
            if (enemigos.juegoGanado) {
                DrawText("HAS GANADO! Presiona ESPACIO para reiniciar", 100, 300, 30, BLACK);
            }
        EndDrawing();
    }

    liberar_recursos(&juego);
    UnloadTexture(sprites);
    UnloadMusicStream(musica);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
