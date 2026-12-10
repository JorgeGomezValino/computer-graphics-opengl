// inclusión de bibliotecas:
#include <windows.h>
#include <glut.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "define.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Definición de constantes que serán empleadas en el programa
#define PI 3.14
#define INCREMENTO .02
#define DISTANCIA 1

// se inicializa la cámara a 1 para tener una visión global cuando se inicia el programa
int camara = 1;

// variables que se emplean para calcular la posición de la cámara en coordenadas esféricas
extern float alpha;
extern float beta;

// se declaran funciones externas del otro script
extern void myTelescopio(float distancia, float angulo, float distanciaObj, float anguloObjeto);
extern void myTeclado(unsigned char tras, int x, int y);
extern int myEsfera(void);
void myTeclasespeciales(int cursor, int x, int y);

// variables para dibujar las órbitas y esferas
extern int orbita;
int lista_orbita;
int esfera;

//Variables de iluminación
GLfloat Ambiente[] = { 0.0f,0.0f,0.0f,1.0f };
GLfloat Difusa[] = { 1.0f,1.0f,1.0f,1.0f };
GLfloat SpecRef[] = { 0.0f,1.0f,1.0f,1.0f };
GLfloat Specular[] = { 1.0f,1.0f,1.0f,1.0f };

//Variables de definición de la posición del foco y dirección de iluminación
GLfloat luzPos[] = { 0.0f,0.0f,0.0f,1.0f };
GLfloat spotDir[] = { 1.0f,1.0f,1.0f };

// ancho y alto de la ventana (se usa después para el aspect ratio)
int ancho = 800;
int alto = 800;

// ángulo de visión vertical
float anguloVisionVertical = 45.0f;

// PARA RECORDAR COMO ES LA ESTRUCTURA:
//typedef struct {
//    float distancia;
//    float velocidad_trans;
//    float angulo_trans;
//    float velocidad_rot;
//    float angulo_rot;
//    int tamano;
//    int listaRender;
//    float r, g, b;
//} objeto;

// se definen e inicializan los objetos (astros) que se van a representar
objeto sol = { 0,0,0, -5,0,20,0, 1.0, 0.8, 0.2 };
objeto mercurio = { 35, 20,0,5,0,5,0,0.6, 0.6, 0.6 };
objeto venus = { 58, 3, 0, 2.5f, 0, 10,0, 0.9, 0.8, 0.5 };
objeto tierra = { 120, 4,0,1,0,15,0, 0.1, 0.5, 0.8 };
objeto marte = { 165, 5,0,1,0,10,0, 0.7, 0.2, 0.1 };
objeto jupiter = { 200, 1, 0, 2,0, 20, 0,0.8, 0.6, 0.2 };
objeto saturno = { 280, 2, 0, 2,0, 16,0, 0.9, 0.8, 0.6 };
objeto urano = { 380, 1.5, 0, 1, 0, 15, 0,0.4, 0.6, 0.8 };
objeto neptuno = { 460, 1, 90, 8,2,14,0,0,0,0.5 };
objeto luna = { 24, -6, 0, 1, 0, 5, 0, 0.8,0.8,0.8 };
objeto ISS = { 34, 6, 0, 1, 0, 5, 0, 0.9,0.2,0.9 };

int text;

// función que se emplea para cargar todas las texturas
unsigned int cargarTexturas(char* ruta) {
    // load and create a texture
        // -------------------------
    unsigned int textura;
    glGenTextures(1, &textura);
    glBindTexture(GL_TEXTURE_2D, textura); // all upcoming GL_TEXTURE_2D operations now have effect on this texture object
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);    // set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load image, create texture and generate mipmaps
    int width, height, nrChannels;
    // The FileSystem::getPath(...) is part of the GitHub repository so we can find files on any IDE/platform; replace it with your own image path.
    unsigned char* data = stbi_load(ruta, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        //gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, width, height, GL_RGB, GL_UNSIGNED_BYTE, data); //con mimap

    }
    else
    {
        printf("ERROR AL CARGAR TEXTURA\n");
        //std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
    return textura;
}

