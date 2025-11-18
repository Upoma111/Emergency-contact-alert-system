// EmergencySystem_GLFW_Class.cpp
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>
#include <algorithm>

using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// -------------------- Models --------------------
enum DangerLevel { NONE = 0, LOW = 1, MEDIUM = 2, HIGH = 3 };

class User {
public:
    string name;
    string bloodGroup;
    string allergies;
    string customMessage;

    void input() {
        cin.ignore(); // clear buffer
        cout << "Enter your name: "; getline(cin, name);
        cout << "Enter blood group: "; getline(cin, bloodGroup);
        cout << "Enter allergies: "; getline(cin, allergies);
        cout << "Enter your emergency message: "; getline(cin, customMessage);
    }
};

// -------------------- Emergency System --------------------
class EmergencySystem {
private:
    User user;
    DangerLevel level;
    int totalContacts = 4;
    int respondedCount = 0;
    int escalationCount = 0;
    bool responded = false;
    vector<int> levelTimeline;
    vector<int> respondTimeline;
    double lastTickTime = 0.0;
    int elapsedSeconds = 0;

    // Location simulation
    float userX = -0.6f, userY = -0.6f;
    float respX = 0.6f, respY = 0.6f;

public:
    EmergencySystem() : level(LOW) {}

    void initUser() {
        user.input();
    }

    void selectDangerLevel() {
        int choice;
        cout << "\nSelect Danger Level:\n1. LOW\n2. MEDIUM\n3. HIGH\nChoice: ";
        cin >> choice;
        if (choice == 1) level = LOW;
        else if (choice == 2) level = MEDIUM;
        else if (choice == 3) level = HIGH;
        else { cout << "Invalid choice. Defaulting to LOW.\n"; level = LOW; }
    }

    void sendAlertOnce() {
        cout << "\n🚨 ALERT SENT TO TRUSTED CONTACTS 🚨\n";
        cout << "Name: " << user.name << "\n";
        cout << "Blood Group: " << user.bloodGroup << "\n";
        cout << "Allergies: " << user.allergies << "\n";
        cout << "Message: " << user.customMessage << "\n";
        cout << "Danger Level: " << (level == LOW ? "LOW" : level == MEDIUM ? "MEDIUM" : "HIGH") << "\n";
        cout << "Simulated location sent. Contacts notified: " << totalContacts << "\n";
    }

    void escalateIfNeeded() {
        if (level == HIGH) return;
        if (!responded) {
            if (level == LOW) level = MEDIUM;
            else if (level == MEDIUM) level = HIGH;
            escalationCount++;
            cout << "⚠ Auto-escalation: New level = " << (level == MEDIUM ? "MEDIUM" : "HIGH") << "\n";
            sendAlertOnce();
        }
    }

    void toggleResponse() {
        responded = !responded;
        if (responded) { respondedCount = min(totalContacts, respondedCount + 1); cout << "✅ Response toggled ON\n"; }
        else cout << "⏳ Response toggled OFF\n";
    }

    void manualEscalate() {
        if (level != HIGH) {
            if (level == LOW) level = MEDIUM;
            else if (level == MEDIUM) level = HIGH;
            escalationCount++;
            cout << "⚠ Manual escalation triggered\n";
            sendAlertOnce();
        }
    }

    // -------------------- Drawing --------------------
    void colorLow() { glColor3f(0.15f, 0.8f, 0.2f); }
    void colorMedium() { glColor3f(0.95f, 0.8f, 0.15f); }
    void colorHigh() { glColor3f(0.9f, 0.15f, 0.15f); }
    void colorGrey() { glColor3f(0.6f, 0.6f, 0.6f); }

    void drawRectFilled(float x1, float y1, float x2, float y2) {
        glBegin(GL_QUADS);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
        glEnd();
    }

    void drawRectBorder(float x1, float y1, float x2, float y2) {
        glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
        glEnd();
    }

