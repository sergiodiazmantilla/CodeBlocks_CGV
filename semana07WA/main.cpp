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

// variables de movimiento del personaje
float anguloPierna1 = 0;
float ladoPierna1 = 1;

float anguloPierna2 = 0;
float ladoPierna2 = 1;

float anguloBrazo1 = 0;
float ladoBrazo1 = 1;

float anguloBrazo2 = 0;
float ladoBrazo2 = 1;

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
    loadTextureFromFile("texturas/cuadros.bmp",0);
    loadTextureFromFile("texturas/goku.bmp",1);
    loadTextureFromFile("texturas/pared.bmp",2);
    loadTextureFromFile("texturas/tierra.bmp",3);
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

void pierna1() {
	glPushMatrix();
		glColor3ub(255,255,0);
		glTranslated(0.8, 0, 1.3);
		glRotated(-30, 1, 0, 0);
		glScaled(1, 6, 1);
		glutSolidCube(1);
	glPopMatrix();
}
void pierna2() {
	glPushMatrix();
		glColor3ub(34,177,76);
		glTranslated(-0.8, 0, -1.3);
		glRotated(30, 1, 0, 0);
		glScaled(1, 6, 1);
		glutSolidCube(1);
	glPopMatrix();
}
void cuerpo() {
	glPushMatrix();
		glColor3ub(179,32,35);
		glTranslated(0, 5, 0);
		glScaled(3, 6, 1);
		glutSolidCube(1);
	glPopMatrix();
}
void brazo1() {
	glPushMatrix();
		glColor3ub(34,177,76);
		glTranslated(-1.5, 4.5, 1);
		glRotated(-30, 1, 0, 0);
		glScaled(1, 4, 1);
		glutSolidCube(1);
	glPopMatrix();
}
void brazo2() {
	glPushMatrix();
		glColor3ub(255,255,0);
		glTranslated(1.5, 4.5, -1);
		glRotated(30, 1, 0, 0);
		glScaled(1, 4, 1);
		glutSolidCube(1);
	glPopMatrix();
}
void cabeza() {
	glPushMatrix();
		glColor3ub(179, 32, 35);
		glTranslated(0, 10, 0);
		glutSolidSphere(1.5,30,30);
	glPopMatrix();
}

void personaje(){
    glPushMatrix();
        glTranslated(0,3,0);
        //Iniciar animacion
        if(iniciarAnimacion){
        anguloPierna1 += velocidad * ladoPierna1;
        anguloPierna2 += velocidad * ladoPierna2;
        anguloBrazo1 += velocidad * ladoBrazo1;
        anguloBrazo2 += velocidad * ladoBrazo2;
        }
        //Pierna 1
        if(anguloPierna1 >= 60){
            ladoPierna1 = -1;
        }
        if(anguloPierna1 <= 0){
            ladoPierna1 = 1;
        }
        glPushMatrix();
            glTranslated(0,2,0);
            glRotated(anguloPierna1,1,0,0);
            glTranslated(0,-2,0);
            pierna1();
        glPopMatrix();
        //Pierna 2
        if(anguloPierna2 <= -60){
            ladoPierna2 = 1;
        }
        if(anguloPierna2 >= 0){
            ladoPierna2 = -1;
        }
        glPushMatrix();
            glTranslated(0,2,0);
            glRotated(anguloPierna2,1,0,0);
            glTranslated(0,-2,0);
            pierna2();
        glPopMatrix();
        //Brazo1
        if(anguloBrazo1 >= 60){
            ladoBrazo1 = -1;
        }
        if(anguloBrazo1 <= 0){
            ladoBrazo1 = 1;
        }
        glPushMatrix();
            glTranslated(0,6.5,0);
            glRotated(anguloBrazo1,1,0,0);
            glTranslated(0,-6.5,0);
            brazo1();
        glPopMatrix();
        //Brazo 2
        if(anguloBrazo2 <= -60){
            ladoBrazo2 = 1;
        }
        if(anguloBrazo2 >= 0){
            ladoBrazo2 = -1;
        }
        glPushMatrix();
            glTranslated(0,6.5,0);
            glRotated(anguloBrazo2,1,0,0);
            glTranslated(0,-6.5,0);
            brazo2();
        glPopMatrix();

        cabeza();
        cuerpo();
    glPopMatrix();
}

void MiPersonaje(){
    glPushMatrix();
        if(iniciarAnimacion){
            desplaza += 0.1;
        }
        glTranslated(0,0,desplaza);
        personaje();
    glPopMatrix();
}

void dibujar(){
    inicializarLuces();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camaraX, camaraY, camaraZ, centroX, 0, centroZ,0,1,0);
    //gluLookAt(radio * cos(angulo), camaraY, radio * sin(angulo),0,centroY,0,0,1,0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    glClearColor(152/255.0, 253/255.0, 221/255.0, 1);

    piso();
    dibujarEjes();

    MiPersonaje();

    glutSwapBuffers();
}

void timer(int t){
    glutPostRedisplay();
    glutTimerFunc(20,timer,0);
}

void teclado(unsigned char key, int x, int y){
    //cout<<"camaraX: "<<camaraX<<"  camaraY: "<<camaraY<<"  camaraz: "<<camaraZ<<"  radio: "<<radio<<"  angulo: "<<angulo<<"  centroY: "<<centroY<<endl;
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
    }
}

void teclado_especial(int tecla, int x, int y){
    //cout<<tecla<<endl;
    //cout<<"camaraX: "<<camaraX<<"   CamaraY: "<<camaraY<<"  CamaraZ: "<<camaraZ<<"  radio: "<<radio<<"  angulo: "<<angulo<<"    centroY: "<<centroY<<endl;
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
    glutSpecialFunc(teclado_especial1);
    glutMainLoop();
    return 0;
}