// esta función se usa para reajustar el tamaño de la ventana cuando éste cambia
void cambio_ventana(GLint anchoNuevo, GLint alturaNueva) {

    ancho = anchoNuevo;
    alto = alturaNueva;
    glViewport(0, 0, anchoNuevo, alturaNueva); // se actualiza el viewport con las nuevas medidas
    glMatrixMode(GL_PROJECTION); // se activa la matriz de proyeccion y se pone a uno (matriz de identidad)
    glLoadIdentity();
    gluPerspective(anguloVisionVertical, (float)ancho / (float)alto, 1.0, 500.0); // se establece una proyección en perspectiva
    glutPostRedisplay(); // se actualiza la pantalla

}

// función que actualiza continuamente la pantalla cuando no hay eventos de entrada
void Idle(void) {

    glutPostRedisplay(); // se redibuja la ventana

}

// función que se llama cuando se selecciona una opción del menú
void opciones_menu(int opcion) {

    switch (opcion) { // dependiendo de la opción seleccionada se establece una cámara u otra
    case 1:
        camara = 1;
        break;
    case 2:
        camara = 2;
        break;
    case 3:
        camara = 3;
        break;
    case 4:
        camara = 4;
        break;
    case 5:
        camara = 5;
        break;
    case 6:
        camara = 6;
        break;
    case 7:
        camara = 7;
        break;
    case 8:
        camara = 8;
        break;
    case 9:
        camara = 9;
        break;
    case 10:
        camara = 10;
        break;
    case 11:
        camara = 11;
        break;
    default:
        break;
    }
}

// crea un menú con diferentes opciones para seleccionar cámaras
void myMenu() {

    int menu;
    menu = glutCreateMenu(opciones_menu); // se crea un menú nuevo
    glutAddMenuEntry("Global", 1);
    glutAddMenuEntry("Sol", 2);
    glutAddMenuEntry("Mercurio", 3);
    glutAddMenuEntry("Venus", 4);
    glutAddMenuEntry("Marte", 5);
    glutAddMenuEntry("Jupiter", 6);
    glutAddMenuEntry("Saturno", 7);
    glutAddMenuEntry("Urano", 8);
    glutAddMenuEntry("Neptuno", 9);
    glutAddMenuEntry("Luna", 10);
    glutAddMenuEntry("ISS", 11);
    glutAttachMenu(GLUT_RIGHT_BUTTON); // asocia el menú al botón derecho del ratón

}

// se encarga de configurar la vista de la cámara
void myCamara(void) {

    float aspectRatio = (float)ancho / (float)alto; // se establece la proporción de la ventana (aspect ratio) para que los objetos se vean sin distorsiones
    glMatrixMode(GL_PROJECTION); // se activa la matriz de proyeccion y se pone a uno (matriz de identidad)
    glLoadIdentity();
    glOrtho(-400.0 * aspectRatio, 400.0f * aspectRatio, -400.0, 400.0f, -500, 500.0f); // se establece una proyección ortográfica (para que los objetos se vean siempre a la misma escala sin inmportar la distancia al observador)
    gluLookAt(((float)DISTANCIA * (float)sin(alpha) * cos(beta)), ((float)DISTANCIA * (float)sin(beta)), ((float)DISTANCIA * cos(alpha) * cos(beta)), 0, 0, 0, 0, cos(beta), 0); // configuración de la posición y orientación de la cámara

}

// se emplea para ver la vista de cada planeta desde la Tierra (utiliza una proyección con perspectiva, frente a la ortográfica de myCamara())
void myTelescopio(float distancia, float angulo, float distanciaObj, float anguloObjeto) {

    glMatrixMode(GL_PROJECTION); // se activa la matriz de proyeccion y se pone a uno (matriz de identidad)
    glLoadIdentity();
    gluPerspective(45.0, (float)ancho / (float)alto, 1.0, 2000.0); // se emplea gluPerspective para obtener una visión con perspectiva (pues estaremos mirando desde los planetas)
    gluLookAt(distancia * cos(angulo * PI / 180.0), 0, -1 * distancia * sin(angulo * PI / 180.0), distanciaObj * cos(anguloObjeto * PI / 180.0), 0, -1 * distanciaObj * sin(anguloObjeto * PI / 180), 0, 1, 0); // configuración de la posición y orientación de la cámara

}

