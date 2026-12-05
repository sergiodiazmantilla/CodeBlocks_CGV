#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "RgbImage/RgbImage.h"

using namespace std;

GLuint arregloTexturas[25];

//Observador
float camaraX   = 40;
float camaraY   = 40;
float camaraZ   = -10;

float radio = 42;
float angulo = 2.55;
float centroX = 0;
float centroY = 40;
float centroZ = 0;
float movimientoCamara = 0.5;
float inclinacion = 0;

GLUquadric* quad;

// Variables para calibrar los visores
bool calibrarVisores = false;
float anguloVisor    = 0;
int direccionVisor   = 1;
float velCalibracion = 1.2;

// Desplazamiento WALLE
bool iniciarAnimacion = false;
bool movReversa = false;
float desplaza = 80; // 80 para el walle estatico y 50 para la primera parte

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

// Variables de los portales
bool abrirPortal1  = false;
float escalaPortal1 = 0;

bool abrirPortal2  = false;
float escalaPortal2 = 0;

float velPortal    = 0.03; // Velocidad de apertura
float giroPortal   = 0;

// Animacion EVA (descenso)
bool iniciarDescensoEva = false;
float posYEva           = 150; // Inicia arriba
float destinoYEva       = 4;  // Altura final al descender
float velDescensoEva    = 0.25;

// Giro conjunto WALL-E + EVA
bool girarConjunto      = false;
float anguloConjunto    = 0;
float velConjunto       = 0.6;

// Elevacion conjunta WALL-E + EVA
bool elevarConjunto     = false;
float alturaConjunto    = 0;
float topeElevacion     = 80;
float velElevacion      = 0.2;

//NAVE
// Desplazamiento de la NAve
float velocidadNave = 1;
float desplazaNave = -50;
bool iniciarNave = false;
float escalaPropulsor = 1;
bool encogiendoPropulsor = true;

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
    loadTextureFromFile("texturas/suelo4.bmp", 0); //principal
    loadTextureFromFile("texturas/suelo3.bmp", 1); //camino
    loadTextureFromFile("texturas/basura1.bmp", 2); //monticulo1
    loadTextureFromFile("texturas/basura3.bmp", 3); //monticulo2
    loadTextureFromFile("texturas/basura5.bmp", 4); //torre1
    loadTextureFromFile("texturas/basura4.bmp", 5); //torre2
    loadTextureFromFile("texturas/fondo2.bmp", 6); //fondo escenario simulacion
    loadTextureFromFile("texturas/desastre.bmp", 7);
    loadTextureFromFile("texturas/portal.bmp", 8);
    loadTextureFromFile("texturas/propulsor.bmp", 9);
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
    //texturas extras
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

        glTexCoord2d(0, 0); glVertex3d(-hx, -hy, hz);
        glTexCoord2d(2, 0); glVertex3d( hx, -hy, hz);
        glTexCoord2d(2, 2); glVertex3d( hx,  hy, hz);
        glTexCoord2d(0, 2); glVertex3d(-hx,  hy, hz);

        glTexCoord2d(2, 0); glVertex3d(-hx, -hy, -hz);
        glTexCoord2d(2, 2); glVertex3d(-hx,  hy, -hz);
        glTexCoord2d(0, 2); glVertex3d( hx,  hy, -hz);
        glTexCoord2d(0, 0); glVertex3d( hx, -hy, -hz);

        glTexCoord2d(2, 0); glVertex3d(hx, -hy,  hz);
        glTexCoord2d(2, 2); glVertex3d(hx,  hy,  hz);
        glTexCoord2d(0, 2); glVertex3d(hx,  hy, -hz);
        glTexCoord2d(0, 0); glVertex3d(hx, -hy, -hz);

        glTexCoord2d(0, 0); glVertex3d(-hx, -hy, -hz);
        glTexCoord2d(2, 0); glVertex3d(-hx, -hy,  hz);
        glTexCoord2d(2, 2); glVertex3d(-hx,  hy,  hz);
        glTexCoord2d(0, 2); glVertex3d(-hx,  hy, -hz);

        glTexCoord2d(0, 1); glVertex3d(-hx, hy, -hz);
        glTexCoord2d(0, 0); glVertex3d(-hx, hy,  hz);
        glTexCoord2d(1, 0); glVertex3d( hx, hy,  hz);
        glTexCoord2d(1, 1); glVertex3d( hx, hy, -hz);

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
            glTranslated(0, 0.02, 0);
            bloqueTexturizado(largo, 0.04, 3.2, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslated(0, 0.03, -1.75);
            bloqueTexturizado(largo, 0.06, 0.45, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslated(0, 0.03, 1.75);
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
            glTranslated(-0.7, 2, 0.1);
            glRotated(7, 0, 0, 1);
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

    // Camino principal (eje X) + dos extensiones laterales
    camino(  0, 0,  0, 140);
    camino(-35, 0, 90,  80);
    camino( 35, 0, 90,  80);

    // Monticulos tipo 1 repartidos en zonas libres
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

    // Torres tipo 1
    torre1(-68, -52, 2.1, 2.0);
    torre1( 16, -78, 2.2, 2.3);
    torre1( 74,  52, 2.0, 2.1);
    torre1(-16,  78, 2.1, 2.2);
    torre1(-85,  65, 1.9, 1.8);

    // Torres tipo 2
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
            glTranslated(0, 0, 0);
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
            glTranslated(0, 0, 2.24);
            glColor3ub(255, 255, 255);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, arregloTexturas[18]);
            quad = gluNewQuadric();
            gluQuadricTexture(quad, 1);
            gluDisk(quad, 0, 0.78, 30, 1);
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
            gluDisk(quad, 0, 0.35, 30, 1);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    glPopMatrix();
}

