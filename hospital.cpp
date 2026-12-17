#include <iostream>
#include <string>
using namespace std;

const int CAPACITY = 5;

struct Patient {
    int id;
    string name;
    int age;
};

void printPatient(const Patient& p) {
    cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age << endl;
}

class PatientQueue {
private:
    Patient* data;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    PatientQueue(int cap) {
        capacity = cap;
        data = new Patient[capacity];
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    ~PatientQueue() {
        delete[] data;
    }

    PatientQueue(const PatientQueue&) = delete;
    PatientQueue& operator=(const PatientQueue&) = delete;

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    int size() const { return count; }

    bool enqueue(const Patient& p) {
        if (isFull()) return false;
        rearIndex = (rearIndex + 1) % capacity;
        data[rearIndex] = p;
        count++;
        return true;
    }

    bool dequeue(Patient& out) {
        if (isEmpty()) return false;
        out = data[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return true;
    }

    bool front(Patient& out) const {
        if (isEmpty()) return false;
        out = data[frontIndex];
        return true;
    }

    bool contains(int id) const {
        for (int i = 0; i < count; i++) {
            if (data[(frontIndex + i) % capacity].id == id) return true;
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Waiting queue is empty." << endl;
            return;
        }
        cout << "Waiting queue (front -> rear), " << count << "/" << capacity << ":" << endl;
        for (int i = 0; i < count; i++) {
            cout << "  " << i + 1 << ". ";
            printPatient(data[(frontIndex + i) % capacity]);
        }
    }
};

class PatientStack {
private:
    Patient* data;
    int capacity;
    int topIndex;

public:
    PatientStack(int cap) {
        capacity = cap;
        data = new Patient[capacity];
        topIndex = -1;
    }

    ~PatientStack() {
        delete[] data;
    }

    PatientStack(const PatientStack&) = delete;
    PatientStack& operator=(const PatientStack&) = delete;

    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == capacity - 1; }
    int size() const { return topIndex + 1; }

    bool push(const Patient& p) {
        if (isFull()) return false;
        topIndex++;
        data[topIndex] = p;
        return true;
    }

    bool pop(Patient& out) {
        if (isEmpty()) return false;
        out = data[topIndex];
        topIndex--;
        return true;
    }

    bool peek(Patient& out) const {
        if (isEmpty()) return false;
        out = data[topIndex];
        return true;
    }

    bool contains(int id) const {
        for (int i = 0; i <= topIndex; i++) {
            if (data[i].id == id) return true;
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Completed stack is empty." << endl;
            return;
        }
        cout << "Completed consultations (top -> bottom), " << size() << "/" << capacity << ":" << endl;
        for (int i = topIndex; i >= 0; i--) {
            cout << "  " << topIndex - i + 1 << ". ";
            printPatient(data[i]);
        }
    }
};

bool readInt(int& value) {
    string line;
    if (!getline(cin, line)) return false;

    int start = 0, end = (int)line.length() - 1;
    while (start <= end && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r')) start++;
    while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\r')) end--;
    if (start > end) return false;

    bool negative = false;
    if (line[start] == '-' || line[start] == '+') {
        negative = (line[start] == '-');
        start++;
        if (start > end) return false;
    }

    long long result = 0;
    for (int i = start; i <= end; i++) {
        if (line[i] < '0' || line[i] > '9') return false;
        result = result * 10 + (line[i] - '0');
        if (result > 2147483647LL) return false;
    }
    value = negative ? (int)(-result) : (int)result;
    return true;
}

bool readName(string& name) {
    string line;
    if (!getline(cin, line)) return false;

    int start = 0, end = (int)line.length() - 1;
    while (start <= end && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r')) start++;
    while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\r')) end--;
    if (start > end) return false;

    name = line.substr(start, end - start + 1);
    for (int i = 0; i < (int)name.length(); i++) {
        unsigned char c = name[i];
        // Bytes from 128 up belong to letters like ş and ğ.
        bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c >= 128;
        if (!letter) return false;
    }
    return true;
}

class HospitalSystem {
private:
    PatientQueue waiting;
    PatientStack completed;
    Patient active;
    bool hasActive;

    bool idExists(int id) const {
        if (hasActive && active.id == id) return true;
        return waiting.contains(id) || completed.contains(id);
    }

public:
    HospitalSystem(int cap) : waiting(cap), completed(cap) {
        hasActive = false;
        active.id = 0;
        active.age = 0;
    }

    void registerPatient() {
        if (waiting.isFull()) {
            cout << "Error: Waiting queue is full. Registration rejected." << endl;
            return;
        }

        Patient p;
        cout << "Enter patient ID (positive integer): ";
        if (!readInt(p.id) || p.id <= 0) {
            cout << "Error: Invalid ID. It must be a positive integer." << endl;
            return;
        }
        if (idExists(p.id)) {
            cout << "Error: A patient with ID " << p.id << " already exists." << endl;
            return;
        }

        cout << "Enter patient name (one word): ";
        if (!readName(p.name)) {
            cout << "Error: Invalid name. Use one word with letters only." << endl;
            return;
        }

        cout << "Enter patient age (0-150): ";
        if (!readInt(p.age) || p.age < 0 || p.age > 150) {
            cout << "Error: Invalid age. It must be an integer between 0 and 150." << endl;
            return;
        }

        waiting.enqueue(p);
        cout << "Patient registered: ";
        printPatient(p);
    }

    void callNext() {
        if (hasActive) {
            cout << "Error: A consultation is already active (ID " << active.id
                 << "). Complete it first." << endl;
            return;
        }
        Patient p;
        if (!waiting.dequeue(p)) {
            cout << "Error: No patients waiting." << endl;
            return;
        }
        active = p;
        hasActive = true;
        cout << "Now in consultation: ";
        printPatient(active);
    }

    void completeConsultation() {
        if (!hasActive) {
            cout << "Error: There is no active consultation." << endl;
            return;
        }
        if (!completed.push(active)) {
            cout << "Error: Completed stack is full. Active patient is kept." << endl;
            return;
        }
        cout << "Consultation completed: ";
        printPatient(active);
        hasActive = false;
    }

    void undoLast() {
        if (completed.isEmpty()) {
            cout << "Error: No completed consultation to undo." << endl;
            return;
        }
        if (waiting.isFull()) {
            cout << "Error: Waiting queue is full. Undo rejected." << endl;
            return;
        }
        Patient p;
        completed.pop(p);
        waiting.enqueue(p);
        cout << "Undo done. Patient moved back to the rear of the queue: ";
        printPatient(p);
    }

    void displayWaiting() const {
        waiting.display();
    }

    void displayCompleted() const {
        completed.display();
    }

    void displayActive() const {
        if (!hasActive) {
            cout << "No consultation is active." << endl;
            return;
        }
        cout << "Active patient: ";
        printPatient(active);
    }
};

void printMenu() {
    cout << "\n===== Hospital Patient Management =====" << endl;
    cout << "1. Register Patient" << endl;
    cout << "2. Call Next Patient" << endl;
    cout << "3. Complete Consultation" << endl;
    cout << "4. Undo Last Consultation" << endl;
    cout << "5. Display Waiting Patients" << endl;
    cout << "6. Display Completed Consultations" << endl;
    cout << "7. Display Active Patient" << endl;
    cout << "0. Exit" << endl;
    cout << "Choice: ";
}

int main() {
    HospitalSystem hospital(CAPACITY);
    int choice;

    while (true) {
        printMenu();
        if (!readInt(choice)) {
            if (cin.eof()) {
                cout << "\nInput ended. Exiting." << endl;
                break;
            }
            cout << "Error: Invalid choice. Enter a number between 0 and 7." << endl;
            continue;
        }

        switch (choice) {
            case 1: hospital.registerPatient(); break;
            case 2: hospital.callNext(); break;
            case 3: hospital.completeConsultation(); break;
            case 4: hospital.undoLast(); break;
            case 5: hospital.displayWaiting(); break;
            case 6: hospital.displayCompleted(); break;
            case 7: hospital.displayActive(); break;
            case 0:
                cout << "Exiting program. Goodbye." << endl;
                return 0;
            default:
                cout << "Error: Invalid choice. Enter a number between 0 and 7." << endl;
        }
    }
    return 0;
}