// es similar a la función de arriba, solo que en lugar de ver la vista desde un planeta sirve para mirar desde los dos satélites que tiene el programa (Luna e ISS)
void myTelescopioSatelite(float distancia, float angulo, float distanciaObj, float anguloObjeto) {

    glMatrixMode(GL_PROJECTION); // se activa la matriz de proyeccion y se pone a uno (matriz de identidad)
    glLoadIdentity();
    gluPerspective(-45, (float)ancho / (float)alto, 1.0, 2000); // se emplea gluPerspective para obtener una visión con perspectiva (pues estaremos mirando desde los planetas)
    gluLookAt(distancia * cos(angulo * PI / 180), 0, -1 * distancia * sin(angulo * PI / 180.0), distancia * cos(angulo * PI / 180.0) + distanciaObj * cos((angulo + anguloObjeto) * PI / 180.0), 0, -1 * distancia * sin(angulo * PI / 180.0) - distanciaObj * sin((angulo + anguloObjeto) * PI / 180.0), 0, 1, PI / 6); // configuración de la posición y orientación de la cámara

}

// se emplea para dibujar las órbitas de los planetas
void cargar_orbita() {

    lista_orbita = glGenLists(1); // se genera un identificador para la lista de visualización de la órbita
    glNewList(lista_orbita, GL_COMPILE); // comienza la definición de la lista de visualización de la órbita (que será un círculo)
    glBegin(GL_LINE_LOOP); // se inicia la definición de un conjunto de segmentos de línea (la órbita)
    float angulo = -PI; // se emplea un bucle para iterar entre -PI y PI y así crear la circunferencia
    while (angulo < PI) {
        glVertex3f(15 * sin(angulo), 0, 15 * cos(angulo)); // se genera el circulo con un radio de 15 unidades
        angulo += 0.01; // se va aumentando gradualmente el ángulo en cada iteración para que se escoge un valor de 0.01 para que haya más densidad de puntos y la línea de la órbita quede lo menos segmentada posible
    }
    glEnd();
    glEndList();

}

// se encarga de renderizar una órbita de un radio especificado alrededor de un astro
void myOrbita(float radio) {

    glPushMatrix(); // se guarda el estado actual de la matriz
    glScalef(radio / 15.0, radio / 15.0, radio / 15.0f); // se escala la órbita para que tenga el radio especificado
    glCallList(lista_orbita); // se llama a la lista de visualización de la órbita 
    glPopMatrix(); // se restaura el modelo anterior de la matriz

}

// se emplea para dibujar los planetas
void dibujarPlaneta(objeto planeta) {

    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotatef(planeta.angulo_trans, 0.0, 1.0, 0.0); // se rota el planeta alrededor del eje Y según su ángulo de translación
    glTranslatef(planeta.distancia, 0.0, 0.0); // se traslada el planeta a su posición en la órbita
    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotatef(planeta.angulo_rot, 0.0, 1.0, 0); // se rota el planeta alrededor del eje Y según su ángulo de rotación
    glColor3f(planeta.r, planeta.g, planeta.b); // se establece el color del planeta
    glScalef(planeta.tamano, planeta.tamano, planeta.tamano); // se escala el planeta según su tamaño
    glBindTexture(GL_TEXTURE_2D, planeta.textura); // se establecen las texturas de los planetas
    glCallList(planeta.listaRender); // se renderiza el modelo del planeta
    glPopMatrix(); // se restauran los estados previos de la matriz
    glPopMatrix();
    glDisable(GL_LIGHTING); // desactiva la iluminación para las órbitas
    glColor3f(planeta.r * 0.5, planeta.g * 0.5, planeta.b * 0.5); // se establece el color para la órbita del planeta (un poco más oscuro)
    if (orbita == 1) { // bucle que dibuja la órbita del planeta si la variable está activada

        myOrbita(planeta.distancia);

    }
    glEnable(GL_LIGHTING); // se activa la iluminación para lo que se dibuje después
}