    void drawCircle(float cx, float cy, float r, int seg = 40) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= seg; i++) {
            float a = 2.0f * M_PI * i / seg;
            glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
        }
        glEnd();
    }

    // Danger bar panel
    void drawDangerBarPanel() {
        drawRectBorder(-0.95f, -0.95f, 0.95f, 0.95f);
        float barW = 0.5f, gap = 0.08f, left = -0.85f;
        // Low
        if (level == LOW) colorLow(); else colorGrey();
        drawRectFilled(left, -0.6f, left + barW, 0.6f);
        // Medium
        if (level == MEDIUM) colorMedium(); else colorGrey();
        drawRectFilled(left + (barW + gap), -0.6f, left + (barW + gap) + barW, 0.6f);
        // High
        if (level == HIGH) colorHigh(); else colorGrey();
        drawRectFilled(left + 2 * (barW + gap), -0.6f, left + 2 * (barW + gap) + barW, 0.6f);
    }

    // Timeline panel
    void drawTimelinePanel() {
        if (levelTimeline.size() < 2) return;
        float x0 = -0.85f, x1 = 0.9f;
        int maxSamples = 80;
        int start = max(0, (int)levelTimeline.size() - maxSamples);
        int samples = (int)levelTimeline.size() - start;
        if (samples < 2) return;
        float step = (x1 - x0) / (float)max(1, samples - 1);

        auto mapLevelY = [](int L)->float {
            switch (L) {
            case 0: return -0.4f;
            case LOW: return -0.0f;
            case MEDIUM: return 0.3f;
            case HIGH: return 0.7f;
            default: return -0.4f;
            }
            };

        glLineWidth(2.0f);
        glBegin(GL_LINE_STRIP);
        for (int i = start; i < (int)levelTimeline.size(); ++i) {
            float x = x0 + (i - start) * step;
            float y = mapLevelY(levelTimeline[i]);
            if (levelTimeline[i] == LOW) colorLow();
            else if (levelTimeline[i] == MEDIUM) colorMedium();
            else if (levelTimeline[i] == HIGH) colorHigh();
            else glColor3f(0.6f, 0.6f, 0.6f);
            glVertex2f(x, y);
        }
        glEnd();
    }

    void drawPiePanel() {
        int responded = respondedCount;
        int pending = max(0, totalContacts - responded);
        float total = (float)max(1, totalContacts);
        float cx = 0.0f, cy = 0.05f, R = 0.6f;
        float startAngle = -M_PI / 2.0f;
        float pendingAngle = startAngle + 2.0f * M_PI * (pending / total);

        // pending
        colorGrey();
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 60; i++) {
            float t = startAngle + (pendingAngle - startAngle) * (i / 60.0f);
            glVertex2f(cx + cosf(t) * R, cy + sinf(t) * R);
        }
        glEnd();

        // responded
        colorLow();
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 60; i++) {
            float t = pendingAngle + ((startAngle + 2.0f * M_PI) - pendingAngle) * (i / 60.0f);
            glVertex2f(cx + cosf(t) * R, cy + sinf(t) * R);
        }
        glEnd();
    }

    void drawContactBarPanel() {
        drawRectBorder(-0.95f, -0.95f, 0.95f, 0.95f);
        float left = -0.8f;
        float rH = -0.7f + 1.4f * ((float)respondedCount / max(1, totalContacts) * 0.9f);
        colorLow();
        drawRectFilled(left + 0.4f, -0.7f, left + 0.7f, rH);
    }

    void drawLocationGridPanel() {
        drawRectBorder(-0.95f, -0.95f, 0.95f, 0.95f);
        glColor3f(0.35f, 0.35f, 0.4f);
        glLineWidth(1.0f);
        for (float x = -0.9f; x <= 0.85f; x += 0.18f) {
            glBegin(GL_LINES); glVertex2f(x, -0.9f); glVertex2f(x, 0.9f); glEnd();
        }
        for (float y = -0.9f; y <= 0.85f; y += 0.18f) {
            glBegin(GL_LINES); glVertex2f(-0.9f, y); glVertex2f(0.9f, y); glEnd();
        }

        colorHigh();
        drawCircle(userX, userY, 0.05f, 32);
        glColor3f(0.2f, 0.4f, 0.95f);
        drawCircle(respX, respY, 0.05f, 32);
    }

    void renderAll() {
        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // divide window into panels
        setOrthoForPanel(0, g_winH / 2, g_winW / 2, g_winH / 2);
        drawDangerBarPanel();

        setOrthoForPanel(g_winW / 2, g_winH / 2, g_winW / 2, g_winH / 2);
        drawTimelinePanel();

        setOrthoForPanel(0, 0, g_winW / 2, g_winH / 2);
        drawPiePanel();

        setOrthoForPanel(g_winW / 2, g_winH / 4, g_winW / 2, g_winH / 4);
        drawContactBarPanel();

        setOrthoForPanel(g_winW / 2, 0, g_winW / 2, g_winH / 4);
        drawLocationGridPanel();
    }

    void setUserLocation(float x, float y) { userX = x; userY = y; }
    void moveResponder(float dx, float dy) { respX = max(-0.9f, min(0.9f, respX + dx)); respY = max(-0.9f, min(0.9f, respY + dy)); }

    void tick() {
        double now = glfwGetTime();
        if (now - lastTickTime >= 1.0) {
            lastTickTime = now;
            elapsedSeconds++;
            levelTimeline.push_back((int)level);
            respondTimeline.push_back(responded ? 1 : 0);
            if ((elapsedSeconds % 10) == 0 && !responded && level != HIGH) escalateIfNeeded();
            if (responded) respondedCount = min(totalContacts, respondedCount + 1);
        }
    }

    void setWindowSize(int w, int h) { g_winW = w; g_winH = h; }
    DangerLevel getLevel() const { return level; }
    void setLevel(DangerLevel L) { level = L; sendAlertOnce(); }
    void toggleResponded() { toggleResponse(); }
    void manualEscalateTrigger() { manualEscalate(); }

    // window size
    int g_winW = 1200, g_winH = 800;
};

