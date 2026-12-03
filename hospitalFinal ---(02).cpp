#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include<cctype>
#include <cstdlib>
#include <conio.h>

using namespace std;

struct Patient {
    int id;
    int roomNumber;
    int age;
    int billAmount;
    int daysAdmitted;
    string cnic; 
    string disease;
    string contact;
    string name;
    string address;
    string admissionDate;
    string dischargeDate;
    bool isappointment;
};


struct Appointment {
    int appointmentId;
    int patientId;
    int doctorId;
    string date;
    string startTime;
    string endTime;
};


struct Doctor {
    int id;
    int age;
    string cnic; 
    string name;
    string contact;
    string address;
    string specialization;
    string joiningDate; 
    bool present;
    bool appointment;
    int noOfAppointments;
};

struct Medicines {
    string name;
    string manufacturer;
    string expiryDate;
    double price;
    int stockQuantity;
    int medicineID;
};

struct User {
    string username;
    string password;
    string role; 
};

vector<User> userDatabase; 
string adminUser = "Umair";
string adminPass = "Umair@203";

// --- UI FUNCTIONS ---
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void drawBox(int width, int height) {
    int startX = (80 - width) / 2;
    int startY = (25 - height) / 2;

    for (int i = 0; i < width; i++) {
        gotoxy(startX + i, startY); 
        cout << "-"; 
        gotoxy(startX + i, startY + height); 
        cout << "-"; 
    }
    for (int i = 0; i <= height; i++) {
        gotoxy(startX, startY + i); 
        cout << "|"; 
        gotoxy(startX + width, startY + i); 
        cout << "|"; 
    }
}


void doctorAddition(vector<Doctor> &doctor) {
    Doctor d;
    system("cls");
    cout << "--- Adding New Doctor ---" << endl;

    cout << "Enter doctor ID: ";
    cin >> d.id;
    cin.ignore();
    cout << "Enter doctor name: ";
    getline(cin, d.name);
    cout << "Enter doctor age: ";
    cin >> d.age;
    cout << "Enter doctor contact: ";
    cin >> d.contact;
    cout << "Enter doctor CNIC: ";
    cin >> d.cnic;
    cin.ignore();
    cout << "Enter doctor address: ";
    getline(cin, d.address);
    cout << "Enter specialization: ";
    getline(cin, d.specialization);
    cout << "Enter joining date (DD/MM/YYYY): ";
    cin >>  d.joiningDate;
    d.present = false;
    doctor.push_back(d);

    cout << "\nDoctor " << d.name << " added successfully." << endl;
    cout << "-----------------------------" << endl;
}

