#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "RgbImage/RgbImage.h"

using namespace std;

GLuint arregloTexturas[10];

//Observador
float camaraX   = -20;
float camaraY   = 10;
float camaraZ   = 20;

float radio     = 42;
float angulo    = 2.55;
float centroY   = 10;

GLUquadric* quad;

//int contador = 0;
double poscubo = 0;
double postierra = 0;
double escalacubo = 1;
int ladoMiEscala = 1;
int ladoMiCubo = 1;

//Variables para mover carrito
double movCarritoZ = 0;
double movCarritoX = 0;
double giroCarrito = 0;
int ladoCarrito = 1;

//variables para helicoptero
float giroHelice = 0;
float velHelice = 0.2;
float alturaHelicoptero = 0;
float movHelicoptero = 0;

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
    loadTextureFromFile("texturas/tierra_cmp.bmp",3);
}

void iniciarVentana(int w, int h){
    glViewport(0,0,w,h); //punto de vista
    glMatrixMode(GL_PROJECTION); // cambiar la forma en la que vemos la profundida
    glLoadIdentity();
    float aspect3d = ((float)w / (float)h);
    gluPerspective(60,aspect3d,1,200); // distancia a la que esta ubicado el enfoque del observador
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

void piso(){
    glColor3ub(255,255,255);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[0]);
    glBegin(GL_QUADS);
        glTexCoord2d(0,1); glVertex3d(-100,0,-100);
        glTexCoord2d(1,1); glVertex3d(100,0,-100);
        glTexCoord2d(1,0); glVertex3d(100,0,100);
        glTexCoord2d(0,0); glVertex3d(-100,0,100);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

void dibujarejes(){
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

void carroceria(float posX){
    glPushMatrix();
        glColor3ub(210,43,81);
        glTranslated(posX,0.8,0);
        glScaled(0.5,2,18);
        glutSolidCube(0.5);
    glPopMatrix();
}

void carroceria1(float posZ){
    glPushMatrix();
        glColor3ub(210,43,81);
        glTranslated(0,0.8,posZ);
        glScaled(10,2,0.5);
        glutSolidCube(0.5);
    glPopMatrix();
}

void cabina(){
    glPushMatrix();
        glColor3ub(233,187,139);
        glTranslated(0,2.8,0);
        glScaled(2.3,1.5,1.3);
        glutSolidCube(2);
    glPopMatrix();

    glPushMatrix();
        glTranslated(0,0.85,3);
        glScaled(4.6,1,3);
        glutSolidCube(1);
    glPopMatrix();
}


void cabina1(){
    glPushMatrix();
        glColor3ub(255,255,255);
        glBegin(GL_QUADS);
            glVertex3d(-2.3,1.3,2.5);
            glVertex3d(2.3,1.3,2.5);
            glVertex3d(2.3,4.3,1.3);
            glVertex3d(-2.3,4.3,1.3);
        glEnd();
    glPopMatrix();

    glPushMatrix();
        glColor3ub(81,216,255);
        glBegin(GL_QUADS);
            glVertex3d(-2.1,1.5,2.51);
            glVertex3d(2.1,1.5,2.51);
            glVertex3d(2.1,4.1,1.4);
            glVertex3d(-2.1,4.1,1.4);
        glEnd();
    glPopMatrix();
}



void cabina2(float posX1, float posX2 ){
    glPushMatrix();
        glColor3ub(255,255,255);
        glBegin(GL_POLYGON);
            glVertex3d(posX1,1.3,2.5);
            glVertex3d(posX1,4.3,1.3);
            glVertex3d(posX1,1.3,1.3);
        glEnd();
    glPopMatrix();

    glPushMatrix();
        glColor3ub(81,216,255);
        glBegin(GL_POLYGON);
            glVertex3d(posX2,1.5,2.4);
            glVertex3d(posX2,3.7,1.4);
            glVertex3d(posX2,1.5,1.4);
        glEnd();
    glPopMatrix();
}

void cabina3(float posX1, float posX2 ){
    glPushMatrix();
        glColor3ub(255,255,255);
        glBegin(GL_POLYGON);
            glVertex3d(posX1,4.3,1.31);
            glVertex3d(posX1,1.3,1.31);
            glVertex3d(posX1,1.3,-1.3);
            glVertex3d(posX1,4.3,-1.3);
        glEnd();
    glPopMatrix();

    glPushMatrix();
        glColor3ub(81,216,255);
        glBegin(GL_POLYGON);
            glVertex3d(posX2,4.1,1.25);
            glVertex3d(posX2,1.5,1.25);
            glVertex3d(posX2,1.5,-1.1);
            glVertex3d(posX2,4.1,-1.1);
        glEnd();
    glPopMatrix();
}

void llanta1(float posZ){
    glPushMatrix();
        glTranslated(0,0,posZ);
        glPushMatrix();
            glColor3ub(50,50,50);
            glTranslated(-2.3,-0.5,0);
            glRotated(-90,0,1,0);
            gluCylinder(gluNewQuadric(),1,1,0.5,50,50);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-2.8,-0.5,0);
            glRotated(-90,0,1,0);
            gluDisk(gluNewQuadric(),0,1,50,50);
        glPopMatrix();
    glPopMatrix();
}

void llanta2(float posZ){
    glPushMatrix();
        glTranslated(0,0,posZ);
        glRotated(180,0,1,0);

        glPushMatrix();
            glColor3ub(50,50,50);
            glTranslated(-2.3,-0.5,0);
            glRotated(-90,0,1,0);
            gluCylinder(gluNewQuadric(),1,1,0.5,50,50);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-2.8,-0.5,0);
            glRotated(-90,0,1,0);
            gluDisk(gluNewQuadric(),0,1,50,50);
        glPopMatrix();
    glPopMatrix();
}

