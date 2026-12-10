// inclusión de librerías
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// definición de constantes
#define CR 0.0175
#define MYTIEMPO 41

typedef struct {

    float x;
    float y;
    float z;

} punto;

typedef struct{

    float x;
    float y;
    float z;

} vector;


// defino el objeto genérico (astro)
// está dotado de velocidad y aceleración lineal y angular
typedef struct{

    float distancia;
    float velocidad_trans;
    float angulo_trans;
    float velocidad_rot;
    float angulo_rot;
    int tamano;
    int listaRender;
    float r,g,b; // se definen 3 variables correspondientes a los colores (red, green, blue) para inicializarlas al principio del programa y no tener que andar cambiandolas después
    GLuint textura;

} objeto;

// funciones necesarias para el programa
void myCamara();
void myTeclado(unsigned char tras, int x, int y);
void myTeclasespeciales(int cursor, int x, int y);
void myEjes();
void myTelescopio(float distancia, float angulo, float distanciaObj, float anguloObjeto);