// se emplea para dibujar los anillos de un planeta (en este caso Saturno y Urano)
void dibujar_anillos(objeto planeta, float radio, float angulo) {

    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotatef(planeta.angulo_trans, 0.0, 1.0, 0.0); // se rota alrededor del eje Y según el ángulo de translación del planeta
    glTranslatef(planeta.distancia, 0.0, 0.0); // se traslada al punto donde se van a dibujar los anillos del planeta
    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotated(angulo, 1.0, 0, 0); // se rotan los anillos alrededor del eje X según el ángulo especificado
    myOrbita(radio); // se dibuja la órbita de los anillos del planeta
    glPopMatrix(); // se restauran los estados previos de la matriz
    glPopMatrix();

}

// se emplea para dibujar un satélite que gira alrededor de un planeta (en este caso hay 2)
void dibujarSatelite(objeto planeta, objeto satelite) {

    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotatef(planeta.angulo_trans, 0.0, 1.0, 0.0); // se aplica el la rotación del planeta alrededor del sol
    glTranslatef(planeta.distancia, 0.0, 0.0); // se traslada al sistema de coordenadas del planeta
    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotatef(satelite.angulo_trans, 0.0, 1.0, 0.0); // se aplica la rotación del satélite sobre el planeta
    glRotatef(PI / 6, 0.0, 0.0, 1.0); // se rota el satélite adicionalmente sobre su propio eje
    glTranslatef(satelite.distancia, 0.0, 0.0); // se traslada al sistema de coordenadas del satélite
    glPushMatrix(); // se guarda el estado actual de la matriz
    glRotatef(satelite.angulo_rot, 0.0, 1.0, 0); // se aplica la rotación del satélite sobre su propio eje
    glScalef(satelite.tamano, satelite.tamano, satelite.tamano); // se escala el satélite
    glBindTexture(GL_TEXTURE_2D, satelite.textura); // se establece la textura del planeta
    glColor3f(satelite.r, satelite.g, satelite.b); // se establece el color del satélite
    glCallList(satelite.listaRender); // se dibuja el satélite usando una lista de visualización
    glPopMatrix(); // se restaura el estado anterior de la matriz
    glPopMatrix();
    glPopMatrix();

}

// función para llamar a la cámara correspondiente en función del modo que se seleccione
void llamarCamara(void) {

    switch (camara) {
    case 1:
        myCamara(); // cámara predeterminada desde arriba de todo el sistema solar
        break;
    case 2:
        myTelescopio(tierra.distancia, tierra.angulo_trans, sol.distancia, sol.angulo_trans); // cámara desde el sol
        break;
    case 3:
        myTelescopio(tierra.distancia, tierra.angulo_trans, mercurio.distancia, mercurio.angulo_trans); // cámara desde Mercurio
        break;
    case 4:
        myTelescopio(tierra.distancia, tierra.angulo_trans, venus.distancia, venus.angulo_trans); // cámara desde Venus
        break;
    case 5:
        myTelescopio(tierra.distancia, tierra.angulo_trans, marte.distancia, marte.angulo_trans); // cámara desde Marte
        break;
    case 6:
        myTelescopio(tierra.distancia, tierra.angulo_trans, jupiter.distancia, jupiter.angulo_trans); // cámara desde Júpiter
        break;
    case 7:
        myTelescopio(tierra.distancia, tierra.angulo_trans, saturno.distancia, saturno.angulo_trans); // cámara desde Saturno
        break;
    case 8:
        myTelescopio(tierra.distancia, tierra.angulo_trans, urano.distancia, urano.angulo_trans); // cámara desde Urano
        break;
    case 9:
        myTelescopio(tierra.distancia, tierra.angulo_trans, neptuno.distancia, neptuno.angulo_trans); // cámara desde Neptuno
        break;
    case 10:
        myTelescopioSatelite(tierra.distancia, tierra.angulo_trans, luna.distancia, luna.angulo_trans); // cámara desde la luna
        break;
    case 11:
        myTelescopioSatelite(tierra.distancia, tierra.angulo_trans, ISS.distancia, ISS.angulo_trans); // cámara desde la estación espacial
        break;
    default:
        break;
    }

}

