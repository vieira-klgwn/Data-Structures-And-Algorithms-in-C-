#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int patient_id;
    string name;
    string dob;
    string gender;
    Patient* next;
};

struct Doctor {
    int doctor_id;
    string name;
    string specialization;
    Doctor* next;
};

struct Appointment {
    int appointment_id;
    int patient_id;
    int doctor_id;
    string appointment_date;
    Appointment* next;
};

Patient* patientsHead = nullptr;
Doctor* doctorsHead = nullptr;
Appointment* appointmentsHead = nullptr;

bool patientExists(int patient_id) {
    Patient* current = patientsHead;
    while (current) {
        if (current->patient_id == patient_id)
            return true;
        current = current->next;
    }
    return false;
}

bool doctorExists(int doctor_id) {
    Doctor* current = doctorsHead;
    while (current) {
        if (current->doctor_id == doctor_id)
            return true;
        current = current->next;
    }
    return false;
}

bool appointmentExists(int appointment_id) {
    Appointment* current = appointmentsHead;
    while (current) {
        if (current->appointment_id == appointment_id)
            return true;
        current = current->next;
    }
    return false;
}

void registerPatient() {
    Patient* newPatient = new Patient;
    cout << "P_ID: ";
    cin >> newPatient->patient_id;
    if (patientExists(newPatient->patient_id)) {
        cout << "Patient ID already exists.\n";
        delete newPatient;
        return;
    }
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, newPatient->name);
    cout << "Enter DOB: ";
    getline(cin, newPatient->dob);
    cout << "Enter Gender: ";
    getline(cin, newPatient->gender);
    newPatient->next = patientsHead;
    patientsHead = newPatient;
    cout << "Patient registered successfully!\n";
}

void registerDoctor() {
    Doctor* newDoctor = new Doctor;
    cout << "Enter Doctor ID: ";
    cin >> newDoctor->doctor_id;
    if (doctorExists(newDoctor->doctor_id)) {
        cout << "Doctor ID already exists.\n";
        delete newDoctor;
        return;
    }
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, newDoctor->name);
    cout << "Enter Specialization: ";
    getline(cin, newDoctor->specialization);
    newDoctor->next = doctorsHead;
    doctorsHead = newDoctor;
    cout << "Doctor registered successfully!\n";
}

void registerAppointment() {
    Appointment* newAppointment = new Appointment;
    cout << "Enter Appointment ID: ";
    cin >> newAppointment->appointment_id;
    if (appointmentExists(newAppointment->appointment_id)) {
        cout << "Appointment ID already exists.\n";
        delete newAppointment;
        return;
    }
    cout << "Enter Patient ID: ";
    cin >> newAppointment->patient_id;
    if (!patientExists(newAppointment->patient_id)) {
        cout << "Patient ID does not exist.\n";
        delete newAppointment;
        return;
    }
    cout << "Enter Doctor ID: ";
    cin >> newAppointment->doctor_id;
    if (!doctorExists(newAppointment->doctor_id)) {
        cout << "Doctor ID does not exist.\n";
        delete newAppointment;
        return;
    }
    cin.ignore();
    cout << "Enter Appointment Date: ";
    getline(cin, newAppointment->appointment_date);
    newAppointment->next = appointmentsHead;
    appointmentsHead = newAppointment;
    cout << "Appointment registered successfully!\n";
}

void displayPatients() {
    if (!patientsHead) {
        cout << "No patients registered.\n";
        return;
    }
    Patient* current = patientsHead;
    while (current) {
        cout << "ID: " << current->patient_id << ", Name: " << current->name
             << ", DOB: " << current->dob << ", Gender: " << current->gender << "\n";
        current = current->next;
    }
}

void displayDoctors() {
    if (!doctorsHead) {
        cout << "No doctors registered.\n";
        return;
    }
    Doctor* current = doctorsHead;
    while (current) {
        cout << "ID: " << current->doctor_id << ", Name: " << current->name
             << ", Specialization: " << current->specialization << "\n";
        current = current->next;
    }
}

void displayAppointments() {
    if (!appointmentsHead) {
        cout << "No appointments registered.\n";
        return;
    }
    Appointment* current = appointmentsHead;
    while (current) {
        cout << "ID: " << current->appointment_id << ", Patient ID: " << current->patient_id
             << ", Doctor ID: " << current->doctor_id << ", Date: " << current->appointment_date << "\n";
        current = current->next;
    }
}

int main() {
    int choice;
    do {
        cout << "\nMenu:\n";
        cout << "1: Register Patient\n";
        cout << "2: Register Doctor\n";
        cout << "3: Register Appointment\n";
        cout << "4: Display Patients\n";
        cout << "5: Display Doctors\n";
        cout << "6: Display Appointments\n";
        cout << "7: Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerPatient();
                break;
            case 2:
                registerDoctor();
                break;
            case 3:
                registerAppointment();
                break;
            case 4:
                displayPatients();
                break;
            case 5:
                displayDoctors();
                break;
            case 6:
                displayAppointments();
                break;
            case 7:
                cout << "Exiting the program...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 7);

    return 0;
}
