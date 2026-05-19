#include <iostream>
#include <graphics.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

using namespace std;

// ===============================
// PANTALLA
// ===============================
int L = GetSystemMetrics(SM_CXSCREEN);
int A = GetSystemMetrics(SM_CYSCREEN);

// ===============================
// MARGEN DE JUEGO
// ===============================
int margen = 420;

// ===============================
// MULTIPLICADOR VELOCIDAD
// ===============================
float speedMultiplier = 2.5;

// ===============================
// JUGADOR
// ===============================
float x = 600;
float y = 700;

int w = 115;
int h = 140;

float velocidad = 7.5 * speedMultiplier;

// ===============================
// DISPARO JUGADOR
// ===============================
bool disparando = false;

float bx, by;

float velocidadBala = 14.8 * speedMultiplier;

// ===============================
// DISPARO ENEMIGO
// ===============================
const int MAX_BALAS = 50;

float ebx[MAX_BALAS];
float eby[MAX_BALAS];

bool balaActiva[MAX_BALAS];

float velocidadBalaEnemiga =
14.0 * speedMultiplier;

// ===============================
// AUMENTO PROGRESIVO
// ===============================
float aumentoVelocidad = 0.0008;

// ===============================
// VIDA
// ===============================
int vida = 1;

// ===============================
// PUNTOS
// ===============================
int puntos = 0;

// ===============================
// RECORD
// ===============================
int mejorPuntaje = 0;

// ===============================
// MENU
// ===============================
int opcionMenu = 0;

// ===============================
// ENEMIGOS
// ===============================
const int filas = 3;
const int cols = 8;

float ex[filas][cols];
float ey[filas][cols];

bool vivo[filas][cols];

int dir = 1;

float velEnemigo =
7.5 * speedMultiplier;

// ===============================
// ENEMIGOS
// ===============================
int enemyW = 40;
int enemyH = 65;

// ===============================
// SPRITES
// ===============================
char mo1[20] = "mo1.gif";
char mo2[20] = "mo2.gif";
char nave[20] = "nave.gif";

// ===============================
// IMAGENES MENU
// ===============================
char tituloImg[30] = "titulo.gif";
char jugarImg[30] = "jugar.gif";
char puntajeImg[30] = "puntaje.gif";
char salirImg[30] = "salir.gif";

// ===============================
// NUEVAS IMAGENES
// ===============================
char mejorImg[30] = "mejor.gif";
char volverImg[30] = "volver2.gif";

// ===============================
// COLISION
// ===============================
bool colision(float x1,float y1,
              float x2,float y2,
              float a1,float b1,
              float a2,float b2){

    return (x1 < a2 && x2 > a1 &&
            y1 < b2 && y2 > b1);
}

// ===============================
// MENU PRINCIPAL
// ===============================
int menuPrincipal(){

    int page = 0;

    while(true){

        setactivepage(page);

        cleardevice();

        readimagefile(
        "Estrella.jpg",
        0, 0, L, A);

        // ===============================
        // TITULO
        // ===============================
        int tituloW = 1000;
        int tituloH = 300;

        readimagefile(
            tituloImg,

            L/2 - tituloW/2,
            60,

            L/2 + tituloW/2,
            60 + tituloH
        );

        // ===============================
        // BOTONES
        // ===============================
        int bw = 600;
        int bh = 200;

        switch(opcionMenu){

            case 0:

                readimagefile(
                    jugarImg,

                    L/2 - (bw+40)/2,
                    300,

                    L/2 + (bw+40)/2,
                    300 + (bh+20)
                );

                readimagefile(
                    puntajeImg,

                    L/2 - bw/2,
                    460,

                    L/2 + bw/2,
                    460 + bh
                );

                readimagefile(
                    salirImg,

                    L/2 - bw/2,
                    610,

                    L/2 + bw/2,
                    610 + bh
                );

            break;

            case 1:

                readimagefile(
                    jugarImg,

                    L/2 - bw/2,
                    310,

                    L/2 + bw/2,
                    310 + bh
                );

                readimagefile(
                    puntajeImg,

                    L/2 - (bw+40)/2,
                    450,

                    L/2 + (bw+40)/2,
                    450 + (bh+20)
                );

                readimagefile(
                    salirImg,

                    L/2 - bw/2,
                    610,

                    L/2 + bw/2,
                    610 + bh
                );

            break;

            case 2:

                readimagefile(
                    jugarImg,

                    L/2 - bw/2,
                    310,

                    L/2 + bw/2,
                    310 + bh
                );

                readimagefile(
                    puntajeImg,

                    L/2 - bw/2,
                    460,

                    L/2 + bw/2,
                    460 + bh
                );

                readimagefile(
                    salirImg,

                    L/2 - (bw+40)/2,
                    600,

                    L/2 + (bw+40)/2,
                    600 + (bh+20)
                );

            break;
        }

        // ===============================
        // DOBLE BUFFER
        // ===============================
        setvisualpage(page);

        page = 1 - page;

        // ===============================
        // CONTROLES
        // ===============================
        if(GetAsyncKeyState(VK_UP)
           & 0x8000){

            opcionMenu--;

            if(opcionMenu < 0)
                opcionMenu = 2;

            delay(80);
        }

        if(GetAsyncKeyState(VK_DOWN)
           & 0x8000){

            opcionMenu++;

            if(opcionMenu > 2)
                opcionMenu = 0;

            delay(80);
        }

        if(GetAsyncKeyState(VK_RETURN)
           & 0x8000){

            delay(120);

            return opcionMenu;
        }

        delay(0);
    }
}

