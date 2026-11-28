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

//variables para helicoptero
float giroHelice = 0;
float velHelice = 0.2;
float alturaHelicoptero = 0;
float movHelicoptero = 0;
float inclinacionHelicoptero = 0;

//variables para el personal
float giropersonal = 0;
float salto = 0;
int bordesalto = 1;
bool festejoActivo = false;
bool festejoTerminado = false;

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
    loadTextureFromFile("texturas/suelo.bmp",0);
    loadTextureFromFile("texturas/helicuerpo2.bmp",1);
    loadTextureFromFile("texturas/metal2.bmp",2);
    loadTextureFromFile("texturas/cartel_simulacion.bmp",3);
    loadTextureFromFile("texturas/helipuerto.bmp",5);
}

void iniciarVentana(int w, int h){
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect3d = ((float)w / (float)h);
    gluPerspective(60,aspect3d,1,200);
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
        glTexCoord2d(0,3); glVertex3d(-100,0,-100);
        glTexCoord2d(3,3); glVertex3d(100,0,-100);
        glTexCoord2d(3,0); glVertex3d(100,0,100);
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

// Helicoptero
void cuerpo(){
    glPushMatrix();
		glColor3ub(255, 0, 0);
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
		glColor3ub(0, 0, 0);
		glTranslated(0, 10, -32);
		gluCylinder(gluNewQuadric(), 1, 3, 20, 30, 30);
	glPopMatrix();
}

void parteCola1() {
	glPushMatrix();
        glColor3ub(255, 0, 0);
		glTranslated(-8, 10, -29);
		glRotated(90, 0, 1, 0);
		glScaled(1, 0.5, 1);
		gluCylinder(gluNewQuadric(), 0.5, 3, 8, 30, 30);
	glPopMatrix();
}

void parteCola2() {
	glPushMatrix();
		glColor3ub(255, 0, 0);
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
			glColor3ub(0, 0, 0);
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
			glColor3ub(0, 0, 0);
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

void punta(){
    glPushMatrix();
        glColor3ub(0, 0, 0);
        glTranslated(0, 10, 12.5);
        glScaled(1, 0.9, 0.2);
        glutSolidSphere(3, 30, 30);
    glPopMatrix();
}

void helicoptero(){
    if(alturaHelicoptero >= 18 && inclinacionHelicoptero < 12){
        inclinacionHelicoptero += 0.2;
    }
    if(movHelicoptero >= 100 && inclinacionHelicoptero > 0){
        inclinacionHelicoptero -= 0.3;
    }
    glPushMatrix();
        glTranslated(0,4+alturaHelicoptero,movHelicoptero);
        glRotated(inclinacionHelicoptero, 1, 0, 0);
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
        punta();
    glPopMatrix();
}

// Escenario
void plataforma(float posz){
    //Base
    glPushMatrix();
        glTranslated(0,0.9,posz);
        glColor3ub(0, 0, 0);
        glRotated(90, 1, 0, 0);
        gluCylinder(gluNewQuadric(), 10, 10, 1, 30, 30);
    glPopMatrix();

    //Superior
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[5]);
    glPushMatrix();
        glTranslated(0, 0.9,posz);
        glColor3ub(255, 255, 255);
        glRotated(-90, 1, 0, 0);
        quad = gluNewQuadric();
        gluQuadricTexture(quad,1);
        gluDisk(quad,0, 10, 30,30);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void cartelSimulacion() {
    glColor3ub(255, 255, 255);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, arregloTexturas[3]);
    glPushMatrix();
        glBegin(GL_QUADS);
            glTexCoord2d(0, 1); glVertex3d(27.4, 34.0, -24.0);
            glTexCoord2d(1, 1); glVertex3d(27.4, 34.0, 24.0);
            glTexCoord2d(1, 0); glVertex3d(27.4, 16.0, 24.0);
            glTexCoord2d(0, 0); glVertex3d(27.4, 16.0, -24.0);
        glEnd();
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void pantalla(){
    glPushMatrix();
        glColor3ub(0, 0, 0);
        glTranslated(30, 25, 0);
        glScaled(0.3, 2, 5);
        glutSolidCube(10);
    glPopMatrix();
    glPushMatrix();
        glColor3ub(0, 0, 0);
        glTranslated(30, 10, -10);
        glScaled(1, 7, 1);
        glutSolidCube(3);
    glPopMatrix();
    glPushMatrix();
        glColor3ub(0, 0, 0);
        glTranslated(30, 10, 10);
        glScaled(1, 7, 1);
        glutSolidCube(3);
    glPopMatrix();
}

// Persona
void pie(float posx){
    glPushMatrix();
        glTranslated(posx,0,0);
        glScaled(1.5,0.3,1.5);
        glutSolidSphere(3,50,50);
    glPopMatrix();
}

void pierna(float posx){
    glPushMatrix();
        glTranslated(posx,0,0);
        glRotated(-90,1,0,0);
        gluCylinder(gluNewQuadric(),4,4,4,50,50);
    glPopMatrix();
}

void cuerpo(float posy){
    glPushMatrix();
        glTranslated(0,posy,0);
        glRotated(-90,1,0,0);
        gluCylinder(gluNewQuadric(),8,6,7,50,50);
    glPopMatrix();
}

void lineaCuerpo(){
    glPushMatrix();
        glTranslated(0,6.5,6.6);
        glRotated(-16,1,0,0);
        glScaled(0.5,7,1);
        glutSolidCube(1);
    glPopMatrix();
}

void cuello(){
    glPushMatrix();
        glTranslated(0,10,0);
        glRotated(-90,1,0,0);
        glScaled(0.6,0.6,0.6);
        glutSolidTorus(1,10,50,50);
    glPopMatrix();
}

void cabeza(){
    glPushMatrix();
        glColor3ub(247, 214, 166);
        glTranslated(0,15.2,0);
        glutSolidSphere(8.2,100,100);
    glPopMatrix();
}

void gorra(int r, int g, int b){
    // Esfera
    glPushMatrix();
        glColor3ub(r,g,b);
        glTranslated(0,16,0);
        glutSolidSphere(7.8,100,100);
    glPopMatrix();

    // Aro
    glPushMatrix();
        glColor3ub(0,0,0);
        glTranslated(0,18.8,0);
        glRotated(-90,1,0,0);
        glutSolidTorus(1,7.2,50,50);
    glPopMatrix();

    // Bola Superior
    glPushMatrix();
        glTranslated(0,23,0);
        glutSolidSphere(3,50,50);
    glPopMatrix();
}

void diente(float posx){
    glPushMatrix();
        glTranslated(posx,12.3,7.7);
        glutSolidCube(0.35);
    glPopMatrix();
}

void boca(){
    glPushMatrix();
        glColor3ub(0,0,0);
        glTranslated(0,12.5,7.35);
        glScaled(1,0.8,0.2);
        glutSolidSphere(2,50,50);
    glPopMatrix();

    glColor3ub(255,255,255);
    diente (0.2);
    diente (-0.2);
}

void ojo(float posx, float rot){
    glPushMatrix();
        glColor3ub(255,255,255);
        glTranslated(posx,15,6.9);
        glRotated(rot,0,0,1);
        glScaled(0.9,0.7,0.7);
        glutSolidSphere(2.8,50,50);
    glPopMatrix();
}

void pupila(float posx){
    glPushMatrix();
        glColor3ub(0,0,0);
        glTranslated(posx, 15, 8.5);
        glutSolidSphere(0.7,50,50);
    glPopMatrix();
}

void ceja(float posx, float rot){
    glPushMatrix();
        glColor3ub(0,0,0);
        glTranslated(posx, 19, 8);
        glRotated(-90,0,1,0);
        glRotated(rot,1,0,0);
        glScaled(0.3,1,1);
        gluCylinder(gluNewQuadric(), 0.5,0.1,3,50,50);
    glPopMatrix();
}

void brazo(float posx, float rot){
    glPushMatrix();
        glTranslated(posx,9,0);
        glRotated(90,0,1,0);
        glRotated(rot,1,0,0);
        gluCylinder(gluNewQuadric(),1.5,1.5,4.8,50,50);
    glPopMatrix();
}

void mano(float posx){
    glPushMatrix();
        glTranslated(posx,5.5,0);
        glScaled(1,0.75,0.65);
        glutSolidSphere(2,50,50);
    glPopMatrix();
}

void brazocompleto(){
    glPushMatrix();
        glColor3ub(255,255,255);
        brazo(5,50);
        brazo(-5,130);
        glColor3ub(0,0,0);
        mano(7.5);
        mano(-7.5);
    glPopMatrix();
}

void persona(int r, int g, int b){
    ceja(3,45);
    ceja(-3,135);
    pupila(1.7);
    pupila(-1.7);
    ojo(1.7,-45);
    ojo(-1.7,45);
    boca();
    gorra(r,g,b);
    cabeza();

    glColor3ub(0,0,0);
    cuello();
    lineaCuerpo();

    glColor3ub(0,0,0);
    pie(-3);
    pie(3);

    glColor3ub(255,255,255);
    pierna(-3);
    pierna(3);
    cuerpo(3);

    brazocompleto();

}

void personal(float posx, float posz, int r, int g, int b){
    if(movHelicoptero > 0 && movHelicoptero <= 75){
        giropersonal -= 0.02;
    }
    if(movHelicoptero >= 95 && alturaHelicoptero <= 4){
        festejoActivo = true;
    }
    if(festejoActivo && movHelicoptero >= 100 && alturaHelicoptero <= 0.1 && velHelice <= 5){
        festejoTerminado = true;
    }

    if(festejoActivo && !festejoTerminado){
        salto += 0.07 * bordesalto;

        if(salto >= 2){
            salto = 2;
            bordesalto = -1;
        }
        else if(salto <= 0){
            salto = 0;
            bordesalto = 1;
        }
    } else if(festejoTerminado){
        if(salto > 0){
            salto -= 0.07;
            if(salto < 0) salto = 0;
        } else {
            salto = 0;
        }
    } else {
        salto = 0;
    }

    glPushMatrix();
        glTranslated(0, salto, 0);
        glPushMatrix();
            glTranslated(posx, 0, posz);
            glScaled(0.1,0.1,0.1);
            glRotated(145, 0,1,0);
            glRotated(giropersonal, 0,1,0);
            persona(r,g,b);
        glPopMatrix();
    glPopMatrix();
}

//FINALES
void MiHelicoptero(){
    glPushMatrix();
        glTranslated(0,1,-40);
        helicoptero();
    glPopMatrix();
}

void MiPlataforma(){
    plataforma(-40);
    plataforma(60);
}

void MiPantalla(){
    pantalla();
    cartelSimulacion();
}

void MiPersonal(){
    personal(-50,10,255,0,0);
    personal(-55,5,0,255,0);
    personal(-48,3,0,0,255);
    personal(-52,-5,0,255,255);
    personal(-60,-7,255,0,255);
    personal(-60,0,255,255,0);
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
    glClearColor(180/255.0, 180/255.0, 180/255.0,1);

    piso();
    dibujarejes();

    MiHelicoptero();
    MiPantalla();
    MiPlataforma();

    MiPersonal();

    glutSwapBuffers();
}

void timer(int t){
    glutPostRedisplay();
    glutTimerFunc(20,timer,0);
}

void timerFrenarHelice(int t){
    velHelice -= 1;
    if (velHelice > 0){
        glutTimerFunc(2000, timerFrenarHelice, 0);
    }else{
        velHelice = 0;
    }
}

void timerBajarHelicoptero(int t){
    alturaHelicoptero -= 0.2;
    if(alturaHelicoptero > 0){
        glutTimerFunc(50, timerBajarHelicoptero, 0);
    }else{
        alturaHelicoptero = 0.0;
        glutTimerFunc(1000, timerFrenarHelice, 0);
    }
}

void timerMoverHelicoptero(int t){
    movHelicoptero += 0.2;
    if(movHelicoptero < 100){
        glutTimerFunc(50, timerMoverHelicoptero, 0);
    }else{
        glutTimerFunc(1500, timerBajarHelicoptero, 0);
    }
}

void timerSubirHelicoptero(int t){
    alturaHelicoptero += 0.2;
    if(alturaHelicoptero < 20){
        glutTimerFunc(50, timerSubirHelicoptero, 0);
    }else{
        glutTimerFunc(500, timerMoverHelicoptero, 0);
    }
}

void timerHelice(int t){
    velHelice += 1;
    if (velHelice < 15){
        glutTimerFunc(2000, timerHelice, 0);
    }else{
        glutTimerFunc(0, timerSubirHelicoptero, 0);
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

