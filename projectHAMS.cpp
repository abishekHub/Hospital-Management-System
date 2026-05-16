#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

#define ADMIN_ID "admin"
#define ADMIN_PASS "password"

// === CLASSES ===
class Patient {
public:
    int id;
    string name;
    int age;
    string disease;
    vector<string> history;
    string username;
    string password;
};

class Doctor {
public:
    int id;
    string name;
    string specialization;
    string arrival_time;
    string username;
    string password;
};

class Appointment {
public:
    int id;
    int patient_id;
    int doctor_id;
    string date;
};

// === GLOBAL VECTORS ===
vector<Patient> patients;
vector<Doctor> doctors;
vector<Appointment> appointments;

// === FILE IO FUNCTIONS ===
void save_patient_to_file(const Patient &p) {
    ofstream out("patients.txt", ios::app);
    out << p.username << " " << p.password << " " << p.id << " " << p.name << " " << p.age << "\n";
    out.close();
}

void save_all_patients_to_file() {
    ofstream out("patients.txt");
    for (const auto &p : patients) {
        out << p.username << " " << p.password << " " << p.id << " " << p.name << " " << p.age << "\n";
    }
    out.close();
}

void load_patients_from_file() {
    patients.clear();
    ifstream in("patients.txt");
    string username, password, name;
    int id, age;
    while (in >> username >> password >> id >> name >> age) {
        Patient p;
        p.username = username;
        p.password = password;
        p.id = id;
        p.name = name;
        p.age = age;
        p.disease = "";
        patients.push_back(p);
    }
    in.close();

    bool found = false;
    for (auto &p : patients) {
        if (p.username == "patient" && p.password == "password") {
            found = true;
            break;
        }
    }
    if (!found) {
        Patient def;
        def.username = "patient";
        def.password = "password";
        def.id = 999;
        def.name = "TestPatient";
        def.age = 30;
        def.disease = "None";
        def.history.push_back("Initial check-up: Healthy.");
        patients.push_back(def);
        save_patient_to_file(def);
    }
}

void save_doctor_to_file(const Doctor &d) {
    ofstream out("doctors.txt", ios::app);
    out << d.username << " " << d.password << " " << d.id << " " << d.name << " " << d.specialization << " " << d.arrival_time << "\n";
    out.close();
}

void save_all_doctors_to_file() {
    ofstream out("doctors.txt");
    for (const auto &d : doctors) {
        out << d.username << " " << d.password << " " << d.id << " " << d.name << " " << d.specialization << " " << d.arrival_time << "\n";
    }
    out.close();
}

void load_doctors_from_file() {
    doctors.clear();
    ifstream in("doctors.txt");
    string username, password, name, specialization, arrival_time;
    int id;
    while (in >> username >> password >> id >> name >> specialization >> arrival_time) {
        Doctor d;
        d.username = username;
        d.password = password;
        d.id = id;
        d.name = name;
        d.specialization = specialization;
        d.arrival_time = arrival_time;
        doctors.push_back(d);
    }
    in.close();

    bool found = false;
    for (auto &d : doctors) {
        if (d.username == "doctor" && d.password == "password") {
            found = true;
            break;
        }
    }
    if (!found) {
        Doctor def;
        def.username = "doctor";
        def.password = "password";
        def.id = 100;
        def.name = "TestDoctor";
        def.specialization = "General";
        def.arrival_time = "09:00";
        doctors.push_back(def);
        save_doctor_to_file(def);
    }
}

void save_appointment_to_file(const Appointment &a) {
    ofstream out("appointments.txt", ios::app);
    out << a.id << " " << a.patient_id << " " << a.doctor_id << " " << a.date << "\n";
    out.close();
}

void load_appointments_from_file() {
    appointments.clear();
    ifstream in("appointments.txt");
    int id, pid, did;
    string date;
    while (in >> id >> pid >> did >> date) {
        appointments.push_back({id, pid, did, date});
    }
    in.close();
}

void save_all_appointments_to_file() {
    ofstream out("appointments.txt");
    for (const auto& a : appointments) {
        out << a.id << " " << a.patient_id << " " << a.doctor_id << " " << a.date << "\n";
    }
    out.close();
}

bool admin_login() {
    string id, pass;
    cout << "Enter Admin ID: ";
    cin >> id;
    cout << "Enter Password: ";
    cin >> pass;
    return (id == ADMIN_ID && pass == ADMIN_PASS);
}

bool patient_login(Patient &loggedInPatient) {
    string uname, pass;
    cout << "Enter Username: ";
    cin >> uname;
    cout << "Enter Password: ";
    cin >> pass;
    for (auto &p : patients) {
        if (p.username == uname && p.password == pass) {
            loggedInPatient = p;
            return true;
        }
    }
    return false;
}

bool doctor_login(Doctor &loggedInDoctor) {
    string uname, pass;
    cout << "Enter Doctor Username: ";
    cin >> uname;
    cout << "Enter Doctor Password: ";
    cin >> pass;
    for (auto &d : doctors) {
        if (d.username == uname && d.password == pass) {
            loggedInDoctor = d;
            return true;
        }
    }
    return false;
}

