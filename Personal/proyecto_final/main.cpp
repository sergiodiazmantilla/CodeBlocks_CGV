#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "RgbImage/RgbImage.h"

using namespace std;

GLuint arregloTexturas[25];

//Observador
float camaraX   = -20;
float camaraY   = 10;
float camaraZ   = 20;

float radio     = 42;
float angulo    = 2.55;
float centroY   = 10;

GLUquadric* quad;

// Variables para calibrar los visores
bool calibrarVisores = false;
float anguloVisor    = 0;
int direccionVisor   = 1;
float velCalibracion = 1.2;

// Desplazamiento WALLE
bool iniciarAnimacion = false;
bool movReversa = false;
float desplaza = 50;

// Giro WALLE
bool giroWalle = false;
float anguloGiro = 0;
float topeGiro = 0;
float velGiro = 0.08;

// Animacion Rueda
float anguloRueda = 0;
float velRueda    = 0.1;
bool girarRuedas  = true;

// Animacion Cabeza
bool movCabeza = false;
bool movCabeza2 = false;
float anguloCabeza    = 0;
float velCabeza = 0.1;

// Animacion Caja
bool soltarCaja     = false;
bool cajaEnSuelo    = false;
bool cajaTermino    = false;
float cajaX         = -14.5;
float cajaY         = 12.8;
float cajaZ         = 0;
float rotRodarCaja  = 0;

// Variables del desastre
bool iniciarDesastre = false;
float posDesastreX   = -200;
float anguloDesastre = 0;

void loadTextureFromFile(const char* filename, int index){
    RgbImage theTextMap(filename);
    glGenTextures(1, &arregloTexturas[index]);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[index]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGB, theTextMap.GetNumCols(), theTextMap.GetNumRows(), 0, GL_RGB, GL_UNSIGNED_BYTE, theTextMap.ImageData());
}

void cargarImagenes(){
    loadTextureFromFile("texturas/suelo4.bmp", 0);
    loadTextureFromFile("texturas/suelo3.bmp", 1);
    loadTextureFromFile("texturas/basura1.bmp", 2); //monticulo1
    loadTextureFromFile("texturas/basura3.bmp", 3); //monticulo2
    loadTextureFromFile("texturas/basura5.bmp", 4); //torre1
    loadTextureFromFile("texturas/basura4.bmp", 5); //torre2
    loadTextureFromFile("texturas/fondo2.bmp", 6); //torre2
    loadTextureFromFile("texturas/desastre.bmp", 7);
    //espacios reservados
    loadTextureFromFile("texturas/frente.bmp",10);
    loadTextureFromFile("texturas/atras.bmp",11);
    loadTextureFromFile("texturas/derecha.bmp",12);
    loadTextureFromFile("texturas/izquierda.bmp",13);
    loadTextureFromFile("texturas/arriba.bmp",14);
    loadTextureFromFile("texturas/abajo.bmp",15);
    loadTextureFromFile("texturas/consola_walle.bmp",16);
    loadTextureFromFile("texturas/puerta2.bmp",17);
    loadTextureFromFile("texturas/ojo.bmp",18);
    loadTextureFromFile("texturas/centro_ojo1.bmp",19);
    loadTextureFromFile("texturas/brazo.bmp",20);
    loadTextureFromFile("texturas/centrorueda.bmp",21);
    loadTextureFromFile("texturas/puerta1.bmp",22);
    loadTextureFromFile("texturas/basura1.bmp",23);
}

void iniciarVentana(int w, int h){
    glViewport(0,0,w,h); //punto de vista
    glMatrixMode(GL_PROJECTION); // cambiar la forma en la que vemos la profundida
    glLoadIdentity();
    float aspect3d = ((float)w / (float)h);
    gluPerspective(60,aspect3d,1,300); // distancia a la que esta ubicado el enfoque del observador
}