// ===============================
// PANTALLA PUNTAJES
// ===============================
void pantallaPuntajes(){

    int page = 0;

    while(true){

        setactivepage(page);

        cleardevice();

        readimagefile(
        "Estrella.jpg",
        0, 0, L, A);

        // ===============================
        // IMAGEN MEJOR
        // ===============================
        int mejorW = 900;
        int mejorH = 300;

        readimagefile(
            mejorImg,

            L/2 - mejorW/2,
            120,

            L/2 + mejorW/2,
            120 + mejorH
        );

        // ===============================
        // PUNTAJE
        // ===============================
        char texto[100];

        sprintf(texto,
                "%d",
                mejorPuntaje);

        setcolor(WHITE);

        settextstyle(3,0,7);

        outtextxy(
        L/2 - 50,
        350,
        texto);

        // ===============================
        // BOTON VOLVER
        // ===============================
        int volverW = 800;
        int volverH = 250;

        readimagefile(
            volverImg,

            L/2 - volverW/2,
            520,

            L/2 + volverW/2,
            520 + volverH
        );

        // ===============================
        // DOBLE BUFFER
        // ===============================
        setvisualpage(page);

        page = 1 - page;

        // ===============================
        // BOTON FUNCIONAL
        // ===============================
        if(GetAsyncKeyState(VK_RETURN)
           & 0x8000){

            delay(120);

            break;
        }

        if(GetAsyncKeyState(VK_ESCAPE)
           & 0x8000){

            delay(120);

            break;
        }

        delay(0);
    }
}

// ===============================
// PANTALLA DERROTA
// ===============================
void pantallaDerrota(){

    int page = 0;

    while(true){

        setactivepage(page);

        cleardevice();

        readimagefile(
        "Estrella.jpg",
        0, 0, L, A);

        setcolor(RED);

        settextstyle(3,0,8);

        outtextxy(
        L/2 - 260,
        220,
        "GAME OVER");

        setcolor(WHITE);

        settextstyle(3,0,4);

        char textoPuntos[100];

        sprintf(textoPuntos,
                "PUNTAJE: %d",
                puntos);

        outtextxy(
        L/2 - 170,
        370,
        textoPuntos);

        int bw = 250;
        int bh = 120;

        int bx1 = L/2 - bw/2;
        int by1 = 520;

        int bx2 = L/2 + bw/2;
        int by2 = 520 + bh;

        setfillstyle(SOLID_FILL,
                     DARKGRAY);

        bar(bx1, by1,
            bx2, by2);

        setcolor(WHITE);

        rectangle(bx1, by1,
                  bx2, by2);

        settextstyle(3,0,4);

        outtextxy(
        L/2 - 180,
        555,
        "VOLVER AL MENU");

        setvisualpage(page);

        page = 1 - page;

        if(GetAsyncKeyState(VK_RETURN)
           & 0x8000){

            delay(120);

            break;
        }

        delay(0);
    }
}

// ===============================
// INICIALIZAR ENEMIGOS
// ===============================
void initEnemigos(){

    for(int i=0;i<filas;i++){
        for(int j=0;j<cols;j++){

            ex[i][j] =
            margen + j * (enemyW + 20);

            ey[i][j] =
            80 + i * (enemyH + 30);

            vivo[i][j] = true;
        }
    }
}

// ===============================
// BALAS ENEMIGAS
// ===============================
void moverBalasEnemigas(){

    velocidadBalaEnemiga +=
    aumentoVelocidad;

    for(int i=0;i<MAX_BALAS;i++){

        if(balaActiva[i]){

            setfillstyle(SOLID_FILL,
                         RED);

            bar((int)ebx[i],
                (int)eby[i],

                (int)ebx[i]+6,
                (int)eby[i]+18);

            eby[i] +=
            velocidadBalaEnemiga;

            if(colision(
                ebx[i], eby[i],

                ebx[i]+6,
                eby[i]+18,

                x, y,
                x+w,
                y+h)){

                balaActiva[i] = false;

                vida--;
            }

            if(eby[i] > A){

                balaActiva[i] = false;
            }
        }
    }
}

// ===============================
// MOVIMIENTO ENEMIGOS
// ===============================
void moverEnemigos(){

    bool borde = false;

    for(int i=0;i<filas;i++){
        for(int j=0;j<cols;j++){

            if(vivo[i][j]){

                ex[i][j] +=
                dir * velEnemigo;

                if(ex[i][j] < margen ||

                   ex[i][j] + enemyW >
                   L - margen){

                    borde = true;
                }
            }
        }
    }

    if(borde){

        dir *= -1;

        for(int i=0;i<filas;i++){
            for(int j=0;j<cols;j++){

                ey[i][j] += 25;
            }
        }
    }
}

