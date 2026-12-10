#include <glad.h>
#include <glfw3.h>
#include <stdio.h>
#include <iomanip>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "esfera.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

unsigned int VAOEjes, VAOEsfera, VAOCubo, VAOCuadrado;

double tiempoActual, ultimoTiempo=0;

int indicePiscina, numText = 16;

const float constanteMovimiento = 0.01f;
float x, z, angBrazo11, angBrazo12, angBrazo21, angBrazo22, angCam1 = 60.0f, radioCam = 100.0f, fov = 60.0f, direccion, velocidad;

void myTeclado(GLFWwindow* window, int key, int scancode, int action, int mods);
void window_size_callback(GLFWwindow* window, int width, int height);

unsigned int ancho = 800;
unsigned int alto = 800;
unsigned int camara;

GLuint textPiscina[16];

glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);
glm::vec3 lightPos = glm::vec3(0.0f, 0.0f, 0.0f);

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

GLuint cargarTextura(const char* nombreArchivo) {
	
	GLuint textura;
	stbi_set_flip_vertically_on_load(true);
	glGenTextures(1, &textura);
	glBindTexture(GL_TEXTURE_2D, textura);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width, height, nrChannels;
	unsigned char* data = stbi_load(nombreArchivo, &width, &height, &nrChannels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Error cargando textura" << std::endl;
	}
	stbi_image_free(data);
	return textura;

}

// se emplea para inicializar varios parámetros para el programa
void openGlInit() {
	glClearDepth(1.0f); // valor del buffer de profundidad
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // se borra el buffer de la ventana
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE); // se ocultan las caras back
	glCullFace(GL_BACK);
	glEnable(GL_TEXTURE_2D); // se activan las texturas
}

// se emplea para tener en cuenta el tiempo para el movimiento del agua
void tiempo() {

	tiempoActual = glfwGetTime();
	if ((tiempoActual - ultimoTiempo) > 0.1f) {
		ultimoTiempo = tiempoActual;
		indicePiscina++; // de esta forma el agua se va moviendo, al cambiar el índice
	}

}

class Objeto {

public:

	// variables miembro públicas
	glm::vec3 escalaBase = glm::vec3(100.0f, 100.0f, 100.0f), posLocal, color, distorsion;
	glm::mat4 rotLocal, matW;
	GLenum primitivas = GL_TRIANGLES, poligonos = GL_FILL;
	unsigned int VAO, numElementos;
	GLuint shader, text1, text2;

	// constructor predeterminado
	Objeto() {};

	// constructor parametrizado
	Objeto(glm::vec3 color, unsigned int VAO, unsigned int numElementos, GLuint shader) {
		// se asigna el color
		this->color = color;
		this->VAO = VAO;
		this->numElementos = numElementos;
		this->shader = shader;
		distorsion = glm::vec3(1.0f, 1.0f, 1.0f);
		posLocal = glm::vec3(0.0f, 0.0f, 0.0f);
		rotLocal = glm::mat4();
		matW = glm::mat4();
	};

	// función para obtener la matriz de transformación del mundo
	void setMatW(glm::mat4 matW) {
		this->matW = matW;
	}

	// función para obtener la matriz de transformación local
	glm::mat4 getMatTL() {
		glm::mat4 matriz = glm::mat4();
		matriz = glm::scale(glm::mat4(), escalaBase) * glm::translate(glm::mat4(), posLocal) * rotLocal * glm::scale(glm::mat4(), distorsion); // escalado, transición, rotación y distorsión locales
		return matriz;
	}

	// función para obtener la matriz de transformación del mundo
	glm::mat4 getMatTransformacionWorld() {
		return matW;
	}

	// funciones para establecer el tipo de primitivas, la posición local y la distorsión
	void setTipoPrimitivas(GLenum t) {
		primitivas = t;
	}

	void setPosicionLocal(glm::vec3 pos) {
		posLocal = pos;
	}

	void setDistorsion(glm::vec3 d) {
		distorsion = d;
	}

	void setRotacionLocal(glm::mat4 rotLocal) {
		this->rotLocal = rotLocal;
	}

	void setTextura1(GLuint tex) {
		this->text1 = tex;
	}

