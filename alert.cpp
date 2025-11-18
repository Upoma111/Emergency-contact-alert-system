#include <iostream>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

enum DangerLevel { NONE = 0, LOW, MEDIUM, HIGH };

struct User {
    string name;
    string bloodGroup;
    string allergies;
    string customMessage;
};

struct Contact {
    string name;
    string phone;
};

// Simulated alert function
void sendAlert(const User& user, DangerLevel level) {
    cout << "\n🚨 ALERT SENT TO TRUSTED CONTACTS 🚨\n";
    cout << "Name: " << user.name << "\n";
    cout << "Blood Group: " << user.bloodGroup << "\n";
    cout << "Allergies: " << user.allergies << "\n";
    cout << "Message: " << user.customMessage << "\n";
    cout << "Danger Level: ";
    if (level == LOW) cout << "LOW\n";
    else if (level == MEDIUM) cout << "MEDIUM\n";
    else if (level == HIGH) cout << "HIGH (Silent Mode Activated)\n";

    cout << "📍 Location: Simulated coordinates sent\n";
    cout << "📞 Contact Action Panel Available\n";
}

// Escalate danger level
DangerLevel escalate(DangerLevel level) {
    if (level == LOW) return MEDIUM;
    if (level == MEDIUM) return HIGH;
    return HIGH;
}

void waitForResponseAndEscalate(DangerLevel& level, const User& user) {
    cout << "\n⏳ Waiting for response (10 seconds)...\n";
    this_thread::sleep_for(chrono::seconds(10));

    char responded;
    cout << "Did the contact respond? (y/n): ";
    cin >> responded;

    if (responded == 'n' || responded == 'N') {
        cout << "\n⚠️ No response received. Danger level will be escalated.\n";
        level = escalate(level);
        sendAlert(user, level);
    }
    else {
        cout << "\n✅ Response received. Assistance on the way.\n";
    }
}

int main() {
    User user;
    DangerLevel level = NONE;

    cout << "📲 Smart Emergency Contact & Assistance System\n\n";

    // Step 1: Input user info
    cout << "Enter your name: ";
    getline(cin, user.name);
    cout << "Enter blood group: ";
    getline(cin, user.bloodGroup);
    cout << "Enter allergies (or type 'None'): ";
    getline(cin, user.allergies);
    cout << "Enter your emergency message: ";
    getline(cin, user.customMessage);

    // Step 2: Select danger level
    int input;
    cout << "\nSelect Danger Level:\n";
    cout << "1. LOW\n2. MEDIUM\n3. HIGH\nChoice: ";
    cin >> input;

    if (input == 1) level = LOW;
    else if (input == 2) level = MEDIUM;
    else if (input == 3) level = HIGH;
    else {
        cout << "Invalid input. Exiting...\n";
        return 0;
    }

    // Step 3: Send alert
    sendAlert(user, level);

    // Step 4: Wait for contact response and escalate if needed
    waitForResponseAndEscalate(level, user);

    // Step 5: Show options
    cout << "\n📬 Receiver Action Panel (Simulation):\n";
    cout << "1. Call Police\n2. Navigate to Location\n3. Mark as Helped\n";
    cout << "Choose an action (1-3): ";
    int action;
    cin >> action;

    switch (action) {
    case 1:
        cout << "📞 Calling police...\n";
        break;
    case 2:
        cout << "🗺️ Navigating to user's location...\n";
        break;
    case 3:
        cout << "✅ Marked as Helped.\n";
        break;
    default:
        cout << "Invalid choice.\n";
    }

    cout << "\n🏁 System process finished. Stay safe!\n";
    return 0;
}