void camioneta(){
    glPushMatrix();
        glTranslated(0,2,0);
        carroceria(-2.4);
        carroceria(2.4);
        carroceria1(-4.4);
        carroceria1(4.4);
        cabina();
        cabina1();
        cabina2(-2.3,-2.31);
        cabina2(2.3,2.31);
        cabina3(-2.31,-2.32);
        cabina3(2.31,2.32);
        llanta1(2.5);
        llanta1(-2.5);
        llanta2(2.5);
        llanta2(-2.5);
    glPopMatrix();
}

void cubo(){
    glColor3ub(245, 221, 39);
    glPushMatrix();
        glTranslated(0,5,0);
        glutSolidCube(10);
    glPopMatrix();
}

void ladoCubo(){
    glColor3ub(255, 255, 255);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[1]);
    glPushMatrix();
        glTranslated(-5,0,5.001);
        glBegin(GL_QUADS);
            glTexCoord2d(0,1); glVertex3d(0,10,0);
            glTexCoord2d(1,1); glVertex3d(10,10,0);
            glTexCoord2d(1,0); glVertex3d(10,0,0);
            glTexCoord2d(0,0); glVertex3d(0,0,0);
        glEnd();
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void pared(){
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[2]);
    glPushMatrix();
        glColor3ub(255,255,255);
        glBegin(GL_POLYGON);
            glTexCoord2d(0,0.25); glVertex3d(-50,10,-50);
            glTexCoord2d(1.6,0.25); glVertex3d(50,10,-50);
            glTexCoord2d(1.6,0); glVertex3d(50,0,-50);
            glTexCoord2d(0,0); glVertex3d(-50,0,-50);
        glEnd();
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void tierra(){
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[3]);
    glPushMatrix();
        glColor3ub(255,255,255);
        glTranslated(0,16,0);
        glRotated(-90,1,0,0);
        quad = gluNewQuadric();
        gluQuadricTexture(quad,1);
        gluSphere(quad,4,50,50);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void miTierra(){
    /*
    if(postierra < 360){
        postierra += 0.5;
    }
    */
    postierra += 0.5;
    glPushMatrix();
        glRotated(postierra,0,1,0);
        glTranslated(20,0,0);
        tierra();
    glPopMatrix();
}

