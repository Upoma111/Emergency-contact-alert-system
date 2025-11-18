#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>4
#include <sstream>
#include <string>

struct Block {
    float x, y;
};

std::vector<Block> snake = { {0.0f, 0.0f} };
float blockSize = 40.0f; // In pixels
float dx = blockSize, dy = 0.0f;
Block food = { 300.0f, 300.0f };
int score = 0;

int windowWidth = 800, windowHeight = 800;

void randomizeFood() {
    int cols = windowWidth / blockSize;
    int rows = windowHeight / blockSize;
    int fx = rand() % cols;
    int fy = rand() % rows;
    food.x = fx * blockSize;
    food.y = fy * blockSize;
}

GLuint shaderProgram;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_UP && dy == 0.0f) {
            dx = 0.0f; dy = blockSize;
        }
        else if (key == GLFW_KEY_DOWN && dy == 0.0f) {
            dx = 0.0f; dy = -blockSize;
        }
        else if (key == GLFW_KEY_LEFT && dx == 0.0f) {
            dx = -blockSize; dy = 0.0f;
        }
        else if (key == GLFW_KEY_RIGHT && dx == 0.0f) {
            dx = blockSize; dy = 0.0f;
        }
    }
}

void drawBlock(float x, float y, float r, float g, float b) {
    float left = 2.0f * x / windowWidth - 1.0f;
    float right = 2.0f * (x + blockSize) / windowWidth - 1.0f;
    float bottom = 2.0f * y / windowHeight - 1.0f;
    float top = 2.0f * (y + blockSize) / windowHeight - 1.0f;

    float vertices[] = {
        left, bottom,
        right, bottom,
        right, top,
        left, top
    };

    unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    GLint colorLoc = glGetUniformLocation(shaderProgram, "ourColor");
    glUniform3f(colorLoc, r, g, b);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

const char* vertexShaderSrc = R"(#version 330 core
layout(location = 0) in vec2 aPos;
void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);
})";

const char* fragmentShaderSrc = R"(#version 330 core
out vec4 FragColor;
uniform vec3 ourColor;
void main() {
    FragColor = vec4(ourColor, 1.0);
})";

GLuint compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    return shader;
}

GLuint createShaderProgram() {
    GLuint vShader = compileShader(GL_VERTEX_SHADER, vertexShaderSrc);
    GLuint fShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSrc);
    GLuint program = glCreateProgram();
    glAttachShader(program, vShader);
    glAttachShader(program, fShader);
    glLinkProgram(program);
    glDeleteShader(vShader);
    glDeleteShader(fShader);
    return program;
}

void drawOverlayText(GLFWwindow* window) {
    std::ostringstream oss;
    oss << "Score: " << score << " | Name: Upoma Saha | Roll: 240117";
    glfwSetWindowTitle(window, oss.str().c_str());
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    windowWidth = width;
    windowHeight = height;
    glViewport(0, 0, width, height);
}

int main() {
    srand(static_cast<unsigned>(time(0)));

    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Snake Game", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glfwSetKeyCallback(window, key_callback);

    shaderProgram = createShaderProgram();
    glUseProgram(shaderProgram);

    randomizeFood();
    double lastMove = glfwGetTime();
    bool gameOver = false;

    while (!glfwWindowShouldClose(window) && !gameOver) {
        glClearColor(1.0f, 0.75f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        double now = glfwGetTime();
        if (now - lastMove >= 0.2) {
            lastMove = now;
            Block newHead = { snake[0].x + dx, snake[0].y + dy };

            // Check wall collision
            if (newHead.x < 0 || newHead.x + blockSize > windowWidth ||
                newHead.y < 0 || newHead.y + blockSize > windowHeight) {
                gameOver = true;
            }

            for (const Block& b : snake) {
                if (b.x == newHead.x && b.y == newHead.y) {
                    gameOver = true;
                    break;
                }
            }

            if (gameOver) break;
            snake.insert(snake.begin(), newHead);

            if (abs(newHead.x - food.x) < 0.001f && abs(newHead.y - food.y) < 0.001f) {
                randomizeFood();
                score++;
            }
            else {
                snake.pop_back();
            }
        }

        drawBlock(food.x, food.y, 0.0f, 0.0f, 1.0f);
        for (const Block& b : snake) {
            drawBlock(b.x, b.y, 0.0f, 1.0f, 0.0f);
        }

        drawOverlayText(window);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
