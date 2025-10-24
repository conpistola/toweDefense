#include "enemigo.h"
#include "mundo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

static const Vector2 direcciones[]={
    {1,0},{0,1},{-1,0},{0,-1}
};

static bool EsTileValido(Mapa mapa,int x,int y){
    return(x>=0&&y>=0&&x<mapa.width&&y<mapa.height&&mapa.data[y*mapa.width+x]!=16);
}

static bool BuscarCaminoSimple(Mapa mapa,Vector2 inicio_tile,Vector2 fin_tile,Vector2 camino[MAX_CAMINO],int*total_pasos){
    int visitado[mapa.height][mapa.width];
    memset(visitado,0,sizeof(visitado));
    int x=inicio_tile.x,y=inicio_tile.y,paso=0;
    bool exito=false;
    while(true){
        camino[paso]=(Vector2){x,y};
        visitado[y][x]=1;
        paso++;
        if(x==fin_tile.x&&y==fin_tile.y){
            exito=true;
            break;
        }
        bool movido=false;
        for(int i=0;i<4;i++){
            int nx=x+direcciones[i].x,ny=y+direcciones[i].y;
            if(EsTileValido(mapa,nx,ny)&&!visitado[ny][nx]){
                x=nx,y=ny;
                movido=true;
                break;
            }
        }
        if(!movido||paso>=MAX_CAMINO)break;
    }
    *total_pasos=paso;
    return exito;
}

void InicializarSistemaEnemigos(SistemaEnemigos*sistema,Mapa mapa,int num_mapa){
    memset(sistema,0,sizeof(SistemaEnemigos));
    Vector2 inicio_tile={.x=(int)(mapa.inicio.x/TILE_SIZE),.y=(int)(mapa.inicio.y/TILE_SIZE)};
    Vector2 fin_tile={.x=(int)(mapa.fin.x/TILE_SIZE),.y=(int)(mapa.fin.y/TILE_SIZE)};
    Vector2 camino_tiles[MAX_CAMINO];
    int total_pasos=0;
    if(BuscarCaminoSimple(mapa,inicio_tile,fin_tile,camino_tiles,&total_pasos)){
        for(int i=0;i<total_pasos;i++){
            sistema->caminoGlobal[i]=(Vector2){camino_tiles[i].x*TILE_SIZE+TILE_SIZE/2,camino_tiles[i].y*TILE_SIZE+TILE_SIZE/2};
        }
        sistema->totalPasosCamino=total_pasos;
    }
    sistema->oleadaActual=1;
    sistema->enemigosPorOleada=10+(num_mapa*5);
    sistema->velocidadEnemigos=VELOCIDAD_BASE+(num_mapa*0.5f);
    sistema->juegoPerdido=false;
    sistema->juegoGanado=false;
}

void SpawnEnemigo(SistemaEnemigos*sistema,Vector2 inicio){
    if(sistema->enemigosSpawnedOleada>=sistema->enemigosPorOleada)return;
    for(int i=0;i<MAX_ENEMIGOS;i++){
        if(!sistema->lista[i].activo){
            sistema->lista[i].posicion=inicio;
            sistema->lista[i].activo=true;
            sistema->lista[i].velocidad=sistema->velocidadEnemigos;
            sistema->lista[i].pasoActual=0;
            sistema->enemigosSpawnedOleada++;
            break;
        }
    }
}

void ActualizarEnemigos(SistemaEnemigos*sistema,Mapa mapa){
    for(int i=0;i<MAX_ENEMIGOS;i++){
        if(!sistema->lista[i].activo)continue;
        Enemigo*enemigo=&sistema->lista[i];
        if(enemigo->pasoActual<sistema->totalPasosCamino){
            Vector2 objetivo=sistema->caminoGlobal[enemigo->pasoActual];
            Vector2 direccion={.x=objetivo.x-enemigo->posicion.x,.y=objetivo.y-enemigo->posicion.y};
            float distancia=sqrtf(direccion.x*direccion.x+direccion.y*direccion.y);
            if(distancia>2.0f){
                direccion.x/=distancia;
                direccion.y/=distancia;
                enemigo->posicion.x+=direccion.x*enemigo->velocidad;
                enemigo->posicion.y+=direccion.y*enemigo->velocidad;
            }else{
                enemigo->pasoActual++;
            }
        }
        if(enemigo->posicion.x>=mapa.fin.x-TILE_SIZE/2&&enemigo->posicion.y>=mapa.fin.y-TILE_SIZE/2){
            enemigo->activo=false;
            sistema->juegoPerdido=true;
        }
    }
}

void DibujarEnemigos(SistemaEnemigos sistema,Texture2D tex){
    for(int i=0;i<MAX_ENEMIGOS;i++){
        if(sistema.lista[i].activo){
            int frame=((int)(GetTime()*8))%4;
            Rectangle src={frame*32,128,32,32};
            Vector2 pos=sistema.lista[i].posicion;
            DrawTexturePro(tex,src,(Rectangle){pos.x-16,pos.y-16,32,32},(Vector2){0},0.0f,WHITE);
        }
    }
}

bool HayEnemigosActivos(SistemaEnemigos sistema){
    for(int i=0;i<MAX_ENEMIGOS;i++){
        if(sistema.lista[i].activo)return true;
    }
    return false;
}