	void setTextura2(GLuint tex) {
		this->text2 = tex;
	}

	// función para dibujar el objeto
	void dibujarObjeto(glm::vec3 eye, glm::vec3 center, glm::mat4 projection) {

		glUseProgram(shader);
		glPolygonMode(GL_FRONT_AND_BACK, poligonos);
		glBindVertexArray(VAO);

		unsigned int modelLoc = glGetUniformLocation(shader, "model");
		unsigned int viewLoc = glGetUniformLocation(shader, "view");
		unsigned int projectionLoc = glGetUniformLocation(shader, "projection");
		unsigned int objectColorLoc = glGetUniformLocation(shader, "objectColor");
		unsigned int lightColorLoc = glGetUniformLocation(shader, "lightColor");
		unsigned int lightPosLoc = glGetUniformLocation(shader, "lightPos");
		unsigned int viewPosLoc = glGetUniformLocation(shader, "viewPos");

		glm::mat4 viewMatrix = glm::lookAt(eye, center, glm::vec3(0.0f, 1.0f, 0.0f));
		glm::mat4 matCalculada = getMatTransformacionWorld() * getMatTL();
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(matCalculada));
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));
		glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniform3fv(objectColorLoc, 1, glm::value_ptr(color));
		glUniform3fv(objectColorLoc, 1, glm::value_ptr(color));
		glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));
		glUniform3fv(lightPosLoc, 1, glm::value_ptr(lightPos));
		glUniform3fv(viewPosLoc, 1, glm::value_ptr(eye));
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, text1);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, text2);

		glDrawElements(primitivas, numElementos, GL_UNSIGNED_INT, NULL);
		glBindVertexArray(0);
		glBindTexture(GL_TEXTURE_2D, 0);
		glUseProgram(0);
	}
};

// se definen las variables tipo 'objeto' del programa
Objeto ejes, cuadricula, base, articulacionBase, articulacionBrazo, brazoInf, brazoSup, piscina;

// se encarga de actualizar las coordenadas de posición X y Z de un objeto
void movimiento() {

	// Calcular el desplazamiento en el eje x sumando la componente x del vector de movimiento
	// ratio_movimiento es un factor de escala para ajustar la velocidad de movimiento
	// velocidad es la magnitud del vector de velocidad
	// sin(glm::radians(direccion)) calcula el componente x del vector de dirección en radianes
	x += constanteMovimiento * velocidad * sin(glm::radians(direccion));

	// Calcular el desplazamiento en el eje z sumando la componente z del vector de movimiento
	// ratio_movimiento es un factor de escala para ajustar la velocidad de movimiento
	// velocidad es la magnitud del vector de velocidad
	// cos(glm::radians(direccion)) calcula el componente z del vector de dirección en radianes
	z += constanteMovimiento * velocidad * cos(glm::radians(direccion));

}

// función para establecer la posición de la luz
void setLightPos() {

	glm::mat4 transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(0.0, 20.0, 0.0));
	transform = glm::rotate(transform, glm::radians(angBrazo21), glm::vec3(1.0f, 0.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(angBrazo22), glm::vec3(0.0f, 1.0f, 0.0f));
	transform = brazoSup.getMatTransformacionWorld() * transform;

	lightPos = glm::vec3(transform * glm::vec4(0, 0, 0, 1.0f));

}

// se encarga de generar los datos necesarios para renderizar ejes en un sistema de coordenadas tridimensional
void crearEjes() {

	unsigned int VBO, EBO;
	
	float vertices[] = { // se definen los vértices y los colores de los ejes
		// vértices           // colores
		0.0f, 0.0f, 0.0f,	 1.0f, 1.0f, 1.0f, // 0
		1.0f, 0.0f, 0.0f,	 1.0f, 0.0f, 0.0f, //x
		0.0f, 1.0f, 0.0f,	 0.0f, 1.0f, 0.0f, // y
		0.0f, 0.0f, 1.0f,	 0.0f, 0.0f, 1.0f, // z  
		1.0f, 1.0f, 1.0f,	 1.0f, 1.0f, 1.0f  // 1,1,1
	};

	// se definen los índices para dibujar los vértices
	unsigned int indices[] = {  // empieza desde cero
		0, 1,
		0, 2,
		0, 3,
		0, 4
	};

	// se genera el array de vértices
	glGenVertexArrays(1, &VAOEjes);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAOEjes);

	// se envian los datos de vértices al buffer de vértices
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// se envian los datos de índices al buffer de elementos
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// se configuran los atributos de vértice
	// posiciones
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// colores
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// se limpia el estado
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// se limpia y se eliminan buffers
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);

}

