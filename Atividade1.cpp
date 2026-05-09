#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

const GLint WIDTH = 800, HEIGHT = 600;

struct VertexPoint {
    float x, y;
};

struct Triangle {
    VertexPoint v1, v2, v3;
    glm::vec3 color;
};

int main() {
    srand(static_cast<unsigned int>(time(0)));

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Atividade Vivencial 1 - 3 Cliques = 1 Triangulo", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;
    glewInit();

    glEnable(GL_PROGRAM_POINT_SIZE);

    const char* vertex_shader =
        "#version 410\n"
        "layout ( location = 0 ) in vec3 vPosition;"
        "uniform mat4 proj;"
        "uniform mat4 matrix;"
        "void main() {"
        "    gl_Position = proj * matrix * vec4 ( vPosition, 1.0);"
        "    gl_PointSize = 8.0;"
        "}";

    const char* fragment_shader =
        "#version 410\n"
        "uniform vec3 uColor;"
        "out vec4 frag_color;"
        "void main(){"
        "  frag_color = vec4(uColor, 1.0f);"
        "}";

    int vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertex_shader, NULL);
    glCompileShader(vs);

    int fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragment_shader, NULL);
    glCompileShader(fs);

    int shader_programme = glCreateProgram();
    glAttachShader(shader_programme, fs);
    glAttachShader(shader_programme, vs);
    glLinkProgram(shader_programme);

    std::vector<Triangle> listaTriangulos;
    std::vector<VertexPoint> cliquesAtuais;
    bool mousePressionado = false;

    glm::mat4 proj = glm::ortho(0.0f, (float)WIDTH, (float)HEIGHT, 0.0f, -1.0f, 1.0f);

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        int estadoMouse = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);

        if (estadoMouse == GLFW_PRESS && !mousePressionado) {
            double mx, my;
            glfwGetCursorPos(window, &mx, &my);

            cliquesAtuais.push_back({ (float)mx, (float)my });

            if (cliquesAtuais.size() == 3) {
                Triangle novoTriangulo;
                novoTriangulo.v1 = cliquesAtuais[0];
                novoTriangulo.v2 = cliquesAtuais[1];
                novoTriangulo.v3 = cliquesAtuais[2];

                float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                float g = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                float b = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                novoTriangulo.color = glm::vec3(r, g, b);

                listaTriangulos.push_back(novoTriangulo);
                cliquesAtuais.clear();
            }

            mousePressionado = true;
        }
        else if (estadoMouse == GLFW_RELEASE) {
            mousePressionado = false;
        }

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        // Cor do Fundo azul claro!!!
        glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shader_programme);
        glUniformMatrix4fv(glGetUniformLocation(shader_programme, "proj"), 1, GL_FALSE, glm::value_ptr(proj));

        glBindVertexArray(VAO);

        // DESENHA OS TRIÂNGULOS
        for (const Triangle& t : listaTriangulos) {
            GLfloat vertices[] = {
                t.v1.x, t.v1.y, 0.0f,
                t.v2.x, t.v2.y, 0.0f,
                t.v3.x, t.v3.y, 0.0f
            };

            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
            glEnableVertexAttribArray(0);

            glm::mat4 modelo = glm::mat4(1.0f);
            glUniformMatrix4fv(glGetUniformLocation(shader_programme, "matrix"), 1, GL_FALSE, glm::value_ptr(modelo));
            glUniform3fv(glGetUniformLocation(shader_programme, "uColor"), 1, glm::value_ptr(t.color));

            glDrawArrays(GL_TRIANGLES, 0, 3);
        }

        if (!cliquesAtuais.empty()) {
            std::vector<GLfloat> pontosVertices;
            for (const VertexPoint& p : cliquesAtuais) {
                pontosVertices.push_back(p.x);
                pontosVertices.push_back(p.y);
                pontosVertices.push_back(0.0f);
            }

            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, pontosVertices.size() * sizeof(GLfloat), pontosVertices.data(), GL_DYNAMIC_DRAW);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
            glEnableVertexAttribArray(0);

            glm::mat4 modelo = glm::mat4(1.0f);
            glUniformMatrix4fv(glGetUniformLocation(shader_programme, "matrix"), 1, GL_FALSE, glm::value_ptr(modelo));

            // Define a cor dos pontos (Vermelho)
            glm::vec3 corPonto(1.0f, 0.0f, 0.0f);
            glUniform3fv(glGetUniformLocation(shader_programme, "uColor"), 1, glm::value_ptr(corPonto));

            glDrawArrays(GL_POINTS, 0, cliquesAtuais.size());
        }

        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return EXIT_SUCCESS;
}
