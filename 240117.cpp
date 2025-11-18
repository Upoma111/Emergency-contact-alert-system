#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>

int windowWidth = 800, windowHeight = 800;
float blockSize = 40.0f;

class Block {
public:
    float x, y;
    Block()
    {
        x = 0;
        y = 0;
    }
    Block(float xPos, float yPos)
    {
        x = xPos;
        y = yPos;
    }
    //Block() : x(0), y(0) {}
   // Block(float xPos, float yPos) : x(xPos), y(yPos) {}
};

class SnakeGame {
private:
    Block snake[1000];
    int snakeLength;
    float dx, dy;
    Block food;
    int score;
    GLuint shaderProgram;

public:
    SnakeGame() : snakeLength(1), dx(blockSize), dy(0), score(0) {
        snake[0] = Block(0, 0);
        randomizeFood();
    }

    void init(GLFWwindow* window) {
        shaderProgram = createShaderProgram();
        glUseProgram(shaderProgram);
        drawOverlayText(window);
    }

    void keyPress(int key) {
        if (key == GLFW_KEY_UP && dy == 0.0f) { dx = 0.0f; dy = blockSize; }
        else if (key == GLFW_KEY_DOWN && dy == 0.0f) { dx = 0.0f; dy = -blockSize; }
        else if (key == GLFW_KEY_LEFT && dx == 0.0f) { dx = -blockSize; dy = 0.0f; }
        else if (key == GLFW_KEY_RIGHT && dx == 0.0f) { dx = blockSize; dy = 0.0f; }
    }

    void randomizeFood() {
        int cols = windowWidth / blockSize;
        int rows = windowHeight / blockSize;
        food.x = (rand() % cols) * blockSize;
        food.y = (rand() % rows) * blockSize;
    }

    bool update(GLFWwindow* window) {
        Block newHead(snake[0].x + dx, snake[0].y + dy);

        // Wall collision
        if (newHead.x < 0 || newHead.x + blockSize > windowWidth ||
            newHead.y < 0 || newHead.y + blockSize > windowHeight) {
            return false;
        }

        // Self collision
        for (int i = 0; i < snakeLength; ++i) {
            if (snake[i].x == newHead.x && snake[i].y == newHead.y) {
                return false;
            }
        }

        // Move snake
        for (int i = snakeLength; i > 0; --i) {
            snake[i] = snake[i - 1];
        }
        snake[0] = newHead;
        ++snakeLength;

        if (abs(newHead.x - food.x) < 0.001f && abs(newHead.y - food.y) < 0.001f) {
            randomizeFood();
            score++;
        }
        else {
            --snakeLength;
        }

        draw(window);
        return true;
    }

    void draw(GLFWwindow* window) {
        glClearColor(1.0f, 0.75f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        drawBlock(food.x, food.y, 0.0f, 0.0f, 1.0f);
        for (int i = 0; i < snakeLength; ++i) {
            drawBlock(snake[i].x, snake[i].y, 0.0f, 1.0f, 0.0f);
        }

        drawOverlayText(window);
    }

    void drawBlock(float x, float y, float r, float g, float b) {
        float left = 2.0f * x / windowWidth - 1.0f;
        float right = 2.0f * (x + blockSize) / windowWidth - 1.0f;
        float bottom = 2.0f * y / windowHeight - 1.0f;
        float top = 2.0f * (y + blockSize) / windowHeight - 1.0f;

        float vertices[] = {
            left, bottom, right, bottom, right, top, left, top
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

    void drawOverlayText(GLFWwindow* window) {
        std::ostringstream oss;
        oss << "Score: " << score << " | Name: Upoma Saha | Roll: 240117";
        glfwSetWindowTitle(window, oss.str().c_str());
    }

    GLuint compileShader(GLenum type, const char* src) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);
        return shader;
    }

    GLuint createShaderProgram() {
        const char* vertexShaderSrc = "#version 330 core\nlayout(location = 0) in vec2 aPos;\nvoid main() { gl_Position = vec4(aPos, 0.0, 1.0); }";
        const char* fragmentShaderSrc = "#version 330 core\nout vec4 FragColor;\nuniform vec3 ourColor;\nvoid main() { FragColor = vec4(ourColor, 1.0); }";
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
};

SnakeGame game;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        game.keyPress(key);
    }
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
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glfwSetKeyCallback(window, key_callback);

    game.init(window);
    double lastMove = glfwGetTime();
    bool gameOver = false;

    while (!glfwWindowShouldClose(window) && !gameOver) {
        double now = glfwGetTime();
        if (now - lastMove >= 0.2) {
            lastMove = now;
            gameOver = !game.update(window);
        }
        else {
            game.draw(window);
        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
