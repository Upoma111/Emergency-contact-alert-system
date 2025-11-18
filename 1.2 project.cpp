#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <map>
#include "stb_easy_font.h"

using namespace std;

// Define PI constant since M_PI is not standard
const float PI = 3.14159265358979323846f;

enum DangerLevel { NONE = 0, LOW = 1, MEDIUM = 2, HIGH = 3 };

class Contact {
public:
    string name;
    string phone;
    string relationship;
    bool responded;
    float responseTime;

    Contact(string n, string p, string r) : name(n), phone(p), relationship(r), responded(false), responseTime(0) {}
};

class User {
public:
    string name;
    int age;
    string bloodGroup;
    string allergies;
    string medicalConditions;
    string emergencyMessage;
    vector<Contact> contacts;

    void inputData() {
        cout << "🆘 EMERGENCY PROFILE SETUP 🆘\n";
        cout << "==============================\n";
        cout << "Full Name: "; getline(cin, name);
        cout << "Age: ";
        string ageStr; getline(cin, ageStr); age = stoi(ageStr);
        cout << "Blood Group: "; getline(cin, bloodGroup);
        cout << "Allergies: "; getline(cin, allergies);
        cout << "Medical Conditions: "; getline(cin, medicalConditions);
        cout << "Emergency Message: "; getline(cin, emergencyMessage);

        contacts.push_back(Contact("Mom", "+1-555-0101", "Family"));
        contacts.push_back(Contact("Dad", "+1-555-0102", "Family"));
        contacts.push_back(Contact("Dr. Smith", "+1-555-0103", "Doctor"));
        contacts.push_back(Contact("EMS", "911", "Emergency"));
        contacts.push_back(Contact("Best Friend", "+1-555-0104", "Friend"));
    }
};

class EmergencySystem {
private:
    User user;
    DangerLevel currentLevel = NONE;
    int totalContacts = 0;
    int respondedCount = 0;
    int escalationCount = 0;
    bool systemActive = false;
    double lastTickTime = 0.0;
    int elapsedSeconds = 0;
    string statusMessage = "System Ready - Press 1,2,3 to start emergency";
    float pulseValue = 0.0f;
    float glowValue = 0.0f;

    vector<int> levelTimeline;
    vector<int> responseTimeline;
    vector<string> eventLog;

    int windowWidth = 1400, windowHeight = 900;

public:
    EmergencySystem() {
        srand((unsigned)time(NULL));
        logEvent("System initialized");
    }

    void run() {
        initializeSystem();
        startVisualization();
    }

private:
    void initializeSystem() {
        cout << "🚑 SMART EMERGENCY RESPONSE SYSTEM 🚑\n";
        cout << "======================================\n";

        user.inputData();
        totalContacts = user.contacts.size();

        cout << "\n✅ Profile Created! " << totalContacts << " contacts loaded.\n";
        cout << "🎮 Controls: 1(Low) 2(Medium) 3(High) R(Response) E(Escalate) P(Print) Q(Quit)\n\n";

        logEvent("User profile: " + user.name);
    }

    void startVisualization() {
        if (!glfwInit()) return;
        GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight,
            "🚑 Emergency Response Dashboard", NULL, NULL);
        if (!window) { glfwTerminate(); return; }

        glfwMakeContextCurrent(window);
        glfwSetWindowUserPointer(window, this);
        glfwSetKeyCallback(window, keyCallbackStatic);