// -------------------- GLFW Helper --------------------
void setOrthoForPanel(int x, int y, int w, int h) {
    glViewport(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// -------------------- App --------------------
class App {
private:
    EmergencySystem sys;
    GLFWwindow* window = nullptr;
public:
    void run() {
        sys.initUser();
        sys.selectDangerLevel();
        sys.sendAlertOnce();

        if (!glfwInit()) { cerr << "GLFW init failed\n"; return; }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        window = glfwCreateWindow(sys.g_winW, sys.g_winH, "Smart Emergency System - Graphs (GLFW)", NULL, NULL);
        if (!window) { cerr << "GLFW window create failed\n"; glfwTerminate(); return; }

        glfwMakeContextCurrent(window);
        glfwSetKeyCallback(window, [](GLFWwindow* w, int key, int sc, int act, int mods) {
            App* app = reinterpret_cast<App*>(glfwGetWindowUserPointer(w));
            if (!app) return;
            if (act != GLFW_PRESS && act != GLFW_REPEAT) return;

            if (key == GLFW_KEY_1) app->sys.setLevel(LOW);
            if (key == GLFW_KEY_2) app->sys.setLevel(MEDIUM);
            if (key == GLFW_KEY_3) app->sys.setLevel(HIGH);
            if (key == GLFW_KEY_R) app->sys.toggleResponded();
            if (key == GLFW_KEY_E) app->sys.manualEscalateTrigger();
            if (key == GLFW_KEY_SPACE) app->sys.setUserLocation(
                -0.9f + static_cast<float>(rand()) / RAND_MAX * 1.8f,
                -0.9f + static_cast<float>(rand()) / RAND_MAX * 1.8f
            );
            if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(w, GLFW_TRUE);
            });
        glfwSetWindowUserPointer(window, this);

        double lastTick = glfwGetTime();

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();

            // arrow keys movement
            if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) sys.moveResponder(-0.01f, 0);
            if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) sys.moveResponder(0.01f, 0);
            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) sys.moveResponder(0, 0.01f);
            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) sys.moveResponder(0, -0.01f);

            sys.tick();

            int w, h;
            glfwGetFramebufferSize(window, &w, &h);
            sys.setWindowSize(w, h);

            sys.renderAll();
            glfwSwapBuffers(window);
        }

        glfwDestroyWindow(window);
        glfwTerminate();
        cout << "Exiting. Stay safe!\n";
    }
};

int main() {
    srand((unsigned)time(NULL));
    App app;
    app.run();
    return 0;
}