// ===============================
// DIBUJAR ENEMIGOS
// ===============================
void dibujarEnemigos(){

    static bool frame = false;

    frame = !frame;

    char *sprite =
    frame ? mo1 : mo2;

    for(int i=0;i<filas;i++){
        for(int j=0;j<cols;j++){

            if(vivo[i][j]){

                readimagefile(
                sprite,

                (int)ex[i][j],
                (int)ey[i][j],

                (int)ex[i][j]
                + enemyW,

                (int)ey[i][j]
                + enemyH);
            }
        }
    }
}

// ===============================
// BALA JUGADOR
// ===============================
void moverBala(){

    if(disparando){

        setfillstyle(SOLID_FILL,
                     YELLOW);

        bar((int)bx,
            (int)by,

            (int)bx+5,
            (int)by+15);

        by -= velocidadBala;

        if(by < 0){

            disparando = false;
        }
    }
}

// ===============================
// COLISION BALA
// ===============================
void colisionBala(){

    if(!disparando)
        return;

    for(int i=0;i<filas;i++){
        for(int j=0;j<cols;j++){

            if(vivo[i][j]){

                if(colision(
                    bx, by,

                    bx+5,
                    by+15,

                    ex[i][j],
                    ey[i][j],

                    ex[i][j]+enemyW,
                    ey[i][j]+enemyH)){

                    vivo[i][j] = false;

                    disparando = false;

                    puntos += 10;
                }
            }
        }
    }
}

// ===============================
// MAIN
// ===============================
int main(){

inicioJuego:

    vida = 1;
    puntos = 0;

    x = 600;
    y = 700;

    disparando = false;

    velocidadBalaEnemiga =
    14.0 * speedMultiplier;

    initwindow(L, A,
               "SPACE INVADERS",
               0, 0);

    int seleccion =
    menuPrincipal();

    if(seleccion == 2){

        closegraph();

        return 0;
    }

    if(seleccion == 1){

        pantallaPuntajes();

        seleccion =
        menuPrincipal();

        if(seleccion == 2){

            closegraph();

            return 0;
        }
    }

    int page = 0;

    initEnemigos();

    int contadorDisparo = 0;

    while(true){

        setactivepage(page);

        cleardevice();

        readimagefile(
        "Estrella.jpg",
        0, 0, L, A);

        // ===============================
        // MOVIMIENTO JUGADOR
        // ===============================
        if(GetAsyncKeyState('D')
           & 0x8000)

            x += velocidad;

        if(GetAsyncKeyState('A')
           & 0x8000)

            x -= velocidad;

        // ===============================
        // LIMITES
        // ===============================
        if(x < margen)
            x = margen;

        if(x > L - margen - w)
            x = L - margen - w;

        // ===============================
        // JUGADOR
        // ===============================
        readimagefile(nave,

                      (int)x,
                      (int)y,

                      (int)x + w,
                      (int)y + h);

        // ===============================
        // DISPARO JUGADOR
        // ===============================
        if(GetAsyncKeyState(
           VK_SPACE) & 0x8000){

            if(!disparando){

                disparando = true;

                bx = x + w/2;

                by = y;
            }
        }

        // ===============================
        // DISPARO ENEMIGOS
        // ===============================
        contadorDisparo++;

        int frecuenciaDisparo =
        20 - (puntos / 50);

        if(frecuenciaDisparo < 5)
            frecuenciaDisparo = 5;

        if(contadorDisparo >
           frecuenciaDisparo){

            int rf =
            rand() % filas;

            int rc =
            rand() % cols;

            if(vivo[rf][rc]){

                for(int i=0;
                    i<MAX_BALAS;
                    i++){

                    if(!balaActiva[i]){

                        balaActiva[i] = true;

                        ebx[i] =
                        ex[rf][rc]
                        + enemyW/2;

                        eby[i] =
                        ey[rf][rc]
                        + enemyH;

                        break;
                    }
                }
            }

            contadorDisparo = 0;
        }

        // ===============================
        // FUNCIONES
        // ===============================
        moverEnemigos();

        dibujarEnemigos();

        moverBala();

        colisionBala();

        moverBalasEnemigas();

        // ===============================
        // TEXTO
        // ===============================
        char texto[50];

        sprintf(texto,
                "PUNTOS: %d",
                puntos);

        setcolor(WHITE);

        outtextxy(50, 50,
                  texto);

        char textoVida[50];

        sprintf(textoVida,
                "VIDA: %d",
                vida);

        outtextxy(50, 80,
                  textoVida);

        // ===============================
        // GAME OVER
        // ===============================
        if(vida <= 0){

            if(puntos >
               mejorPuntaje)

                mejorPuntaje =
                puntos;

            pantallaDerrota();

            goto inicioJuego;
        }

        // ===============================
        // DOBLE BUFFER
        // ===============================
        setvisualpage(page);

        page = 1 - page;

        // ===============================
        // SALIR
        // ===============================
        if(GetAsyncKeyState('O')
           & 0x8000)

            break;

        delay(0);
    }

    closegraph();

    return 0;
}
