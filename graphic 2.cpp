#define _CRT_SECURE_NO_WARNINGS
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <map>


static const unsigned char font_data[][5] = {
   
    {0x00, 0x00, 0x00, 0x00, 0x00},
  
    {0x00, 0x00, 0x7b, 0x00, 0x00},
   
    {0x00, 0x60, 0x00, 0x60, 0x00},
    
    {0x24, 0x7e, 0x24, 0x7e, 0x24},

    {0x24, 0xd4, 0x56, 0x24, 0x00},
 
    {0x62, 0x64, 0x08, 0x13, 0x26},
  
    {0x36, 0x49, 0x5a, 0x24, 0x50},
   
    {0x00, 0x00, 0x60, 0x00, 0x00},
   
    {0x00, 0x1c, 0x22, 0x41, 0x00},
   
    {0x00, 0x41, 0x22, 0x1c, 0x00},
 
    {0x00, 0x08, 0x3e, 0x08, 0x00},
    // 0x2b (+)
    {0x08, 0x08, 0x3e, 0x08, 0x08},
    // 0x2c (,)
    {0x00, 0x00, 0x06, 0x03, 0x00},
    // 0x2d (-)
    {0x00, 0x08, 0x08, 0x08, 0x00},
    // 0x2e (.)
    {0x00, 0x00, 0x03, 0x00, 0x00},
    // 0x2f (/)
    {0x40, 0x40, 0x08, 0x10, 0x20},
    // 0x30 (0)
    {0x3e, 0x41, 0x41, 0x41, 0x3e},
    // 0x31 (1)
    {0x00, 0x42, 0x7f, 0x40, 0x00},
    // 0x32 (2)
    {0x42, 0x61, 0x51, 0x49, 0x46},
    // 0x33 (3)
    {0x21, 0x41, 0x45, 0x4b, 0x31},
    // 0x34 (4)
    {0x18, 0x20, 0x40, 0x7f, 0x00},
    // 0x35 (5)
    {0x7b, 0x49, 0x49, 0x49, 0x41},
    // 0x36 (6)
    {0x3e, 0x49, 0x49, 0x49, 0x46},
    // 0x37 (7)
    {0x41, 0x41, 0x41, 0x49, 0x47},
    // 0x38 (8)
    {0x36, 0x49, 0x49, 0x49, 0x36},
    // 0x39 (9)
    {0x36, 0x49, 0x49, 0x49, 0x3e},
    // 0x3a (:)
    {0x00, 0x00, 0x24, 0x00, 0x00},
    // 0x3b (;)
    {0x00, 0x00, 0x54, 0x28, 0x00},
    // 0x3c (<)
    {0x08, 0x10, 0x20, 0x10, 0x08},
    // 0x3d (=)
    {0x24, 0x24, 0x24, 0x24, 0x24},
    // 0x3e (>)
    {0x00, 0x08, 0x10, 0x20, 0x00},
    // 0x3f (?)
    {0x20, 0x40, 0x40, 0x42, 0x3c},
    // 0x40 (@)
    {0x3e, 0x41, 0x5d, 0x55, 0x3a},
    // 0x41 (A)
    {0x7e, 0x11, 0x11, 0x11, 0x7e},
    // 0x42 (B)
    {0x7f, 0x49, 0x49, 0x49, 0x36},
    // 0x43 (C)
    {0x3e, 0x41, 0x41, 0x41, 0x22},
    // 0x44 (D)
    {0x7f, 0x41, 0x41, 0x41, 0x3e},
    // 0x45 (E)
    {0x7f, 0x49, 0x49, 0x49, 0x41},
    // 0x46 (F)
    {0x7f, 0x09, 0x09, 0x09, 0x01},
    // 0x47 (G)
    {0x3e, 0x41, 0x41, 0x49, 0x3a},
    // 0x48 (H)
    {0x7f, 0x08, 0x08, 0x08, 0x7f},
    // 0x49 (I)
    {0x00, 0x41, 0x7f, 0x41, 0x00},
    // 0x4A (J)
    {0x30, 0x40, 0x40, 0x40, 0x7f},
    // 0x4B (K)
    {0x7f, 0x08, 0x14, 0x22, 0x41},
    // 0x4C (L)
    {0x7f, 0x40, 0x40, 0x40, 0x40},
    // 0x4D (M)
    {0x7f, 0x02, 0x0c, 0x02, 0x7f},
    // 0x4E (N)
    {0x7f, 0x02, 0x04, 0x08, 0x7f},
    // 0x4F (O)
    {0x3e, 0x41, 0x41, 0x41, 0x3e},
    // 0x50 (P)
    {0x7f, 0x09, 0x09, 0x09, 0x06},
    // 0x51 (Q)
    {0x3e, 0x41, 0x51, 0x21, 0x7e},
    // 0x52 (R)
    {0x7f, 0x09, 0x09, 0x09, 0x76},
    // 0x53 (S)
    {0x46, 0x49, 0x49, 0x49, 0x31},
    // 0x54 (T)
    {0x01, 0x01, 0x7f, 0x01, 0x01},
    // 0x55 (U)
    {0x3f, 0x40, 0x40, 0x40, 0x3f},
    // 0x56 (V)
    {0x1f, 0x20, 0x40, 0x20, 0x1f},
    // 0x57 (W)
    {0x3f, 0x40, 0x38, 0x40, 0x3f},
    // 0x58 (X)
    {0x41, 0x22, 0x14, 0x22, 0x41},
    // 0x59 (Y)
    {0x07, 0x08, 0x70, 0x08, 0x07},
    // 0x5A (Z)
    {0x41, 0x46, 0x4c, 0x50, 0x61}
};

