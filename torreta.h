#pragma once
#include "mundo.h"
#include "enemigo.h"
#include "economia.h"

#define MAX_TORRETAS 20
#define MAX_BALAS 50
#define COSTO_TORRETA 100
#define RANGO_TORRETA 150.0f
#define COOLDOWN_DISPARO 3.0f
#define VELOCIDAD_BALA 500.0f

typedef struct {
    Vector2 posicion;
    Vector2 objetivo;
    bool activa;
    float velocidad;
} Bala;

typedef struct {
    Vector2 posicion;
    float angulo;
    float tiempoUltimoDisparo;
    bool activa;
} Torreta;

void InicializarTorretas(Torreta torretas[MAX_TORRETAS]);
bool ColocarTorreta(Torreta torretas[MAX_TORRETAS], Vector2 posicion, Economia* economia, Mapa mapa);
void ActualizarTorretas(Torreta torretas[MAX_TORRETAS], SistemaEnemigos* enemigos, Bala balas[MAX_BALAS], float deltaTime);
void DibujarTorretas(Torreta torretas[MAX_TORRETAS], Texture2D tex);
void ActualizarBalas(Bala balas[MAX_BALAS], SistemaEnemigos* enemigos, float deltaTime);
void DibujarBalas(Bala balas[MAX_BALAS], Texture2D tex);