void moverCabeza(){
    float anguloTope = -90; // tope hasta donde llegua el mov de cabeza

    if(movCabeza2){
        anguloTope = 90; // switch para cambiar de lado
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
            posDesastreX += 0.02;
        }
        anguloDesastre += 0.2;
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
        glDisable(GL_LIGHTING);
        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, arregloTexturas[6]);

        glRotated(-90, 1, 0, 0);
        glRotated(90, 0, 0, 1);
        quad = gluNewQuadric();
        gluQuadricTexture(quad, 1);
        gluSphere(quad, 165, 40, 40);

        glDisable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

void actualizarPortales(){
    // Portal 1 (tecla 5)
    float obj1 = abrirPortal1 ? 1 : 0;
    if(escalaPortal1 < obj1){
        escalaPortal1 += velPortal;
        if(escalaPortal1 > obj1) escalaPortal1 = obj1;
    } else if(escalaPortal1 > obj1){
        escalaPortal1 -= velPortal;
        if(escalaPortal1 < obj1) escalaPortal1 = obj1;
    }

    // Portal 2 (tecla 6)
    float obj2 = abrirPortal2 ? 1 : 0;
    if(escalaPortal2 < obj2){
        escalaPortal2 += velPortal;
        if(escalaPortal2 > obj2) escalaPortal2 = obj2;
    } else if(escalaPortal2 > obj2){
        escalaPortal2 -= velPortal;
        if(escalaPortal2 < obj2) escalaPortal2 = obj2;
    }

    // Giro
    giroPortal += 0.8;
    if(giroPortal >= 360) giroPortal -= 360;
}

void dibujarPortal(float x, float y, float z, float radioMax, float escala, float rotY, float rotX){
    if(escala <= 0.001f) return;

    glPushMatrix();
        glDisable(GL_LIGHTING);
        glTranslated(x, y, z);
        glScaled(escala, escala, escala);
        glRotated(rotY, 0, 1, 0);
        glRotated(rotX, 1, 0, 0);
        glRotated(giroPortal, 0, 0, 1);

        glColor3ub(255, 255, 255);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, arregloTexturas[8]);

        quad = gluNewQuadric();
        gluQuadricTexture(quad, 1);
        gluDisk(quad, 0.0, radioMax, 40, 1);

        glDisable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

void portales(){
    actualizarPortales();
    dibujarPortal(80, 80, -90, 20, escalaPortal1, 0, 0);
    dibujarPortal(80, 80,  90, 20, escalaPortal2, 180, 0);
}

// NAVE
// Dibujar una esfera escalada
void esfera(float x, float y, float z,float sx, float sy, float sz,float r, float g, float b) {
    glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(sx, sy, sz);
        glColor3f(r, g, b);
        glutSolidSphere(1, 32, 32);
    glPopMatrix();
}

