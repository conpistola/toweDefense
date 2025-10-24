#pragma once
#include "raylib.h"
#include "enemigo.h"

typedef struct {
    int dinero;
    int enemigosEliminadosTotales;
} Economia;

void InicializarEconomia(Economia* economia);
void ActualizarEconomia(Economia* economia, int eliminados);
void DibujarUI(Economia economia, SistemaEnemigos enemigos, int mapa_actual, int total_mapas);
