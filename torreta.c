#include "torreta.h"
#include <math.h>

void InicializarTorretas(Torreta torretas[MAX_TORRETAS]) {
    for (int i = 0; i < MAX_TORRETAS; i++) {
        torretas[i].activa = false;
        torretas[i].tiempoUltimoDisparo = 0.0f;
        torretas[i].angulo = 0.0f;
    }
}

bool ColocarTorreta(Torreta torretas[MAX_TORRETAS], Vector2 posicion, Economia* economia, Mapa mapa) {
    int tileX = (int)(posicion.x / 32);
    int tileY = (int)(posicion.y / 32);

    if (tileX < 0 || tileY < 0 || tileX >= mapa.width || tileY >= mapa.height ||
        mapa.data[tileY * mapa.width + tileX] != 16 || economia->dinero < COSTO_TORRETA)
        return false;

    for (int i = 0; i < MAX_TORRETAS; i++) {
        if (torretas[i].activa && (int)torretas[i].posicion.x == tileX * 32 + 32 &&
            (int)torretas[i].posicion.y == tileY * 32 + 32)
            return false;
    }

    for (int i = 0; i < MAX_TORRETAS; i++) {
        if (!torretas[i].activa) {
            torretas[i].posicion.x = tileX * 32 + 32;
            torretas[i].posicion.y = tileY * 32 + 32;
            torretas[i].activa = true;
            economia->dinero -= COSTO_TORRETA;
            return true;
        }
    }
    return false;
}

void ActualizarTorretas(Torreta torretas[MAX_TORRETAS], SistemaEnemigos* enemigos, Bala balas[MAX_BALAS], float deltaTime) {
    for (int i = 0; i < MAX_TORRETAS; i++) {
        if (!torretas[i].activa) continue;
        torretas[i].tiempoUltimoDisparo += deltaTime;

        float distanciaMin = RANGO_TORRETA;
        Vector2 objetivo = {0};
        for (int j = 0; j < MAX_ENEMIGOS; j++) {
            if (!enemigos->lista[j].activo) continue;
            float dx = enemigos->lista[j].posicion.x - torretas[i].posicion.x;
            float dy = enemigos->lista[j].posicion.y - torretas[i].posicion.y;
            float distancia = sqrtf(dx * dx + dy * dy);

            if (distancia < distanciaMin) {
                distanciaMin = distancia;
                objetivo = enemigos->lista[j].posicion;
                torretas[i].angulo = atan2f(dy, dx) * (180.0f / PI) - 15.0f;
            }
        }

        if ((objetivo.x != 0 || objetivo.y != 0) && torretas[i].tiempoUltimoDisparo >= COOLDOWN_DISPARO) {
            for (int b = 0; b < MAX_BALAS; b++) {
                if (!balas[b].activa) {
                    balas[b].posicion = torretas[i].posicion;
                    balas[b].objetivo = objetivo;
                    balas[b].velocidad = VELOCIDAD_BALA;
                    balas[b].activa = true;
                    break;
                }
            }
            torretas[i].tiempoUltimoDisparo = 0.0f;
        }
    }
}

void DibujarTorretas(Torreta torretas[MAX_TORRETAS], Texture2D tex) {
    for (int i = 0; i < MAX_TORRETAS; i++) {
        if (torretas[i].activa) {
            DrawTexturePro(tex, (Rectangle){160, 128, 32, 32},
                (Rectangle){torretas[i].posicion.x - 16, torretas[i].posicion.y - 16, 32, 32},
                (Vector2){16, 16}, torretas[i].angulo, WHITE);
        }
    }
}

void ActualizarBalas(Bala balas[MAX_BALAS], SistemaEnemigos* enemigos, float deltaTime) {
    for (int i = 0; i < MAX_BALAS; i++) {
        if (!balas[i].activa) continue;

        float dx = balas[i].objetivo.x - balas[i].posicion.x;
        float dy = balas[i].objetivo.y - balas[i].posicion.y;
        float distancia = sqrtf(dx * dx + dy * dy);

        if (distancia < 5.0f) {
            balas[i].activa = false;
            continue;
        }

        if (distancia > 0) {
            dx /= distancia;
            dy /= distancia;
        }

        balas[i].posicion.x += dx * balas[i].velocidad * deltaTime;
        balas[i].posicion.y += dy * balas[i].velocidad * deltaTime;

        for (int j = 0; j < MAX_ENEMIGOS; j++) {
            if (enemigos->lista[j].activo) {
                float edx = balas[i].posicion.x - enemigos->lista[j].posicion.x;
                float edy = balas[i].posicion.y - enemigos->lista[j].posicion.y;
                float edistancia = sqrtf(edx * edx + edy * edy);
                if (edistancia < 15.0f) {
                    enemigos->lista[j].activo = false;
                    balas[i].activa = false;
                    enemigos->enemigosEliminadosOleada++;
                    break;
                }
            }
        }
    }
}

void DibujarBalas(Bala balas[MAX_BALAS], Texture2D tex) {
    for (int i = 0; i < MAX_BALAS; i++) {
        if (balas[i].activa) {
            DrawTexturePro(tex, (Rectangle){160, 224, 32, 32},
                (Rectangle){balas[i].posicion.x, balas[i].posicion.y, 24, 24},
                (Vector2){12, 12}, 0.0f, WHITE);
        }
    }
}
