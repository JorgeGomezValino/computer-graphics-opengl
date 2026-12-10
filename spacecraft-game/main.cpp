#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <glut.h>
#include <math.h>

#define PI 3.14159			
#define MAX_ROCAS  100				// numero de rocas que se generan
#define MAX_TIPOS_ROCAS 3			//variedades de rocas diferentes
#define VELOCIDAD_ROTACION_ROCA 30	// velocidad de movimiento de las rocas
#define VELOCIDAD_NAVE 40           

#define ANCHO_VENTANA 1920
#define ALTO_VENTANA 1080
#define ANCHO_NAVE 140				// Asumiendo que la nave tiene un ancho de 140 unidades
#define ALTO_NAVE 40				// Asumiendo que la nave tiene una altura de 40 unidades


int VELOCIDAD_TRASLACION_ROCA = 40;  // velocidad de movimiento de las rocas
GLint m_viewport[4];
int x, y, i, indice;
int indicesAleatoriosRocas[100];
int salud = 100;					//puntos de salud de la nave al inicio

float anguloRoca = 0;
float xNave = 0, yNave = 0;					//Coordenadas de la nave
float xRoca[100], yRoca[100];				//coordenadas roca
float inicioBarraSalud = 1920;				//Coordenada inicial de la barra de salud
GLint roca[100];						    //comprobar roca
bool iniciarJuego = false, juegoTerminado = false;

GLfloat a[][2] = { 0,-50, 70,-50, 70,70, -70,70 };
GLfloat CuerpoAlienigena[][2] = { {0,0}, {1,9}, {0,12}, {-15,10}, {-16,0},{0,0} };

void dibujar();
void generarRocas();
void mostrarTexto(float x, float y, float z, const char* stringToDisplay) {
	int length;
	glRasterPos3f(x, y, z);
	length = strlen(stringToDisplay);

	for (int i = 0; i < length; i++) {
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, stringToDisplay[i]);
	}
}
void inicializarArrayRocas() {
	for (int i = 0; i < MAX_ROCAS; i++) {
		indicesAleatoriosRocas[i] = rand() % MAX_TIPOS_ROCAS;
		roca[i] = true;
	}

	xRoca[0] = -(200 * MAX_ROCAS) - 960;             //LÍNEA DE INICIO para la aparición de rocas

	for (int i = 0; i < MAX_ROCAS; i++) {				//aparición aleatoria yIndex para cada roca
		yRoca[i] = rand() % 960;
		if (int(yRoca[i]) % 2)
			yRoca[i] *= -1;
		xRoca[i + 1] = xRoca[i] + 200;				//xIndex de roca alineado con un hueco de 200 unidades
	}
}