        lastTickTime = glfwGetTime();
        systemActive = true;

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            updateSystem();
            renderDashboard(window);
            glfwSwapBuffers(window);
        }

        glfwDestroyWindow(window);
        glfwTerminate();
    }

    void updateSystem() {
        double now = glfwGetTime();
        if (now - lastTickTime >= 1.0) {
            lastTickTime = now;
            elapsedSeconds++;

            glowValue = 0.5f + 0.5f * sinf(elapsedSeconds * 3.0f);
            pulseValue = 0.7f + 0.3f * sinf(elapsedSeconds * 2.0f);

            levelTimeline.push_back((int)currentLevel);
            responseTimeline.push_back(respondedCount);

            if ((elapsedSeconds % 15) == 0 && currentLevel != NONE && !hasSufficientResponse() && currentLevel != HIGH) {
                escalateDangerLevel();
            }

            if (currentLevel != NONE && rand() % 100 < 8 && respondedCount < totalContacts) {
                simulateContactResponse();
            }
        }
    }

    void sendEmergencyAlert() {
        statusMessage = "🚨 EMERGENCY ALERT: Level " + getLevelText(currentLevel) + " 🚨";
        cout << "\n🔊 ALERT SENT TO " << totalContacts << " CONTACTS!\n";
        logEvent("Alert sent - Level: " + getLevelText(currentLevel));
    }

    void escalateDangerLevel() {
        DangerLevel oldLevel = currentLevel;
        if (currentLevel == NONE) currentLevel = LOW;
        else if (currentLevel == LOW) currentLevel = MEDIUM;
        else if (currentLevel == MEDIUM) currentLevel = HIGH;

        escalationCount++;
        statusMessage = "⚠️ ESCALATED: " + getLevelText(oldLevel) + " → " + getLevelText(currentLevel);
        logEvent("Escalated to " + getLevelText(currentLevel));
        sendEmergencyAlert();
    }

    bool hasSufficientResponse() {
        return (float)respondedCount / totalContacts > 0.6f;
    }

    void simulateContactResponse() {
        if (respondedCount < totalContacts) {
            for (auto& contact : user.contacts) {
                if (!contact.responded) {
                    contact.responded = true;
                    respondedCount++;
                    statusMessage = "✅ " + contact.name + " responded!";
                    logEvent(contact.name + " responded");
                    break;
                }
            }
        }
    }

    // COMPLETELY NEW VISUAL DESIGN
    void renderDashboard(GLFWwindow* window) {
        glfwGetFramebufferSize(window, &windowWidth, &windowHeight);
        glClearColor(0.95f, 0.95f, 0.98f, 1.0f); // Light background
        glClear(GL_COLOR_BUFFER_BIT);

        // Header
        setOrthoForPanel(0, windowHeight - 100, windowWidth, 100);
        renderHeader();

        // Main cards layout
        int cardHeight = (windowHeight - 150) / 2;
        int cardWidth = (windowWidth - 60) / 2;

        // Card 1: Emergency Status
        setOrthoForPanel(20, windowHeight - 170 - cardHeight, cardWidth, cardHeight);
        renderStatusCard();

        // Card 2: Response Network
        setOrthoForPanel(40 + cardWidth, windowHeight - 170 - cardHeight, cardWidth, cardHeight);
        renderResponseCard();

        // Card 3: Timeline
        setOrthoForPanel(20, windowHeight - 190 - 2 * cardHeight, cardWidth, cardHeight);
        renderTimelineCard();

        // Card 4: System Info
        setOrthoForPanel(40 + cardWidth, windowHeight - 190 - 2 * cardHeight, cardWidth, cardHeight);
        renderSystemCard();
    }

    void renderHeader() {
        // Modern header with gradient
        drawRoundedRect(-0.98f, -0.9f, 0.98f, 0.9f, 0.1f, 0.2f, 0.4f, 0.8f);

        // Title
        drawText(-0.9f, 0.3f, "🚑 EMERGENCY RESPONSE DASHBOARD", 1, 1, 1, 3.0f);
        drawText(-0.9f, -0.2f, statusMessage.c_str(), 1, 1, 1, 1.8f);

        // Time indicator
        char timeStr[50];
        sprintf(timeStr, "Uptime: %02d:%02d", elapsedSeconds / 60, elapsedSeconds % 60);
        drawText(0.6f, -0.2f, timeStr, 1, 1, 1, 1.5f);
    }

    void renderStatusCard() {
        drawCardBackground();
        drawText(-0.9f, 0.8f, "🆘 EMERGENCY STATUS", 0.2f, 0.2f, 0.4f, 2.2f);

        // Danger level indicator with modern design
        float glow = currentLevel == NONE ? 0.3f : glowValue;

        if (currentLevel == NONE) {
            drawRoundedRect(-0.8f, 0.3f, 0.8f, 0.6f, 0.1f, 0.3f, 0.3f, 0.3f);
            drawText(-0.3f, 0.4f, "SYSTEM READY", 1, 1, 1, 2.0f);
        }
        else {
            // Modern level indicators
            float levelWidth = 1.6f / 3.0f;
            for (int i = 1; i <= 3; i++) {
                bool active = i <= currentLevel;
                float x = -0.8f + (i - 1) * levelWidth;
                float r = i == 1 ? 0.2f : i == 2 ? 0.9f : 0.9f;
                float g = i == 1 ? 0.8f : i == 2 ? 0.7f : 0.2f;
                float b = i == 1 ? 0.2f : i == 2 ? 0.1f : 0.2f;

                if (active) {
                    drawRoundedRect(x, 0.3f, x + levelWidth - 0.05f, 0.6f, 0.05f,
                        r * glow, g * glow, b * glow);
                }
                else {
                    drawRoundedRect(x, 0.3f, x + levelWidth - 0.05f, 0.6f, 0.05f,
                        0.8f, 0.8f, 0.8f);
                }
            }

            drawText(-0.15f, 0.4f, getLevelText(currentLevel).c_str(), 1, 1, 1, 2.0f);
        }

        // User info in modern compact form
        drawText(-0.9f, 0.1f, ("👤 " + user.name).c_str(), 0.3f, 0.3f, 0.3f, 1.3f);
        drawText(-0.9f, -0.1f, ("🩸 " + user.bloodGroup).c_str(), 0.3f, 0.3f, 0.3f, 1.3f);
        drawText(-0.9f, -0.3f, ("⏱️ Responses: " + to_string(respondedCount) + "/" + to_string(totalContacts)).c_str(),
            0.3f, 0.3f, 0.3f, 1.3f);
    }

    void renderResponseCard() {
        drawCardBackground();
        drawText(-0.9f, 0.8f, "📱 CONTACT RESPONSES", 0.2f, 0.2f, 0.4f, 2.2f);

        // Modern progress ring
        float progress = totalContacts > 0 ? (float)respondedCount / totalContacts : 0;
        drawProgressRing(0.0f, 0.2f, 0.3f, progress);

        // Progress text
        char progressText[50];
        sprintf(progressText, "%.0f%% RESPONDED", progress * 100);
        drawText(-0.2f, 0.15f, progressText, 0.2f, 0.2f, 0.4f, 1.5f);

        // Contact list with modern chips
        float yPos = -0.2f;
        for (int i = 0; i < min(4, (int)user.contacts.size()); i++) {
            auto& contact = user.contacts[i];
            float r = contact.responded ? 0.2f : 0.8f;
            float g = contact.responded ? 0.7f : 0.8f;
            float b = contact.responded ? 0.2f : 0.8f;

            drawRoundedRect(-0.9f, yPos, 0.9f, yPos + 0.15f, 0.08f, r, g, b);
            string status = contact.responded ? "✅ " : "⏳ ";
            drawText(-0.8f, yPos + 0.04f, (status + contact.name).c_str(), 1, 1, 1, 1.2f);
            drawText(0.2f, yPos + 0.04f, contact.relationship.c_str(), 1, 1, 1, 1.0f);
            yPos -= 0.2f;
        }
    }

    void renderTimelineCard() {
        drawCardBackground();
        drawText(-0.9f, 0.8f, "📊 ACTIVITY TIMELINE", 0.2f, 0.2f, 0.4f, 2.2f);

        if (levelTimeline.size() < 2) {
            drawText(-0.3f, 0.0f, "No data yet...", 0.6f, 0.6f, 0.6f, 1.5f);
            return;
        }

        // Modern area chart
        int samples = min(30, (int)levelTimeline.size());
        int start = max(0, (int)levelTimeline.size() - samples);

        float xStart = -0.8f, xEnd = 0.8f;
        float yBase = -0.6f;

        // Fill area
        glColor4f(0.2f, 0.4f, 0.8f, 0.3f);
        glBegin(GL_QUAD_STRIP);
        for (int i = start; i < levelTimeline.size(); i++) {
            float x = xStart + (xEnd - xStart) * (i - start) / samples;
            float y = yBase + (levelTimeline[i] / 3.0f) * 1.2f;
            glVertex2f(x, yBase);
            glVertex2f(x, y);
        }
        glEnd();

        // Line
        glColor3f(0.2f, 0.4f, 0.8f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_STRIP);
        for (int i = start; i < levelTimeline.size(); i++) {
            float x = xStart + (xEnd - xStart) * (i - start) / samples;
            float y = yBase + (levelTimeline[i] / 3.0f) * 1.2f;
            glVertex2f(x, y);
        }
        glEnd();

        // Labels
        drawText(-0.9f, 0.3f, "HIGH", 0.9f, 0.2f, 0.2f, 1.0f);
        drawText(-0.9f, -0.2f, "MED", 0.9f, 0.7f, 0.2f, 1.0f);
        drawText(-0.9f, -0.7f, "LOW", 0.2f, 0.7f, 0.2f, 1.0f);
    }

    void renderSystemCard() {
        drawCardBackground();
        drawText(-0.9f, 0.8f, "⚙️ SYSTEM CONTROL", 0.2f, 0.2f, 0.4f, 2.2f);

        // Stats in modern layout
        drawText(-0.9f, 0.5f, "📈 SYSTEM STATS", 0.3f, 0.3f, 0.3f, 1.5f);

        char stats[100];
        sprintf(stats, "🕐 Uptime: %d sec", elapsedSeconds);
        drawText(-0.8f, 0.3f, stats, 0.4f, 0.4f, 0.4f, 1.2f);

        sprintf(stats, "🚨 Escalations: %d", escalationCount);
        drawText(-0.8f, 0.1f, stats, 0.4f, 0.4f, 0.4f, 1.2f);

        sprintf(stats, "📞 Response Rate: %.0f%%", totalContacts > 0 ? (100.0f * respondedCount / totalContacts) : 0);
        drawText(-0.8f, -0.1f, stats, 0.4f, 0.4f, 0.4f, 1.2f);

        // Recent events
        drawText(-0.9f, -0.4f, "📝 RECENT ACTIVITY", 0.3f, 0.3f, 0.3f, 1.5f);
        int startEvent = max(0, (int)eventLog.size() - 3);
        float yPos = -0.6f;
        for (int i = startEvent; i < eventLog.size(); i++) {
            drawText(-0.8f, yPos, eventLog[i].c_str(), 0.5f, 0.5f, 0.5f, 1.0f);
            yPos -= 0.15f;
        }
    }

    // NEW MODERN DRAWING FUNCTIONS
    void drawCardBackground() {
        drawRoundedRect(-0.95f, -0.95f, 0.95f, 0.95f, 0.1f, 1.0f, 1.0f, 1.0f);
        glColor3f(0.9f, 0.9f, 0.9f);
        drawRoundedRectBorder(-0.95f, -0.95f, 0.95f, 0.95f, 0.1f);
    }

    void drawRoundedRect(float x1, float y1, float x2, float y2, float radius, float r, float g, float b) {
        glColor3f(r, g, b);
        glBegin(GL_QUADS);
        // Main rectangle
        glVertex2f(x1 + radius, y1);
        glVertex2f(x2 - radius, y1);
        glVertex2f(x2 - radius, y2);
        glVertex2f(x1 + radius, y2);

        glVertex2f(x1, y1 + radius);
        glVertex2f(x1 + radius, y1 + radius);
        glVertex2f(x1 + radius, y2 - radius);
        glVertex2f(x1, y2 - radius);

        glVertex2f(x2 - radius, y1 + radius);
        glVertex2f(x2, y1 + radius);
        glVertex2f(x2, y2 - radius);
        glVertex2f(x2 - radius, y2 - radius);
        glEnd();

        // Rounded corners (using PI constant)
        drawQuarterCircle(x1 + radius, y1 + radius, radius, 1, 0, 0, 1);
        drawQuarterCircle(x2 - radius, y1 + radius, radius, 0, 1, 0, 1);
        drawQuarterCircle(x1 + radius, y2 - radius, radius, 0, 0, 1, 1);
        drawQuarterCircle(x2 - radius, y2 - radius, radius, 0, 0, 0, 1);
    }

    void drawRoundedRectBorder(float x1, float y1, float x2, float y2, float radius) {
        glLineWidth(2.0f);
        glBegin(GL_LINE_STRIP);
        // Top line
        for (float x = x1 + radius; x <= x2 - radius; x += 0.01f) {
            glVertex2f(x, y1);
        }
        // Top-right corner
        for (float angle = -PI / 2; angle <= 0; angle += 0.1f) {
            glVertex2f(x2 - radius + cos(angle) * radius, y1 + radius + sin(angle) * radius);
        }
        // Right line
        for (float y = y1 + radius; y <= y2 - radius; y += 0.01f) {
            glVertex2f(x2, y);
        }
        // Bottom-right corner
        for (float angle = 0; angle <= PI / 2; angle += 0.1f) {
            glVertex2f(x2 - radius + cos(angle) * radius, y2 - radius + sin(angle) * radius);
        }
        // Bottom line
        for (float x = x2 - radius; x >= x1 + radius; x -= 0.01f) {
            glVertex2f(x, y2);
        }
        // Bottom-left corner
        for (float angle = PI / 2; angle <= PI; angle += 0.1f) {
            glVertex2f(x1 + radius + cos(angle) * radius, y2 - radius + sin(angle) * radius);
        }
        // Left line
        for (float y = y2 - radius; y >= y1 + radius; y -= 0.01f) {
            glVertex2f(x1, y);
        }
        // Top-left corner
        for (float angle = PI; angle <= 3 * PI / 2; angle += 0.1f) {
            glVertex2f(x1 + radius + cos(angle) * radius, y1 + radius + sin(angle) * radius);
        }
        glEnd();
    }

    void drawQuarterCircle(float cx, float cy, float radius, int quadrant, float r, float g, float b) {
        glColor3f(r, g, b);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        float startAngle = quadrant * PI / 2;
        float endAngle = startAngle + PI / 2;
        for (float angle = startAngle; angle <= endAngle; angle += 0.1f) {
            glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
        }
        glVertex2f(cx + cos(endAngle) * radius, cy + sin(endAngle) * radius);
        glEnd();
    }

    void drawProgressRing(float cx, float cy, float radius, float progress) {
        // Background ring
        glColor3f(0.9f, 0.9f, 0.9f);
        glLineWidth(8.0f);
        glBegin(GL_LINE_STRIP);
        for (float angle = 0; angle <= 2 * PI; angle += 0.1f) {
            glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
        }
        glEnd();

        // Progress ring
        if (progress > 0) {
            if (progress < 0.3f) glColor3f(0.9f, 0.6f, 0.1f);
            else if (progress < 0.7f) glColor3f(0.9f, 0.8f, 0.1f);
            else glColor3f(0.2f, 0.8f, 0.2f);

            glLineWidth(8.0f);
            glBegin(GL_LINE_STRIP);
            for (float angle = -PI / 2; angle <= -PI / 2 + 2 * PI * progress; angle += 0.1f) {
                glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
            }
            glEnd();
        }
    }

    void drawText(float x, float y, const char* text, float r, float g, float b, float scale) {
        glColor3f(r, g, b);
        char buffer[99999];
        int num_quads = stb_easy_font_print(0, 0, (char*)text, NULL, buffer, sizeof(buffer));
        glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(scale * 0.5f, scale * 0.5f, 1.0f);
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(2, GL_FLOAT, 16, buffer);
        glDrawArrays(GL_QUADS, 0, num_quads * 4);
        glDisableClientState(GL_VERTEX_ARRAY);
        glPopMatrix();
    }

    void setOrthoForPanel(int x, int y, int w, int h) {
        glViewport(x, y, w, h);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-1, 1, -1, 1, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    void logEvent(const string& message) {
        char timeStamp[64];
        sprintf(timeStamp, "[%03ds]", elapsedSeconds);
        eventLog.push_back(timeStamp + string(" ") + message);
        if (eventLog.size() > 20) eventLog.erase(eventLog.begin());
    }

    string getLevelText(DangerLevel level) {
        switch (level) {
        case NONE: return "STANDBY";
        case LOW: return "LOW";
        case MEDIUM: return "MEDIUM";
        case HIGH: return "HIGH";
        default: return "UNKNOWN";
        }
    }

    void handleKeyInput(int key, int action) {
        if (action != GLFW_PRESS) return;
        switch (key) {
        case GLFW_KEY_1: currentLevel = LOW; sendEmergencyAlert(); break;
        case GLFW_KEY_2: currentLevel = MEDIUM; sendEmergencyAlert(); break;
        case GLFW_KEY_3: currentLevel = HIGH; sendEmergencyAlert(); break;
        case GLFW_KEY_R: simulateContactResponse(); break;
        case GLFW_KEY_E: if (currentLevel != HIGH) escalateDangerLevel(); break;
        case GLFW_KEY_Q: glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE); break;
        }
    }

    static void keyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods) {
        EmergencySystem* system = (EmergencySystem*)glfwGetWindowUserPointer(window);
        if (system) system->handleKeyInput(key, action);
    }
};

int main() {
    EmergencySystem system;
    system.run();
    return 0;
}