// se emplea para asignar las cámaras y realizar el dibujo de los planetas
void myDisplay(void) {

    float aspectRatio = (float)ancho / (float)alto; // se calcula el aspect ratio de la ventana
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // se limpia el buffer de color y el buffer de profundidad

    llamarCamara();

    glMatrixMode(GL_MODELVIEW); // se activa la matriz del modelador
    glLoadIdentity(); // se reinicializa la matriz del modelo a la identidad
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // se establece el modo de polígono
    glEnable(GL_DEPTH_TEST); // se habilita la profundidad

    // SE DIBUJAN LOS RESPECTIVOS PLANETAS:

    // sol
    glDisable(GL_LIGHTING); // se desactiva la iluminación
    dibujarPlaneta(sol);
    glEnable(GL_LIGHTING); // se vuelve a activar la iluminación

    // mercurio
    dibujarPlaneta(mercurio);

    // venus
    dibujarPlaneta(venus);

    // tierra
    dibujarPlaneta(tierra);

    // marte
    dibujarPlaneta(marte);

    // júpiter
    dibujarPlaneta(jupiter);

    // saturno
    dibujarPlaneta(saturno);
    // se dibujan los anillos a saturno
    glDisable(GL_LIGHTING); // se desactiva la iluminación para las órbitas
    dibujar_anillos(saturno, 20, 45);
    dibujar_anillos(saturno, 25, 45);
    dibujar_anillos(saturno, 30, 45);
    dibujar_anillos(saturno, 35, 45);
    glEnable(GL_LIGHTING); // se activa la iluminación para lo siguiente

    // urano
    dibujarPlaneta(urano);
    // se dibujan los anillos a urano
    glDisable(GL_LIGHTING); // se desactiva la iluminación para las órbitas
    dibujar_anillos(urano, 20, 90);
    dibujar_anillos(urano, 25, 90);
    glEnable(GL_LIGHTING); // se activa la iluminación para lo siguiente

    // neptuno
    dibujarPlaneta(neptuno);

    // luna
    dibujarSatelite(tierra, luna);

    // ISS
    dibujarSatelite(tierra, ISS);

    glFlush(); // se limpian los buffers
    glutSwapBuffers();

}

// se encarga de actualizar los movimientos de translación y rotación de los planetas
void translacion_rotacion(objeto* planeta) {

    planeta->angulo_trans += planeta->velocidad_trans; // se actualiza el ángulo de translación del planeta según su velocidad
    if (planeta->angulo_trans > 360) { // se asegura de que el ángulo de translación esté dentro del rango [-360, 360]
        planeta->angulo_trans -= 360;
    }
    else if (planeta->angulo_trans < -360) {
        planeta->angulo_trans += 360;
    }
    planeta->angulo_rot += planeta->velocidad_rot; // se actualiza el ángulo de rotación del planeta según su velocidad

}

// se encarga de actualizar las posiciones y rotaciones de los planetas
// controla el movimiento continuo de cada astro
void myMovimiento() {

    // SE EJECUTA LA FUNCIÓN DE translacion_rotacion PARA CADA ASTRO:

    // sol
    translacion_rotacion(&sol);

    // mercurio
    translacion_rotacion(&mercurio);

    // venus
    translacion_rotacion(&venus);

    // tierra
    translacion_rotacion(&tierra);

    // marte
    translacion_rotacion(&marte);

    // júpiter
    translacion_rotacion(&jupiter);

    // saturno
    translacion_rotacion(&saturno);

    // urano
    translacion_rotacion(&urano);

    // neptuno
    translacion_rotacion(&neptuno);

    // luna
    translacion_rotacion(&luna);

    // ISS
    translacion_rotacion(&ISS);

    glutPostRedisplay(); // se actualiza la ventana
    glutTimerFunc(MYTIEMPO, myMovimiento, 0); // se establece un temporizador para que la función se vuelva a llamar al terminar MYTIEMPO

}

