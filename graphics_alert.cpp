// EmergencySystem_OOP.cpp
// Full single-file C++ program using GLFW + OpenGL (immediate mode)
// Converted to OOP style

#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>
using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
enum DangerLevel { NONE = 0, LOW = 1, MEDIUM = 2, HIGH = 3 };

class User {
public:
    string name, bloodGroup, allergies, customMessage;

    void input() {
        cout << "Enter your name: "; getline(cin, name);
        cout << "Enter blood group: "; getline(cin, bloodGroup);
        cout << "Enter allergies: "; getline(cin, allergies);
        cout << "Enter message: "; getline(cin, customMessage);
    }
};

class EmergencySystem {
private:
    User user;
    DangerLevel level;
    int totalContacts, respondedCount, escalationCount;
    bool responded;
    float userX, userY, respX, respY;
    vector<int> levelTimeline, respondTimeline;
    double lastTick;
    int elapsed;

public:
    EmergencySystem() : level(LOW), totalContacts(4), respondedCount(0),
        escalationCount(0), responded(false), userX(-0.6f), userY(-0.6f),
        respX(0.6f), respY(0.6f), lastTick(0), elapsed(0) {
    }

    void initUser() { user.input(); }
    void sendAlert() {
        cout << "\n🚨 ALERT SENT 🚨\n";
        cout << "Name: " << user.name << "\n";
        cout << "Blood Group: " << user.bloodGroup << "\n";
        cout << "Message: " << user.customMessage << "\n";
        cout << "Level: " << level << "\n";
    }

    void setLevel(DangerLevel l) { level = l; sendAlert(); }
    void toggleRespond() {
        responded = !responded;
        if (responded) respondedCount++;
    }
    void moveResp(float dx, float dy) {
        respX = max(-0.9f, min(0.9f, respX + dx));
        respY = max(-0.9f, min(0.9f, respY + dy));
    }

    void tick() {
        double now = glfwGetTime();
        if (now - lastTick >= 1.0) {
            lastTick = now;
            elapsed++;
            levelTimeline.push_back((int)level);
            respondTimeline.push_back(responded ? 1 : 0);

            if ((elapsed % 10) == 0 && !responded && level != HIGH)
                escalate();
        }
    }

    void escalate() {
        if (level == LOW) level = MEDIUM;
        else if (level == MEDIUM) level = HIGH;
        escalationCount++;
        sendAlert();
    }

    // ---------------- drawing panels ----------------
    void drawDangerBar() {
        glColor3f(0.9, 0.9, 0.9); glBegin(GL_LINE_LOOP);
        glVertex2f(-1, 1); glVertex2f(0, 1); glVertex2f(0, 0); glVertex2f(-1, 0);
        glEnd();
        float dangerH = (level / 3.0f) * 1.0f;
        if (level == LOW) glColor3f(0, 1, 0);
        if (level == MEDIUM) glColor3f(1, 1, 0);
        if (level == HIGH) glColor3f(1, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(-1, 0); glVertex2f(0, 0);
        glVertex2f(0, 0 + dangerH); glVertex2f(-1, 0 + dangerH);
        glEnd();
    }

    void drawTimeline() {
        glColor3f(0.9, 0.9, 0.9); glBegin(GL_LINE_LOOP);
        glVertex2f(0, 1); glVertex2f(1, 1); glVertex2f(1, 0); glVertex2f(0, 0);
        glEnd();
        float dx = 1.0f / max(50, (int)levelTimeline.size());
        float x0 = 0;
        for (size_t i = 1; i < levelTimeline.size(); i++) {
            float y1 = 0.3f * (levelTimeline[i - 1] / 3.0f);
            float y2 = 0.3f * (levelTimeline[i] / 3.0f);
            glColor3f(1, 0, 0);
            glBegin(GL_LINES);
            glVertex2f(x0, 0 + y1); glVertex2f(x0 + dx, 0 + y2);
            glEnd();
            x0 += dx;
        }
    }

    void drawPie() {
        float cx = -0.5f, cy = -0.5f, r = 0.3f;
        float ang = 2 * M_PI * respondedCount / max(1, totalContacts);
        glColor3f(0, 1, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (float a = 0; a <= ang; a += 0.1f)
            glVertex2f(cx + r * cos(a), cy + r * sin(a));
        glEnd();
        glColor3f(1, 0, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (float a = ang; a <= 2 * M_PI; a += 0.1f)
            glVertex2f(cx + r * cos(a), cy + r * sin(a));
        glEnd();
    }

    void drawContacts() {
        float x0 = 0.1f, y0 = -0.1f, w = 0.15f, h = 0.1f;
        for (int i = 0; i < totalContacts; i++) {
            if (i < respondedCount) glColor3f(0, 1, 0);
            else glColor3f(0.5, 0.5, 0.5);
            glBegin(GL_QUADS);
            glVertex2f(x0 + i * w, y0);
            glVertex2f(x0 + (i + 1) * w, y0);
            glVertex2f(x0 + (i + 1) * w, y0 + h);
            glVertex2f(x0 + i * w, y0 + h);
            glEnd();
        }
    }

    void drawLocation() {
        glColor3f(0.9, 0.9, 0.9); glBegin(GL_LINE_LOOP);
        glVertex2f(-1, -1); glVertex2f(1, -1); glVertex2f(1, -0.2); glVertex2f(-1, -0.2);
        glEnd();
        glColor3f(0, 0, 1); glPointSize(10);
        glBegin(GL_POINTS); glVertex2f(userX, userY); glEnd();
        glColor3f(1, 0, 0); glPointSize(10);
        glBegin(GL_POINTS); glVertex2f(respX, respY); glEnd();
    }

    void renderAll() {
        drawDangerBar();
        drawTimeline();
        drawPie();
        drawContacts();
        drawLocation();
    }
};

class App {
private:
    EmergencySystem sys;
    GLFWwindow* window;
    int W = 1200, H = 800;

public:
    void run() {
        sys.initUser();
        sys.sendAlert();

        if (!glfwInit()) { cerr << "GLFW failed\n"; return; }
        window = glfwCreateWindow(W, H, "Emergency System OOP", NULL, NULL);
        if (!window) { glfwTerminate(); return; }
        glfwMakeContextCurrent(window);

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            handleKeys();
            sys.tick();

            glClear(GL_COLOR_BUFFER_BIT);
            sys.renderAll();
            glfwSwapBuffers(window);
        }
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    void handleKeys() {
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) sys.setLevel(LOW);
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) sys.setLevel(MEDIUM);
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) sys.setLevel(HIGH);
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) sys.toggleRespond();
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) sys.moveResp(-0.01f, 0);
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) sys.moveResp(0.01f, 0);
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) sys.moveResp(0, 0.01f);
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) sys.moveResp(0, -0.01f);
    }
};

int main() { App a; a.run(); }