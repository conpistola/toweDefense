#include "mundo.h"

static Rectangle areas[] = {
    [6] = {160, 0, 32, 32}, [7] = {192, 0, 32, 32},
    [8] = {224, 0, 32, 32}, [9] = {256, 0, 32, 32},
    [15] = {160, 32, 32, 32}, [16] = {192, 32, 32, 32},
    [17] = {224, 32, 32, 32}, [24] = {160, 64, 32, 32},
    [25] = {192, 64, 32, 32}, [26] = {224, 64, 32, 32},
    [36] = {256, 96, 32, 32}
};

void inicializar_juego(Juego* juego) {
    juego->total_mapas = 0;
    char nombre_archivo[100];
    for (int i = 1; i <= MAX_MAPAS; i++) {
        snprintf(nombre_archivo, sizeof(nombre_archivo), "%s%d.txt", RUTA_MAPAS, i);
        if (!FileExists(nombre_archivo)) break;
        char* contenido = LoadFileText(nombre_archivo);
        if (!contenido) continue;
        char* ancho_ptr = strstr(contenido, "\"width\":");
        char* alto_ptr = strstr(contenido, "\"height\":");
        char* data_ptr = strstr(contenido, "\"data\":[");
        char* inicio_ptr = strstr(contenido, "\"empiezo\"");
        char* fin_ptr = strstr(contenido, "\"final\"");
        if (!ancho_ptr || !alto_ptr || !data_ptr || !inicio_ptr || !fin_ptr) {
            UnloadFileText(contenido);
            continue;
        }
        int width = atoi(ancho_ptr + 8);
        int height = atoi(alto_ptr + 9);
        if (width <= 0 || height <= 0 || width * height > MAX_TILES) {
            UnloadFileText(contenido);
            continue;
        }
        int total_tiles = width * height;
        char* token = strtok(data_ptr + 8, ",]");
        for (int j = 0; token && j < total_tiles; j++) {
            juego->mapas[juego->total_mapas].data[j] = atoi(token);
            token = strtok(NULL, ",]");
        }
        Vector2 inicio = {.x = atoi(strstr(inicio_ptr, "\"x\":") + 4), .y = atoi(strstr(inicio_ptr, "\"y\":") + 4)};
        Vector2 fin = {.x = atoi(strstr(fin_ptr, "\"x\":") + 4), .y = atoi(strstr(fin_ptr, "\"y\":") + 4)};
        juego->mapas[juego->total_mapas].width = width;
        juego->mapas[juego->total_mapas].height = height;
        juego->mapas[juego->total_mapas].inicio = inicio;
        juego->mapas[juego->total_mapas].fin = fin;
        UnloadFileText(contenido);
        juego->total_mapas++;
    }
    if (juego->total_mapas > 0) juego->tileset = LoadTexture(RUTA_TEXTURA);
}

void dibujar_mapa(Juego juego) {
    if (juego.total_mapas == 0) return;
    Mapa actual = juego.mapas[juego.mapa_actual];
    for (int y = 0; y < actual.height; y++) {
        for (int x = 0; x < actual.width; x++) {
            int idx = y * actual.width + x;
            if (idx >= MAX_TILES) break;
            int tileID = actual.data[idx];
            if (tileID >= 0 && tileID < (int)(sizeof(areas)/sizeof(Rectangle))) {
                Vector2 pos = {x * TILE_SIZE, y * TILE_SIZE};
                DrawTextureRec(juego.tileset, areas[tileID], pos, WHITE);
            }
        }
    }
}

void liberar_recursos(Juego* juego) {
    if (juego->tileset.id != 0) UnloadTexture(juego->tileset);
}