void inicializarLuces(){
    GLfloat luz_ambiente[]  = {0.35, 0.35,0.35};
    GLfloat luz_difusa[]    = {0.5, 0.5,0.5};
    GLfloat luz_especular[]  = {0.3, 0.3,0.3};

    float posicionLuz[] = {0,70,60,1};

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luz_ambiente);
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz_ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz_difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luz_especular);
    glLightfv(GL_LIGHT0, GL_POSITION, posicionLuz);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);

    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

// Bloque con coordenadas de textura en todas sus caras
void bloqueTexturizado(float sx, float sy, float sz, int idTextura) {
    float hx = sx * 0.5;
    float hy = sy * 0.5;
    float hz = sz * 0.5;

    glColor3ub(255, 255, 255);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[idTextura]);
    glBegin(GL_QUADS);
        // Frente (+Z)
        //glNormal3f(0, 0, 1);
        glTexCoord2d(0, 0); glVertex3d(-hx, -hy, hz);
        glTexCoord2d(2, 0); glVertex3d( hx, -hy, hz);
        glTexCoord2d(2, 2); glVertex3d( hx,  hy, hz);
        glTexCoord2d(0, 2); glVertex3d(-hx,  hy, hz);

        // Atras (-Z)
        //glNormal3f(0, 0, -1);
        glTexCoord2d(2, 0); glVertex3d(-hx, -hy, -hz);
        glTexCoord2d(2, 2); glVertex3d(-hx,  hy, -hz);
        glTexCoord2d(0, 2); glVertex3d( hx,  hy, -hz);
        glTexCoord2d(0, 0); glVertex3d( hx, -hy, -hz);

        // Derecha (+X)
        //glNormal3f(1, 0, 0);
        glTexCoord2d(2, 0); glVertex3d(hx, -hy,  hz);
        glTexCoord2d(2, 2); glVertex3d(hx,  hy,  hz);
        glTexCoord2d(0, 2); glVertex3d(hx,  hy, -hz);
        glTexCoord2d(0, 0); glVertex3d(hx, -hy, -hz);

        // Izquierda (-X)
        //glNormal3f(-1, 0, 0);
        glTexCoord2d(0, 0); glVertex3d(-hx, -hy, -hz);
        glTexCoord2d(2, 0); glVertex3d(-hx, -hy,  hz);
        glTexCoord2d(2, 2); glVertex3d(-hx,  hy,  hz);
        glTexCoord2d(0, 2); glVertex3d(-hx,  hy, -hz);

        // Arriba (+Y)
        //glNormal3f(0, 1, 0);
        glTexCoord2d(0, 1); glVertex3d(-hx, hy, -hz);
        glTexCoord2d(0, 0); glVertex3d(-hx, hy,  hz);
        glTexCoord2d(1, 0); glVertex3d( hx, hy,  hz);
        glTexCoord2d(1, 1); glVertex3d( hx, hy, -hz);

        // Abajo (-Y)
        //glNormal3f(0, -1, 0);
        glTexCoord2d(0, 0); glVertex3d(-hx, -hy, -hz);
        glTexCoord2d(1, 0); glVertex3d( hx, -hy, -hz);
        glTexCoord2d(1, 1); glVertex3d( hx, -hy,  hz);
        glTexCoord2d(0, 1); glVertex3d(-hx, -hy,  hz);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

void suelo() {
    glColor3ub(214,214,214);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[0]);
    glBegin(GL_QUADS);
        glTexCoord2d(0, 8); glVertex3d(-100,0,-100);
        glTexCoord2d(8, 8); glVertex3d(100,0,-100);
        glTexCoord2d(8, 0); glVertex3d(100,0,100);
        glTexCoord2d(0, 0); glVertex3d(-100,0,100);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

