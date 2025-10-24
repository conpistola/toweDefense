#include "economia.h"

void InicializarEconomia(Economia* economia) {
    economia->dinero = 300;
    economia->enemigosEliminadosTotales = 0;
}

void ActualizarEconomia(Economia* economia, int eliminados) {
    economia->enemigosEliminadosTotales += eliminados;
    economia->dinero += eliminados * 25;
}

void DibujarUI(Economia economia, SistemaEnemigos enemigos, int mapa_actual, int total_mapas) {
    int ancho = GetScreenWidth();
    DrawRectangle(ancho - 250, 0, 250, 170, Fade(DARKGRAY, 0.7f));
    DrawText(TextFormat("Dinero: %d$", economia.dinero), ancho - 240, 10, 20, GOLD);
    DrawText(TextFormat("Eliminados: %d", economia.enemigosEliminadosTotales), ancho - 240, 40, 20, RED);
    DrawText(TextFormat("Oleada: %d/5", enemigos.oleadaActual), ancho - 240, 70, 20, BLACK);
    DrawText(TextFormat("Mapa: %d/%d", mapa_actual + 1, total_mapas), ancho - 240, 100, 20, GREEN);
    DrawText("CLIC DERECHO para colocar torreta (100$)", ancho - 240, 130, 18, LIGHTGRAY);
}
