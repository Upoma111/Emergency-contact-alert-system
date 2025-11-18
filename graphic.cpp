// snake_glfw.cpp
// Simple Snake game using GLFW (no GLUT). C++11+
// Compile on Linux: g++ snake_glfw.cpp -o snake -lglfw -lGL
// Compile on Windows (MSYS/MinGW): g++ snake_glfw.cpp -o snake -lglfw3 -lopengl32 -lgdi32

#include <GLFW/glfw3.h>
#include <vector>
#include <deque>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

struct Vec2 { int x, y; bool operator==(const Vec2& o) const { return x == o.x && y == o.y; } };

enum Dir { UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3 };

class Snake {
public:
    std::deque<Vec2> body;
    Dir dir;
    bool growFlag = false;

    Snake(int startX, int startY) {
        body.clear();
        body.push_back({ startX, startY });
        dir = RIGHT;
    }

    Vec2 head() const { return body.front(); }

    void setDirection(Dir d) {
        // prevent reversing directly
        if ((dir == UP && d == DOWN) || (dir == DOWN && d == UP) ||
            (dir == LEFT && d == RIGHT) || (dir == RIGHT && d == LEFT)) return;
        dir = d;
    }

    void move() {
        Vec2 h = head();
        Vec2 nh = h;
        if (dir == UP) nh.y += 1;
        if (dir == DOWN) nh.y -= 1;
        if (dir == LEFT) nh.x -= 1;
        if (dir == RIGHT) nh.x += 1;
        body.push_front(nh);
        if (!growFlag) body.pop_back();
        else growFlag = false;
    }

    void grow() { growFlag = true; }

    bool collidesWithBody(const Vec2& pt, bool skipHead = false) const {
        int i = 0;
        for (auto& b : body) {
            if (skipHead && i == 0) { ++i; continue; }
            if (b == pt) return true;
            ++i;
        }
        return false;
    }
};

class Food {
public:
    Vec2 pos;
    Food() : pos({ -1,-1 }) {}
    void spawn(int gridW, int gridH, const Snake& snake) {
        // random free cell
        while (true) {
            int x = std::rand() % gridW;
            int y = std::rand() % gridH;
            Vec2 p{ x,y };
            if (!snake.collidesWithBody(p)) { pos = p; break; }
        }
    }
};

class Game {
public:
    int gridW, gridH;
    int windowW, windowH;
    Snake snake;
    Food food;
    bool gameOver = false;
    double tickInterval = 0.12; // seconds per move
    double lastTick = 0.0;
    int score = 0;

    Game(int gw, int gh, int ww, int wh)
        : gridW(gw), gridH(gh), windowW(ww), windowH(wh), snake(gw / 2, gh / 2) {
        std::srand((unsigned)std::time(nullptr));
        food.spawn(gridW, gridH, snake);
        lastTick = glfwGetTime();
    }

    void update() {
        if (gameOver) return;
        double now = glfwGetTime();
        if (now - lastTick >= tickInterval) {
            lastTick = now;
            snake.move();
            // collision with walls
            Vec2 h = snake.head();
            if (h.x < 0 || h.x >= gridW || h.y < 0 || h.y >= gridH) {
                gameOver = true;
                return;
            }
            // collision with self
            if (snake.collidesWithBody(h, true)) {
                gameOver = true;
                return;
            }
            // eat food?
            if (h == food.pos) {
                snake.grow();
                score += 1;
                // speed up slightly every few points (optional)
                if (score % 5 == 0 && tickInterval > 0.03) tickInterval *= 0.93;
                food.spawn(gridW, gridH, snake);
            }
        }
    }

    void restart() {
        snake = Snake(gridW / 2, gridH / 2);
        score = 0;
        tickInterval = 0.12;
        gameOver = false;
        food.spawn(gridW, gridH, snake);
        lastTick = glfwGetTime();
    }

    void draw() {
        // set projection so that 1 unit == 1 grid cell
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, gridW, 0, gridH, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glClear(GL_COLOR_BUFFER_BIT);

        // draw background (optional subtle grid)
        glColor3f(0.07f, 0.07f, 0.07f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0); glVertex2f(gridW, 0); glVertex2f(gridW, gridH); glVertex2f(0, gridH);
        glEnd();

        // draw food (bright)
        glColor3f(0.9f, 0.1f, 0.1f);
        drawCell(food.pos.x, food.pos.y);

        // draw snake
        bool headDrawn = false;
        for (size_t i = 0; i < snake.body.size(); ++i) {
            Vec2 b = snake.body[i];
            if (i == 0) {
                // head
                glColor3f(0.1f, 0.9f, 0.1f);
                drawCell(b.x, b.y);
                headDrawn = true;
            }
            else {
                glColor3f(0.05f, 0.6f, 0.05f);
                drawCell(b.x, b.y);
            }
        }

        // if game over, draw translucent overlay
        if (gameOver) {
            // overlay
            glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
            glBegin(GL_QUADS);
            glVertex2f(0, 0); glVertex2f(gridW, 0); glVertex2f(gridW, gridH); glVertex2f(0, gridH);
            glEnd();
        }
    }

private:
    void drawCell(int gx, int gy) {
        float x = (float)gx;
        float y = (float)gy;
        // small padding to see separation between cells
        float pad = 0.08f;
        glBegin(GL_QUADS);
        glVertex2f(x + pad, y + pad);
        glVertex2f(x + 1 - pad, y + pad);
        glVertex2f(x + 1 - pad, y + 1 - pad);
        glVertex2f(x + pad, y + 1 - pad);
        glEnd();
    }
};

// global pointer for callbacks
Game* g_game = nullptr;
GLFWwindow* g_window = nullptr;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        if (!g_game) return;
        if (!g_game->gameOver) {
            if (key == GLFW_KEY_UP || key == GLFW_KEY_W) g_game->snake.setDirection(UP);
            else if (key == GLFW_KEY_DOWN || key == GLFW_KEY_S) g_game->snake.setDirection(DOWN);
            else if (key == GLFW_KEY_LEFT || key == GLFW_KEY_A) g_game->snake.setDirection(LEFT);
            else if (key == GLFW_KEY_RIGHT || key == GLFW_KEY_D) g_game->snake.setDirection(RIGHT);
        }
        // Restart
        if (key == GLFW_KEY_R && action == GLFW_PRESS) {
            if (g_game->gameOver) {
                g_game->restart();
            }
        }
        // Quit
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
    }
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    int windowW = 600, windowH = 600;
    GLFWwindow* window = glfwCreateWindow(windowW, windowH, "Simple Snake (GLFW)", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to open window\n";
        glfwTerminate();
        return -1;
    }
    g_window = window;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // vsync

    int gridW = 20, gridH = 20;
    Game game(gridW, gridH, windowW, windowH);
    g_game = &game;

    glfwSetKeyCallback(window, key_callback);

    // initial gl state
    glViewport(0, 0, windowW, windowH);
    glClearColor(0.02f, 0.02f, 0.02f, 1.0f);

    while (!glfwWindowShouldClose(window)) {
        // handle window resize to keep viewport correct
        int ww, wh;
        glfwGetFramebufferSize(window, &ww, &wh);
        glViewport(0, 0, ww, wh);

        game.update();

        game.draw();

        // update window title with score and status
        std::string title = "Simple Snake (GLFW) - Score: " + std::to_string(game.score);
        if (game.gameOver) title += "  [GAME OVER]  Press R to restart";
        glfwSetWindowTitle(window, title.c_str());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
