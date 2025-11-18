#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <cstdlib>
#include <ctime>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;
const int GRID_SIZE = 20;

float snakeX = 0.0f, snakeY = 0.0f;
int dirX = 1, dirY = 0;
float foodX = 0.4f, foodY = 0.4f;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_UP && dirY != -1) { dirX = 0; dirY = 1; }
        else if (key == GLFW_KEY_DOWN && dirY != 1) { dirX = 0; dirY = -1; }
        else if (key == GLFW_KEY_LEFT && dirX != 1) { dirX = -1; dirY = 0; }
        else if (key == GLFW_KEY_RIGHT && dirX != -1) { dirX = 1; dirY = 0; }
    }
}

void drawRect(float x, float y, float size, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + size, y);
    glVertex2f(x + size, y + size);
    glVertex2f(x, y + size);
    glEnd();
}

int main() {
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Snake Game (GLFW)", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glfwSetKeyCallback(window, key_callback);
    glOrtho(-1, 1, -1, 1, -1, 1);

    srand(static_cast<unsigned>(time(0)));

    float speed = 0.02f;
    float size = 0.05f;
    float moveTimer = 0.0f;

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw food
        drawRect(foodX, foodY, size, 1.0f, 0.0f, 0.0f);

        // Draw snake
        drawRect(snakeX, snakeY, size, 0.0f, 1.0f, 0.0f);

        // Move snake
        moveTimer += 0.01f;
        if (moveTimer >= 0.1f) {
            snakeX += dirX * size;
            snakeY += dirY * size;
            moveTimer = 0.0f;
        }

        // Check food collision
        if (abs(snakeX - foodX) < size && abs(snakeY - foodY) < size) {
            foodX = (rand() % 20 - 10) * size;
            foodY = (rand() % 20 - 10) * size;
        }

        // Check wall collision
        if (snakeX > 1.0f || snakeX < -1.0f || snakeY > 1.0f || snakeY < -1.0f) {
            break; // Game over
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
