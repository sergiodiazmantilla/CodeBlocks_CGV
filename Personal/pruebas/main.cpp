#include <GL/glut.h>

#include <math.h>

#include <iostream>

#include "RgbImage/RgbImage.h"



using namespace std;



GLuint arregloTexturas[10];



float camaraX = -20;

float camaraY = 10;

float camaraZ = 20;



float radio = 42;

float angulo = 2.55;

float centroX = 0;

float centroY = 10;

float centroZ = 0;

float movimientoCamara = 0.5;



GLUquadric* quad;





// Variables de los portales

bool abrirPortal1 = false;

float escalaPortal1 = 0;



bool abrirPortal2 = false;

float escalaPortal2 = 0;



float velPortal = 0.03; // Velocidad de apertura

float giroPortal = 0;



// Desplazamiento de la NAve

float velocidad = 1;

float desplaza = -50;



// variable para configuraciones del proyecto

bool iniciarAnimacion = false;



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

loadTextureFromFile("texturas/fondo2.bmp",6);

loadTextureFromFile("texturas/portal.bmp", 8);

}



void iniciarVentana(int w, int h){

glViewport(0,0,w,h);

glMatrixMode(GL_PROJECTION);

glLoadIdentity();

gluPerspective(60, (float)w/(float)h, 1,200);

}



