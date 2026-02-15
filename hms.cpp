#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Node structure for the linked list
struct Patient {
    string name;       // Patient's name
    int age;           // Patient's age
    int priority;      // Priority: 1 = High, 2 = Medium, 3 = Low
    Patient* next;     // Pointer to the next node (linked list)
};

class HospitalManagement {
private:
    Patient* head;

    // Function to create a new patient node
    Patient* createPatient(string name, int age, int priority) {
        Patient* newPatient = new Patient;
        newPatient->name = name;
        newPatient->age = age;
        newPatient->priority = priority;
        newPatient->next = nullptr;
        return newPatient;
    }

public:
    // Constructor
    HospitalManagement() : head(nullptr) {}

    // Add a patient to the priority queue
    void addPatient(string name, int age, int priority) {
        Patient* newPatient = createPatient(name, age, priority);

        // Insert at the beginning if the queue is empty or if the priority is highest
        if (!head || priority < head->priority) {
            newPatient->next = head;
            head = newPatient;
        } else {
            // Traverse the queue to find the correct position based on priority
            Patient* temp = head;
            while (temp->next && temp->next->priority <= priority) {
                temp = temp->next;
            }
            newPatient->next = temp->next;
            temp->next = newPatient;
        }

        cout << "Patient added successfully.\n";
    }

    // Serve the highest-priority patient
    void servePatient() {
        if (!head) {
            cout << "No patients in the queue.\n";
            return;
        }

        // Remove the head node
        Patient* temp = head;
        head = head->next;

        // Display the details of the served patient
        cout << "\n--- Serving Patient ---\n";
        cout << "Name: " << temp->name << "\nAge: " << temp->age << "\nPriority: ";
        if (temp->priority == 1) cout << "High\n";
        else if (temp->priority == 2) cout << "Medium\n";
        else cout << "Low\n";

        delete temp;
    }

    // Display all patients
    void displayPatients() {
        if (!head) {
            cout << "\nNo patients in the queue.\n";
            return;
        }

        cout << "\n--- Patient Queue (Grouped by Priority) ---\n";
        cout << left << setw(10) << "Priority" << setw(20) << "Name" << "Age\n";
        cout << string(40, '-') << "\n";

        // Display patients with High priority
        cout << "\nHigh Priority (1):\n";
        Patient* temp = head;
        while (temp) {
            if (temp->priority == 1) {
                cout << left << setw(10) << temp->priority << setw(20) << temp->name << temp->age << "\n";
            }
            temp = temp->next;
        }

        // Display patients with Medium priority
        cout << "\nMedium Priority (2):\n";
        temp = head; // Reset temp to head
        while (temp) {
            if (temp->priority == 2) {
                cout << left << setw(10) << temp->priority << setw(20) << temp->name << temp->age << "\n";
            }
            temp = temp->next;
        }

        // Display patients with Low priority
        cout << "\nLow Priority (3):\n";
        temp = head; // Reset temp to head
        while (temp) {
            if (temp->priority == 3) {
                cout << left << setw(10) << temp->priority << setw(20) << temp->name << temp->age << "\n";
            }
            temp = temp->next;
        }
    }

    // Destructor
    ~HospitalManagement() {
        while (head) {
            Patient* temp = head;
            head = head->next;
            delete temp;
        }
        cout << "All patient records have been cleared.\n";
    }
};

// Main function
int main() {
    HospitalManagement hm;

    int choice;
    do {
        cout << "\n=== Hospital Management System ===\n";
        cout << "1. Add Patient\n";
        cout << "2. Serve Patient\n";
        cout << "3. Display Patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string name;
            int age, priority;

            cout << "Enter name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
            getline(cin, name);

            cout << "Enter age: ";
            cin >> age;

            do {
                cout << "Enter priority (1-High, 2-Medium, 3-Low): ";
                cin >> priority;
                if (priority < 1 || priority > 3) {
                    cout << "Invalid priority! Please enter a value between 1 and 3.\n";
                }
            } while (priority < 1 || priority > 3);

            hm.addPatient(name, age, priority);
            break;
        }
        case 2:
            hm.servePatient();
            break;
        case 3:
            hm.displayPatients();
            break;
        case 4:
            cout << "Exiting the system.\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}