// Dibujar un cubo escalado
void cubo(float x, float y, float z,float sx, float sy, float sz,float r, float g, float b) {
    glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(sx, sy, sz);
        glColor3f(r, g, b);
        glutSolidCube(1.0);
    glPopMatrix();
}

// Cilindro orientado horizontalmente
void cilindroHorizontal(float x, float y, float z, float radio, float altura,float r, float g, float b) {
    glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(90, 0, 1, 0);
        glColor3f(r, g, b);
        GLUquadric* cilindro = gluNewQuadric();
        gluQuadricNormals(cilindro, GLU_SMOOTH);
        gluCylinder(cilindro, radio, radio, altura, 24, 8);
        gluDeleteQuadric(cilindro);
    glPopMatrix();
}

void cuerpoNave() {
    // Estructura principal
    esfera(0, 0, 0, 2.7, 1.05, 0.75,0.78, 0.82, 0.88);

    // Parte inferior oscura
    esfera(-0.1, 0, -0.38, 2.45, 0.92, 0.40,0.30, 0.35, 0.42);

    // Cubierta superior
    esfera(-0.25, 0, 0.48, 2.15, 0.90, 0.30,0.90, 0.93, 0.98);

    // Cabina frontal
    esfera(1.85, 0, 0.52, 0.85, 0.77, 0.38,0.05, 0.30, 0.65);

    // Brillo de la cabina
    esfera(2.05, 0, 0.73, 0.48, 0.56, 0.13,0.15, 0.65, 0.95);

    // Ventanas laterales
    for (int lado = -1; lado <= 1; lado += 2) {

        for (int i = 0; i < 4; i++) {
            esfera(0.4 - i * 0.65,lado * 0.91,0.30,0.22, 0.055, 0.16,0.05, 0.55, 0.90);
        }
    }
}

void alas() {
    for (int lado = -1; lado <= 1; lado += 2) {
        // Ala principal
        cubo(-0.5, lado * 1.45, -0.05,2.1, 1.0, 0.13,0.68, 0.73, 0.82);

        // Punta del ala
        esfera(-0.5, lado * 1.95, -0.05,0.65, 0.25, 0.10,0.25, 0.38, 0.55);

        // Luces de las alas
        esfera(-0.5, lado * 2.05, 0.08,0.13, 0.13, 0.13,0.0, 0.85, 1.0);
    }
}

void animarPropulsor(){
    /*
    if(!iniciarNave){
        escalaPropulsor = 1;
        return;
    }
    */
    float velocidadPulso = 0.14; // Ajusta velocidad de encoge y vuelve
    if(encogiendoPropulsor){
        escalaPropulsor -= velocidadPulso;
        if(escalaPropulsor <= 0.45){
            escalaPropulsor = 0.45;
            encogiendoPropulsor = false;
        }
    } else {
        escalaPropulsor += velocidadPulso;
        if(escalaPropulsor >= 1.15){
            escalaPropulsor = 1.15;
            encogiendoPropulsor = true;
        }
    }
}

void conoPropulsion(float x, float y, float z){
    glPushMatrix();
        glDisable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, arregloTexturas[9]);

        glColor3f(1, 1, 1);
        glTranslatef(x, y, z);
        glRotatef(-90, 0, 1, 0); // Apunta el cono hacia atrás (-X)
        glScalef(1, 1, escalaPropulsor); // Encoge y vuelve rápido en su largo

        GLUquadric* cono = gluNewQuadric();
        gluQuadricTexture(cono, GL_TRUE);
        gluQuadricNormals(cono, GLU_SMOOTH);
        gluCylinder(cono, 0.26, 0.05, 1.2, 24, 8);

        gluDeleteQuadric(cono);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

void motores() {
    for (int lado = -1; lado <= 1; lado += 2) {
        for (int nivel = 0; nivel < 2; nivel++) {

            float z = (nivel == 0) ? 0.30 : -0.35;
            float y = lado * 0.58;

            // Carcasa del motor
            cilindroHorizontal(-3.1, y, z, 0.30, 0.85, 0.38, 0.43, 0.52);

            // Cono texturizado animado en vez de la esfera
            conoPropulsion(-3.1f, y, z);

            // Anillo exterior
            glPushMatrix();
                glTranslatef(-3.12, y, z);
                glRotatef(90, 0, 1, 0);
                glColor3f(0.15, 0.55, 0.95);
                glutSolidTorus(0.055, 0.31, 12, 24);
            glPopMatrix();
        }
    }
}