// Camino base texturizado
void camino(float x, float z, float rotY, float largo) {
    glPushMatrix();
        glTranslated(x, 0.02, z);
        glRotated(rotY, 0, 1, 0);

        glPushMatrix();
            glTranslated(0.0, 0.02, 0.0);
            bloqueTexturizado(largo, 0.04, 3.2, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslated(0.0, 0.03, -1.75);
            bloqueTexturizado(largo, 0.06, 0.45, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslated(0.0, 0.03, 1.75);
            bloqueTexturizado(largo, 0.06, 0.45, 1);
        glPopMatrix();
    glPopMatrix();
}

// MONTICULO TIPO 1: escalonado ancho (3 bloques texturizados)
void monticulo1(float x, float z, float escala) {
    glPushMatrix();
        glTranslated(x, 0, z);
        glScaled(escala, escala, escala);

        glPushMatrix();
            glTranslated(0, 0.7, 0);
            bloqueTexturizado(7.2, 1.4, 6.8, 2);
        glPopMatrix();

        glPushMatrix();
            glTranslated(0.8, 1.8, -0.4);
            bloqueTexturizado(4.8, 1.2, 4.4, 2);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-0.6, 2.75, 0.4);
            bloqueTexturizado(2.5, 0.9, 2.5, 2);
        glPopMatrix();
    glPopMatrix();
}

// MONTICULO TIPO 2: alargado con loma inclinada (2 bloques texturizados)
void monticulo2(float x, float z, float rotY, float escala) {
    glPushMatrix();
        glTranslated(x, 0.0, z);
        glRotated(rotY, 0, 1, 0);
        glScaled(escala, escala, escala);

        glPushMatrix();
            glTranslated(0.0, 0.75, 0);
            bloqueTexturizado(8.2, 1.5, 5.4, 3);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-0.7, 2.0, 0.1);
            glRotated(7.0, 0, 0, 1);
            bloqueTexturizado(4.8, 1.1, 3.6, 3);
        glPopMatrix();
    glPopMatrix();
}

// TORRE TIPO 1: torre alta y mas ancha (3 bloques texturizados)
void torre1(float x, float z, float escalaXZ, float escalaY) {
    glPushMatrix();
        glTranslated(x, 0, z);
        glScaled(escalaXZ, escalaY, escalaXZ);

        // Base ancha
        glPushMatrix();
            glTranslated(0, 2.2, 0);
            bloqueTexturizado(6.4, 4.4, 6.4, 4);
        glPopMatrix();

        // Cuerpo alto
        glPushMatrix();
            glTranslated(0.2, 8.4, -0.2);
            bloqueTexturizado(5.2, 8, 5.2, 4);
        glPopMatrix();

        // Remate superior
        glPushMatrix();
            glTranslated(-0.25, 13.4, 0.2);
            bloqueTexturizado(3.6, 2, 3.6, 4);
        glPopMatrix();
    glPopMatrix();
}

// TORRE TIPO 2: torre gigante escalonada y ancha (3 bloques texturizados)
void torre2(float x, float z, float escalaXZ, float escalaY) {
    glPushMatrix();
        glTranslated(x, 0.0, z);
        glScaled(escalaXZ, escalaY, escalaXZ);

        // Base muy ancha
        glPushMatrix();
            glTranslated(0, 2, 0);
            bloqueTexturizado(8.4, 4, 8.4, 5);
        glPopMatrix();

        // Cuerpo intermedio ancho
        glPushMatrix();
            glTranslated(-0.3, 5.8, 0.25);
            bloqueTexturizado(6.4, 3.6, 6.4, 5);
        glPopMatrix();

        // Bloque superior
        glPushMatrix();
            glTranslated(0.35, 8.9, -0.25);
            bloqueTexturizado(4.4, 2.6, 4.4, 5);
        glPopMatrix();
    glPopMatrix();
}

