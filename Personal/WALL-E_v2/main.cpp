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
float desplaza = 50;

// Animacion Rueda
float anguloRueda = 0;
float velRueda    = 0.1;
bool girarRuedas  = true;

// Animacion Cabeza
bool movCabeza = false;
bool movCabeza2 = false;
float anguloCabeza    = 0;
float velCabeza = 0.1;

//Animacion Caja
bool soltarCaja     = false;
bool cajaEnSuelo    = false;
bool cajaTermino    = false;
float cajaX         = -14.5;
float cajaY         = 12.8;
float cajaZ         = 0;
float rotRodarCaja  = 0;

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
    glColor3ub(214,214,214);
    glBegin(GL_QUADS);
        glVertex3d(-100,0,-100);
        glVertex3d(100,0,-100);
        glVertex3d(100,0,100);
        glVertex3d(-100,0,100);
    glEnd();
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

// La una cara (del lado derecho) y se duplica para lo demás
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
        glTranslated(-8.0, 12.2, 0);

        glPushMatrix();
            glColor3ub(127, 105, 94);
            glScaled(0.1, 0.7, 1.5);
            glutSolidCube(5);
        glPopMatrix();

        glPushMatrix();
            glTranslated(-0.27, 0.0, 0.0);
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
            glTranslated(-0.27, 0.0, 0.0);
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
            glTranslated(0.27, 0.0, 0.0);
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
                glTexCoord2d(0, 0); glVertex3d(-3.2, -0.45, 0.0);
                glTexCoord2d(1, 0); glVertex3d( 3.2, -0.45, 0.0);
                glTexCoord2d(1, 1); glVertex3d( 3.2,  0.45, 0.0);
                glTexCoord2d(0, 1); glVertex3d(-3.2,  0.45, 0.0);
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
            glTranslated(0.0, 0.0, 2.27);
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
        glTranslated(0.0, 25, 0.0);
        glRotated(90,1,0,0);
        glRotated(-90,0,0,1);
        glScaled(2,2,2);

        // visor
        visor(1, -0.45,1);
        visor(-1, 0.45,-1);

        // union
        glPushMatrix();
            glColor3ub(67, 71, 72);
            glTranslated(0.0, -1, 0.8);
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
        glTranslated(-10, 5, 0);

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
    if(iniciarAnimacion){
        desplaza -= 0.05;
    }
    glPushMatrix();
        glTranslated(desplaza,0,0);
        walle();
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

    piso();
    dibujarejes();

    //cajaEstatica();
    MiWalle();

    glutSwapBuffers();
}

void timer(int t){
    glutPostRedisplay();
    glutTimerFunc(0,timer,0);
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
    glutCreateWindow("WALL-E con Texturas");
    cargarImagenes();
    glutReshapeFunc(iniciarVentana);
    glutDisplayFunc(dibujar);
    glutTimerFunc(0,timer,0);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclado_especial);
    glutMainLoop();
    return 0;
}
