#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "RgbImage/RgbImage.h"

using namespace std;

GLuint arregloTexturas[10];

// Observador
float camaraY   = 42.0f;
float radio     = 92.0f;
float angulo    = 0.61f;
float centroY   = 4.0f;

void loadTextureFromFile(const char* filename, int index){
    RgbImage theTextMap(filename);
    glGenTextures(1, &arregloTexturas[index]);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[index]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, theTextMap.GetNumCols(), theTextMap.GetNumRows(), 0, GL_RGB, GL_UNSIGNED_BYTE, theTextMap.ImageData());
}

void cargarImagenes(){
    loadTextureFromFile("texturas/suelo1.bmp", 0);
    loadTextureFromFile("texturas/suelo3.bmp", 1);
    loadTextureFromFile("texturas/basura1.bmp", 2); //monticulo1
    loadTextureFromFile("texturas/basura3.bmp", 3); //monticulo2
    loadTextureFromFile("texturas/basura5.bmp", 4); //torre1
    loadTextureFromFile("texturas/basura4.bmp", 5); //torre2
}

void iniciarVentana(int w, int h) {
    if (h < 1) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect3d = (float)w / (float)h;
    gluPerspective(58.0, aspect3d, 1.0, 260.0);
}

void inicializarLuces() {
    GLfloat luz_ambiente[]  = {0.54, 0.46, 0.34, 1.0};
    GLfloat luz_difusa[]    = {0.88, 0.76, 0.57, 1.0};
    GLfloat luz_especular[] = {0.25, 0.25, 0.25, 1.0};
    float posicionLuz[]     = {-40.0, 80.0, 30.0, 1.0};

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luz_ambiente);
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz_ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz_difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luz_especular);
    glLightfv(GL_LIGHT0, GL_POSITION, posicionLuz);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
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
    glColor3ub(255, 255, 255);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[0]);
    glBegin(GL_QUADS);
        glTexCoord2d(0, 8); glVertex3d(-35.0, 0.0, -35.0);
        glTexCoord2d(8, 8); glVertex3d( 35.0, 0.0, -35.0);
        glTexCoord2d(8, 0); glVertex3d( 35.0, 0.0,  35.0);
        glTexCoord2d(0, 0); glVertex3d(-35.0, 0.0,  35.0);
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
        glTranslated(x, 0.0, z);
        glScaled(escala, escala, escala);

        glPushMatrix();
            glTranslated(0.0, 0.7, 0.0);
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
            glTranslated(0.0, 0.75, 0.0);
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
        glTranslated(x, 0.0, z);
        glScaled(escalaXZ, escalaY, escalaXZ);

        // Base ancha
        glPushMatrix();
            glTranslated(0.0, 2.2, 0.0);
            bloqueTexturizado(6.4, 4.4, 6.4, 4);
        glPopMatrix();

        // Cuerpo alto
        glPushMatrix();
            glTranslated(0.2, 8.4, -0.2);
            bloqueTexturizado(5.2, 8.0, 5.2, 4);
        glPopMatrix();

        // Remate superior
        glPushMatrix();
            glTranslated(-0.25, 13.4, 0.2);
            bloqueTexturizado(3.6, 2.0, 3.6, 4);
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
            glTranslated(0.0, 2.0, 0.0);
            bloqueTexturizado(8.4, 4.0, 8.4, 5);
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

    // Camino duplicado y girado por tramos
    camino(-17.5, -10.0, 0.0, 35.0);
    camino(-2.0, -3.0, 90.0, 14.0);
    camino(10.0, 4.0, 0.0f, 28.0);

    // Monticulos duplicados (2 tipos)
    monticulo1(-24.0, 20.0, 1.05);
    monticulo1(12.0,  19.0, 1.05);
    monticulo1(2.0,   -24.0, 1.05);

    monticulo2(-20.0, -3.0, 20.0, 1.20);
    monticulo2(-4.0,  8.0,  -15.0, 1.30);
    monticulo2(18.0,  -2.0, 30.0, 1.35);

    // Torres duplicadas mas altas y anchas (2 tipos)
    torre1(-22.0, -19.0, 1.25, 1.35);
    torre1(13.0,  -18.0, 1.30, 1.55);
    torre1(23.0,  16.0,  1.20, 1.25);

    torre2(-5.0,  -16.0, 1.40, 1.65);
    torre2(-26.0, 6.0,   1.15, 1.15);
    torre2(22.0,  -14.0, 1.25, 1.30);
}

void dibujar() {
    inicializarLuces();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(radio * cos(angulo), camaraY, radio * sin(angulo), 0.0, centroY, 0.0, 0.0, 1.0, 0.0);
    glClearColor(176.0f / 255.0f, 143.0f / 255.0f, 97.0f / 255.0f, 1.0f);

    escenario();

    glutSwapBuffers();
}

void timer(int t) {
    glutPostRedisplay();
    glutTimerFunc(20, timer, 0);
}

void teclado(unsigned char key, int x, int y) {
    switch (key) {
        case 'n':
            if (radio > 25.0f) radio -= 2.5f;
            break;
        case 'm':
            if (radio < 160.0f) radio += 2.5f;
            break;
        case 'j':
            centroY -= 0.8f;
            break;
        case 'k':
            centroY += 0.8f;
            break;
    }
}

void teclado_especial(int tecla, int x, int y) {
    switch (tecla) {
        case GLUT_KEY_LEFT:
            angulo += 0.15f;
            break;
        case GLUT_KEY_RIGHT:
            angulo -= 0.15f;
            break;
        case GLUT_KEY_UP:
            camaraY += 2.0f;
            break;
        case GLUT_KEY_DOWN:
            if (camaraY > 3.0f) camaraY -= 2.0f;
            break;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);
    glutInitWindowSize(1100, 720);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("PROYECTO FINAL : WALL-E");
    cargarImagenes();
    glutReshapeFunc(iniciarVentana);
    glutDisplayFunc(dibujar);
    glutTimerFunc(0, timer, 0);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclado_especial);
    glutMainLoop();
    return 0;
}