void escenario() {
    suelo();

    // Camino principal (eje X) + dos extensiones laterales (eje Z) -> forma de cruz
    camino(  0, 0,  0, 140);
    camino(-35, 0, 90,  80);
    camino( 35, 0, 90,  80);

    // Monticulos tipo 1 repartidos en zonas libres (evitando la cruz)
    monticulo1(-70,  45, 2.2);
    monticulo1(-15,  55, 2.0);
    monticulo1( 15, -55, 2.1);
    monticulo1( 72, -48, 2.3);
    monticulo1(-80, -25, 1.9);
    monticulo1( 80,  25, 2.0);

    // Monticulos tipo 2 repartidos en zonas libres
    monticulo2(-55,  22,  25, 2.3);
    monticulo2( 55, -22, -20, 2.4);
    monticulo2(-18, -25,  15, 2.1);
    monticulo2( 18,  25, -30, 2.2);
    monticulo2(-65, -72,  10, 2.5);
    monticulo2( 65,  72, -15, 2.4);

    // Torres tipo 1 escaladas para el mapa grande
    torre1(-68, -52, 2.1, 2.0);
    torre1( 16, -78, 2.2, 2.3);
    torre1( 74,  52, 2.0, 2.1);
    torre1(-16,  78, 2.1, 2.2);
    torre1(-85,  65, 1.9, 1.8);

    // Torres tipo 2 escaladas para el mapa grande
    torre2(-18, -52, 2.3, 2.2);
    torre2( 58,  22, 2.2, 2.0);
    torre2(-58, -22, 2.1, 2.1);
    torre2( 18,  52, 2.3, 2.2);
    torre2( 85, -68, 2.0, 2.1);
}

void rueda(float posx, float posy, float posz, float tmn, float inv) {
    if (girarRuedas && iniciarAnimacion) {
        anguloRueda += velRueda;
        if (anguloRueda >= 360) {
            anguloRueda -= 360;
        }
    }
    // Interior
    glPushMatrix();
        glColor3ub(88, 88, 88);
        glTranslated(posx, posy, posz);
        glRotated(anguloRueda, 0, 0, 1);
        glutSolidTorus(2, tmn, 20, 20);
    glPopMatrix();

    // Exterior
    glPushMatrix();
        glColor3ub(22, 22, 22);
        glTranslated(posx, posy, posz);
        glRotated(anguloRueda, 0, 0, 1);
        glutWireTorus(2,tmn,30,30);
    glPopMatrix();

    // Disco texturizado lateral de la rueda
    glPushMatrix();
        glTranslated(posx, posy, posz+inv);
        glRotated(anguloRueda, 0, 0, 1);
        glColor3ub(124, 135, 138);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, arregloTexturas[21]);
        quad = gluNewQuadric();
        gluQuadricTexture(quad, 1);
        gluDisk(quad, 0, tmn, 30, 1);
        glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

// La una cara (del lado derecho) y se duplica para lo demas
void cara(float hx, float hy, float hz, int idTextura){
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[idTextura]);
    glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glTexCoord2d(0, 0); glVertex3d(-hx, -hy, hz);
        glTexCoord2d(1, 0); glVertex3d( hx, -hy, hz);
        glTexCoord2d(1, 1); glVertex3d( hx,  hy, hz);
        glTexCoord2d(0, 1); glVertex3d(-hx,  hy, hz);
    glEnd();
}

void cuerpo(){
    float hx = 7.5, hy = 5.5, hz = 5.0;

    glPushMatrix();
        glTranslated(0, 9.5, 0);
        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);

        cara(hx, hy, hz, 13); // Derecha

        glPushMatrix(); glRotated(180, 0, 1, 0); cara(hx, hy, hz, 12); glPopMatrix(); // Izquierda
        glPushMatrix(); glRotated( 90, 0, 1, 0); cara(hz, hy, hx, 11); glPopMatrix(); // Atras
        glPushMatrix(); glRotated(-90, 0, 1, 0); cara(hz, hy, hx, 10); glPopMatrix(); // Frente
        glPushMatrix(); glRotated(-90, 1, 0, 0); cara(hx, hz, hy, 14); glPopMatrix(); // Arriba
        glPushMatrix(); glRotated( 90, 1, 0, 0); cara(hx, hz, hy, 15); glPopMatrix(); // Abajo

        glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    // consola
    glPushMatrix();
        glTranslated(-8, 12.2, 0);

        glPushMatrix();
            glColor3ub(127, 105, 94);
            glScaled(0.1, 0.7, 1.5);
            glutSolidCube(5);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-0.27, 0, 0);
            glRotated(-90, 0, 1, 0);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            cara(3.75, 1.75, 0, 16);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    glPopMatrix();

    // puerta 1
    glPushMatrix();
        glTranslated(-8,7.3,0);

        glPushMatrix();
            glColor3ub(166, 95, 27);
            glScaled(0.1,1.1,1.5);
            glutSolidCube(5);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-0.27, 0, 0);
            glRotated(270, 0, 1, 0);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            cara(3.75, 2.75, 0, 22);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    glPopMatrix();


    // puerta 2
    glPushMatrix();
        glTranslated(8, 7.3, 0);

        glPushMatrix();
            glColor3ub(112, 95, 61);
            glScaled(0.1, 1.1, 1.5);
            glutSolidCube(5);
        glPopMatrix();

        glPushMatrix();
            glTranslated(0.27, 0, 0);
            glRotated(90, 0, 1, 0);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            cara(3.75, 2.75, 0, 17);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    glPopMatrix();

}