void soportes() {
    for (int lado = -1; lado <= 1; lado += 2) {
        // Patas
        cubo(-0.6, lado * 0.65, -0.82, 0.16, 0.16, 0.75,0.30, 0.34, 0.40);
        // Bases
        esfera(-0.6, lado * 0.65, -1.18, 0.38, 0.30, 0.10,0.12, 0.16, 0.22);
    }
}

void detalles() {

    // Antenas superiores
    cilindroHorizontal(0, 0, 0,0.07, 0.01,0.30, 0.35, 0.40);
    esfera(-1.0, 0, 0.85,0.12, 0.12, 0.12,0.0, 0.85, 1.0);

    // Luces de navegacion
    esfera(2.2, 0.65, 0.10,0.12, 0.12, 0.12,0.0, 1.0, 1.0);
    esfera(2.2, -0.65, 0.10,0.12, 0.12, 0.12,1.0, 0.15, 0.15);

    // Franja decorativa lateral
    for (int lado = -1; lado <= 1; lado += 2) {
        cubo(-0.5, lado * 1.02, -0.10,2.0, 0.035, 0.08,0.05, 0.55, 0.90);
    }
}

void Nave() {
    glPushMatrix();
        glTranslated(80, 80, -145);
        glScaled(8,8,8);
        glRotated(-90,1,0,0);
        glRotated(-90,0,0,1);

        cuerpoNave();
        alas();
        motores();
        soportes();
        detalles();
    glPopMatrix();
}

void MiNave(){
    glPushMatrix();
        if(iniciarNave){
            desplazaNave += 0.2;
        }

        glTranslated(0,0,desplazaNave);
        Nave();
    glPopMatrix();
    animarPropulsor();
}

// PERSONAJE EVA
// esfera base - con diferentes proporciones
void esferaEva(float x, float y, float z,float sx, float sy, float sz,float r, float g, float b) {
    glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(sx, sy, sz);
        glColor3f(r, g, b);
        glutSolidSphere(1.0, 25, 25);
    glPopMatrix();
}

// Cuerpo EVA
void cuerpoEva() {
    // Cuerpo blanco
    esferaEva(0, 2.7, 0,0.85, 1.55, 0.65,0.90, 0.93, 0.97);
    // Parte inferior
    esferaEva(0, 1.5, 0,0.55, 0.65, 0.52,0.88, 0.92, 0.96);
}


// Dibuja la cabeza y los ojos
void cabezaEva() {
    // Cabeza
    esferaEva(0, 4.7, 0,1.05, 0.90, 0.80,0.94, 0.96, 0.99);
    // Borde del visor
    esferaEva(0, 4.65, 0.66,0.87, 0.53, 0.16,0.35, 0.47, 0.58);
    // Visor oscuro
    esferaEva(0, 4.65, 0.76,0.79, 0.45, 0.12,0.01, 0.04, 0.12);
    // Ojos
    esferaEva(-0.34, 4.67, 0.87,0.19, 0.23, 0.07,0, 0.70, 0.95);
    esferaEva(0.34, 4.67, 0.87,0.19, 0.23, 0.07,0, 0.70, 0.95);
}


// Dibuja los brazos
void brazosEva() {
    // Brazo izquierdo
    glPushMatrix();
        glTranslatef(-1.0, 3.0, 0);
        glRotatef(-12, 0, 0, 1);
        glScalef(0.24, 0.90, 0.30);
        glColor3f(0.90, 0.94, 0.98);
        glutSolidSphere(1.0, 20, 20);
    glPopMatrix();

    // Brazo derecho
    glPushMatrix();
        glTranslatef(1.0, 3.0, 0);
        glRotatef(12, 0, 0, 1);
        glScalef(0.24, 0.90, 0.30);
        glColor3f(0.90, 0.94, 0.98);
        glutSolidSphere(1.0, 20, 20);
    glPopMatrix();
}


// Personaje completo
void dibujarEva() {

    glPushMatrix();
        cuerpoEva();
        cabezaEva();
        brazosEva();
    glPopMatrix();
}