int find_doctor_index_by_username(const string &uname) {
    for (size_t i = 0; i < doctors.size(); ++i) {
        if (doctors[i].username == uname) return (int)i;
    }
    return -1;
}

int find_patient_index_by_id(int pid) {
    for (size_t i = 0; i < patients.size(); ++i) {
        if (patients[i].id == pid) return (int)i;
    }
    return -1;
}

// === ADMIN FUNCTIONS ===
void add_patient() {
    Patient p;
    cout << "Enter username: ";
    cin >> p.username;
    p.password = "default";
    cout << "Enter patient ID: ";
    cin >> p.id;
    for (const auto& patient : patients) {
        if (patient.id == p.id || patient.username == p.username) {
            cout << "Patient ID or Username already exists!" << endl;
            return;
        }
    }
    cout << "Enter patient name: ";
    cin >> p.name;
    cout << "Enter patient age: ";
    cin >> p.age;
    cout << "Enter disease: ";
    cin >> p.disease;
    p.history.push_back("Initial diagnosis: " + p.disease);
    patients.push_back(p);
    save_patient_to_file(p);
    cout << "Patient added and registered successfully!" << endl;
}

void delete_patient() {
    int patient_id;
    cout << "Enter Patient ID to remove: ";
    cin >> patient_id;
    for (auto it = patients.begin(); it != patients.end(); ++it) {
        if (it->id == patient_id) {
            patients.erase(it);
            save_all_patients_to_file();
            cout << "Patient removed successfully!" << endl;
            return;
        }
    }
    cout << "Patient ID not found!" << endl;
}

void add_doctor() {
    Doctor d;
    //cout << "Enter doctor username: ";
    //cin >> d.username;
    //d.password = "password";
    cout << "Enter doctor ID: ";
    cin >> d.id;
    for (const auto& doctor : doctors) {
        if (doctor.username == d.username || doctor.id == d.id) {
            cout << "Doctor username or ID already exists!" << endl;
            return;
        }
    }
    cout << "Enter doctor name: ";
    cin >> d.name;
    cout << "Enter specialization: ";
    cin.ignore();             
    getline(cin, d.specialization);
    cout << "Enter arrival time: ";
    getline(cin, d.arrival_time);
    doctors.push_back(d);
    save_doctor_to_file(d);
    cout << "Doctor added successfully!" << endl;
}

void add_patient_history() {
    int patient_id;
    cout << "Enter patient ID: ";
    cin >> patient_id;
    for (auto& patient : patients) {
        if (patient.id == patient_id) {
            string entry;
            cout << "Enter history entry: ";
            cin.ignore();
            getline(cin, entry);
            patient.history.push_back(entry);
            save_all_patients_to_file();
            cout << "Patient history updated successfully!" << endl;
            return;
        }
    }
    cout << "Invalid Patient ID!" << endl;
}

void view_patient_history() {
    int patient_id;
    cout << "Enter patient ID: ";
    cin >> patient_id;
    for (const auto& patient : patients) {
        if (patient.id == patient_id) {
            cout << "Patient History for " << patient.name << ":\n";
            for (const string &entry : patient.history) {
                cout << "- " << entry << endl;
            }
            return;
        }
    }
    cout << "Invalid Patient ID!" << endl;
}

void show_available_doctors() {
    cout << "\nAvailable Doctors:\n";
    for (const auto& d : doctors) {
        cout << "ID: " << d.id << ", Name: " << d.name << ", Specialization: " << d.specialization << ", Arrival: " << d.arrival_time << endl;
    }
}

void show_appointments() {
    cout << "\nAll Appointments:\n";
    for (const auto& a : appointments) {
        cout << "Appointment ID: " << a.id << ", Patient ID: " << a.patient_id << ", Doctor ID: " << a.doctor_id << ", Date: " << a.date << endl;
    }
}

// === DOCTOR MENU ===
void doctor_menu(Doctor &d) {
    int choice;
    while (true) {
        cout << "\nWelcome Dr. " << d.name << "!\n";
        cout << "1. View My Appointments\n";
        cout << "2. Update My Arrival Time\n";
        cout << "3. View Patient History\n";
        cout << "4. Add Treatment/Diagnosis Notes\n";
        cout << "5. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "Your appointments:\n";
                bool found = false;
                for (const auto& a : appointments) {
                    if (a.doctor_id == d.id) {
                        cout << "Appointment ID: " << a.id << ", Patient ID: " << a.patient_id << ", Date: " << a.date << endl;
                        found = true;
                    }
                }
                if (!found) cout << "No appointments found.\n";
                break;
            }
            case 2: {
                cout << "Enter new arrival time: ";
                string new_time;
                cin >> new_time;
                int idx = find_doctor_index_by_username(d.username);
                if (idx != -1) {
                    doctors[idx].arrival_time = new_time;
                    d.arrival_time = new_time;
                    save_all_doctors_to_file();
                    cout << "Arrival time updated to " << new_time << endl;
                }
                break;
            }
            case 3: {
                view_patient_history();
                break;
            }
            case 4: {
                int pid;
                cout << "Enter patient ID: ";
                cin >> pid;
                int pidx = find_patient_index_by_id(pid);
                if (pidx != -1) {
                    string note;
                    cout << "Enter treatment/diagnosis note: ";
                    cin.ignore();
                    getline(cin, note);
                    string composed = "Dr. " + d.name + ": " + note;
                    patients[pidx].history.push_back(composed);
                    save_all_patients_to_file();
                    cout << "Note added to patient history.\n";
                }
                break;
            }
            case 5: return;
            default: cout << "Invalid choice!\n";
        }
    }
}