void soporte(){
    // soporte principal - pieza 0
    glPushMatrix();
        glColor3ub(120, 81, 20);
        glTranslated(0,16.9,0);
        glRotated(90,1,0,0);
        glRotated(10,0,1,0);
        gluCylinder(gluNewQuadric(), 0.8, 0.8, 2, 50, 50);
    glPopMatrix();
    glPushMatrix();
        glTranslated(0,16.8,0);
        glRotated(90,1,0,0);
        glRotated(10,0,1,0);
        gluDisk(gluNewQuadric(), 0, 0.8, 50, 50);
    glPopMatrix();
    glPushMatrix();
        glColor3ub(47, 51, 52);
        glTranslated(0.3, 15.1, 0);
        glutSolidSphere(0.9,20,20);
    glPopMatrix();

    // pieza 1
    glPushMatrix();
        glColor3ub(180, 125, 30);
        glTranslated(-1.8,18.8,0);
        glRotated(90,1,0,0);
        glRotated(40,0,1,0);;
        gluCylinder(gluNewQuadric(), 0.5, 0.5, 3, 50, 50);
    glPopMatrix();
    glPushMatrix();
        glColor3ub(47, 51, 52);
        glTranslated(-2, 19.3, 0);
        glutSolidSphere(0.8,20,20);
    glPopMatrix();

    //pieza 2
    glPushMatrix();
        glColor3ub(180, 125, 30);
        glTranslated(0.9,21.9,0);
        glRotated(90,1,0,0);
        glRotated(-50,0,1,0);
        gluCylinder(gluNewQuadric(), 0.5, 0.5, 3.5, 50, 50);
    glPopMatrix();
    glPushMatrix();
        glColor3ub(47, 51, 52);
        glTranslated(0.8, 22.0, 0);
        glutSolidSphere(0.8,20,20);
    glPopMatrix();
}

void brazo(float posy, float posz, float rot, float ladoExternoZ){
    glPushMatrix();
        glTranslated(-4.0, posy, posz);
        glRotated(rot,0,0,1);

        // Cubo del brazo
        glPushMatrix();
            glColor3ub(66, 59, 57);
            glScaled(7,1.1,1);
            glutSolidCube(1);
        glPopMatrix();

        // Lienzo externo
        glPushMatrix();
            glTranslated(0, 0, ladoExternoZ);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, arregloTexturas[20]);
            glBegin(GL_QUADS);
                glNormal3f(0, 0, ladoExternoZ);
                glTexCoord2d(0, 0); glVertex3d(-3.2, -0.45, 0);
                glTexCoord2d(1, 0); glVertex3d( 3.2, -0.45, 0);
                glTexCoord2d(1, 1); glVertex3d( 3.2,  0.45, 0);
                glTexCoord2d(0, 1); glVertex3d(-3.2,  0.45, 0);
            glEnd();
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    glPopMatrix();

    glPushMatrix();
        glColor3ub(94, 64, 16);
        glTranslated(-1.0, 13, posz);
        glutSolidSphere(1,20,20);
    glPopMatrix();
}

