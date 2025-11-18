#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <fstream> // ✅ Added for saving summary to file
#include "stb_easy_font.h"

using namespace std;

enum DangerLevel { NONE = 0, LOW = 1, MEDIUM = 2, HIGH = 3 };

class User {
public:
    string name;
    string bloodGroup;
    string allergies;
    string customMessage;

    void inputData() {
        cout << "Enter name: "; getline(cin, name);
        cout << "Enter blood group: "; getline(cin, bloodGroup);
        cout << "Enter allergies: "; getline(cin, allergies);
        cout << "Enter emergency message: "; getline(cin, customMessage);
    }
};

class EmergencySystem {
private:
    User user;
    DangerLevel level = NONE;
    int totalContacts = 4;
    int respondedCount = 0;
    int escalationCount = 0;
    bool responded = false;
    double lastTickTime = 0.0;
    int elapsedSeconds = 0;

    vector<int> levelTimeline;
    vector<int> respondTimeline;

    int winW = 1200, winH = 800;

public:
    EmergencySystem() { srand((unsigned)time(NULL)); }

    void run() {
        cout << "📲 Smart Emergency Contact System\n";

        // ✅ Enable user data input
        cin.ignore();
        user.inputData();

        int choice;
        cout << "Select Danger Level (1:LOW 2:MED 3:HIGH): "; cin >> choice;
        level = (choice == 1 ? LOW : choice == 2 ? MEDIUM : HIGH);
        sendAlert();

        levelTimeline.push_back((int)level);
        respondTimeline.push_back(responded ? 1 : 0);

        if (!glfwInit()) { cerr << "GLFW init failed\n"; return; }
        GLFWwindow* window = glfwCreateWindow(winW, winH, "Smart Emergency System", NULL, NULL);
        if (!window) { glfwTerminate(); return; }
        glfwMakeContextCurrent(window);
        glfwSetWindowUserPointer(window, this);
        glfwSetKeyCallback(window, keyCallbackStatic);

        lastTickTime = glfwGetTime();

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            double now = glfwGetTime();
            if (now - lastTickTime >= 1.0) {
                lastTickTime = now;
                elapsedSeconds++;
                levelTimeline.push_back((int)level);
                respondTimeline.push_back(responded ? 1 : 0);
                if ((elapsedSeconds % 10) == 0 && !responded && level != HIGH) escalateIfNeeded();
                if (responded) respondedCount = min(totalContacts, respondedCount + 1);
            }
            int w, h; glfwGetFramebufferSize(window, &w, &h); winW = w; winH = h;
            renderAll();
            glfwSwapBuffers(window);
        }

        // ✅ Print summary at program exit
        cout << "\n--- Session Summary ---\n";
        cout << "Duration: " << elapsedSeconds << " seconds\n";
        cout << "Final Danger Level: "
            << (level == LOW ? "LOW" : level == MEDIUM ? "MEDIUM" : "HIGH") << "\n";
        cout << "Contacts Responded: " << respondedCount << "/" << totalContacts << "\n";
        cout << "Total Escalations: " << escalationCount << "\n";

        // ✅ Save summary to file
        ofstream file("emergency_log.txt");
        file << "Duration: " << elapsedSeconds << " seconds\n";
        file << "Final Danger Level: " << (int)level << "\n";
        file << "Responded: " << respondedCount << "/" << totalContacts << "\n";
        file << "Escalations: " << escalationCount << "\n";
        file.close();

        glfwDestroyWindow(window);
        glfwTerminate();
        cout << "Exiting. Stay safe!\n";
    }