// === PATIENT MENU ===
void take_appointment(Patient &p) {
    Appointment a;
    a.id = appointments.size() + 1;
    a.patient_id = p.id;
    cout << "Enter Doctor ID: ";
    cin >> a.doctor_id;
    cout << "Enter Appointment Date (YYYY-MM-DD): ";
    cin >> a.date;
    appointments.push_back(a);
    save_appointment_to_file(a);
    cout << "Appointment booked successfully!\n";
}

void cancel_appointment(Patient &p) {
    int appt_id;
    cout << "Enter Appointment ID to cancel: ";
    cin >> appt_id;
    bool found = false;
    for (auto it = appointments.begin(); it != appointments.end(); ++it) {
        if (it->id == appt_id && it->patient_id == p.id) {
            appointments.erase(it);
            save_all_appointments_to_file();
            cout << "Appointment canceled successfully!\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Appointment not found or you don't have permission to cancel it.\n";
    }
}

void show_my_appointments(int pid) {
    cout << "\nYour Appointments:\n";
    bool any = false;
    for (const auto &a : appointments) {
        if (a.patient_id == pid) {
            cout << "Appointment ID: " << a.id << ", Doctor ID: " << a.doctor_id << ", Date: " << a.date << endl;
            any = true;
        }
    }
    if (!any) cout << "No appointments found.\n";
}

void patient_menu(Patient &p) {
    int choice;
    while (true) {
        cout << "\nWelcome, " << p.name << "!\n";
        cout << "1. View My History\n";
        cout << "2. View Available Doctors\n";
        cout << "3. Book Appointment\n";
        cout << "4. View My Appointments\n";
        cout << "5. Cancel Appointment\n";
        cout << "6. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int idx = find_patient_index_by_id(p.id);
                if (idx != -1) {
                    cout << "Patient History for " << patients[idx].name << ":\n";
                    for (const auto &entry : patients[idx].history) {
                        cout << "- " << entry << endl;
                    }
                }
                break;
            }
            case 2: show_available_doctors(); break;
            case 3: take_appointment(p); break;
            case 4: show_my_appointments(p.id); break;
            case 5: cancel_appointment(p); break;
            case 6: return;
            default: cout << "Invalid choice!\n";
        }
    }
}

// === MAIN SYSTEM ===
void run_system() {
    load_patients_from_file();
    load_doctors_from_file();
    load_appointments_from_file();

    int mode;
    cout << "\nLogin as: 1) Admin  2) Patient  3) Doctor\nEnter choice: ";
    cin >> mode;

    if (mode == 1) {
        if (!admin_login()) {
            cout << "Access Denied!" << endl;
            return;
        }
        int choice;
        while (true) {
            cout << "\nHospital Management System (Admin)\n";
            cout << "1. Add Patient\n";
            cout << "2. Remove Patient\n";
            cout << "3. Add Doctor\n";
            cout << "4. Add Patient History\n";
            cout << "5. View Patient History\n";
            cout << "6. View Available Doctors\n";
            cout << "7. View All Appointments\n";
            cout << "8. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: add_patient(); break;
                case 2: delete_patient(); break;
                case 3: add_doctor(); break;
                case 4: add_patient_history(); break;
                case 5: view_patient_history(); break;
                case 6: show_available_doctors(); break;
                case 7: show_appointments(); break;
                case 8: return;
                default: cout << "Invalid choice, try again." << endl;
            }
        }
    } else if (mode == 2) {
        Patient loggedInPatient;
        if (!patient_login(loggedInPatient)) {
            cout << "Login Failed!" << endl;
            return;
        }
        int pidx = find_patient_index_by_id(loggedInPatient.id);
        if (pidx != -1) {
            patient_menu(patients[pidx]);
        } else {
            patient_menu(loggedInPatient);
        }
    } else if (mode == 3) {
        Doctor loggedInDoctor;
        if (!doctor_login(loggedInDoctor)) {
            cout << "Login Failed!" << endl;
            return;
        }
        int didx = find_doctor_index_by_username(loggedInDoctor.username);
        if (didx != -1) {
            doctor_menu(doctors[didx]);
        } else {
            doctor_menu(loggedInDoctor);
        }
    } else {
        cout << "Invalid selection!" << endl;
    }
}

int main() {
    while (true) {
        run_system();
    }
    return 0;
}