void eva(){
    if(iniciarDescensoEva){
        if(posYEva > destinoYEva){
            posYEva -= velDescensoEva;
            if(posYEva < destinoYEva) posYEva = destinoYEva;
        }
    } else {
        // Si se desactiva sube
        if(posYEva < 45){
            posYEva += velDescensoEva;
            if(posYEva > 45) posYEva = 45;
        }
    }

    //EVA
    glPushMatrix();
        glColor3ub(235, 240, 245);
        glTranslated(10, posYEva, 0);
        glRotated(-90,0,1,0);
        glScaled(5,5,5);
        dibujarEva();
    glPopMatrix();
}

void giroPersonajes(){
    if(girarConjunto){
        anguloConjunto += velConjunto;
        if(anguloConjunto >= 360){
            anguloConjunto -= 360;
        }
    }
    glRotated(anguloConjunto, 0, 1, 0);
}

void elevacionPersonajes(){
    float objetivoElev = elevarConjunto ? topeElevacion : 0;

    if(alturaConjunto < objetivoElev){
        alturaConjunto += velElevacion;
        if(alturaConjunto > objetivoElev) alturaConjunto = objetivoElev;
    } else if(alturaConjunto > objetivoElev){
        alturaConjunto -= velElevacion;
        if(alturaConjunto < objetivoElev) alturaConjunto = objetivoElev;
    }

    glTranslated(0, alturaConjunto, 0);
}

void personajesJuntos(){
    glPushMatrix();
        // Posicion en el escenario y elevacion conjunta - paquete
        glTranslated(desplaza, 0, 0);
        elevacionPersonajes();

        // Giro sobre su propio eje
        giroPersonajes();
        glScaled(0.5, 0.5, 0.5);

        // WALL-E y EVA dentro del mismo sistema de coordenadas

        glPushMatrix();
            glRotated(180,0,1,0);
            walle();
        glPopMatrix();
        eva();
    glPopMatrix();
}

void dibujar(){
    inicializarLuces();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    //gluLookAt(camaraX, camaraY, camaraZ, centroX, 0, centroZ,0,1,0);
    //gluLookAt(radio * cos(angulo), camaraY, radio * sin(angulo),0,centroY,0,0,1,0);
    gluLookAt(centroX + radio * cos(angulo),camaraY + inclinacion,centroZ + radio * sin(angulo),centroX,centroY,centroZ,0, 1, 0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    glClearColor(195/255.0, 151/255.0, 126/255.0,1);

    fondo();
    cajaEstatica();
    MiWalle(); // Activar caja() y animacionCaja() dentro de walle()
    escenario();
    desastre();
    portales();
    //personajesJuntos();
    MiNave();

    glutSwapBuffers();
}

void timer(int t){
    glutPostRedisplay();
    glutTimerFunc(20,timer,0);
}

void teclado(unsigned char key, int x, int y){
    //cout<<"camaraX: "<<camaraX<<"  camaraY: "<<camaraY<<"  camaraz: "<<camaraZ<<"  radio: "<<radio<<"  angulo: "<<angulo<<"  centroY: "<<centroY<<endl;
    switch(key){
        // Subir y bajar
        case 'w':
            camaraY += movimientoCamara;
            centroY += movimientoCamara;
            break;

        case 's':
            camaraY -= movimientoCamara;
            centroY -= movimientoCamara;
            break;

        // Acercar y alejar
        case '+':
            radio -= 1.0;
            if(radio < 5) radio = 5;
            break;

        case '-':
            radio += 1.0;
            break;

        // Rotación de cámara
        case 'a':
            angulo += 0.05;
            break;

        case 'd':
            angulo -= 0.05;
            break;

        // animaciones del proyecto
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
        case 'u':
            iniciarNave = !iniciarNave;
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
        case '5':
            abrirPortal1 = !abrirPortal1;
            break;
        case '6':
            abrirPortal2 = !abrirPortal2;
            break;
        case '7':
            iniciarDescensoEva = !iniciarDescensoEva;
            break;
        case '8':
            girarConjunto = !girarConjunto;
            break;
        case '9':
            elevarConjunto = !elevarConjunto;
            break;

    }
}

void teclado_especial(int tecla, int x, int y) {
    switch(tecla) {
        case 100:
            camaraX -= movimientoCamara;
            centroX -= movimientoCamara;
            break;

        case 101:
            camaraX += movimientoCamara;
            centroX += movimientoCamara;
            break;

        case 102:
            camaraZ += movimientoCamara;
            centroZ += movimientoCamara;
            break;

        case 103:
            camaraZ -= movimientoCamara;
            centroZ -= movimientoCamara;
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