using namespace std;

// --- Constants and Global Settings ---
#define PI 3.14159265358979323846
const int WIN_W = 1200;
const int WIN_H = 800;
const int RESPONSE_DELAY_SEC = 3;

struct Color {
    float r, g, b;
};

// Global log storage for rendering
vector<string> systemLog;

// Helper functions
double random_range(double min, double max) {
    return min + (max - min) * ((double)rand() / RAND_MAX);
}

void addLog(const string& message) {
    time_t now = time(0);
    struct tm ltm_storage;

    // Using localtime_s for safer time stamping
    if (localtime_s(&ltm_storage, &now) == 0) {
        ostringstream ss;
        ss << "[" << put_time(&ltm_storage, "%H:%M:%S") << "] " << message;
        systemLog.push_back(ss.str());
    }
    else {
        systemLog.push_back("[--:--:--] ERROR: Time function failed. " + message);
    }

    if (systemLog.size() > 20) {
        systemLog.erase(systemLog.begin());
    }
}

// --- Danger Level Enumeration ---
enum DangerLevel { NONE = 0, LOW = 1, MEDIUM = 2, HIGH = 3 };

string levelToString(DangerLevel level) {
    switch (level) {
    case LOW: return "LOW";
    case MEDIUM: return "MEDIUM";
    case HIGH: return "HIGH";
    default: return "NONE";
    }
}

// --- User Data Class ---
class User {
public:
    string name = "N/A";
    string bloodGroup = "N/A";
    string allergies = "N/A";
    string customMessage = "No message set.";
    double latitude;
    double longitude;

    User() : latitude(0.0), longitude(0.0) {
        latitude = random_range(51.4, 51.6);
        longitude = random_range(0.0, 0.2);
    }

    void updateLocation() {
        latitude += random_range(-0.00005, 0.00005);
        longitude += random_range(-0.00005, -0.00005);
    }
};



