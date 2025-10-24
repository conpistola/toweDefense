#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "raylib.h"

#define RUTA_MAPAS "assets/mapa/mapa"
#define RUTA_TEXTURA "assets/sprites/Tower_defense.png"
#define TILE_SIZE 32
#define MAX_MAPAS 10
#define MAX_TILES 625


typedef struct {
    int width;
    int height;
    int data[MAX_TILES];
    Vector2 inicio;
    Vector2 fin;
} Mapa;

typedef struct {
    Texture2D tileset;
    Mapa mapas[MAX_MAPAS];
    int total_mapas;
    int mapa_actual;
} Juego;


void inicializar_juego(Juego* juego);
void dibujar_mapa(Juego juego);
void liberar_recursos(Juego* juego);
