#pragma once
#include "mundo.h"

#define MAX_ENEMIGOS 50
#define VELOCIDAD_BASE 1.4f
#define MAX_CAMINO 100

typedef struct {
    Vector2 posicion;
    float velocidad;
    bool activo;
    int pasoActual;
} Enemigo;

typedef struct {
    Enemigo lista[MAX_ENEMIGOS];
    Vector2 caminoGlobal[MAX_CAMINO]; // Camino compartido por todos los enemigos
    int totalPasosCamino;             // Total de pasos del camino
    bool juegoPerdido;
    int enemigosPorOleada;
    int oleadaActual;
    int enemigosSpawnedOleada;
    int enemigosEliminadosOleada;
    float velocidadEnemigos;
    bool juegoGanado;
} SistemaEnemigos;

void InicializarSistemaEnemigos(SistemaEnemigos* sistema, Mapa mapa, int num_mapa);
void SpawnEnemigo(SistemaEnemigos* sistema, Vector2 inicio);
void ActualizarEnemigos(SistemaEnemigos* sistema, Mapa mapa);
void DibujarEnemigos(SistemaEnemigos sistema, Texture2D tex);
bool HayEnemigosActivos(SistemaEnemigos sistema);