void drawRectFilled(float x1, float y1, float x2, float y2, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void drawClearText(const string& text, float x, float y, float r, float g, float b, float scale = 0.005f) {
    glColor3f(r, g, b);


    const float pixel_w = scale * 0.4f;
    const float pixel_h = scale * 0.4f;

   
    const float char_spacing = pixel_w * 7.0f;
    const float char_h = pixel_h * 7.0f;

    float current_x = x;

   
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (char character : text) {
        int index = character - 0x20;
        if (index < 0 || index >= sizeof(font_data) / sizeof(font_data[0])) {
            index = 0;
        }

        const unsigned char* data = font_data[index];

        for (int col = 0; col < 5; ++col) {
            unsigned char column_bits = data[col];

            for (int row = 0; row < 7; ++row) {
                if (column_bits & (1 << row)) {
                    float px1 = current_x + col * pixel_w;
                    float py1 = y + char_h - (row + 1) * pixel_h;
                    float py2 = py1 + pixel_h;

                    glBegin(GL_QUADS);
                    glVertex2f(px1, py1);
                    glVertex2f(px1 + pixel_w, py1);
                    glVertex2f(px1 + pixel_w, py2);
                    glVertex2f(px1, py2);
                    glEnd();
                }
            }
        }

        current_x += char_spacing;
    }
    glDisable(GL_BLEND);
}


enum AppState { INPUT_SCREEN, DASHBOARD };
enum InputField { FIELD_NAME, FIELD_BLOOD, FIELD_ALLERGIES, FIELD_MESSAGE, FIELD_COUNT };

class EmergencySystem {
private:
    User user;
    DangerLevel level = NONE;
    int totalContacts = 5;
    int respondedCount = 0;
    int escalationCount = 0;
    int totalAlertsSent = 0;
    bool responseInitiated = false;
    double responseNextTickTime = 0.0;
    double lastTickTime = 0.0;
    int elapsedSeconds = 0;
    bool gpsError = false;

    vector<int> levelTimeline;
    vector<int> respondTimeline;

    int winW = WIN_W, winH = WIN_H;

    AppState currentState = INPUT_SCREEN;
    InputField currentInputField = FIELD_NAME;
    string currentInputBuffer;

public:
    EmergencySystem() {
        srand((unsigned)time(NULL));
        user.name = "JOHN DOE";
        user.bloodGroup = "A+";
        user.allergies = "NONE";
        user.customMessage = "NEED HELP FAST";
        currentInputBuffer = user.name;
    }

    void run() {
        if (!glfwInit()) { return; }
        // Removed glfwWindowHint(GLFW_SAMPLES, 4);
        GLFWwindow* window = glfwCreateWindow(winW, WIN_H, "Smart Emergency System Dashboard", NULL, NULL);
        if (!window) { glfwTerminate(); return; }
        glfwMakeContextCurrent(window);
        glfwSetWindowUserPointer(window, this);
        glfwSetKeyCallback(window, keyCallbackStatic);
        glfwSetCharCallback(window, charCallbackStatic);

        // Removed: glEnable(GL_MULTISAMPLE);
        // Removed: glEnable(GL_POINT_SMOOTH);
        // Removed: glEnable(GL_LINE_SMOOTH);

        addLog("SYSTEM START: Please enter user data in the window.");
        lastTickTime = glfwGetTime();

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            double now = glfwGetTime();

            if (currentState == DASHBOARD) {
                if (now - lastTickTime >= 1.0) {
                    lastTickTime = now;
                    elapsedSeconds++;
                    user.updateLocation();

                    if (random_range(1, 100) <= 2 && !gpsError) {
                        gpsError = true; addLog("🛑 GPS SIGNAL DEGRADED!");
                    }
                    else if (gpsError && random_range(1, 100) <= 5) {
                        gpsError = false; addLog("🟢 GPS Signal Recovered.");
                    }
                    if (level != NONE && (elapsedSeconds % 10) == 0 && respondedCount < totalContacts && level != HIGH) {
                        escalateIfNeeded();
                    }
                    levelTimeline.push_back((int)level);
                }
                if (responseInitiated && respondedCount < totalContacts && now >= responseNextTickTime) {
                    respondedCount++;
                    addLog("✅ Contact " + to_string(respondedCount) + " responded.");
                    if (respondedCount == totalContacts) {
                        addLog("✅ All contacts responded.");
                        responseInitiated = false;
                    }
                    else {
                        responseNextTickTime = now + random_range(1.0, RESPONSE_DELAY_SEC);
                    }
                }
            }

            int w, h; glfwGetFramebufferSize(window, &w, &h); winW = w; winH = h;
            if (currentState == INPUT_SCREEN) {
                renderInputScreen();
            }
            else {
                renderAllDashboard();
            }
            glfwSwapBuffers(window);
        }

        glfwDestroyWindow(window);
        glfwTerminate();
    }

private:
    void sendAlert() {
        totalAlertsSent++;
        ostringstream ss;
        ss << "🚨 ALERT Sent (" << totalAlertsSent << ") (Level: " << levelToString(level) << ")!";
        addLog(ss.str());
    }

    void escalateIfNeeded() {
        if (level == HIGH) return;

        if (level == LOW) level = MEDIUM;
        else if (level == MEDIUM) level = HIGH;

        escalationCount++;
        addLog("--- ⚠ Auto-escalation: New level = " + levelToString(level));
        sendAlert();
    }

    // --- Input Screen Helpers ---
    void commitCurrentBuffer() {
        string committed = currentInputBuffer;
        transform(committed.begin(), committed.end(), committed.begin(), ::toupper);

        switch (currentInputField) {
        case FIELD_NAME: user.name = committed.empty() ? "N/A" : committed; break;
        case FIELD_BLOOD: user.bloodGroup = committed.empty() ? "N/A" : committed; break;
        case FIELD_ALLERGIES: user.allergies = committed.empty() ? "N/A" : committed; break;
        case FIELD_MESSAGE: user.customMessage = committed.empty() ? "NO MESSAGE SET" : committed; break;
        default: break;
        }
    }

    void loadNextBuffer() {
        currentInputBuffer = "";
        switch (currentInputField) {
        case FIELD_NAME: currentInputBuffer = user.name; break;
        case FIELD_BLOOD: currentInputBuffer = user.bloodGroup; break;
        case FIELD_ALLERGIES: currentInputBuffer = user.allergies; break;
        case FIELD_MESSAGE: currentInputBuffer = user.customMessage; break;
        default: break;
        }
    }

    void renderInputScreen() {
        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        setOrthoForPanel(0, 0, winW, winH);

      
        drawClearText("EMERGENCY SYSTEM SETUP", -0.9f, 0.8f, 1.0f, 1.0f, 1.0f, 0.020f);
        drawClearText("PRESS ENTER TO MOVE FIELDS", -0.9f, 0.65f, 0.7f, 0.7f, 0.7f, 0.010f);
        drawClearText("PRESS SPACE TO START DASHBOARD", -0.9f, 0.55f, 0.7f, 0.7f, 0.7f, 0.010f);

        float y_start = 0.3f;
        float x_label = -0.9f;
        float x_input = -0.2f;
        float r_active = 1.0f, g_active = 1.0f, b_active = 0.5f;
        float r_inactive = 0.7f, g_inactive = 0.7f, b_inactive = 0.7f;
        const float scale_input = 0.02f;
        const float scale_label = 0.02f;

        InputField fields[] = { FIELD_NAME, FIELD_BLOOD, FIELD_ALLERGIES, FIELD_MESSAGE };
        string labels[] = { "NAME", "BLOOD", "ALLERGIES", "MESSAGE" };

        for (int i = 0; i < 4; ++i) {
            bool active = (currentInputField == fields[i]);
            float y_pos = y_start - i * 0.2f;

            Color color = active ? Color{ r_active, g_active, b_active } : Color{ r_inactive, g_inactive, b_inactive };
            string display_text;

            if (active) {
                string temp_buffer = currentInputBuffer;
                transform(temp_buffer.begin(), temp_buffer.end(), temp_buffer.begin(), ::toupper);
                display_text = temp_buffer + ((int)(glfwGetTime() * 4) % 2 ? "_" : " "); // Use underscore for cursor
            }
            else {
                switch (fields[i]) {
                case FIELD_NAME: display_text = user.name; break;
                case FIELD_BLOOD: display_text = user.bloodGroup; break;
                case FIELD_ALLERGIES: display_text = user.allergies; break;
                case FIELD_MESSAGE: display_text = user.customMessage; break;
                default: display_text = ""; break;
                }
            }

            drawClearText(labels[i], x_label, y_pos, color.r, color.g, color.b, scale_label);
            drawClearText(display_text, x_input, y_pos, color.r, color.g, color.b, scale_input);
        }
    }

    Color get_color(DangerLevel lvl, float r_on, float g_on, float b_on, float r_off, float g_off, float b_off) {
        if (lvl == level) { return { r_on, g_on, b_on }; }
        else { return { r_off, g_off, b_off }; }
    }

    void drawDangerBarPanel() {
        drawRectFilled(-1.0f, -1.0f, 1.0f, 1.0f, 0.12f, 0.12f, 0.18f);
        float pulse = (sinf(glfwGetTime() * 4.0f) + 1.0f) / 2.0f;
        const float scale_main = 0.02f;

        float r_low = 0.15f, g_low = 0.9f, b_low = 0.2f;
        float r_med = 1.0f, g_med = 0.8f, b_med = 0.0f;
        float r_high = 1.0f, g_high = 0.1f, b_high = 0.1f;
        float r_off = 0.3f, g_off = 0.3f, b_off = 0.4f;

        float barW = 0.2f, gap = 0.1f, barH = 1.4f;
        float center_x = -0.4f;
        float bottom = -0.7f;

      
        float left = center_x - barW - gap;
        Color colorL = get_color(LOW, r_low + pulse * 0.2, g_low + pulse * 0.1, b_low, r_off, g_off, b_off);
        drawRectFilled(left, bottom, left + barW, bottom + barH, colorL.r, colorL.g, colorL.b);
        drawClearText("LOW", left, bottom + barH + 0.1f, colorL.r, colorL.g, colorL.b, 0.03f);

        left = center_x;
        Color colorM = get_color(MEDIUM, r_med + pulse * 0.2, g_med + pulse * 0.1, b_med, r_off, g_off, b_off);
        drawRectFilled(left, bottom, left + barW, bottom + barH * 0.8f, colorM.r, colorM.g, colorM.b);
        drawClearText("MEDIUM", left, bottom + barH + 0.1f, colorM.r, colorM.g, colorM.b, 0.03f);

        left = center_x + barW + gap;
        Color colorH = get_color(HIGH, r_high + pulse * 0.2, g_high + pulse * 0.1, b_high, r_off, g_off, b_off);
        drawRectFilled(left, bottom, left + barW, bottom + barH * 0.6f, colorH.r, colorH.g, colorH.b);
        drawClearText("HIGH", left+0.25f, bottom + barH + 0.1f, colorH.r, colorH.g, colorH.b, 0.03f);

        if (level == NONE) {
            drawClearText("MODE: STANDBY", -0.9f, -0.9f, 0.5f, 0.5f, 0.8f, scale_main);
            drawClearText("PRESS 1, 2, 3", -0.9f, -0.7f, 0.5f, 0.5f, 0.8f, scale_main);
        }

      
        ostringstream loc_ss;
        loc_ss << fixed << setprecision(4) << user.latitude << "/" << user.longitude;

        drawClearText("EMERGENCY DATA", -0.9f, 0.9f, 1.0f, 1.0f, 1.0f, 0.03f);

        float data_r = 0.8f + pulse * 0.2f, data_g = 0.8f + pulse * 0.2f, data_b = 1.0f;
        drawClearText("NAME: " + user.name, -0.9f, 0.70f, data_r, data_g, data_b, scale_main);
        drawClearText("BLOOD: " + user.bloodGroup, -0.9f, 0.50f, data_r, data_g, data_b, scale_main);
        drawClearText("ALLERGIES: " + user.allergies, -0.9f, 0.30f, data_r, data_g, data_b, scale_main);

        float loc_r = gpsError ? 1.0f : 0.8f;
        float loc_g = gpsError ? 0.8f : 1.0f;
        float loc_b = gpsError ? 0.2f : 0.8f;
        drawClearText("LOC: " + loc_ss.str(), -0.9f, 0.10f, loc_r, loc_g, loc_b, scale_main);

      
        if (level == HIGH && ((int)(glfwGetTime() * 3) % 2) == 0) {
            drawClearText("!!! ALERT ALERT !!!", 0.1f, 0.65f, 1.0f, 0.1f, 0.1f, 0.02f);
        }
    }

    void drawTimelinePanel() {
        drawRectFilled(-1.0f, -1.0f, 1.0f, 1.0f, 0.15f, 0.15f, 0.22f);
        const float scale_small = 0.02f;

        glLineWidth(6.0f);
        float x_start = -0.9f, x_end = 0.9f;
        float y_low = -0.6f, y_medium = 0.0f, y_high = 0.6f;
        int max_points = 60;
        int start_index = max(0, (int)levelTimeline.size() - max_points);
        int total_points = levelTimeline.size() - start_index;

        glLineWidth(2.0f); glColor3f(0.3f, 0.3f, 0.35f);
        glBegin(GL_LINES);
        glVertex2f(x_start, y_low); glVertex2f(x_end, y_low);
        glVertex2f(x_start, y_medium); glVertex2f(x_end, y_medium);
        glVertex2f(x_start, y_high); glVertex2f(x_end, y_high);
        glEnd();

        glLineWidth(8.0f);
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i < total_points; ++i) {
            int index = start_index + i;
            float x = x_start + (x_end - x_start) * ((float)i / (total_points > 1 ? (total_points - 1) : 1.0f));
            float y = y_medium;

            if (levelTimeline[index] == LOW) { glColor3f(0.15f, 0.9f, 0.2f); y = y_low; }
            else if (levelTimeline[index] == MEDIUM) { glColor3f(1.0f, 0.8f, 0.0f); y = y_medium; }
            else if (levelTimeline[index] == HIGH) { glColor3f(1.0f, 0.1f, 0.1f); y = y_high; }
            glVertex2f(x, y);
        }
        glEnd();

        drawClearText("HIGH", 0.7f, y_high + 0.1f, 1.0f, 0.1f, 0.1f, scale_small);
        drawClearText("MEDIUM", 0.7f, y_medium + 0.1f, 1.0f, 0.8f, 0.0f, scale_small);
        drawClearText("LOW", 0.7f, y_low + 0.1f, 0.15f, 0.9f, 0.2f, scale_small);
    }

    void drawPiePanel() {
        drawRectFilled(-1.0f, -1.0f, 1.0f, 1.0f, 0.1f, 0.15f, 0.1f);
        float pulse = (sinf(glfwGetTime() * 2.0f) + 1.0f) / 2.0f;
        const float scale_main = 0.03f;

        int responded_count = respondedCount;
        float total = max(1.0f, (float)totalContacts);
        float responded_ratio = (float)responded_count / total;

        float cx = 0.0f, cy = 0.0f, R = 0.7f;
        float startAngle = PI / 2.0f;
        float respondedAngle = startAngle - 2.0f * PI * responded_ratio;

       
        glColor3f(0.3f, 0.3f, 0.4f);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
        for (int i = 0; i <= 60; i++) {
            float t = respondedAngle + (startAngle - respondedAngle) * (i / 60.0f);
            glVertex2f(cx + cosf(t) * R, cy + sinf(t) * R);
        } glEnd();

       
        float r_g = 0.2f + pulse * 0.3f;
        glColor3f(0.2f, 0.9f + r_g, 0.2f);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
        float endAngle = startAngle - 2.0f * PI;
        for (int i = 0; i <= 60; i++) {
            float t = endAngle + (respondedAngle - endAngle) * (i / 60.0f);
            glVertex2f(cx + cosf(t) * R, cy + sinf(t) * R);
        } glEnd();

        ostringstream ss;
        ss << "RESPONDED: " << responded_count << " / " << totalContacts;
        drawClearText("RESPONSE STATUS", -0.9f, 0.9f, 1.0f, 1.0f, 1.0f, scale_main);
        drawClearText(ss.str(), -0.9f, 0.7f, 0.8f, 1.0f, 0.8f, scale_main);

        ostringstream es_ss;
        es_ss << "ESCALATIONS: " << escalationCount;
        drawClearText(es_ss.str(), -0.9f, -0.8f, 1.0f, 0.7f, 0.7f, scale_main);
    }

    void drawLogPanel() {
        drawRectFilled(-1.0f, -1.0f, 1.0f, 1.0f, 0.15f, 0.1f, 0.15f);
        float pulse = (sinf(glfwGetTime() * 4.0f) + 1.0f) / 2.0f;
        const float scale_header = 0.03f;
        const float scale_log = 0.015f;

        drawClearText("SYSTEM LOG", -0.95f, 0.9f, 1.0f, 1.0f, 1.0f, scale_header);

        string displayMessage = user.customMessage.substr(0, 30);
        if (user.customMessage.length() > 30) displayMessage += "...";
        drawClearText("MSG: " + displayMessage, -0.95f, 0.75f, 0.9f, 0.9f, 0.5f + pulse * 0.2f, scale_log);

        Color gps_color;
        if (gpsError) {
            if (((int)(glfwGetTime() * 4) % 2) == 0) { gps_color = { 1.0f, 0.1f, 0.1f }; }
            else { gps_color = { 1.0f, 0.6f, 0.1f }; }
            drawClearText("GPS: DEGRADED", 0.3f, 0.9f, gps_color.r, gps_color.g, gps_color.b, scale_header);
        }
        else {
            gps_color = { 0.1f + pulse * 0.2f, 0.6f + pulse * 0.4f, 0.1f + pulse * 0.2f };
            drawClearText("GPS: HEALTHY", 0.3f, 0.9f, gps_color.r, gps_color.g, gps_color.b, scale_header);
        }

        
        float y_pos = 0.65f;

     
        const float char_height = scale_log * 7.0f * 0.4f;
        const float log_line_spacing = char_height * 1.5f;

        for (int i = systemLog.size() - 1; i >= 0; --i) {
            float r = 0.8f, g = 0.8f, b = 0.8f;
            if (systemLog[i].find("ALERT") != string::npos) { r = 1.0f; g = 0.5f; b = 0.5f; }
            else if (systemLog[i].find("Escalation") != string::npos) { r = 1.0f; g = 1.0f; b = 0.5f; }
            else if (systemLog[i].find("ERROR") != string::npos || systemLog[i].find("DEGRADED") != string::npos) { r = 1.0f; g = 0.2f; b = 0.2f; }
            else if (systemLog[i].find("Contact") != string::npos) { r = 0.5f; g = 1.0f, b = 0.5f; }

            float log_pulse = (sinf(glfwGetTime() * 8.0f + i * 0.5f) + 1.0f) / 4.0f;
            if (i == systemLog.size() - 1) { r += log_pulse; g += log_pulse; }

            drawClearText(systemLog[i], -0.95f, y_pos, r, g, b, scale_log);
            y_pos -= log_line_spacing; // Use dynamic spacing
            if (y_pos < -0.8f) break;
        }

        Color r_color;
        if (responseInitiated) {
            float r_pulse = 0.4f + pulse * 0.6f;
            r_color = { 0.1f, r_pulse, r_pulse };
        }
        else {
            r_color = { 0.7f, 0.7f, 1.0f };
        }

        drawClearText("1, 2, 3: SET LEVEL | E: ESCALATE", -0.9f, -0.7f, 0.7f, 1.0f, 0.7f, scale_log);
        drawClearText("R: START RESPONSE | Q/ESC: QUIT", -0.9f, -0.9f, r_color.r, r_color.g, r_color.b, scale_log);
    }

    void renderAllDashboard() {
        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        int panelW = winW / 2;
        int panelH = winH / 2;

        setOrthoForPanel(0, panelH, panelW, panelH); drawDangerBarPanel();
        setOrthoForPanel(panelW, panelH, panelW, panelH); drawTimelinePanel();
        setOrthoForPanel(0, 0, panelW, panelH); drawPiePanel();
        setOrthoForPanel(panelW, 0, panelW, panelH); drawLogPanel();

        // --- VISUAL WARNING SIGNAL: Flashing Red Border ---
        if (level == HIGH && ((int)(glfwGetTime() * 6) % 2) == 0) {
            glViewport(0, 0, winW, winH);
            glMatrixMode(GL_PROJECTION); glLoadIdentity();
            glOrtho(-1, 1, -1, 1, -1, 1);
            glMatrixMode(GL_MODELVIEW); glLoadIdentity();

            float pulse_r = (sinf(glfwGetTime() * 12.0f) + 1.0f) * 0.5f;
            glColor3f(1.0f, 0.1f + pulse_r * 0.2f, 0.1f + pulse_r * 0.2f);
            glLineWidth(15.0f);

            glBegin(GL_LINE_LOOP);
            glVertex2f(-0.99f, -0.99f);
            glVertex2f(0.99f, -0.99f);
            glVertex2f(0.99f, 0.99f);
            glVertex2f(-0.99f, 0.99f);
            glEnd();
        }
    }

    void setOrthoForPanel(int x, int y, int w, int h) {
        glViewport(x, y, w, h);
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(-1, 1, -1, 1, -1, 1);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    }

   
    void keyCallback(int key, int scancode, int action, int mods) {
        if (action != GLFW_PRESS && action != GLFW_REPEAT) return;

        if (currentState == INPUT_SCREEN) {
            if (key == GLFW_KEY_ENTER) {
                commitCurrentBuffer();
                currentInputField = (InputField)((currentInputField + 1) % FIELD_COUNT);
                loadNextBuffer();
            }
            else if (key == GLFW_KEY_BACKSPACE) {
                if (!currentInputBuffer.empty()) {
                    currentInputBuffer.pop_back();
                }
            }
            else if (key == GLFW_KEY_SPACE) {
                commitCurrentBuffer();
                currentState = DASHBOARD;
                addLog("SETUP COMPLETE. Entering Dashboard Mode.");
            }
            else if (key == GLFW_KEY_ESCAPE) {
                glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);
            }

        }
        else if (currentState == DASHBOARD) {
            if (key == GLFW_KEY_1) { level = LOW; if (level == NONE) sendAlert(); addLog("LEVEL SET/CHANGED: LOW (1)"); }
            else if (key == GLFW_KEY_2) { level = MEDIUM; if (level == NONE) sendAlert(); addLog("LEVEL SET/CHANGED: MEDIUM (2)"); }
            else if (key == GLFW_KEY_3) { level = HIGH; if (level == NONE) sendAlert(); addLog("LEVEL SET/CHANGED: HIGH (3)"); }
            else if (key == GLFW_KEY_R) {
                if (level == NONE) { addLog("ERROR: Set danger level first (1, 2, or 3)."); }
                else if (!responseInitiated) {
                    responseInitiated = true; respondedCount = 0;
                    responseNextTickTime = glfwGetTime() + random_range(1.0, RESPONSE_DELAY_SEC);
                    addLog("Key R Pressed: Response initiated. Waiting for contacts...");
                }
                else { addLog("Response already in progress."); }
            }
            else if (key == GLFW_KEY_E) {
                if (level == NONE) { addLog("ERROR: Set danger level first (1, 2, or 3)."); }
                else if (level != HIGH) {
                    level = (level == LOW ? MEDIUM : HIGH);
                    escalationCount++;
                    addLog("Key E Pressed: Manual Escalation.");
                    sendAlert();
                }
                else { addLog("Cannot escalate further (already HIGH)."); }
            }
            else if (key == GLFW_KEY_Q || key == GLFW_KEY_ESCAPE) {
                glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);
            }
        }
    }

    // Character callback for typing actual text (only used in INPUT_SCREEN)
    void charCallback(unsigned int codepoint) {
        if (currentState == INPUT_SCREEN) {
            // Check for valid printable characters and length limit
            if (codepoint >= 32 && codepoint <= 126 && currentInputBuffer.length() < 50) {
                currentInputBuffer += static_cast<char>(codepoint);
            }
        }
    }

    static void keyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods) {
        EmergencySystem* sys = (EmergencySystem*)glfwGetWindowUserPointer(window);
        if (sys) sys->keyCallback(key, scancode, action, mods);
    }

    static void charCallbackStatic(GLFWwindow* window, unsigned int codepoint) {
        EmergencySystem* sys = (EmergencySystem*)glfwGetWindowUserPointer(window);
        if (sys) sys->charCallback(codepoint);
    }
};


int main() {
    EmergencySystem system;
    system.run();
    return 0;
}