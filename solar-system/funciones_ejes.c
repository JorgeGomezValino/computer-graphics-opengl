// inclusión de bibliotecas:
#include <windows.h>
#include <glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// definición de constantes
#define INCREMENTO .02
#define DISTANCIA 1
#define PI 3.1416

// variable que indica si las órbitas están visibles
int orbita = 1;

// variables para los movimientos
float alpha = PI / 4;
float beta = PI / 6;

void myTeclado(unsigned char tras, int x, int y)
{
    switch (tras) {
        // si se pulsa el 0 se ocultan las órbitas
        // si las órbitas están ocultas, se muestran
    case '0':
        orbita = !orbita;
        break;
        // si se pulsa el 9 se quita la iluminación del dibujo
    case '9':

        break;
        // si se pulsa el 1 se sale del programa
    case '1':
        exit(0);
        break;
    default:
        break;
    }
    // si se modifica algo se dibuja de nuevo
    glutPostRedisplay();
}

void myTeclasespeciales(int cursor, int x, int y)
{
    switch (cursor)
    {
        // GIROS DE LA CÁMARA:
        // flecha arriba
    case GLUT_KEY_UP:
        beta += INCREMENTO;
        break;
        // flecha abajo
    case GLUT_KEY_DOWN:
        beta -= INCREMENTO;
        break;
        // flecha derecha
    case GLUT_KEY_RIGHT:
        alpha -= INCREMENTO;
        break;
        // flecha izquierda
    case GLUT_KEY_LEFT:
        alpha += INCREMENTO;
        break;
    default:
        break;
    }

    // se limitan los ángulos alpha y beta en el rango [0, 2*PI]
    if (alpha >= PI * 2.0 && alpha <= 0) alpha = 0;
    if (beta >= PI * 2.0 && beta <= 0) beta = 0;

    // si se modifica algo se dibuja de nuevo
    glutPostRedisplay();
}

// función para dibujar los ejes
void myEjes() {

    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(10.0f, 0.0f, 0.0f);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 10.0f, 0.0f);
    glEnd();

    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0, 10.0f);
    glEnd();

}
