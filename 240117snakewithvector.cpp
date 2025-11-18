#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>

struct Block {
    float x, y;
};

std::vector<Block> snake = { {0.0f, 0.0f} };
float blockSize = 0.1f;
float dx = blockSize, dy = 0.0f;
Block food = { 0.3f, 0.3f };
int score = 0;

void randomizeFood() {
    int gridSize = 20;
    int fx = rand() % gridSize - gridSize / 2;
    int fy = rand() % gridSize - gridSize / 2;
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
    float vertices[] = {
        x, y,
        x + blockSize, y,
        x + blockSize, y + blockSize,
        x, y + blockSize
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

    // Optional: check compile errors
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER_COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    return shader;
}

GLuint createShaderProgram() {
    GLuint vShader = compileShader(GL_VERTEX_SHADER, vertexShaderSrc);
    GLuint fShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSrc);

    GLuint program = glCreateProgram();
    glAttachShader(program, vShader);
    glAttachShader(program, fShader);
    glLinkProgram(program);

    // Optional: check linking errors
    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cerr << "ERROR::PROGRAM_LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vShader);
    glDeleteShader(fShader);
    return program;
}

void drawOverlayText(GLFWwindow* window) {
    std::ostringstream oss;
    oss << "Score: " << score << " | Name: Upoma Saha | Roll: 240117";
    glfwSetWindowTitle(window, oss.str().c_str());
}

int main() {
    srand(static_cast<unsigned>(time(0)));

    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "Snake Game", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glfwSetKeyCallback(window, key_callback);

    shaderProgram = createShaderProgram();
    glUseProgram(shaderProgram);

    randomizeFood();
    double lastMove = glfwGetTime();
    bool gameOver = false;

    while (!glfwWindowShouldClose(window) && !gameOver) {
        // Change background color here (dark green)
        glClearColor(0.0f, 0.2f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        double now = glfwGetTime();
        if (now - lastMove >= 0.15) {
            lastMove = now;
            Block newHead = { snake[0].x + dx, snake[0].y + dy };

            // Check collision with walls
            if (newHead.x < -1.0f || newHead.x > 1.0f - blockSize || newHead.y < -1.0f || newHead.y > 1.0f - blockSize) {
                gameOver = true;
            }

            // Check collision with itself
            for (const Block& b : snake) {
                if (b.x == newHead.x && b.y == newHead.y) {
                    gameOver = true;
                    break;
                }
            }

            if (gameOver) break;
            snake.insert(snake.begin(), newHead);

            // Check if food eaten
            if (abs(newHead.x - food.x) < 0.001f && abs(newHead.y - food.y) < 0.001f) {
                randomizeFood();
                score += 10;
            }
            else {
                snake.pop_back();
            }
        }
        //drawCircle(food.x + blockSize / 2, food.y + blockSize / 2, blockSize / 2, 1.0f, 0.0f, 0.0f);

        drawBlock(food.x, food.y, 1.0f, 0.0f, 0.0f);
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
