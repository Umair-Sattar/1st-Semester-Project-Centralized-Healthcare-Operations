#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

enum class Role { Admin, Doctor, Finance };

struct User {
    std::string username;
    std::string password;
    Role role;
    int doctorId;
};

struct Doctor {
    int id;
    std::string name;
    std::string specialization;
    std::string cnic;
    std::string contact;
    std::string joiningDate;
    bool present;
};

struct Patient {
    int id;
    std::string name;
    int room;
    std::string disease;
    std::string admissionDate;
    std::string dischargeDate;
    int daysAdmitted;
    std::string cnic;
    double hospitalBill;
    std::string contact;
    std::string address;
};

struct Appointment {
    int patientId;
    int doctorId;
    std::string date;
    int startMinute;
};

struct Medicine {
    int id;
    std::string name;
    std::string manufacturer;
    std::string expiryDate;
    double unitPrice;
    int stock;
};

std::vector<User> users;
std::vector<Doctor> doctors;
std::vector<Patient> patients;
std::vector<Appointment> appointments;
std::vector<Medicine> medicines;

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    if (!std::getline(std::cin, value))
        std::exit(0);
    return value;
}

int readInt(const std::string& prompt, int minimum, int maximum) {
    for (;;) {
        const std::string text = readLine(prompt);
        std::istringstream input(text);
        int value;
        char extra;
        if (input >> value && !(input >> extra) && value >= minimum && value <= maximum)
            return value;
        std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

double readMoney(const std::string& prompt) {
    for (;;) {
        const std::string text = readLine(prompt);
        std::istringstream input(text);
        double value;
        char extra;
        if (input >> value && !(input >> extra) && std::isfinite(value) && value >= 0)
            return value;
        std::cout << "Enter a valid non-negative amount.\n";
    }
}

std::string readRequired(const std::string& prompt) {
    for (;;) {
        std::string value = readLine(prompt);
        if (!value.empty())
            return value;
        std::cout << "This field cannot be empty.\n";
    }
}

bool validDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
            return false;
    }
    const int year = std::atoi(date.substr(0, 4).c_str());
    const int month = std::atoi(date.substr(5, 2).c_str());
    const int day = std::atoi(date.substr(8, 2).c_str());
    if (year < 1 || month < 1 || month > 12)
        return false;
    const int monthDays[] = {31, (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28,
                             31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return day >= 1 && day <= monthDays[month - 1];
}

std::string readDate(const std::string& prompt) {
    for (;;) {
        const std::string date = readRequired(prompt + " (YYYY-MM-DD): ");
        if (validDate(date))
            return date;
        std::cout << "Enter a valid calendar date in YYYY-MM-DD format.\n";
    }
}

int readTime(const std::string& prompt) {
    for (;;) {
        const std::string time = readRequired(prompt + " (HH:MM): ");
        if (time.size() == 5 && time[2] == ':' &&
            std::isdigit(static_cast<unsigned char>(time[0])) &&
            std::isdigit(static_cast<unsigned char>(time[1])) &&
            std::isdigit(static_cast<unsigned char>(time[3])) &&
            std::isdigit(static_cast<unsigned char>(time[4]))) {
            const int hour = std::atoi(time.substr(0, 2).c_str());
            const int minute = std::atoi(time.substr(3, 2).c_str());
            if (hour < 24 && minute < 60)
                return hour * 60 + minute;
        }
        std::cout << "Enter a valid 24-hour time in HH:MM format.\n";
    }
}

std::string formatTime(int minute) {
    std::ostringstream result;
    result << std::setfill('0') << std::setw(2) << minute / 60 << ":"
           << std::setw(2) << minute % 60;
    return result.str();
}

int findDoctor(int id) {
    for (std::size_t i = 0; i < doctors.size(); ++i)
        if (doctors[i].id == id)
            return static_cast<int>(i);
    return -1;
}

int findPatient(int id) {
    for (std::size_t i = 0; i < patients.size(); ++i)
        if (patients[i].id == id)
            return static_cast<int>(i);
    return -1;
}

int findMedicine(int id) {
    for (std::size_t i = 0; i < medicines.size(); ++i)
        if (medicines[i].id == id)
            return static_cast<int>(i);
    return -1;
}

int findUser(const std::string& username) {
    for (std::size_t i = 0; i < users.size(); ++i)
        if (users[i].username == username)
            return static_cast<int>(i);
    return -1;
}

std::string roleName(Role role) {
    if (role == Role::Admin) return "Admin";
    if (role == Role::Doctor) return "Doctor";
    return "Finance";
}

void addDoctor() {
    Doctor doctor;
    doctor.id = readInt("Doctor ID: ", 1, std::numeric_limits<int>::max());
    if (findDoctor(doctor.id) >= 0) {
        std::cout << "That doctor ID is already registered.\n";
        return;
    }
    doctor.name = readRequired("Name: ");
    doctor.specialization = readRequired("Specialization: ");
    doctor.cnic = readRequired("CNIC: ");
    doctor.contact = readRequired("Contact: ");
    doctor.joiningDate = readDate("Joining date");
    doctor.present = false;
    doctors.push_back(doctor);
    std::cout << "Doctor added.\n";
}

void showDoctor(const Doctor& doctor) {
    std::cout << "ID: " << doctor.id << " | " << doctor.name << " | "
              << doctor.specialization << " | CNIC: " << doctor.cnic
              << " | Contact: " << doctor.contact << " | Joined: " << doctor.joiningDate
              << " | Attendance: " << (doctor.present ? "Present" : "Absent") << "\n";
}

void viewDoctors() {
    if (doctors.empty()) std::cout << "No doctor profiles registered.\n";
    for (std::size_t i = 0; i < doctors.size(); ++i) showDoctor(doctors[i]);
}

void viewAttendance() {
    if (doctors.empty()) {
        std::cout << "No doctor attendance records.\n";
        return;
    }
    for (std::size_t i = 0; i < doctors.size(); ++i)
        std::cout << "Doctor " << doctors[i].id << " | " << doctors[i].name << " | "
                  << (doctors[i].present ? "Present" : "Absent") << "\n";
}

void searchDoctor() {
    const int index = findDoctor(readInt("Doctor ID: ", 1, std::numeric_limits<int>::max()));
    if (index < 0) std::cout << "Doctor not found.\n";
    else showDoctor(doctors[index]);
}

void updateDoctor() {
    const int index = findDoctor(readInt("Doctor ID to update: ", 1, std::numeric_limits<int>::max()));
    if (index < 0) {
        std::cout << "Doctor not found.\n";
        return;
    }
    Doctor& doctor = doctors[index];
    doctor.name = readRequired("Name: ");
    doctor.specialization = readRequired("Specialization: ");
    doctor.cnic = readRequired("CNIC: ");
    doctor.contact = readRequired("Contact: ");
    doctor.joiningDate = readDate("Joining date");
    std::cout << "Doctor profile updated.\n";
}

void deleteDoctor() {
    const int id = readInt("Doctor ID to delete: ", 1, std::numeric_limits<int>::max());
    const int index = findDoctor(id);
    if (index < 0) {
        std::cout << "Doctor not found.\n";
        return;
    }
    for (std::size_t i = 0; i < appointments.size(); ++i) {
        if (appointments[i].doctorId == id) {
            std::cout << "Cannot delete a doctor with scheduled appointments.\n";
            return;
        }
    }
    for (std::size_t i = 0; i < users.size(); ++i) {
        if (users[i].doctorId == id) {
            std::cout << "Cannot delete a doctor linked to a staff account.\n";
            return;
        }
    }
    doctors.erase(doctors.begin() + index);
    std::cout << "Doctor deleted.\n";
}

void manageDoctors(Role role) {
    for (;;) {
        std::cout << "\nDoctor profiles: 1 Add  2 View all  3 Search  4 Update";
        if (role == Role::Admin) std::cout << "  5 Delete";
        std::cout << "  0 Back\n";
        const int choice = readInt("Choice: ", 0, role == Role::Admin ? 5 : 4);
        if (choice == 0) return;
        if (choice == 1) addDoctor();
        else if (choice == 2) viewDoctors();
        else if (choice == 3) searchDoctor();
        else if (choice == 4) updateDoctor();
        else if (choice == 5 && role == Role::Admin) deleteDoctor();
    }
}

void addPatient() {
    Patient patient;
    patient.id = readInt("Patient ID: ", 1, std::numeric_limits<int>::max());
    if (findPatient(patient.id) >= 0) {
        std::cout << "That patient ID is already registered.\n";
        return;
    }
    patient.name = readRequired("Name: ");
    patient.room = readInt("Room number: ", 1, std::numeric_limits<int>::max());
    patient.disease = readRequired("Disease: ");
    patient.admissionDate = readDate("Admission date");
    patient.dischargeDate = readRequired("Discharge date (YYYY-MM-DD or Pending): ");
    if (patient.dischargeDate != "Pending" && !validDate(patient.dischargeDate)) {
        std::cout << "Invalid discharge date; patient was not added.\n";
        return;
    }
    if (patient.dischargeDate != "Pending" && patient.dischargeDate < patient.admissionDate) {
        std::cout << "Discharge date cannot be before admission; patient was not added.\n";
        return;
    }
    patient.daysAdmitted = readInt("Days admitted: ", 0, std::numeric_limits<int>::max());
    patient.cnic = readRequired("CNIC: ");
    patient.hospitalBill = readMoney("Hospital bill amount: ");
    patient.contact = readRequired("Contact: ");
    patient.address = readRequired("Address: ");
    patients.push_back(patient);
    std::cout << "Patient admitted.\n";
}

void showPatient(const Patient& patient) {
    std::cout << "ID: " << patient.id << " | " << patient.name << " | Room: " << patient.room
              << " | Disease: " << patient.disease << " | Admission: " << patient.admissionDate
              << " | Discharge: " << patient.dischargeDate << " | Days: " << patient.daysAdmitted
              << " | CNIC: " << patient.cnic << " | Bill: " << std::fixed << std::setprecision(2)
              << patient.hospitalBill << " | Contact: " << patient.contact
              << " | Address: " << patient.address << "\n";
}

void viewPatients() {
    if (patients.empty()) std::cout << "No patients registered.\n";
    for (std::size_t i = 0; i < patients.size(); ++i) showPatient(patients[i]);
}

void searchPatient() {
    const int index = findPatient(readInt("Patient ID: ", 1, std::numeric_limits<int>::max()));
    if (index < 0) std::cout << "Patient not found.\n";
    else showPatient(patients[index]);
}

void updatePatient() {
    const int index = findPatient(readInt("Patient ID to update: ", 1, std::numeric_limits<int>::max()));
    if (index < 0) {
        std::cout << "Patient not found.\n";
        return;
    }
    patients[index].contact = readRequired("Contact: ");
    patients[index].address = readRequired("Address: ");
    std::cout << "Patient contact and address updated.\n";
}

void deletePatient() {
    const int id = readInt("Patient ID to delete: ", 1, std::numeric_limits<int>::max());
    const int index = findPatient(id);
    if (index < 0) {
        std::cout << "Patient not found.\n";
        return;
    }
    if (patients[index].dischargeDate == "Pending") {
        std::cout << "Only discharged patients can be deleted.\n";
        return;
    }
    for (std::size_t i = 0; i < appointments.size(); ++i) {
        if (appointments[i].patientId == id) {
            std::cout << "Cannot delete a patient with scheduled appointments.\n";
            return;
        }
    }
    patients.erase(patients.begin() + index);
    std::cout << "Patient record deleted.\n";
}

void managePatients(Role role) {
    for (;;) {
        std::cout << "\nPatient records: 1 Admit  2 View all  3 Search  4 Update contact/address";
        if (role == Role::Admin) std::cout << "  5 Delete discharged";
        std::cout << "  0 Back\n";
        const int choice = readInt("Choice: ", 0, role == Role::Admin ? 5 : 4);
        if (choice == 0) return;
        if (choice == 1) addPatient();
        else if (choice == 2) viewPatients();
        else if (choice == 3) searchPatient();
        else if (choice == 4) updatePatient();
        else if (choice == 5 && role == Role::Admin) deletePatient();
    }
}

void markAttendance(int doctorId) {
    const int index = findDoctor(doctorId);
    if (index < 0) {
        std::cout << "Doctor profile not found.\n";
        return;
    }
    const int status = readInt("Attendance: 1 Present  2 Absent: ", 1, 2);
    doctors[index].present = status == 1;
    std::cout << "Attendance updated.\n";
}

void attendanceMenu(Role role, int signedInDoctorId) {
    if (role == Role::Doctor) {
        if (signedInDoctorId <= 0) {
            std::cout << "Your account is not linked to a doctor profile. Ask an admin to create a linked account.\n";
            return;
        }
        markAttendance(signedInDoctorId);
        return;
    }
    for (;;) {
        std::cout << "\nAttendance: 1 View status  ";
        if (role == Role::Admin) std::cout << "2 Mark/update  ";
        std::cout << "0 Back\n";
        const int choice = readInt("Choice: ", 0, role == Role::Admin ? 2 : 1);
        if (choice == 0) return;
        if (choice == 1) {
            if (role == Role::Finance) viewAttendance();
            else viewDoctors();
        }
        else if (choice == 2 && role == Role::Admin)
            markAttendance(readInt("Doctor ID: ", 1, std::numeric_limits<int>::max()));
    }
}

void bookAppointment() {
    Appointment appointment;
    appointment.patientId = readInt("Patient ID: ", 1, std::numeric_limits<int>::max());
    if (findPatient(appointment.patientId) < 0) {
        std::cout << "Patient ID is not registered.\n";
        return;
    }
    appointment.doctorId = readInt("Doctor ID: ", 1, std::numeric_limits<int>::max());
    const int doctorIndex = findDoctor(appointment.doctorId);
    if (doctorIndex < 0) {
        std::cout << "Doctor ID is not registered.\n";
        return;
    }
    if (!doctors[doctorIndex].present) {
        std::cout << "Cannot book: the doctor is marked Absent.\n";
        return;
    }
    appointment.date = readDate("Appointment date");
    appointment.startMinute = readTime("Appointment time");
    const int duration = 30;
    if (appointment.startMinute > 24 * 60 - duration) {
        std::cout << "Appointments must finish before midnight (latest start: 23:30).\n";
        return;
    }
    for (std::size_t i = 0; i < appointments.size(); ++i) {
        const Appointment& existing = appointments[i];
        if (existing.doctorId == appointment.doctorId && existing.date == appointment.date &&
            appointment.startMinute < existing.startMinute + duration &&
            existing.startMinute < appointment.startMinute + duration) {
            std::cout << "This 30-minute slot overlaps an existing appointment at "
                      << formatTime(existing.startMinute) << ".\n";
            return;
        }
    }
    appointments.push_back(appointment);
    std::cout << "Appointment booked.\n";
}

void viewAppointments() {
    if (appointments.empty()) {
        std::cout << "No appointments scheduled.\n";
        return;
    }
    for (std::size_t i = 0; i < appointments.size(); ++i) {
        const int patient = findPatient(appointments[i].patientId);
        const int doctor = findDoctor(appointments[i].doctorId);
        std::cout << appointments[i].date << " " << formatTime(appointments[i].startMinute)
                  << " | Patient " << appointments[i].patientId;
        if (patient >= 0) std::cout << " (" << patients[patient].name << ")";
        std::cout << " | Doctor " << appointments[i].doctorId;
        if (doctor >= 0) std::cout << " (" << doctors[doctor].name << ")";
        std::cout << "\n";
    }
}

void appointmentMenu() {
    for (;;) {
        std::cout << "\nAppointments: 1 Book  2 View all  0 Back\n";
        const int choice = readInt("Choice: ", 0, 2);
        if (choice == 0) return;
        if (choice == 1) bookAppointment();
        else viewAppointments();
    }
}

void addMedicine() {
    Medicine medicine;
    medicine.id = readInt("Medicine ID: ", 1, std::numeric_limits<int>::max());
    if (findMedicine(medicine.id) >= 0) {
        std::cout << "That medicine ID already exists. Use restock instead.\n";
        return;
    }
    medicine.name = readRequired("Medicine name: ");
    medicine.manufacturer = readRequired("Manufacturer: ");
    medicine.expiryDate = readDate("Expiry date");
    medicine.unitPrice = readMoney("Unit price: ");
    medicine.stock = readInt("Initial stock quantity: ", 0, std::numeric_limits<int>::max());
    medicines.push_back(medicine);
    std::cout << "Medicine added.\n";
}

void viewMedicines() {
    if (medicines.empty()) std::cout << "No medicines in inventory.\n";
    for (std::size_t i = 0; i < medicines.size(); ++i) {
        const Medicine& medicine = medicines[i];
        std::cout << "ID: " << medicine.id << " | " << medicine.name << " | Manufacturer: "
                  << medicine.manufacturer << " | Expires: " << medicine.expiryDate
                  << " | Unit price: " << std::fixed << std::setprecision(2) << medicine.unitPrice
                  << " | Stock: " << medicine.stock << "\n";
    }
}

void restockMedicine() {
    const int index = findMedicine(readInt("Medicine ID: ", 1, std::numeric_limits<int>::max()));
    if (index < 0) {
        std::cout << "Medicine not found.\n";
        return;
    }
    const int amount = readInt("Quantity to add: ", 1, std::numeric_limits<int>::max());
    if (amount > std::numeric_limits<int>::max() - medicines[index].stock) {
        std::cout << "Stock quantity would exceed the supported limit.\n";
        return;
    }
    medicines[index].stock += amount;
    std::cout << "Inventory restocked.\n";
}

void createBill() {
    if (medicines.empty()) {
        std::cout << "Add medicines before creating a bill.\n";
        return;
    }
    std::map<int, int> quantities;
    for (;;) {
        const int id = readInt("Medicine ID (0 to finish): ", 0, std::numeric_limits<int>::max());
        if (id == 0) break;
        const int index = findMedicine(id);
        if (index < 0) {
            std::cout << "Medicine not found.\n";
            continue;
        }
        const int quantity = readInt("Quantity: ", 1, std::numeric_limits<int>::max());
        if (quantity > medicines[index].stock - quantities[id]) {
            std::cout << "Insufficient stock. Available: "
                      << medicines[index].stock - quantities[id] << "\n";
            continue;
        }
        quantities[id] += quantity;
    }
    if (quantities.empty()) {
        std::cout << "No items selected; no bill generated.\n";
        return;
    }
    double total = 0;
    std::cout << "\nPharmacy bill\n";
    for (std::map<int, int>::const_iterator item = quantities.begin(); item != quantities.end(); ++item) {
        const int index = findMedicine(item->first);
        const double lineTotal = medicines[index].unitPrice * item->second;
        total += lineTotal;
        medicines[index].stock -= item->second;
        std::cout << medicines[index].name << " x " << item->second << " @ "
                  << std::fixed << std::setprecision(2) << medicines[index].unitPrice
                  << " = " << lineTotal << "\n";
    }
    std::cout << "Total: " << std::fixed << std::setprecision(2) << total << "\n";
}

void pharmacyMenu() {
    for (;;) {
        std::cout << "\nPharmacy: 1 Add medicine  2 View inventory  3 Restock  4 Create bill  0 Back\n";
        const int choice = readInt("Choice: ", 0, 4);
        if (choice == 0) return;
        if (choice == 1) addMedicine();
        else if (choice == 2) viewMedicines();
        else if (choice == 3) restockMedicine();
        else createBill();
    }
}

void manageAccounts() {
    for (;;) {
        std::cout << "\nStaff accounts: 1 Create  2 View  3 Change password  4 Delete  0 Back\n";
        const int choice = readInt("Choice: ", 0, 4);
        if (choice == 0) return;
        if (choice == 1) {
            User user;
            user.username = readRequired("Username: ");
            if (findUser(user.username) >= 0) {
                std::cout << "Username already exists.\n";
                continue;
            }
            const int roleChoice = readInt("Role: 1 Doctor  2 Finance: ", 1, 2);
            user.role = roleChoice == 1 ? Role::Doctor : Role::Finance;
            user.doctorId = 0;
            if (user.role == Role::Doctor) {
                user.doctorId = readInt("Linked doctor profile ID: ", 1, std::numeric_limits<int>::max());
                if (findDoctor(user.doctorId) < 0) {
                    std::cout << "Create the doctor profile first.\n";
                    continue;
                }
                for (std::size_t i = 0; i < users.size(); ++i) {
                    if (users[i].role == Role::Doctor && users[i].doctorId == user.doctorId) {
                        std::cout << "That doctor profile already has a staff account.\n";
                        user.doctorId = 0;
                        break;
                    }
                }
                if (user.doctorId == 0) continue;
            }
            user.password = readRequired("Password: ");
            users.push_back(user);
            std::cout << "Staff account created.\n";
        } else if (choice == 2) {
            bool found = false;
            for (std::size_t i = 0; i < users.size(); ++i) {
                std::cout << users[i].username << " | " << roleName(users[i].role);
                if (users[i].doctorId > 0) std::cout << " | Doctor ID: " << users[i].doctorId;
                std::cout << "\n";
                found = true;
            }
            if (!found) std::cout << "No staff accounts registered.\n";
        } else if (choice == 3) {
            const std::string username = readRequired("Username: ");
            const int index = findUser(username);
            if (index < 0)
                std::cout << "Staff account not found.\n";
            else {
                users[index].password = readRequired("New password: ");
                std::cout << "Password updated.\n";
            }
        } else if (choice == 4) {
            const std::string username = readRequired("Username to delete: ");
            const int index = findUser(username);
            if (index < 0 || users[index].role == Role::Admin)
                std::cout << "Staff account not found.\n";
            else {
                users.erase(users.begin() + index);
                std::cout << "Staff account deleted.\n";
            }
        }
    }
}

void adminMenu() {
    for (;;) {
        std::cout << "\nAdmin panel: 1 Staff accounts  2 Patient records  3 Doctor profiles"
                     "  4 Appointments  5 Attendance  6 Pharmacy  0 Logout\n";
        const int choice = readInt("Choice: ", 0, 6);
        if (choice == 0) return;
        if (choice == 1) manageAccounts();
        else if (choice == 2) managePatients(Role::Admin);
        else if (choice == 3) manageDoctors(Role::Admin);
        else if (choice == 4) appointmentMenu();
        else if (choice == 5) attendanceMenu(Role::Admin, 0);
        else pharmacyMenu();
    }
}

void doctorMenu(int doctorId) {
    for (;;) {
        std::cout << "\nDoctor panel: 1 Patient records  2 Doctor profiles  3 Appointments"
                     "  4 Mark attendance  0 Logout\n";
        const int choice = readInt("Choice: ", 0, 4);
        if (choice == 0) return;
        if (choice == 1) managePatients(Role::Doctor);
        else if (choice == 2) manageDoctors(Role::Doctor);
        else if (choice == 3) appointmentMenu();
        else attendanceMenu(Role::Doctor, doctorId);
    }
}

void financeMenu() {
    for (;;) {
        std::cout << "\nFinance panel: 1 Pharmacy  2 Attendance status  0 Logout\n";
        const int choice = readInt("Choice: ", 0, 2);
        if (choice == 0) return;
        if (choice == 1) pharmacyMenu();
        else attendanceMenu(Role::Finance, 0);
    }
}

bool signUpAdmin() {
    std::cout << "No administrator is registered. Create the initial admin account.\n";
    User admin;
    admin.username = readRequired("Admin username: ");
    admin.password = readRequired("Admin password: ");
    admin.role = Role::Admin;
    admin.doctorId = 0;
    users.push_back(admin);
    std::cout << "Admin account created. Please sign in.\n";
    return true;
}

bool login() {
    const std::string username = readRequired("Username: ");
    const std::string password = readRequired("Password: ");
    const int index = findUser(username);
    if (index < 0 || users[index].password != password) {
        std::cout << "Invalid username or password.\n";
        return false;
    }
    std::cout << "Signed in as " << roleName(users[index].role) << ".\n";
    if (users[index].role == Role::Admin) adminMenu();
    else if (users[index].role == Role::Doctor) doctorMenu(users[index].doctorId);
    else financeMenu();
    return true;
}

int main() {
    std::cout << "========================================\n"
                 " Hospital Management System\n"
                 "========================================\n";
    while (std::cin.good()) {
        if (users.empty()) signUpAdmin();
        std::cout << "\n1 Sign in  0 Exit\n";
        const int choice = readInt("Choice: ", 0, 1);
        if (choice == 0) break;
        login();
    }
    std::cout << "Goodbye.\n";
    return 0;
}