// se emplea para inicializar algunos valores
void openGlInit() {

    glClearDepth(1.0f); // se establece el valor de limpieza del buffer de profundidad a 1.0
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // se establece el color de fondo    

    // para meter la textura del fondo con estrellas
    glEnable(GL_TEXTURE_2D);
    GLuint fondo = cargarTexturas("fondo.jpeg");

    glEnable(GL_DEPTH_TEST); // se habilita el uso del buffer de profundidad
    glEnable(GL_CULL_FACE); // se habilita el culling de caras para ocultar las caras traseras
    glCullFace(GL_BACK); // se indica que se ocultará la cara trasera de los objetos

}

// función main del programa
int main(int argc, char** argv) {

    glutInit(&argc, argv); // se inicializa el GLUT y se crea la ventana
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(ancho, alto);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutCreateWindow("Sistema solar");

    glClearDepth(1.0f); // se establece el valor de limpieza del buffer de profundidad a 1.0
    glEnable(GL_DEPTH_TEST); // habilita el buffer de profundidad
    glEnable(GL_CULL_FACE); // habilita el culling de caras
    glEnable(GL_NORMALIZE); // normaliza las normales

    glEnable(GL_TEXTURE_2D); // se habilitan las texturas
    glShadeModel(GL_SMOOTH); // se habilita el modo de sombreado

    glutIdleFunc(Idle); // función que actualiza la pantalla cuando no hay eventos de entrada
    glutDisplayFunc(myDisplay); // funciones para manejar el teclado
    glutKeyboardFunc(myTeclado);
    glutSpecialFunc(myTeclasespeciales);
    glutReshapeFunc(cambio_ventana); // función que maneja los cambios de tamaño de ventana

    // se establece la iluminación:

    glLightfv(GL_LIGHT0, GL_AMBIENT, Ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, Difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, Specular);
    glLightfv(GL_LIGHT0, GL_POSITION, luzPos);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDir);

    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 179.9f); // efecto de foco

    glEnable(GL_LIGHT0); // se activan las luces
    glEnable(GL_LIGHTING);

    glEnable(GL_COLOR_MATERIAL); // se define el seguimiento del color como propiedad luminosa de los materiales
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glMatrixMode(GL_PROJECTION); // configuración de la matriz de proyección
    glLoadIdentity();
    gluPerspective(anguloVisionVertical, (float)ancho / (float)alto, 1.0, 800.0); // se configura la perspectiva

    esfera = myEsfera(); // se inicializan los objetos
    cargar_orbita();

    openGlInit(); // se inicializa openGL

    // se asigna a cada planeta una esfera para su renderizado
    sol.listaRender = esfera;
    mercurio.listaRender = esfera;
    venus.listaRender = esfera;
    tierra.listaRender = esfera;
    luna.listaRender = esfera;
    ISS.listaRender = esfera;
    marte.listaRender = esfera;
    jupiter.listaRender = esfera;
    saturno.listaRender = esfera;
    urano.listaRender = esfera;
    neptuno.listaRender = esfera;

    sol.textura = cargarTexturas("sol.jpeg");
    mercurio.textura = cargarTexturas("mercurio.jpeg");
    venus.textura = cargarTexturas("venus.jpeg");
    tierra.textura = cargarTexturas("tierra.jpeg");
    luna.textura = cargarTexturas("luna.jpeg");
    marte.textura = cargarTexturas("marte.jpeg");
    jupiter.textura = cargarTexturas("jupiter.jpeg");
    saturno.textura = cargarTexturas("saturno.jpeg");
    urano.textura = cargarTexturas("urano.jpeg");
    neptuno.textura = cargarTexturas("neptuno.jpeg");
    ISS.textura = cargarTexturas("iss.jpg");
    //fondo.textura = cargarTexturas("fondo.jpeg");

    myMovimiento(); // inicia el movimiento de los objetos
    myMenu(); // crea el menú
    glutMainLoop(); // inicia el bucle de eventos GLUT
    return 0;

}