void inicializarLuces(){

GLfloat luz_ambiente[] = {0.35,0.35,0.35,1};

GLfloat luz_difusa[] = {0.5,0.5,0.5,1};

GLfloat luz_especular[] = {0.3,0.3,0.3,1};



float posicionLuz[] = {0, 70, 60, 1};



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



void piso(){

glColor3ub(255,255,255);

glEnable(GL_TEXTURE_2D);

glBindTexture(GL_TEXTURE_2D, arregloTexturas[0]);

glBegin(GL_QUADS);

glTexCoord2d(0,3); glVertex3d(-100,0,-100);

glTexCoord2d(3,3); glVertex3d(100,0,-100);

glTexCoord2d(3,0); glVertex3d(100,0,100);

glTexCoord2d(0,0); glVertex3d(-100,0,100);

glEnd();

glDisable(GL_TEXTURE_2D);

}



void dibujarEjes(){

glLineWidth(2);

glBegin(GL_LINES);

glColor3ub(255,0,0);

glVertex3d(0,0,0);

glVertex3d(100,0,0);



glColor3ub(0,255,0);

glVertex3d(0,0,0);

glVertex3d(0,100,0);



glColor3ub(0,0,255);

glVertex3d(0,0,0);

glVertex3d(0,0,100);

glEnd();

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

float obj1 = abrirPortal1 ? 1.0f : 0.0f;

if(escalaPortal1 < obj1){

escalaPortal1 += velPortal;

if(escalaPortal1 > obj1) escalaPortal1 = obj1;

} else if(escalaPortal1 > obj1){

escalaPortal1 -= velPortal;

if(escalaPortal1 < obj1) escalaPortal1 = obj1;

}



// Portal 2 (tecla 6)

float obj2 = abrirPortal2 ? 1.0f : 0.0f;

if(escalaPortal2 < obj2){

escalaPortal2 += velPortal;

if(escalaPortal2 > obj2) escalaPortal2 = obj2;

} else if(escalaPortal2 > obj2){

escalaPortal2 -= velPortal;

if(escalaPortal2 < obj2) escalaPortal2 = obj2;

}



// Giro suave continuo para darle efecto de portal activo

giroPortal += 0.8f;

if(giroPortal >= 360.0f) giroPortal -= 360.0f;

}

void dibujarPortal(float x, float y, float z, float radioMax, float escala, float rotY, float rotX){

if(escala <= 0.001f) return;



glPushMatrix();

glDisable(GL_LIGHTING);

glTranslated(x, y, z);

glScaled(escala, escala, escala);

glRotated(rotY, 0.0f, 1.0f, 0.0f); // Gira en horizontal para mirarse entre s

glRotated(rotX, 1.0f, 0.0f, 0.0f); // Inclinacin vertical (0 = de frente, no hacia el piso)

glRotated(giroPortal, 0.0f, 0.0f, 1.0f);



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



// Ambos en X = 80.0f, lo ms arriba posible segn la curvatura de la esfera (radio 165)

// Portal 1 mirando hacia +Z (hacia el Portal 2)

dibujarPortal(80.0f, 80.0f, -90.0f, 20.0f, escalaPortal1, 0.0f, 0.0f);



// Portal 2 mirando hacia -Z (hacia el Portal 1)

dibujarPortal(80.0f, 80.0f, 90.0f, 20.0f, escalaPortal2, 180.0f, 0.0f);

}







// Dibujar una esfera escalada

void esfera(float x, float y, float z,float sx, float sy, float sz,float r, float g, float b) {

glPushMatrix();

glTranslatef(x, y, z);

glScalef(sx, sy, sz);

glColor3f(r, g, b);

glutSolidSphere(1.0, 32, 32);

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



void motores() {

for (int lado = -1; lado <= 1; lado += 2) {

for (int nivel = 0; nivel < 2; nivel++) {



float z = (nivel == 0) ? 0.30 : -0.35;

float y = lado * 0.58;



// Carcasa del motor

cilindroHorizontal(-3.1, y, z,0.30, 0.85,0.38, 0.43, 0.52);



// Salida luminosa

esfera(-3.98, y, z,0.10, 0.23, 0.23,0.0, 0.65, 1.0);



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

glTranslated(80.0f, 80.0f, -145.0f);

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

if(iniciarAnimacion){

desplaza += 0.3;

}

glTranslated(0,0,desplaza);

Nave();

glPopMatrix();

}



// ======================================
// PERSONAJE EVA
// ======================================

// Dibuja una esfera con diferentes proporciones
void esferaEva(float x, float y, float z,
               float sx, float sy, float sz,
               float r, float g, float b) {

    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glColor3f(r, g, b);
    glutSolidSphere(1.0, 25, 25);

    glPopMatrix();
}


// Dibuja el cuerpo de EVA
void cuerpoEva() {

    // Cuerpo blanco
    esferaEva(0, 2.7, 0,
              0.85, 1.55, 0.65,
              0.90, 0.93, 0.97);

    // Parte inferior del cuerpo
    esferaEva(0, 1.5, 0,
              0.55, 0.65, 0.52,
              0.88, 0.92, 0.96);
}


// Dibuja la cabeza y los ojos
void cabezaEva() {

    // Cabeza
    esferaEva(0, 4.7, 0,
              1.05, 0.90, 0.80,
              0.94, 0.96, 0.99);

    // Borde del visor
    esferaEva(0, 4.65, 0.66,
              0.87, 0.53, 0.16,
              0.35, 0.47, 0.58);

    // Visor oscuro
    esferaEva(0, 4.65, 0.76,
              0.79, 0.45, 0.12,
              0.01, 0.04, 0.12);

    // Ojo izquierdo
    esferaEva(-0.34, 4.67, 0.87,
              0.19, 0.23, 0.07,
              0.00, 0.70, 0.95);

    // Ojo derecho
    esferaEva(0.34, 4.67, 0.87,
              0.19, 0.23, 0.07,
              0.00, 0.70, 0.95);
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








void dibujar(){

inicializarLuces();

glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

glMatrixMode(GL_MODELVIEW);

glLoadIdentity();

//gluLookAt(camaraX, camaraY, camaraZ, centroX, 0, centroZ,0,1,0);

gluLookAt(radio * cos(angulo), camaraY, radio * sin(angulo),0,centroY,0,0,1,0);

glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

glEnable(GL_BLEND);

glClearColor(152/255.0, 253/255.0, 221/255.0, 1);



piso();

dibujarEjes();



fondo();

portales();

MiNave();
dibujarEva();


glutSwapBuffers();

}



void timer(int t){

glutPostRedisplay();

glutTimerFunc(20,timer,0);

}



void teclado(unsigned char key, int x, int y){

//cout<<"camaraX: "<<camaraX<<" camaraY: "<<camaraY<<" camaraz: "<<camaraZ<<" radio: "<<radio<<" angulo: "<<angulo<<" centroY: "<<centroY<<endl;

switch(key){

case 'a':

camaraX -= movimientoCamara;

break;

case 'z':

camaraX += movimientoCamara;

break;

case 's':

camaraY -= movimientoCamara;

break;

case 'x':

camaraY += movimientoCamara;

break;

case 'd':

camaraZ -= movimientoCamara;

break;

case 'c':

camaraZ += movimientoCamara;

break;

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

case 'p':

iniciarAnimacion = !iniciarAnimacion;

break;

case '5':

abrirPortal1 = !abrirPortal1;

break;

case '6':

abrirPortal2 = !abrirPortal2;

break;

}

}



void teclado_especial(int tecla, int x, int y){

//cout<<tecla<<endl;

//cout<<"camaraX: "<<camaraX<<" CamaraY: "<<camaraY<<" CamaraZ: "<<camaraZ<<" radio: "<<radio<<" angulo: "<<angulo<<" centroY: "<<centroY<<endl;

switch(tecla){

case 100:

angulo += 0.05;

break;



case 101:

camaraY += 0.2;

break;



case 102:

angulo -= 0.05;

break;



case 103:

camaraY -= 0.2;

break;

}

}



void teclado_especial1(int tecla,int x, int y){

switch(tecla){

case 100:

camaraX -= movimientoCamara;

centroX -= movimientoCamara;

break;



case 101:

camaraZ -= movimientoCamara;

centroZ -= movimientoCamara;

break;



case 102:

camaraX += movimientoCamara;

centroX += movimientoCamara;

break;



case 103:

camaraZ += movimientoCamara;

centroZ += movimientoCamara;

break;

}

}



int main(int argc, char* argv[]){

glutInit(&argc, argv);

glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);

glutInitWindowSize(1420,880);

glutInitWindowPosition(0,0);

glutCreateWindow("Computacion Grafica");

cargarImagenes();

glutReshapeFunc(iniciarVentana);

glutDisplayFunc(dibujar);

glutTimerFunc(0,timer,0);

glutKeyboardFunc(teclado);

glutSpecialFunc(teclado_especial);

glutMainLoop();

return 0;

}