void calibracionVisores(){
    float anguloObjetivo = calibrarVisores ? -25 : 0;

    if(anguloVisor < anguloObjetivo){
        anguloVisor += velCalibracion;
        if(anguloVisor > anguloObjetivo){
            anguloVisor = anguloObjetivo;
        }
    } else if(anguloVisor > anguloObjetivo){
        anguloVisor -= velCalibracion;
        if(anguloVisor < anguloObjetivo){
            anguloVisor = anguloObjetivo;
        }
    }
}

void visor(float posx, float trx, float inv){
    glPushMatrix();
        glColor3ub(97, 100, 102);
        glTranslated(posx, 1, 1);
        glRotated(anguloVisor*inv, 0, 1, 0);
        glRotated(90, 1, 0, 0);
        glScaled(1,1,1.5);
        gluCylinder(gluNewQuadric(), 0.9, 0.9, 2.2, 30, 30);

        // front
        glPushMatrix();
            glColor3ub(97, 100, 102);
            glTranslated(0.0, 0.0, 2.21);
            gluDisk(gluNewQuadric(), 0, 0.9, 20, 20);
        glPopMatrix();

        // back
        glPushMatrix();
            glColor3ub(47, 51, 52);
            glTranslated(0.0, 0.0, 0);
            gluDisk(gluNewQuadric(), 0, 0.9, 20, 20);
        glPopMatrix();

        // punta
        glPushMatrix();
            glColor3ub(97, 100, 102);
            glTranslated(trx, -0.45, 1.1);
            glScaled(1,1,2.4);
            glutSolidCube(0.9);
        glPopMatrix();

        // Circulo grande del ojo
        glPushMatrix();
            glTranslated(0.0, 0.0, 2.24);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, arregloTexturas[18]);
            quad = gluNewQuadric();
            gluQuadricTexture(quad, 1);
            gluDisk(quad, 0.0, 0.78, 30, 1);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // Iris pequeno en el centro del ojo
        glPushMatrix();
            glTranslated(0, 0, 2.27);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, arregloTexturas[19]);
            quad = gluNewQuadric();
            gluQuadricTexture(quad, 1);
            gluDisk(quad, 0.0, 0.35, 30, 1);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    glPopMatrix();
}

void moverCabeza(){
    float anguloTope = -90; // tope hasta donde llegua el mov de cabeza

    if(movCabeza2){
        anguloTope = 90; // funciona como switch para cambiar de lado
    }

    float anguloObjetivo = movCabeza ? anguloTope : 0;

    if(anguloCabeza < anguloObjetivo){
        anguloCabeza += velCabeza;
        if(anguloCabeza > anguloObjetivo){
            anguloCabeza = anguloObjetivo;
        }
    } else if(anguloCabeza > anguloObjetivo){
        anguloCabeza -= velCabeza;
        if(anguloCabeza < anguloObjetivo){
            anguloCabeza = anguloObjetivo;
        }
    }
}

void cabeza(){
    glPushMatrix();
        // conf
        glTranslated(0, 25, 0);
        glRotated(90,1,0,0);
        glRotated(-90,0,0,1);
        glScaled(2,2,2);

        // visor
        visor(1, -0.45,1);
        visor(-1, 0.45,-1);

        // union
        glPushMatrix();
            glColor3ub(67, 71, 72);
            glTranslated(0, -1, 0.8);
            glRotated(90,0,0,1);
            glScaled(2.4, 0.7, 0.9);
            glutSolidCube(1.0);
        glPopMatrix();
    glPopMatrix();
}

void MiCabeza(){
    glPushMatrix();
        glRotated(anguloCabeza,0,1,0);
        cabeza();
    glPopMatrix();
}

void pinza(float posy1, float posy2, float posz, float rotp){
    glPushMatrix();
        glColor3ub(100, 90, 80);
        glTranslated(-12.7, posy1, posz);
        glRotated(rotp*-1,0,0,1);
        glScaled(0.1, 0.7, 0.5);
        glutSolidCube(2);
    glPopMatrix();

    glPushMatrix();
        glColor3ub(100, 90, 80);
        glTranslated(-12.7, posy2, posz);
        glRotated(rotp,0,0,1);
        glScaled(0.1, 0.7, 0.5);
        glutSolidCube(2);
    glPopMatrix();
}

