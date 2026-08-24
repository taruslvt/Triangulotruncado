#include<iostream>
#include<glad/gl.h>
#include<GLFW/glfw3.h>

// Codigo fuente del Vertex Shader
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

// Codigo fuente del Fragment Shader
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";



int main()
{
	// Inicializar GLFW
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	// Decirle a GLFW que usé el perfil CORE
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	//  ventana GLFW de 800 x 800 pixeles
	GLFWwindow* window = glfwCreateWindow(800, 800, "YoutubeOpenGL", NULL, NULL);
	// Verificar si la ventana fallo al crearse
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	// Cargar glad para que configure opengl
	gladLoadGL(glfwGetProcAddress);
	// Especificar el viewport de OpenGL dentro de la ventana
	glViewport(0, 0, 800, 800);



	// Crear el Vertex Shader y obtener su referencia
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	// Crear el Fragment Shader
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	// Crear el Shader Program y enlazar ambos shaders
	GLuint shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	// Eliminar los shaders ya quedaron dentro del Shader Program
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);



	// Coordenadas de los vertices
	// 6 puntos: las 3 esquinas del triangulo grande + los 3 puntos medios de cada lado
	GLfloat vertices[] =
	{
		-0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f,       // 0 - Esquina inferior izquierda
		 0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f,       // 1 - Esquina inferior derecha
		 0.0f,  0.5f * float(sqrt(3)) * 2 / 3, 0.0f,   // 2 - Esquina superior
		-0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f,    // 3 - Punto medio izquierdo
		 0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f,    // 4 - Punto medio derecho
		 0.0f, -0.5f * float(sqrt(3)) / 3, 0.0f        // 5 - Punto medio inferior
	};

	// Indices: definen 3 triangulos chicos reutilizando los 6 vertices de arriba
	GLuint indices[] =
	{
		0, 3, 5, // Triangulo inferior izquierdo
		3, 2, 4, // Triangulo superior
		5, 4, 1  // Triangulo inferior derecho
	};

	// Crear los contenedores de referencia para el VAO, el VBO y el EBO
	GLuint VAO, VBO, EBO;

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	// Enlazar el VAO primero
	glBindVertexArray(VAO);

	// Enlazar el VBO y cargar los vertices
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Enlazar el EBO y cargar los indices
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// configura el Vertex Attribute para que opengl sepa leer el VBO
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// Desenlazar VBO y VAO
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	// Desenlazar el EBO DESPUES del VAO (queda ligado al VAO)
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);



	// Bucle ¿ de la ventana
	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		// 3 indices por triangulo x 3 triangulos = 9
		glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, 0);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}



	// elimina  todos los objetos creados
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(shaderProgram);
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}