void miCubo(){
    poscubo += 0.4 * ladoMiCubo;
    if(poscubo >= 100){
        ladoMiCubo = -1;
    }
    if(poscubo <= -100){
        ladoMiCubo = 1;
    }
    glPushMatrix();
        glTranslated(poscubo, 0, 0);
        cubo();
        ladoCubo();
    glPopMatrix();
}

void CuboCrece(){
    glPushMatrix();
        glTranslated(0, 0, -20);
        cubo();
        ladoCubo();
    glPopMatrix();
}

void camionetaMueve(){
    glPushMatrix();
        if(ladoCarrito == 1){
            giroCarrito = 0;
            movCarritoZ += 0.1;
            if(movCarritoZ >= 50){
                ladoCarrito = 2;
            }
        }
        if(ladoCarrito == 2){
            giroCarrito = -90;
            movCarritoX -= 0.1;
            if(movCarritoX <= -50){
                ladoCarrito = 3;
            }
        }
        if(ladoCarrito == 3){
            giroCarrito = -180;
            movCarritoZ -= 0.1;
            if(movCarritoZ <= 0){
                ladoCarrito = 4;
            }
        }
        if(ladoCarrito == 4){
            giroCarrito = -270;
            movCarritoX += 0.1;
            if(movCarritoX >= 0){
                ladoCarrito = 1;
            }
        }
        glTranslated(movCarritoX,0,movCarritoZ);
        glRotated(giroCarrito,0,1,0);
        camioneta();
    glPopMatrix();
}

// Helicoptero
void cuerpo() {
	glPushMatrix();
		glColor3ub(0, 0, 255);
		glTranslated(0, 10, 0);
		glScaled(1, 1, 1.3);
		glutWireSphere(10,20,20);
	glPopMatrix();
}

void trenAterrizaje(float posX) {
	glPushMatrix();
		glColor3ub(100, 100, 100);
		glTranslated(posX, -3, -10);
		gluCylinder(gluNewQuadric(), 1, 1, 20, 30, 30);
	glPopMatrix();
	glPushMatrix();
		glColor3ub(220, 83, 0);
		glTranslated(posX, -3, -10);
		gluSphere(gluNewQuadric(), 1, 30, 30);
	glPopMatrix();
	glPushMatrix();
		glTranslated(posX, -3, 10);
		gluSphere(gluNewQuadric(), 1, 30, 30);
	glPopMatrix();
}

void unionTren(float posX, float posZ, float giro) {
	glPushMatrix();
		glColor3ub(100, 100, 100);
		glTranslated(posX, 2.5, posZ);
		glRotated(90, 0, 1, 0);
		glRotated(giro, 1, 0, 0);
		gluCylinder(gluNewQuadric(), 0.5, 0.7, 7, 30, 30);
	glPopMatrix();
}

void cola() {
	glPushMatrix();
		glColor3ub(0, 0, 255);
		glTranslated(0, 10, -32);
		gluCylinder(gluNewQuadric(), 1, 3, 20, 30, 30);
	glPopMatrix();
}

void parteCola1() {
	glPushMatrix();
		glTranslated(-8, 10, -29);
		glRotated(90, 0, 1, 0);
		glScaled(1, 0.5, 1);
		gluCylinder(gluNewQuadric(), 0.5, 3, 8, 30, 30);
	glPopMatrix();
}

void parteCola2() {
	glPushMatrix();
		glTranslated(0, 18, -29);
		glRotated(90, 0, 0, 1);
		glRotated(-90, 0, 1, 0);
		glScaled(1, 0.5, 1);
		gluCylinder(gluNewQuadric(), 0.5, 3, 8, 30, 30);
	glPopMatrix();
}