private:
    void sendAlert() {
        cout << "\n🚨 ALERT SENT TO CONTACTS 🚨\n";
        cout << "Name: " << user.name << ", Blood: " << user.bloodGroup
            << ", Allergies: " << user.allergies << ", Message: " << user.customMessage << "\n";
        cout << "Danger Level: " << (level == LOW ? "LOW" : level == MEDIUM ? "MEDIUM" : "HIGH") << "\n";
    }

    void escalateIfNeeded() {
        if (level == HIGH) return;
        if (!responded) {
            if (level == LOW) level = MEDIUM;
            else if (level == MEDIUM) level = HIGH;
            escalationCount++;
            cout << "⚠ Auto-escalation: New level = "
                << (level == MEDIUM ? "MEDIUM" : "HIGH") << "\n";
            sendAlert();
        }
    }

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

    void drawText(float x, float y, const char* text, float r = 1, float g = 1, float b = 1, float scale = 1.0f) {
        glColor3f(r, g, b);
        char buffer[99999];
        int num_quads = stb_easy_font_print(0, 0, (char*)text, NULL, buffer, sizeof(buffer));
        glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(scale, scale, 1.0f);
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(2, GL_FLOAT, 16, buffer);
        glDrawArrays(GL_QUADS, 0, num_quads * 4);
        glDisableClientState(GL_VERTEX_ARRAY);
        glPopMatrix();
    }

    void drawDangerBarPanel() {
        drawRectBorder(-0.95f, -0.95f, 0.95f, 0.95f);
        drawText(-0.4f, 0.85f, "Danger Level", 1, 1, 1, 2.0f);

        float barW = 0.5f, gap = 0.08f, left = -0.85f;
        auto colorLow = []() { glColor3f(0.15f, 0.8f, 0.2f); };
        auto colorMedium = []() { glColor3f(0.95f, 0.8f, 0.15f); };
        auto colorHigh = []() { glColor3f(0.9f, 0.15f, 0.15f); };
        auto colorGrey = []() { glColor3f(0.6f, 0.6f, 0.6f); };

        if (level == LOW) colorLow(); else colorGrey();
        drawRectFilled(left, -0.6f, left + barW, 0.6f); drawText(left, -0.7f, "LOW", 1, 1, 1, 1.5f);

        if (level == MEDIUM) colorMedium(); else colorGrey();
        drawRectFilled(left + (barW + gap), -0.6f, left + (barW + gap) + barW, 0.6f); drawText(left + (barW + gap), -0.7f, "MEDIUM", 1, 1, 1, 1.5f);

        if (level == HIGH) colorHigh(); else colorGrey();
        drawRectFilled(left + 2 * (barW + gap), -0.6f, left + 2 * (barW + gap) + barW, 0.6f); drawText(left + 2 * (barW + gap), -0.7f, "HIGH", 1, 1, 1, 1.5f);

        if (level == HIGH && ((int)(glfwGetTime() * 2) % 2) == 0) {
            drawText(-0.2f, 0.0f, "!!! HIGH ALERT !!!", 1, 0, 0, 3.0f);
        }
    }

    void drawTimelinePanel() {
        drawRectBorder(-0.95f, -0.95f, 0.95f, 0.95f);
        drawText(-0.4f, 0.85f, "Danger Timeline", 1, 1, 1, 2.0f);

        auto mapLevelY = [](int L)->float {
            switch (L) { case 0: return -0.4f; case LOW: return -0.0f; case MEDIUM: return 0.3f; case HIGH: return 0.7f; default: return -0.4f; }
            };

        int maxSamples = 80;
        int start = max(0, (int)levelTimeline.size() - maxSamples);
        int samples = (int)levelTimeline.size() - start;
        if (samples < 2) return;
        float x0 = -0.85f, x1 = 0.9f, step = (x1 - x0) / max(1, samples - 1);
        glLineWidth(2.0f);
        glBegin(GL_LINE_STRIP);
        for (int i = start; i < levelTimeline.size(); ++i) {
            float x = x0 + (i - start) * step;
            float y = mapLevelY(levelTimeline[i]);
            if (levelTimeline[i] == LOW) glColor3f(0.15f, 0.8f, 0.2f);
            else if (levelTimeline[i] == MEDIUM) glColor3f(0.95f, 0.8f, 0.15f);
            else if (levelTimeline[i] == HIGH) glColor3f(0.9f, 0.15f, 0.15f);
            else glColor3f(0.6f, 0.6f, 0.6f);
            glVertex2f(x, y);
        }
        glEnd();
    }

    void drawPiePanel() {
        drawRectBorder(-0.95f, -0.95f, 0.95f, 0.95f);
        drawText(-0.2f, 0.85f, "Response Status", 1, 1, 1, 2.0f);
        int pending = max(0, totalContacts - respondedCount);
        float total = max(1.0f, (float)totalContacts);
        float cx = 0.0f, cy = 0.05f, R = 0.6f;
        float startAngle = -3.14159f / 2.0f;
        float pendingAngle = startAngle + 2.0f * 3.14159f * (pending / total);

        glColor3f(0.6f, 0.6f, 0.7f);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
        for (int i = 0; i <= 60; i++) { float t = startAngle + (pendingAngle - startAngle) * (i / 60.0f); glVertex2f(cx + cosf(t) * R, cy + sinf(t) * R); }
        glEnd();

        glColor3f(0.2f, 0.9f, 0.2f);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
        for (int i = 0; i <= 60; i++) { float t = pendingAngle + ((startAngle + 2.0f * 3.14159) - pendingAngle) * (i / 60.0f); glVertex2f(cx + cosf(t) * R, cy + sinf(t) * R); }
        glEnd();

        char label[32]; sprintf(label, "Responded: %d / %d", respondedCount, totalContacts);
        drawText(-0.2f, -0.8f, label, 1, 1, 1, 1.5f);
    }

    // ✅ New overlay showing user info and timer
    void drawUserInfoOverlay() {
        setOrthoForPanel(0, 0, winW, winH); // full window
        drawText(-0.95f, 0.9f, ("Name: " + user.name).c_str(), 0.8f, 0.9f, 1.0f, 1.5f);
        drawText(-0.95f, 0.8f, ("Blood Group: " + user.bloodGroup).c_str(), 0.8f, 0.9f, 1.0f, 1.5f);
        drawText(-0.95f, 0.7f, ("Message: " + user.customMessage).c_str(), 1.0f, 0.9f, 0.7f, 1.5f);
        drawText(0.7f, 0.9f, ("Time: " + to_string(elapsedSeconds) + "s").c_str(), 0.6f, 1.0f, 0.6f, 1.5f);
    }

    void renderAll() {
        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        setOrthoForPanel(0, winH / 2, winW / 2, winH / 2);
        drawDangerBarPanel();

        setOrthoForPanel(winW / 2, winH / 2, winW / 2, winH / 2);
        drawTimelinePanel();

        setOrthoForPanel(0, 0, winW / 2, winH / 2);
        drawPiePanel();

        drawUserInfoOverlay(); // ✅ Call overlay
    }

    void setOrthoForPanel(int x, int y, int w, int h) {
        glViewport(x, y, w, h);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-1, 1, -1, 1, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    void keyCallback(int key, int scancode, int action, int mods) {
        if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
        if (key == GLFW_KEY_1) { level = LOW; sendAlert(); }
        if (key == GLFW_KEY_2) { level = MEDIUM; sendAlert(); }
        if (key == GLFW_KEY_3) { level = HIGH; sendAlert(); }
        if (key == GLFW_KEY_R) { responded = !responded; if (responded) respondedCount = min(totalContacts, respondedCount + 1); }
        if (key == GLFW_KEY_E) { if (level != HIGH) { level = (level == LOW ? MEDIUM : HIGH); escalationCount++; sendAlert(); } }
        if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);
    }

    static void keyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods) {
        EmergencySystem* sys = (EmergencySystem*)glfwGetWindowUserPointer(window);
        if (sys) sys->keyCallback(key, scancode, action, mods);
    }
};

int main() {
    EmergencySystem system;
    system.run();
    return 0;
}