void circulo(int x, int y)
{
	float th;
	glColor3f(0, 0, 1);
	glBegin(GL_POLYGON);
	for (int i = 0; i < 360; i++)
	{
		th = i * (3.1416 / 180);
		glVertex2f(x + 13 * cos(th), y + 13 * sin(th));
	}

	glEnd();
}
void dibujarCuerpoAlienigena()
{
	glColor3f(0, 1, 0);				//color del cuerpo
	glBegin(GL_POLYGON);
	for (i = 0; i <= 5; i++)
		glVertex2fv(CuerpoAlienigena[i]);
	glEnd();
	glColor3f(0, 0, 0);			//contorno del cuerpo
	glLineWidth(1);
	glBegin(GL_LINE_STRIP);
	for (i = 0; i <= 5; i++)
		glVertex2fv(CuerpoAlienigena[i]);
	glEnd();
}
void dibujarCaraAlienigena()
{
	circulo(-8, 24);
	glColor3f(0, 0, 0);
	glBegin(GL_LINES);
	glLineWidth(5);
	glVertex2f(-14, 19);
	glVertex2f(-2, 19);
	glEnd();

}
void dibujarOjosAlienigena()
{

	glColor3f(0, 1, 1);
	glPushMatrix();
	glRotated(-5, 0, 0, 1);
	glTranslated(-7, 27.5, 0);      //Ojo izquierdo
	glScalef(2.5, 4, 0);
	glutSolidSphere(1, 20, 30);
	glPopMatrix();
	glPushMatrix();
	glRotated(-1, 0, 0, 1);
	glTranslated(-13, 27.5, 0);							//Ojo derecho	
	glScalef(2.5, 4, 0);
	glutSolidSphere(1, 100, 100);
	glPopMatrix();
}
void dibujarAlienigena()
{
	dibujarCuerpoAlienigena();
	dibujarCaraAlienigena();
	dibujarOjosAlienigena();
}
void dibujarCuerpoNave() //HECHO
{
	glColor3f(1, 0, 0);				//BASE
	glPushMatrix();
	glScalef(70, 20, 1);
	glutSolidSphere(1, 50, 50);
	glPopMatrix();
	glPushMatrix();							//LUCES DE LA NAVE
	glScalef(3, 3, 1);
	glTranslated(-20, 0, 0);			//1
	glColor3f(0, 1, 0);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//2
	glColor3f(0, 0, 1);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//3
	glColor3f(0, 1, 0);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//4				
	glColor3f(0, 0, 1);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//5
	glColor3f(0, 1, 0);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//6			
	glColor3f(0, 0, 1);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//7
	glColor3f(0, 1, 0);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//8				
	glColor3f(0, 0, 1);
	glutSolidSphere(1, 1000, 1000);
	glTranslated(5, 0, 0);					//9
	glColor3f(0, 1, 0);
	glutSolidSphere(1, 1000, 1000);
	glPopMatrix();
}
void dibujarNave()
{
	glPushMatrix();
	glLineWidth(3);
	glColor3f(0, 0., 0);
	glScalef(7, 4, 1);
	glTranslated(-1.9, 5.5, 0);
	glutWireSphere(1, 8, 8);
	glPopMatrix();
}
void dibujarCupulaNave()
{
	glColor4f(0.7, 1, 1, 0.0011);
	glPushMatrix();
	glTranslated(0, 30, 0);
	glScalef(35, 50, 1);
	glutSolidSphere(1, 50, 50);
	glPopMatrix();
}

void dibujarRoca(int indiceRoca) 
{
	glPushMatrix();
	glLoadIdentity();
	switch (indiceRoca)              //EXISTEN 3 TIPOS DE ROCAS                         
	{
	case 0:

		glTranslated(xRoca[indice], yRoca[indice], 0);
		glRotatef(anguloRoca, 0, 0, 1);
		glTranslated(0, 0, 0);
		glColor3f(0.4f, 0.0f, 0.0f);
		glScalef(35, 35, 1);
		glutSolidSphere(1, 9, 50);
		break;

	case 1:
		glColor3f(1.0f, 0.8f, 0.8f);
		glTranslated(xRoca[indice], yRoca[indice], 0);
		glRotatef(anguloRoca, 0, 0, 1);
		glTranslated(0, 0, 0);
		glScalef(40, 30, 1);
		glutSolidSphere(1, 9, 50);
		break;

	case 2:
		glColor3f(0.2f, 0.2f, 0.0f);
		glTranslated(xRoca[indice], yRoca[indice], 0);
		glRotatef(anguloRoca, 0, 0, 1);
		glTranslated(0, 0, 0);
		glScalef(60, 25, 1);
		glutSolidSphere(1, 9, 50);
		break;
	}
	glPopMatrix();
}