void mano(float posy,float posz, float rot, float posmy){
    //extencion
    glPushMatrix();
        glColor3ub(100, 90, 80);
        glTranslated(-9.5, posy, posz);
        glRotated(rot, 0,0,1);
        glScaled(2.4, 0.4, 0.4);
        glutSolidCube(2);
    glPopMatrix();

    //munieca
    glPushMatrix();
        glColor3ub(47, 51, 52);
        glTranslated(-12, posmy, posz);
        glutSolidSphere(0.7,20,20);
    glPopMatrix();
}

void animacionCaja(){
    if(soltarCaja && !cajaTermino){
        if(!cajaEnSuelo){
            cajaY -= 0.1;
            if(cajaY <= 5){
                cajaY = 5;
                cajaEnSuelo = true;
            }
        }
        else {
            rotRodarCaja += 1.5;
            cajaX -= 0.02;
            if(rotRodarCaja >= 180){
                rotRodarCaja = 180;
                cajaTermino = true;
            }
        }
    }
}

void caja(){
    float hx = 5, hy = 5, hz = 5;

    glPushMatrix();
        glTranslated(cajaX, cajaY, cajaZ);
        glRotated(rotRodarCaja, 0, 0, 1);

        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);

        cara(hx, hy, hz, 23); // Frente
        glPushMatrix(); glRotated(180, 0, 1, 0); cara(hx, hy, hz, 23); glPopMatrix(); // Atras
        glPushMatrix(); glRotated( 90, 0, 1, 0); cara(hz, hy, hx, 23); glPopMatrix(); // Derecha
        glPushMatrix(); glRotated(-90, 0, 1, 0); cara(hz, hy, hx, 23); glPopMatrix(); // Izquierda
        glPushMatrix(); glRotated(-90, 1, 0, 0); cara(hx, hz, hy, 23); glPopMatrix(); // Arriba
        glPushMatrix(); glRotated( 90, 1, 0, 0); cara(hx, hz, hy, 23); glPopMatrix(); // Abajo

        glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void cajaEstatica(){
    float hx = 5, hy = 5, hz = 5;

    glPushMatrix();
        glTranslated(-45, 2.5, -7);
        glScaled(0.5,0.5,0.5);

        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);

        cara(hx, hy, hz, 23); // Frente
        glPushMatrix(); glRotated(180, 0, 1, 0); cara(hx, hy, hz, 23); glPopMatrix(); // Atras
        glPushMatrix(); glRotated( 90, 0, 1, 0); cara(hz, hy, hx, 23); glPopMatrix(); // Derecha
        glPushMatrix(); glRotated(-90, 0, 1, 0); cara(hz, hy, hx, 23); glPopMatrix(); // Izquierda
        glPushMatrix(); glRotated(-90, 1, 0, 0); cara(hx, hz, hy, 23); glPopMatrix(); // Arriba
        glPushMatrix(); glRotated( 90, 1, 0, 0); cara(hx, hz, hy, 23); glPopMatrix(); // Abajo

        glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void walle(){
    animacionCaja();
    calibracionVisores();
    moverCabeza();

    caja();

    rueda(5.0, 5.1, -7.0, 3.0,-1.8);
    rueda(-5.0, 4.1, 7.0, 2.0,1.8);
    rueda(-5.0, 4.1, -7.0, 2.0,-1.8);
    rueda(5.0, 5.1, 7.0, 3.0,1.8);

    cuerpo();
    brazo(13,5.7,0,0.52);
    brazo(12.4,-5.7,15,-0.52);

    soporte();
    MiCabeza();

    mano(13,5.7,0,13);
    mano(12,-5.7,-15,12.7);
    pinza(12.3,14,5.7,40);
    pinza(11.8,13.5,-5.7,40);
}