void markDoctorAttendance(vector<Doctor> &doctor) {
    system("cls");
    int searchId;
    cout << "--- Doctor Attendance System ---" << endl;
    cout << "Enter Doctor ID: ";
    cin >> searchId;

    bool found = false;
    for (int i = 0; i < (int)doctor.size(); i++) {
        if (doctor[i].id == searchId) {
            int status;
            cout << "Doctor Name: " << doctor[i].name << endl;
            cout << "Mark Attendance (1 for Present / 0 for Absent): ";
            cin >> status;

            if (status == 1) {
                doctor[i].present = true;
                cout << "Status set to: PRESENT" << endl;
            } else {
                doctor[i].present = false;
                cout << "Status set to: ABSENT" << endl;
            }
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Doctor with ID " << searchId << " not found." << endl;
    }
    system("pause");
}

void patientsAddition(vector<Patient> &patients) {
    Patient p;
    system("cls");
    cout << "--- Adding New Patient ---" << endl;

    cout << "Enter patient ID: ";
    cin >> p.id;
    cin.ignore(); 
    cout << "Enter patient name: ";
    getline(cin, p.name); 
    cout << "Enter patient age: ";
    cin >> p.age;
    cout << "Enter patient contact: ";
    cin >> p.contact;
    cout << "Enter patient CNIC: ";
    cin >> p.cnic;
    cin.ignore();
    cout << "Enter patient address: ";
    getline(cin, p.address);
    cout << "Enter disease: ";
    getline(cin, p.disease);
    cout << "Enter room number: ";
    cin >> p.roomNumber;
    cout << "Enter admission date (DD/MM/YYYY): ";
    cin >> p.admissionDate;
    cout << "Enter discharge date (DD/MM/YYYY): ";
    cin >> p.dischargeDate;
    cout << "Enter number of days admitted: ";
    cin >> p.daysAdmitted;
    cout << "Enter bill amount: ";
    cin >> p.billAmount;
    patients.push_back(p);

    cout << "\nPatient " << p.name << " added successfully." << endl;
    cout << "-----------------------------" << endl;
}


int toMinutes(string t) {
    int h = 0, m = 0;
    size_t colon = t.find(':');
    if (colon != string::npos) {
        for (size_t i = 0; i < colon; i++) {
    		if (isdigit(t[i])) h = h * 10 + (t[i] - '0');
		}
        for (size_t i = colon + 1; i < t.length(); i++) 
             m = m * 10 + (t[i] - '0');
    }
    return (h * 60) + m;
}


void bookAppointment(vector<Patient> &patients, vector<Doctor> &doctors, vector<Appointment> &appointments) {
    system("cls");
    Appointment newApp;
    int p_id, d_id;
    bool p_exists = false, d_exists = false;
    int d_index = -1;

    cout << "--- Hospital Appointment System ---" << endl;

    cout << "Enter Patient ID: "; cin >> p_id;
    for (int i = 0; i < (int)patients.size(); i++) {
        if (patients[i].id == p_id) { p_exists = true; break; }
    }
    if (!p_exists) {
        cout << "Error: Patient ID record did not found!" << endl;
        system("pause"); return;
    }


    cout << "Enter Doctor ID: "; cin >> d_id;
    for (int i = 0; i < (int)doctors.size(); i++) {
        if (doctors[i].id == d_id) { d_exists = true; d_index = i; break; }
    }
    if (!d_exists) {
        cout << "Error: Doctor ID record did not found!" << endl;
        system("pause"); return;
    }

    if (!doctors[d_index].present) { 
        cout << "Error: Doctor is currently ABSENT. Appointment cant be booked!" << endl;
        system("pause"); return;
    }

    newApp.patientId = p_id;
    newApp.doctorId = d_id;
    cout << "Enter Appointment ID: "; cin >> newApp.appointmentId;
    cin.ignore();
    cout << "Enter Date (DD/MM/YYYY): "; getline(cin, newApp.date);
    cout << "Enter Start Time (HH:MM): "; getline(cin, newApp.startTime);
    cout << "Enter End Time (HH:MM): "; getline(cin, newApp.endTime);

    int newStartMin = toMinutes(newApp.startTime);
    int newEndMin = toMinutes(newApp.endTime);
    bool clash = false;

    for (int i = 0; i < (int)appointments.size(); i++) {
        if (appointments[i].doctorId == d_id && appointments[i].date == newApp.date) {
            
            int oldStartMin = toMinutes(appointments[i].startTime);
            int oldEndMin = toMinutes(appointments[i].endTime);

            if (newStartMin < oldEndMin && newEndMin > oldStartMin) { 
                clash = true;
                break;
            }
        }
    }

    if (clash) {
        cout << "\n!!! TIMING CLASH ERROR !!!" << endl;
        cout << "Doctor is already busy" << endl;
    } else {
        appointments.push_back(newApp);
        doctors[d_index].appointment = true; 
        cout << "\nSUCCESS: Appointment booked successfully!" << endl;
    }
    system("pause");
}


void displayAppointments(vector<Appointment> &appointments) {
    system("cls");
    cout << "--- List of Scheduled Appointments ---" << endl;
    if (appointments.empty()) {
        cout << "No appointments scheduled." << endl;
    } else {
        for (int i = 0; i < appointments.size(); i++) {
            cout << "App ID: " << appointments[i].appointmentId 
                 << " | Patient ID: " << appointments[i].patientId 
                 << " | Doctor ID: " << appointments[i].doctorId 
                 << " | Time: " << appointments[i].startTime << " to " << appointments[i].endTime << endl;
        }
    }
    cout << "---------------------------------------" << endl;
    system("pause");
}

void displayAllPatients(vector<Patient> &patients) {
	system("cls");
    cout << "---  List of All Patients ---" << endl;
    if(patients.size() == 0) {
        cout << "No patients available." << endl;
    }

    for(int i = 0; i < (int)patients.size(); i++) {
        cout << "ID: " << patients[i].id << " | Name: " << patients[i].name << " | Disease: " << patients[i].disease << " | Contact NO: " << patients[i].contact << endl;
    }
    cout << "-----------------------------" << endl;
}

void displayAllDoctors(vector<Doctor> &doctor) {
	system("cls");
    cout << "---  List of All Doctors ---" << endl;
    if(doctor.size() == 0) {
        cout << "No doctors available." << endl;
    }

    for(int i = 0; i < (int)doctor.size(); i++) {
        cout << "ID: " << doctor[i].id << " | Name: " << doctor[i].name << " | Specialization: " << doctor[i].specialization << " | Contact NO: " << doctor[i].contact << endl;
    }
    cout << "-----------------------------" << endl;
}

void searchDoctor(vector<Doctor> &doctor) {
	system("cls");
    int searchId;
    cout << "Enter Doctor ID to search: ";
    cin >> searchId;
    bool found = false;
    for(int i = 0; i < (int)doctor.size(); i++) {
        if(doctor[i].id == searchId) {
            cout << "Doctor Found: " << endl;
            cout << "ID: " << doctor[i].id << endl;
            cout << "Name: " << doctor[i].name << endl;
            cout << "Age: " << doctor[i].age << endl;
            cout << "Contact: " << doctor[i].contact << endl;
            cout << "CNIC: " << doctor[i].cnic << endl;
            cout << "Address: " << doctor[i].address << endl;
            cout << "Specialization: " << doctor[i].specialization << endl;
            cout << "Joining Date: " << doctor[i].joiningDate << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Doctor with ID " << searchId << " not found." << endl;
    }
    cout << "-----------------------------" << endl;
}

void searchPatient(vector<Patient> &patients) {
	system("cls");
    int searchId;
    cout << "Enter Patient ID to search: ";
    cin >> searchId;
    bool found = false;
    for(int i = 0; i < (int)patients.size(); i++) {
        if(patients[i].id == searchId) {
            cout << "Patient Found: " << endl;
            cout << "ID: " << patients[i].id << endl;
            cout << "Name: " << patients[i].name << endl;
            cout << "Age: " << patients[i].age << endl;
            cout << "Contact: " << patients[i].contact << endl;
            cout << "CNIC: " << patients[i].cnic << endl;
            cout << "Address: " << patients[i].address << endl;
            cout << "Disease: " << patients[i].disease << endl;
            cout << "Room Number: " << patients[i].roomNumber << endl;
            cout << "Admission Date: " << patients[i].admissionDate << endl;
            cout << "Discharge Date: " << patients[i].dischargeDate << endl;
            cout << "Days Admitted: " << patients[i].daysAdmitted << endl;
            cout << "Bill Amount: " << patients[i].billAmount << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Patient with ID " << searchId << " not found." << endl;
    }
    cout << "-----------------------------" << endl;
}

void updatePatientRecord(vector<Patient> &patients) {
	system("cls");
    int searchId;
    cout << "Enter Patient ID to update: ";
    cin >> searchId;
    bool found = false;
    for(int i = 0; i < (int)patients.size(); i++) {
        if(patients[i].id == searchId) {
            cout << "Updating Patient Record for ID: " << patients[i].id << endl;
            cout << "Enter new contact: ";
            cin >> patients[i].contact;
            cout << "Enter new address: ";
            cin.ignore();
            getline(cin, patients[i].address);
            cout << "Patient record updated successfully." << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Patient with ID " << searchId << " not found." << endl;
    }
    cout << "-----------------------------" << endl;
}

void doctorUpdateRecord(vector<Doctor> &doctor) {
	system("cls");
    int searchId;
    cout << "Enter Doctor ID to update: ";
    cin >> searchId;
    bool found = false;
    for(int i = 0; i < (int)doctor.size(); i++) {
        if(doctor[i].id == searchId) {
            cout << "Updating Doctor Record for ID: " << doctor[i].id << endl;
            cout << "Enter new contact: ";
            cin >> doctor[i].contact;
            cout << "Enter new address: ";
            cin.ignore();
            getline(cin, doctor[i].address);
            cout << "Doctor record updated successfully." << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Doctor with ID " << searchId << " not found." << endl;
    }
    cout << "-----------------------------" << endl;
}

void doctorDeletion(vector<Doctor> &doctor) {
	system("cls");
    int deleteId;
    cout << "Enter Doctor ID to delete: ";
    cin >> deleteId;
    for(int i = 0; i < (int)doctor.size(); i++) {
        if(doctor[i].id == deleteId) {
            doctor.erase(doctor.begin() + i);
            cout << "Doctor with ID " << deleteId << " deleted successfully." << endl;
            return;
        }
    }
    cout << "Doctor with ID " << deleteId << " not found." << endl;
}

void patientDeletion(vector<Patient> &patients) {
	system("cls");
    int deleteId;
    cout << "Enter Patient ID to delete: ";
    cin >> deleteId;
    for(int i = 0; i < (int)patients.size(); i++) {
        if(patients[i].id == deleteId) {
            patients.erase(patients.begin() + i);
            cout << "Patient with ID " << deleteId << " deleted successfully." << endl;
            return;
        }
    }
    cout << "Patient with ID " << deleteId << " not found." << endl;
}

void addMedicines(vector<Medicines> &medicines) {
	system("cls");
    Medicines m;
    cout << "--- Adding New Medicine ---" << endl;
    cout << "Enter medicine ID: ";
    cin >> m.medicineID;
    cin.ignore();
    cout << "Enter medicine name: ";
    getline(cin, m.name);
    cout << "Enter manufacturer: ";
    getline(cin, m.manufacturer);
    cout << "Enter expiry date (DD/MM/YYYY): ";
    cin >> m.expiryDate;
    cout << "Enter price: ";
    cin >> m.price;
    cout << "Enter stock quantity: ";
    cin >> m.stockQuantity;
    
    medicines.push_back(m);
    
    cout << "\nMedicine " << m.name << " added successfully." << endl;
    cout << "-----------------------------" << endl;
}

void displayAllMedicines(vector<Medicines> &medicines) {
	system("cls");
    cout << "---  List of All Medicines ---" << endl;
    if(medicines.size() == 0) {
        cout << "No medicines available." << endl;
    }
    for(int i = 0; i < (int)medicines.size(); i++) {
        cout << "ID: " << medicines[i].medicineID << " | Name: " << medicines[i].name << " | Manufacturer: " << medicines[i].manufacturer << " | Price: " << medicines[i].price << " | Stock: " << medicines[i].stockQuantity << endl;
    }
    cout << "-----------------------------" << endl;
}

void addQuantity(vector<Medicines> &medicines) {
	system("cls");
    int searchId;
    int addQty;
    cout << "Enter Medicine ID to add quantity: ";
    cin >> searchId;
    bool found = false;
    for(int i = 0; i < (int)medicines.size(); i++) {
        if(medicines[i].medicineID == searchId) {
            cout << "Enter quantity to add: ";
            cin >> addQty;
            medicines[i].stockQuantity += addQty;
            cout << "Updated stock quantity: " << medicines[i].stockQuantity << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Medicine with ID " << searchId << " not found." << endl;
    }
    cout << "-----------------------------" << endl;
}

void medicinesBill(vector<Medicines> &medicines) {
	system("cls");
    string medicineName;
    int quantity;
    int choice;
    float medicineBill = 0;
    do {
        cout << "Enter Medicine Name: ";
        cin >> medicineName;
        cout << "Enter quantity: ";
        cin >> quantity;
        bool found = false;
        for(int i = 0; i < (int)medicines.size(); i++) {
            if(medicines[i].name == medicineName) {
                found = true;
                medicineBill = (quantity * medicines[i].price) + medicineBill;
                break;
            }
        }
        if (!found) {
            cout << "Medicine " << medicineName << " not found." << endl;
        }
        cout << "1. Calculate bill: " << endl;
        cout << "2. Add another Medicines: " << endl;
        cout << "Enter choice: ";
        cin >> choice;
        if(choice == 1) {
            cout << "Total Bill Amount for Medicines is: " << medicineBill << endl;
        }
    } while(choice != 1);
}

void runHospitalSystem(string userRole, vector<Patient>& patients, vector<Doctor>& doctor, vector<Medicines>& medicines,vector<Appointment>& appointments) {
    int choice = 0;
    do {
        system("cls");
        cout << "Welcome to HMS [" << userRole << "]" << endl;
        cout << "-------------------------------------" << endl;
        cout << "1. Add Doctor" << endl;
        cout << "2. Display All Doctors" << endl;
        cout << "3. Search Doctor" << endl;
        cout << "4. Update Doctor Record" << endl;
        cout << "5. Delete Doctor Record" << endl;
        cout << "6. Add Patient" << endl;
        cout << "7. Display All Patients" << endl;
        cout << "8. Search Patient" << endl;
        cout << "9. Update Patient Record" << endl;
        cout << "10. Delete Patient Record" << endl;
        cout << "11. Add Medicines" << endl;
        cout << "12. Display All Medicines" << endl;
        cout << "13. Add Quantity to Medicine" << endl;
        cout << "14. Pharmacy Bill" << endl;
        cout << "15. Book Appointment" << endl;
        cout << "16. View Appointments" << endl;
        cout << "17. Doctor Attendence" <<endl;
        cout << "18. Exit (Logout)" << endl;
        
        cout << "Enter Choice: ";
        cin >> choice;

        string checkRole = userRole; 

        for (int i = 0; i < checkRole.length(); i++) {
    		checkRole[i] = tolower(checkRole[i]);
		}
        if (checkRole == "doctor" && (choice == 1 || choice == 5 || choice == 10 || choice > 10 && choice != 17)) {
            cout << "Access Denied! Doctor Staff cannot delete or access Pharmacy."; 
			getch();
			continue;
        }
        if (checkRole == "finance" && (choice < 11 && choice != 17)) {
            cout << "Access Denied! Finance can only access Pharmacy Billing."; getch(); continue;
        }

        switch(choice) {
            case 1:
			    doctorAddition(doctor); 
			    break;
            case 2:
			    displayAllDoctors(doctor); 
			    break;
            case 3: 
				searchDoctor(doctor); 
				break;
            case 4: 
				doctorUpdateRecord(doctor); 
				break;
            case 5: 
				doctorDeletion(doctor); 
				break;
            case 6: 
				patientsAddition(patients); 
				break;
            case 7: 
				displayAllPatients(patients); 
				break;
            case 8: 
				searchPatient(patients); 
				break;
            case 9: 
				updatePatientRecord(patients); 
				break;
            case 10: 
				patientDeletion(patients); 
				break;
            case 11: 
				addMedicines(medicines); 
				break;
            case 12: 
				displayAllMedicines(medicines); 
				break;
            case 13: 
				addQuantity(medicines); 
				break;
            case 14: 
				medicinesBill(medicines); 
				break;
			case 15: 
				bookAppointment(patients, doctor, appointments);
				break;
			case 16: 
				displayAppointments(appointments); 
				break;
            case 17: 
            	markDoctorAttendance(doctor);
				break;
			case 18:
				return;
				
        }
        cout << "\nPress any key..."; 
		getch();
    } while(choice != 18);
}

void adminDashboard() {
    int choice;
    while (true) {
        system("cls");
        drawBox(50, 15);
        gotoxy(30, 7); cout << "--- ADMIN PANEL ---";
        gotoxy(25, 9); cout << "1. Create New Account";
        gotoxy(25, 10); cout << "2. Change User Password";
        gotoxy(25, 11); cout << "3. Delete User Account";
        gotoxy(25, 12); cout << "4. View All Users";
        gotoxy(25, 13); cout << "5. Logout";
        
        gotoxy(25, 15); cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            string u, p, r;
            system("cls");
            cout << "Enter New Username: ";
            cin >> u;
            cout << "Enter New Password: ";
            cin >> p;
            cout << "Enter Role (Doctor/Finance): ";
            cin >> r;

            User temp;
            temp.username = u;
            temp.password = p;
            temp.role = r;

            userDatabase.push_back(temp);
            cout << "Account Created Successfully!";
            getch();
        }
        else if (choice == 2) {
            string u, newPass;
            bool found = false;
            system("cls");
            cout << "Enter Username to Change Password: ";
            cin >> u;

            for (int i = 0; i < userDatabase.size(); i++) {
                if (userDatabase[i].username == u) {
                    cout << "Enter New Password for " << u << ": ";
                    cin >> newPass;
                    userDatabase[i].password = newPass;
                    cout << "Password Updated Successfully!";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "User Not Found!";
            getch();
        }
        else if (choice == 3) {
            string u;
            bool found = false;
            system("cls");
            cout << "Enter Username to Delete Account: ";
            cin >> u;

            for (int i = 0; i < userDatabase.size(); i++) {
                if (userDatabase[i].username == u) {
                    userDatabase.erase(userDatabase.begin() + i);
                    cout << "Account Deleted Successfully!";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "User Not Found!";
            getch();
        }
        else if (choice == 4) {
            system("cls");
            cout << "--- Registered Users List ---\n";
            for (int i = 0; i < userDatabase.size(); i++) {
                cout << i + 1 << ". " << userDatabase[i].username << " [" << userDatabase[i].role << "]" << endl;
            }
            getch();
        }
        else if (choice == 5) {
            break;
        }
    }
}

int main() {
    vector<Patient> patients;
    vector<Doctor> doctor;
    vector<Medicines> medicines;
    vector<Appointment> appointments;
    
    int mainChoice;

    while (true) {
        system("cls");
        system("color 0E"); 
        drawBox(40, 10);
        gotoxy(25, 9); cout << "WELCOME TO HMS SYSTEM";
        gotoxy(30, 11); cout << "1. Sign In";
        gotoxy(30, 12); cout << "2. Sign Up (Admin Only)";
        gotoxy(30, 13); cout << "3. Exit";
        gotoxy(30, 15); cout << "Choice: ";
        cin >> mainChoice;

        if (mainChoice == 1) {
            system("cls");
            drawBox(40, 10);
            string u, p;
            gotoxy(25, 9); cout << "Username: "; 
            gotoxy(25, 10); cin >> u; 
            gotoxy(25, 11); cout << "Password: "; 
            gotoxy(25, 12); cin >> p;

            if (u == adminUser && p == adminPass) {
                runHospitalSystem("Admin", patients, doctor, medicines,appointments);
            } else {
                bool found = false;
                for (int i = 0; i < (int)userDatabase.size(); i++) {
                    if (userDatabase[i].username == u && userDatabase[i].password == p) {
                        found = true;
                        runHospitalSystem(userDatabase[i].role, patients, doctor, medicines,appointments);
                        break;
                    }
                }
                if (!found) { cout << "Login Failed!"; getch(); }
            }
        }
        else if (mainChoice == 2) {
            system("cls");
            drawBox(50, 10);
            string au, ap;
            gotoxy(18, 9); cout << "Admin Username: "; 
            gotoxy(18, 10); cin >> au; 
            gotoxy(18, 11); cout << "Admin Password: "; 
            gotoxy(18, 12); cin >> ap; 

            if (au == adminUser && ap == adminPass) 
			{
				adminDashboard();
		    }
            else { 
				cout << "Unauthorized!";
				getch(); 
			}
        }
        else if (mainChoice == 3) 
		break;
    }
    return 0;
}