void helice(){
    giroHelice += velHelice;

    if(giroHelice >= 360){
        giroHelice = 0;
    }

	glPushMatrix();
		glTranslated(0, 21, 0);
        glRotated(giroHelice, 0,1,0);
		glPushMatrix();
			glColor3ub(255, 255, 0);
			glScaled(25, 0.5, 3);
			glutSolidCube(1);
		glPopMatrix();

		glPushMatrix();
			glRotatef(90, 0, 1, 0);
			glScaled(25, 0.5, 3);
			glutSolidCube(1);
		glPopMatrix();

		glPushMatrix();
			glColor3ub(220, 83, 0);
			glRotated(90, 1, 0, 0);
			gluCylinder(gluNewQuadric(), 1, 1, 1.5, 30, 30);
		glPopMatrix();

		glPushMatrix();
			glTranslated(0, 0.2, 0);
			glScaled(1.2, 0.7, 1.2);
			glutSolidSphere(1, 30, 30);
		glPopMatrix();
	glPopMatrix();
}

void helice2() {
	glPushMatrix();
		glTranslated(2, 14, -29);
        glRotated(giroHelice, 1,0,0);
        glRotated(-90, 0, 0, 1);
		glPushMatrix();
			glColor3ub(255, 255, 0);
			glScaled(25, 0.5, 3);
			glutSolidCube(0.5);
		glPopMatrix();

		glPushMatrix();
			glRotatef(90, 0, 1, 0);
			glScaled(25, 0.5, 3);
			glutSolidCube(0.5);
		glPopMatrix();

		glPushMatrix();
			glColor3ub(220, 83, 0);
			glRotated(90, 1, 0, 0);
			gluCylinder(gluNewQuadric(), 0.5, 0.5, 1.5, 30, 30);
		glPopMatrix();

		glPushMatrix();
			glTranslated(0, 0.2, 0);
			glScaled(1.2, 0.7, 1.2);
			glutSolidSphere(0.5, 30, 30);
		glPopMatrix();
	glPopMatrix();
}

void helicoptero(){
    glPushMatrix();
        glTranslated(0,4+alturaHelicoptero,movHelicoptero);
        cuerpo();
        trenAterrizaje(-8);
        trenAterrizaje(8);
        unionTren(-2.5, 4, 135);
        unionTren(-2.5, -4, 135);
        unionTren(2.5, 4, 45);
        unionTren(2.5, -4, 45);
        cola();
        parteCola1();
        parteCola2();
        helice();
        helice2();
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
    glClearColor(66/255.0, 211/255.0, 242/255.0,1);

    //contador++;
    //cout<<contador<<endl;


    piso();
    dibujarejes();
    /*
    miCubo();

    glPushMatrix();
        glTranslated(0,0,20);
        camionetaMueve();
    glPopMatrix();

    glPushMatrix();
        escalacubo += 0.01 * ladoMiEscala;
        if(escalacubo >= 2){
            ladoMiEscala = -1;
        }
        if(escalacubo <= 1){
            ladoMiEscala = 1;
        }
        glScaled(escalacubo, escalacubo, escalacubo);
        CuboCrece();
    glPopMatrix();

    pared();
    miTierra();

    */

    helicoptero();

    glutSwapBuffers();
}

void timer(int t){
    glutPostRedisplay();
    glutTimerFunc(20,timer,0);
}

void timerMoverHelicoptero(int t){
    movHelicoptero += 0.2;
    if(movHelicoptero < 100);{
        glutTimerFunc(50,timerMoverHelicoptero,0);
    }
}

void timerSubirHelicoptero(int t){
    alturaHelicoptero += 0.2;
    if(alturaHelicoptero < 20){
        glutTimerFunc(50,timerSubirHelicoptero,0);
    }else{
        glutTimerFunc(2000, timerMoverHelicoptero, 0);
    }
}

void timerHelice(int t){
    velHelice += 1;
    if (velHelice < 15){
        glutTimerFunc(3000,timerHelice,0);
    }else{
        glutTimerFunc(0,timerSubirHelicoptero,0);
    }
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
    glutCreateWindow("Computacion Grafica");
    cargarImagenes();
    glutReshapeFunc(iniciarVentana);
    glutDisplayFunc(dibujar);
    glutTimerFunc(0,timer,0);
    glutTimerFunc(3000,timerHelice,0);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclado_especial);
    glutMainLoop();
    return 0;
}