void MiWalle(){

    float inv = 1;

    if(movReversa){
        inv = -1;
    }

    if(iniciarAnimacion){
        desplaza -= 0.05 * inv;
    }

    if(giroWalle){
        anguloGiro += velGiro;
        if(anguloGiro >= topeGiro){
            anguloGiro = topeGiro;
            giroWalle = false;

            if(anguloGiro >= 360){
                anguloGiro = 0;
                topeGiro = 0;
            }
        }
    }

    glPushMatrix();
        glTranslated(desplaza,0,0);
        glScaled(0.5,0.5,0.5);
        glRotated(-anguloGiro,0,1,0);
        walle();
    glPopMatrix();
}

void desastre(){
    if(iniciarDesastre){
        if(posDesastreX < 100){
            posDesastreX += 0.02; // Avance muy lento por el escenario
        }
        anguloDesastre += 0.2; // Giro muy lento continuo
        if(anguloDesastre >= 360){
            anguloDesastre -= 360;
        }
    }

    glPushMatrix();
        glTranslated(posDesastreX, 18, 0);
        glRotated(90, 0, 1, 0);
        glRotated(anguloDesastre, 0, 0, 1);

        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);
        cara(165, 165, 0, 7);
        glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void fondo(){
    glPushMatrix();
        glDisable(GL_LIGHTING); // Evita que la luz oscurezca la mitad del cielo
        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, arregloTexturas[6]);

        glRotated(-90, 1, 0, 0); // Endereza los polos de la esfera hacia arriba/abajo
        glRotated(90, 0, 0, 1); // Endereza los polos de la esfera hacia arriba/abajo
        quad = gluNewQuadric();
        gluQuadricTexture(quad, 1);
        gluSphere(quad, 165, 40, 40);

        glDisable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

void dibujar(){
    inicializarLuces();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    //gluLookAt(camaraX, CamaraY, CamaraZ, 0,0,0,0,1,0);
    gluLookAt(radio * cos(angulo),camaraY,radio * sin(angulo),0,centroY,0,0,1,0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    glClearColor(195/255.0, 151/255.0, 126/255.0,1);

    fondo();
    cajaEstatica();
    MiWalle();
    escenario();
    desastre();

    glutSwapBuffers();
}

void timer(int t){
    glutPostRedisplay();
    glutTimerFunc(5,timer,0);
}

void teclado(unsigned char key, int x, int y){
    switch(key){
        case 'n':
            radio -= 0.5;
            break;
        case 'm':
            radio += 0.5;
            break;
        case 'j':
            centroY -= 0.5;
            break;
        case 'k':
            centroY += 0.5;
            break;
        case 'v':
            calibrarVisores = !calibrarVisores;
            break;
        case 'p':
            iniciarAnimacion = !iniciarAnimacion;
            break;
        case 'o':
            movCabeza = !movCabeza;
            break;
        case 'i':
            movCabeza2 = !movCabeza2;
            break;
        case '1':
            soltarCaja = true;
            break;
        case '2':
            if(!giroWalle){
                topeGiro += 90;
                giroWalle = true;
            }
            break;
        case '3':
            movReversa = !movReversa;
            break;
        case '4':
            iniciarDesastre = !iniciarDesastre;
            break;
    }
}

void teclado_especial(int tecla, int x, int y){
    //cout<<tecla<<endl;
    switch(tecla){
        case 100:
            angulo += 0.3;
            break;
        case 101:
            camaraY += 0.5;
            break;
        case 102:
            angulo -= 0.3;
            break;
        case 103:
            camaraY -= 0.5;
            break;
    }
}

int main(int argc, char* argv[]){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);
    glutInitWindowSize(1420, 880);
    glutInitWindowPosition(0,0);
    glutCreateWindow("PROYECTO FINAL : WALL-E");
    cargarImagenes();
    glutReshapeFunc(iniciarVentana);
    glutDisplayFunc(dibujar);
    glutTimerFunc(0,timer,0);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclado_especial);
    glutMainLoop();
    return 0;
}