// se encarga de generar los datos necesarios para renderizar una esfera
void crearEsfera() {

	unsigned int VBO, EBO;

	unsigned int indices[] = {
	0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,330,331,332,333,334,335,336,337,338,339,340,341,342,343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,359,360,361,362,363,364,365,366,367,368,369,370,371,372,373,374,375,376,377,378,379,380,381,382,383,384,385,386,387,388,389,390,391,392,393,394,395,396,397,398,399,400,401,402,403,404,405,406,407,408,409,410,411,412,413,414,415,416,417,418,419,420,421,422,423,424,425,426,427,428,429,430,431,432,433,434,435,436,437,438,439,440,441,442,443,444,445,446,447,448,449,450,451,452,453,454,455,456,457,458,459,460,461,462,463,464,465,466,467,468,469,470,471,472,473,474,475,476,477,478,479,480,481,482,483,484,485,486,487,488,489,490,491,492,493,494,495,496,497,498,499,500,501,502,503,504,505,506,507,508,509,510,511,512,513,514,515,516,517,518,519,520,521,522,523,524,525,526,527,528,529,530,531,532,533,534,535,536,537,538,539,540,541,542,543,544,545,546,547,548,549,550,551,552,553,554,555,556,557,558,559,560,561,562,563,564,565,566,567,568,569,570,571,572,573,574,575,576,577,578,579,580,581,582,583,584,585,586,587,588,589,590,591,592,593,594,595,596,597,598,599,600,601,602,603,604,605,606,607,608,609,610,611,612,613,614,615,616,617,618,619,620,621,622,623,624,625,626,627,628,629,630,631,632,633,634,635,636,637,638,639,640,641,642,643,644,645,646,647,648,649,650,651,652,653,654,655,656,657,658,659,660,661,662,663,664,665,666,667,668,669,670,671,672,673,674,675,676,677,678,679,680,681,682,683,684,685,686,687,688,689,690,691,692,693,694,695,696,697,698,699,700,701,702,703,704,705,706,707,708,709,710,711,712,713,714,715,716,717,718,719,720,721,722,723,724,725,726,727,728,729,730,731,732,733,734,735,736,737,738,739,740,741,742,743,744,745,746,747,748,749,750,751,752,753,754,755,756,757,758,759,760,761,762,763,764,765,766,767,768,769,770,771,772,773,774,775,776,777,778,779,780,781,782,783,784,785,786,787,788,789,790,791,792,793,794,795,796,797,798,799,800,801,802,803,804,805,806,807,808,809,810,811,812,813,814,815,816,817,818,819,820,821,822,823,824,825,826,827,828,829,830,831,832,833,834,835,836,837,838,839,840,841,842,843,844,845,846,847,848,849,850,851,852,853,854,855,856,857,858,859,860,861,862,863,864,865,866,867,868,869,870,871,872,873,874,875,876,877,878,879,880,881,882,883,884,885,886,887,888,889,890,891,892,893,894,895,896,897,898,899,900,901,902,903,904,905,906,907,908,909,910,911,912,913,914,915,916,917,918,919,920,921,922,923,924,925,926,927,928,929,930,931,932,933,934,935,936,937,938,939,940,941,942,943,944,945,946,947,948,949,950,951,952,953,954,955,956,957,958,959,960,961,962,963,964,965,966,967,968,969,970,971,972,973,974,975,976,977,978,979,980,981,982,983,984,985,986,987,988,989,990,991,992,993,994,995,996,997,998,999,1000,1001,1002,1003,1004,1005,1006,1007,1008,1009,1010,1011,1012,1013,1014,1015,1016,1017,1018,1019,1020,1021,1022,1023,1024,1025,1026,1027,1028,1029,1030,1031,1032,1033,1034,1035,1036,1037,1038,1039,1040,1041,1042,1043,1044,1045,1046,1047,1048,1049,1050,1051,1052,1053,1054,1055,1056,1057,1058,1059,1060,1061,1062,1063,1064,1065,1066,1067,1068,1069,1070,1071,1072,1073,1074,1075,1076,1077,1078,1079
	};

	glGenVertexArrays(1, &VAOEsfera);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	// bind the Vertex Array Object first.
	glBindVertexArray(VAOEsfera);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

	// Textura
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(2);

	// Vertices
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
	glEnableVertexAttribArray(0);

	// Normales
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);

}