bool comprobarSiNaveEstaSegura() {
	for (int i = 0; i < MAX_ROCAS; i++) {
		if (roca[i] & ((xNave >= (xRoca[i] / 2 - 70) && xNave <= (xRoca[i] / 2 + 70) && yNave >= (yRoca[i] / 2 - 18) && yNave <= (yRoca[i] / 2 + 53)) || (yNave <= (yRoca[i] / 2 - 20) && yNave >= (yRoca[i] / 2 - 90) && xNave >= (xRoca[i] / 2 - 40) && xNave <= (xRoca[i] / 2 + 40))))
		{
			roca[i] = 0;
			return false;
		}
	}
	return true;
}
void crearNave() {
	glPushMatrix();
	glTranslated(xNave, yNave, 0);
	if (!comprobarSiNaveEstaSegura() && salud) {
		salud -= 10;
		inicioBarraSalud -= 384; //para que la barra baje proporcionalmente
	}
	dibujarCupulaNave();
	glPushMatrix();
	glTranslated(4, 19, 0);
	dibujarAlienigena();
	glPopMatrix();
	dibujarNave();
	dibujarCuerpoNave();
	glEnd();
	glPopMatrix();
}
void mostrarBarraSalud() {

	glColor3f(1, 0, 0);
	glBegin(GL_POLYGON);
	glVertex2f(-inicioBarraSalud, 1080);
	glVertex2f(1920, 1080);
	glVertex2f(1920, 1040);
	glVertex2f(-inicioBarraSalud, 1040);
	glEnd();
	char temp[40];
	sprintf_s(temp, "  SALUD = %d", salud);
	mostrarTexto(-100, 1000, 0.4, temp);
	//glColor3f(1, 0, 0);
}

void mostrarPantallaJuego()
{
	glClearColor(0, 0, 0, 1);
	mostrarBarraSalud();
	glScalef(2, 2, 0);
	if (salud) {
		crearNave();
	}
	else {
		juegoTerminado = true;
	}

	generarRocas();

}
void generarRocas() {

	if (xRoca[0] >= 1920) {      //Si la última pantalla llega al final de la pantalla, entonces pasa al siguiente nivel
		inicializarArrayRocas();
		mostrarPantallaJuego();
	}

	for (int i = 0; i < MAX_ROCAS; i++) {
		indice = i;
		xRoca[i] += VELOCIDAD_TRASLACION_ROCA;
		if (roca[i])             
			dibujarRoca(indicesAleatoriosRocas[i]);
	}
	anguloRoca += VELOCIDAD_ROTACION_ROCA;
	if (anguloRoca > 360) anguloRoca = 0;
}
void actualizar() {
	glClear(GL_COLOR_BUFFER_BIT);
	glViewport(0, 0, 1920, 1080);
	mostrarPantallaJuego();

	if (juegoTerminado)
		exit(0);
	glScalef(1 / 2, 1 / 2, 0);
	glFlush();
	glLoadIdentity();
	glutSwapBuffers();
}
void teclas(unsigned char tecla, int x, int y) {
	if (tecla == 'd') xNave += VELOCIDAD_NAVE;
	if (tecla == 'a') xNave -= VELOCIDAD_NAVE;
	if (tecla == 'w') yNave += VELOCIDAD_NAVE;
	if (tecla == 's') yNave -= VELOCIDAD_NAVE;

	// Mantener la nave dentro de los límites de la ventana
	if (xNave + ANCHO_NAVE / 2 > 960) xNave = 960 - ANCHO_NAVE / 2;
	if (xNave - ANCHO_NAVE / 2 < -960) xNave = -960 + ANCHO_NAVE / 2;
	if (yNave + ALTO_NAVE / 2 > 540) yNave = 540 - ALTO_NAVE / 2;
	if (yNave - ALTO_NAVE / 2 < -540) yNave = -540 + ALTO_NAVE / 2;

	actualizar();
}

void miInit()
{
	glClearColor(0.5, 0.5, 0.5, 0);
	glColor3f(1.0, 0.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-1920, 1920, -1080, 1080);     
	glMatrixMode(GL_MODELVIEW);
}

void IdleCallBack() {			//cuando no hay interacción del usuario
	actualizar();
}
void main(int argc, char** argv) {

	glutInit(&argc, argv);
	glutInitWindowSize(1920, 1080);
	glutInitWindowPosition(90, 0);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutCreateWindow("NAVE");
	glutDisplayFunc(actualizar);

	glutKeyboardFunc(teclas);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glutIdleFunc(IdleCallBack);
	glGetIntegerv(GL_VIEWPORT, m_viewport);
	miInit();
	glClearColor(0, 0, 0, 1);
	inicializarArrayRocas();
	glutFullScreen();
	glutMainLoop();
}