// se encarga de generar los datos necesarios para renderizar un cuadrado
void crearCuadrado() {
	unsigned int VBO, EBO;

	float vertices[] = {
	-0.5f, -0.5f,  0.0f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
	0.5f,  -0.5f,  0.0f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
	0.5f,   0.5f,  0.0f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
	-0.5f,  0.5f,  0.0f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f
	};

	unsigned int indices[] = {
		0, 1, 2,
		0, 2, 3
	};

	glGenVertexArrays(1, &VAOCuadrado);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glBindVertexArray(VAOCuadrado);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

// se encarga de generar los datos necesarios para renderizar un cubo
void crearCubo() {
	unsigned int VBO, EBO;

	float vertices[] = {
	-0.5f, -0.5f, +0.5f, +0.0f, +0.0f, +1.0f, +0.0f, +0.0f, // 0  vertice inferior izquierdo de la cara frontal, normal hacia +z
	-0.5f, -0.5f, -0.5f, +0.0f, +0.0f, -1.0f, +1.0f, +0.0f, // 1  vertice inferior derecho de la cara trasera, normal hacia -z
	-0.5f, +0.5f, +0.5f, +0.0f, +0.0f, +1.0f, +0.0f, +1.0f, // 2  vertice superior izquierdo de la cara frontal, normal hacia +z
	-0.5f, +0.5f, -0.5f, +0.0f, +0.0f, -1.0f, +1.0f, +1.0f, // 3  vertice superior derecho de la cara trasera, normal hacia -z
	+0.5f, -0.5f, +0.5f, +0.0f, +0.0f, +1.0f, +1.0f, +0.0f, // 4  vertice inferior derecho de la cara frontal, normal hacia +z
	+0.5f, -0.5f, -0.5f, +0.0f, +0.0f, -1.0f, +0.0f, +0.0f, // 5  vertice inferior izquierdo de la cara trasera, normal hacia -z
	+0.5f, +0.5f, +0.5f, +0.0f, +0.0f, +1.0f, +1.0f, +1.0f, // 6  vertice superior derecho de la cara frontal, normal hacia +z
	+0.5f, +0.5f, -0.5f, +0.0f, +0.0f, -1.0f, +0.0f, +1.0f, // 7  vertice superior izquierdo de la cara trasera, normal hacia -z

	-0.5f, -0.5f, +0.5f, -1.0f, +0.0f, +0.0f, +0.0f, +0.0f, // 8  vertice inferior derecho de la cara izquierda, normal hacia -x
	-0.5f, -0.5f, -0.5f, -1.0f, +0.0f, +0.0f, +1.0f, +0.0f, // 9  vertice inferior izquierdo de la cara izquierda, normal hacia -x
	-0.5f, +0.5f, +0.5f, -1.0f, +0.0f, +0.0f, +0.0f, +1.0f, // 10 vertice superior derecho de la cara izquierda, normal hacia -x
	-0.5f, +0.5f, -0.5f, -1.0f, +0.0f, +0.0f, +1.0f, +1.0f, // 11 vertice superior izquierdo de la cara izquierda, normal hacia -x
	+0.5f, -0.5f, +0.5f, +1.0f, +0.0f, +0.0f, +1.0f, +0.0f, // 12 vertice inferior izquierdo de la cara derecha, normal hacia +x
	+0.5f, -0.5f, -0.5f, +1.0f, +0.0f, +0.0f, +0.0f, +0.0f, // 13 vertice inferior derecho de la cara derecha, normal hacia +x
	+0.5f, +0.5f, +0.5f, +1.0f, +0.0f, +0.0f, +1.0f, +1.0f, // 14 vertice superior izquierdo de la cara derecha, normal hacia +x
	+0.5f, +0.5f, -0.5f, +1.0f, +0.0f, +0.0f, +0.0f, +1.0f, // 15 vertice superior derecho de la cara derecha, normal hacia +x

	-0.5f, -0.5f, +0.5f, +0.0f, -1.0f, +0.0f, +0.0f, +0.0f, // 16 vertice superior izquierdo de la cara inferior, normal hacia -y
	-0.5f, -0.5f, -0.5f, +0.0f, -1.0f, +0.0f, +1.0f, +0.0f, // 17 vertice inferior izquierdo de la cara inferior, normal hacia -y
	-0.5f, +0.5f, +0.5f, +0.0f, +1.0f, +0.0f, +0.0f, +1.0f, // 18 vertice inferior izquierdo de la cara superior, normal hacia +y
	-0.5f, +0.5f, -0.5f, +0.0f, +1.0f, +0.0f, +1.0f, +1.0f, // 19 vertice superior izquierdo de la cara superior, normal hacia +y
	+0.5f, -0.5f, +0.5f, +0.0f, -1.0f, +0.0f, +1.0f, +0.0f, // 20 vertice superior derecho de la cara inferior, normal hacia -y
	+0.5f, -0.5f, -0.5f, +0.0f, -1.0f, +0.0f, +0.0f, +0.0f, // 21 vertice inferior derecho de la cara inferior, normal hacia -y
	+0.5f, +0.5f, +0.5f, +0.0f, +1.0f, +0.0f, +1.0f, +1.0f, // 22 vertice inferior derecho de la cara superior, normal hacia +y
	+0.5f, +0.5f, -0.5f, +0.0f, +1.0f, +0.0f, +0.0f, +1.0f, // 23 vertice superior derecho de la cara superior, normal hacia +y
	};

	unsigned int indices[] = {
		1,7,5, // cara trasera
		1,3,7, // cara trasera
		0,6,2, // cara delantera
		0,4,6, // cara delantera
		13,14,12, // cara derecha
		13,15,14, // cara derecha
		9,10,11, // cara izquierda
		9,8,10, // cara izquierda
		19,22,23, // cara superior
		19,18,22, // cara superior
		16,21,20, // cara inferior
		16,17,21  // cara inferior
	};

	glGenVertexArrays(1, &VAOCubo);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glBindVertexArray(VAOCubo);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

// se encarga de dibujar todos los elementos de la escena (suelo, base de la grúa, brazos, esferas asociadas)
void dibujarElementos(glm::vec3 eye, glm::vec3 center, glm::mat4 projection) {

	float i, j;
	float tamCuadricula = 8;


	// se establece la distorsión del cuadrado del suelo
	cuadricula.setDistorsion(glm::vec3((1 / tamCuadricula), (1 / tamCuadricula), (1 / tamCuadricula)));

	
	// se dibuja el suelo con una cuadrícula
	for (i = -200; i <= 200; i += 100*(1 / tamCuadricula)) {
		for (j = -200; j <= 200; j += 100*(1 / tamCuadricula)) {

			// se establece la posición del cuadrado del suelo y se dibuja
			cuadricula.setMatW(glm::translate(glm::mat4(), glm::vec3(i, 0.0f, j)));
			cuadricula.dibujarObjeto(eye, center, projection);

		}
	}

	piscina.setTextura1(textPiscina[indicePiscina % 16]);
	piscina.setTextura2(textPiscina[(indicePiscina + 2) % 16]);
	piscina.dibujarObjeto(eye, center, projection);


	// se hace una transformación para la base de la grúa
	glm::mat4 matWorld = glm::translate(glm::mat4(), glm::vec3(x, 0.0f, z));
	matWorld = glm::rotate(matWorld, glm::radians(direccion), glm::vec3(0.0f, 1.0f, 0.0f));
	

	// se establece la matriz de transformación para la base de la grúa y dibujarla
	base.setMatW(matWorld);
	base.dibujarObjeto(eye, center, projection);


	// se establece la matriz de transformación para la esfera de la base y dibujarla
	articulacionBase.setMatW(base.getMatTransformacionWorld());
	articulacionBase.dibujarObjeto(eye, center, projection);


	// se establece la matriz de transformación para los ejes y dibujarlos
	ejes.setMatW(base.getMatTransformacionWorld());
	ejes.dibujarObjeto(eye, center, projection);


	///////////////////////////////////////////////////


	// se hace una transformación para el primer brazo de la grúa
	glm::mat4 transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(0.0, 20.0, 0.0));
	transform = glm::rotate(transform, glm::radians(angBrazo11), glm::vec3(1.0f, 0.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(angBrazo12), glm::vec3(0.0f, 0.0f, 1.0f));
	transform = base.getMatTransformacionWorld() * transform;
	

	// se establece la matriz de transformación para el primer brazo y dibujarlo
	brazoInf.setMatW(transform);
	brazoInf.dibujarObjeto(eye, center, projection);


	/////////////////////////////////////////////////


	// se establece la matriz de transformación para la esfera del primer brazo y dibujarla
	articulacionBrazo.setMatW(brazoInf.getMatTransformacionWorld() * glm::translate(glm::mat4(), glm::vec3(0.0, 30.0, 0.0)));
	articulacionBrazo.dibujarObjeto(eye, center, projection);


	// se hace una transformación para el segundo brazo de la grúa
	transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(0.0, 30.0, 0.0));
	transform = glm::rotate(transform, glm::radians(angBrazo21), glm::vec3(1.0f, 0.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(angBrazo22), glm::vec3(0.0f, 0.0f, 1.0f));
	transform = brazoInf.getMatTransformacionWorld() * transform;


	// se establece la matriz de transformación para el segundo brazo y dibujarlo
	brazoSup.setMatW(transform);
	brazoSup.dibujarObjeto(eye, center, projection);

}

// se encarga de configurar la vista en primera persona
void vistaPrimeraPersona() {

	glm::vec3 eye(x + 8.0f * sin(glm::radians(direccion)), 23.0f, z + 8.0f * cos(glm::radians(direccion)));
	glm::vec3 center(x + 30.0f * sin(glm::radians(direccion)), 23.0f, z + 30.0f * cos(glm::radians(direccion)));
	glm::mat4 projection = glm::perspective(glm::radians(60.0f), (float)ancho / (float)alto, 0.1f, 1000.0f);
	dibujarElementos(eye, center, projection);

}

// se encarga de configurar la vista en tercera persona
void vistaTerceraPersona() {

	glm::vec3 eye(x + 100.0f * sin(glm::radians(direccion)), 150.0f, z + 100.0f * cos(glm::radians(direccion)));
	glm::vec3 center(x, 20.0f, z);
	glm::mat4 projection = glm::perspective(glm::radians(60.0f), (float)ancho / (float)alto, 0.1f, 1000.0f);
	dibujarElementos(eye, center, projection);

}

// se encarga de configurar la vista exterior
void vistaExterior() {

	glm::vec3 eye(0.0f, radioCam * sin(glm::radians(angCam1)), radioCam * cos(glm::radians(angCam1)));
	glm::vec3 center(0.0f, 0.0f, 0.0f);
	glm::mat4 projection = glm::perspective(glm::radians(fov), (float)ancho / (float)alto, 0.1f, 1000.0f);
	dibujarElementos(eye, center, projection);

}

// se emplea para renderizar la escena en la ventana
void display() {

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // se borra el buffer de color y el buffer de profundidad

	glViewport(0, 0, ancho, alto); // se establece el área de la ventana de visualización

	setLightPos();

	// se selecciona la cámara según el modo de visualización actual
	switch (camara) {


	// modo de primera persona
	case 1:
		vistaPrimeraPersona();
		break;


	// modo de cámara exterior
	case 2:
		vistaExterior();
		break;


	// modo de tercera persona
	// es el modo predeterminado
	case 0:
	default:
		vistaTerceraPersona();
		break;
	}

}

// se emplea como una llamada de retorno que se llama cuando se realiza un cambio del tamaño de la ventana
void window_size_callback(GLFWwindow* ventana, int nuevoAncho, int nuevoAlto) {

	// actualiza las variables de ancho y alto de la ventana con los nuevos valores
	ancho = nuevoAncho;
	alto = nuevoAlto;

}

// se emplea para interactuar con el programa mediante el teclado
void myTeclado(GLFWwindow* window, int key, int scancode, int action, int mods) {

	switch (key) {




	// MOVIMIENTOS GRÚA:


	// acelerar
	case 'W': case 'w':
		velocidad++;
		break;


	// frenar
	case 'X': case 'x':
		velocidad--;
		break;


	// giro izquierda
	case 'A': case 'a':
		direccion++;
		break;


	// giro derecha
	case 'D': case 'd':
		direccion--;
		break;




		// MOVIMIENTOS BRAZO INFERIOR:


	// adelante
	case 'I': case 'i':
		if (angBrazo11 > -80) angBrazo11--;
		break;


	// derecha
	case 'L': case 'l':
		if (angBrazo12 > -80) angBrazo12--;
		break;


	// izquierda
	case 'J': case 'j':
		if (angBrazo12 < 80) angBrazo12++;
		break;


	// atrás
	case 'M': case 'm':
		if (angBrazo11 < 80) angBrazo11++;
		break;




		// MOVIMIENTOS BRAZO SUPERIOR:


	// adelante
	case 'T': case 't':
		if (angBrazo21 < 120) angBrazo21++;
		break;


	// derecha
	case 'H': case 'h':
		if (angBrazo22 > -120) angBrazo22--;
		break;


	// izquierda
	case 'F': case 'f':
		if (angBrazo22 < 120) angBrazo22++;
		break;


	// atrás
	case 'B': case 'b':
		if (angBrazo21 > -120) angBrazo21--;
		break;




		// CAMBIAR FOV (zoom cuando está en vista exterior)


	// alejar
	case '3':
		fov++;
		break;


	// acercar
	case '4':
		fov--;
		break;




		// CAMBIAR DISTANCIA DE CÁMARA (cuando está en vista exterior)


	// alejar
	case '5':
		radioCam++;
		break;


	// acercar
	case '6':
		radioCam--;
		break;




		// CAMBIO DE CÁMARA:


	// primera persona
	case '1':
		camara = 1;
		break;


	// tercera persona
	case '0':
		camara = 0;
		break;


	// vista exterior
	case '2':
		camara = 2;
		break;

	}




	// MOVER ÁNGULO CÁMARA (otra perspectiva)
	
	


	// izquierda
	if (key == GLFW_KEY_UP) {
		angCam1--;
	}


	// derecha
	if (key == GLFW_KEY_DOWN) {
		angCam1++;
	}

}

// función main del programa
int main()
{
	// se inicializa y configura el GLFW
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// se crea la ventana
	GLFWwindow* ventana = glfwCreateWindow(ancho, alto, "Grua", NULL, NULL);
	if (ventana == NULL) {

		std::cout << "Error al crear la ventana" << std::endl;
		glfwTerminate();
		return -1;

	}

	glfwMakeContextCurrent(ventana); // se establece la ventana como el contexto actual de openGL

	// se configuran los callbacks
	glfwSetKeyCallback(ventana, myTeclado);
	glfwSetWindowSizeCallback(ventana, window_size_callback);


	// se inicializa el glad
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{

		std::cout << "Error con la inicialización del GLAD" << std::endl;
		return -1;

	}


	// se inicializa opengl
	openGlInit();


	// se cargan los shaders
	GLuint shaderSinTexturas = setShaders("shader.vert", "shader.frag");
	GLuint shaderConTexturas = setShaders("shaderTextura.vert", "shaderTextura.frag");


	// se cargan las texturas
	for (int i = 0; i < numText; i++) {

		char num[3];
		char fichero[100];
		itoa(i, num, 10);
		strcpy(fichero, "caust");
		strcat(fichero, num);
		strcat(fichero, ".png");
		textPiscina[i] = cargarTextura(fichero);

	}

	GLuint hierba = cargarTextura("hierba.png");

	GLuint amarillo = cargarTextura("amarillo.jpg");
	GLuint marron = cargarTextura("marron.jpeg");
	GLuint rueda = cargarTextura("rueda.jpeg");
	GLuint eje = cargarTextura("eje.jpg");


	// se crean los objetos de la escena
	crearEjes();
	crearEsfera();
	crearCubo();
	crearCuadrado();


	glUniform1i(glGetUniformLocation(shaderConTexturas, "tex1"), 0);
	glUniform1i(glGetUniformLocation(shaderConTexturas, "tex2"), 1);


	// se inicializan los objetos de la escena
	ejes = Objeto(glm::vec3(1.0f, 1.0f, 1.0f), VAOEjes, 10, shaderSinTexturas);
	ejes.poligonos = GL_LINE;
	ejes.primitivas = GL_LINES;


	cuadricula = Objeto(glm::vec3(1.0f, 1.0f, 0.0f), VAOCuadrado, 6, shaderConTexturas);
	cuadricula.setRotacionLocal(glm::rotate(glm::mat4(), -glm::half_pi<float>(), glm::vec3(1.0f, 0.0f, 0.0f)));
	cuadricula.setTextura1(hierba);
	cuadricula.setTextura2(hierba);

	piscina = Objeto(glm::vec3(0.0f, 0.0f, 1.0f), VAOCuadrado, 6, shaderConTexturas);
	piscina.setRotacionLocal(glm::rotate(glm::mat4(), -glm::half_pi<float>(), glm::vec3(1.0f, 0.0f, 0.0f)));
	piscina.setMatW(glm::translate(glm::mat4(), glm::vec3(150.0f, 0.05f, 0.0f)));

	base = Objeto(glm::vec3(1.0f, 0.0f, 0.0f), VAOCubo, 36, shaderConTexturas);
	base.setPosicionLocal(glm::vec3(0.0f, 0.1f, 0.0f));
	base.setDistorsion(glm::vec3(0.3f, 0.2f, 0.3f));
	base.setTextura1(rueda);
	base.setTextura2(rueda);

	articulacionBase = Objeto(glm::vec3(0.0f, 1.0f, 0.0f), VAOEsfera, 1080, shaderConTexturas);
	articulacionBase.setDistorsion(glm::vec3(0.05f, 0.05f, 0.05f));
	articulacionBase.setPosicionLocal(glm::vec3(0.0f, 0.2f, 0.0f));
	articulacionBase.setTextura1(eje);
	articulacionBase.setTextura2(eje);

	brazoInf = Objeto(glm::vec3(0.0f, 0.0f, 1.0f), VAOCubo, 36, shaderConTexturas);
	brazoInf.setPosicionLocal(glm::vec3(0.0f, 0.15f, 0.0f));
	brazoInf.setDistorsion(glm::vec3(0.05f, 0.3f, 0.05f));
	brazoInf.setTextura1(amarillo);
	brazoInf.setTextura2(amarillo);

	articulacionBrazo = Objeto(glm::vec3(0.0f, 1.0f, 0.0f), VAOEsfera, 1080, shaderConTexturas);
	articulacionBrazo.setDistorsion(glm::vec3(0.05f, 0.05f, 0.05f));
	articulacionBrazo.setPosicionLocal(glm::vec3(0.0f, 0.0f, 0.0f));
	articulacionBrazo.setTextura1(eje);
	articulacionBrazo.setTextura2(eje);

	brazoSup = Objeto(glm::vec3(0.0f, 0.0f, 1.0f), VAOCubo, 36, shaderConTexturas);
	brazoSup.setPosicionLocal(glm::vec3(0.0f, 0.1f, 0.0f));
	brazoSup.setDistorsion(glm::vec3(0.03f, 0.2f, 0.03f));
	brazoSup.setTextura1(amarillo);
	brazoSup.setTextura2(amarillo);


	// usa el programa de shader especificado
	glUseProgram(shaderProgram);


	// se renderiza continuamente la escena hasta que se cierra la ventana
	while (!glfwWindowShouldClose(ventana))
	{

		// renderiza la escena
		display();
		// realiza actualiazciones de tiempo
		tiempo();
		// realiza actualizaciones de movimiento
		movimiento();

		// intercambia los buffers de la ventana
		glfwSwapBuffers(ventana);
		// procesa los eventos de entrada
		glfwPollEvents();

	}


	// finaliza glfw
	glfwTerminate();
	return 0;

}