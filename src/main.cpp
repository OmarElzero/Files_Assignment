#include <iostream>
#include "Doctor.h"
#include "Appointment.h"
#include "FileManager.h"
#include "IndexManager.h"
#include <fstream>
using namespace std;

void showMainMenu() {
    cout << "\nHealthcare Management System\n";
    cout << "1. Add New Doctor\n";
    cout << "2. Add New Appointment\n";
    cout << "3. Update Doctor Name\n";
    cout << "4. Update Appointment Date\n";
    cout << "5. Delete Appointment\n";
    cout << "6. Delete Doctor\n";
    cout << "7. Print Doctor Info\n";
    cout << "8. Print Appointment Info\n";
    cout << "9. Write Query\n";
    cout << "10. Exit\n";
    cout << "Enter your choice: ";
}

void populateInitialData(FileManager& fm, IndexManager& im) {
    ifstream docFile("data/doctors.dat", ios::ate);
    if (docFile.tellg() == 0) {
        Doctor doctors[] = {
            {"D01", "Dr. Smith", "123 Main St"},
            {"D02", "Dr. Jones", "456 Oak Ave"},
            {"D03", "Dr. Williams", "789 Pine Ln"},
            {"D04", "Dr. Brown", "101 Maple Dr"},
            {"D05", "Dr. Davis", "212 Birch Rd"}
        };
        for (const auto& doc : doctors) {
            long offset = fm.writeDoctor(doc);
            im.addDoctorIndex(doc.doctorId, doc.doctorName, offset);
        }
    }

    ifstream apptFile("data/appointments.dat", ios::ate);
    if (apptFile.tellg() == 0) {
        Appointment appointments[] = {
            {"A01", "2025-12-01", "D01"},
            {"A02", "2025-12-01", "D02"},
            {"A03", "2025-12-02", "D01"},
            {"A04", "2025-12-02", "D03"},
            {"A05", "2025-12-03", "D04"},
            {"A06", "2025-12-03", "D05"},
            {"A07", "2025-12-04", "D02"},
            {"A08", "2025-12-04", "D03"},
            {"A09", "2025-12-05", "D01"},
            {"A10", "2025-12-05", "D05"}
        };
        for (const auto& appt : appointments) {
            long offset = fm.writeAppointment(appt);
            im.addAppointmentIndex(appt.appointmentId, appt.doctorId, offset);
        }
    }
}

int main() {
    FileManager fileManager("data/doctors.dat", "data/appointments.dat");
    IndexManager indexManager("data/doc_id_pk.idx", "data/doc_name_sk.idx", "data/appt_id_pk.idx", "data/appt_doc_id_sk.idx");
    
    populateInitialData(fileManager, indexManager);

    int choice;
    do {
        showMainMenu();
        cin >> choice;
        switch (choice) {
            case 1: {
                Doctor newDoctor;
                cout << "Enter Doctor ID: ";
                cin >> newDoctor.doctorId;
                cout << "Enter Doctor Name: ";
                cin.ignore();
                cin.getline(newDoctor.doctorName, 31);
                cout << "Enter Address: ";
                cin.getline(newDoctor.address, 31);
                long offset = fileManager.writeDoctor(newDoctor);
                indexManager.addDoctorIndex(newDoctor.doctorId, newDoctor.doctorName, offset);
                break;
            }
            case 2: {
                Appointment newAppointment;
                cout << "Enter Appointment ID: ";
                cin >> newAppointment.appointmentId;
                cout << "Enter Appointment Date (YYYY-MM-DD): ";
                cin >> newAppointment.appointmentDate;
                cout << "Enter Doctor ID: ";
                cin >> newAppointment.doctorId;
                long offset = fileManager.writeAppointment(newAppointment);
                indexManager.addAppointmentIndex(newAppointment.appointmentId, newAppointment.doctorId, offset);
                break;
            }
            case 3: {
                char doctorId[16];
                cout << "Enter Doctor ID to update: ";
                cin >> doctorId;
                long offset = indexManager.findDoctorById(doctorId);
                if (offset != -1) {
                    Doctor doc = fileManager.readDoctor(offset);
                    cout << "Enter new Doctor Name: ";
                    cin.ignore();
                    cin.getline(doc.doctorName, 31);
                    fileManager.writeDoctor(doc); 
                } else {
                    cout << "Doctor not found.\n";
                }
                break;
            }
            case 4: {
                char apptId[16];
                cout << "Enter Appointment ID to update: ";
                cin >> apptId;
                long offset = indexManager.findAppointmentById(apptId);
                if (offset != -1) {
                    Appointment appt = fileManager.readAppointment(offset);
                    cout << "Enter new Appointment Date: ";
                    cin >> appt.appointmentDate;
                    fileManager.writeAppointment(appt); 
                } else {
                    cout << "Appointment not found.\n";
                }
                break;
            }
            case 5: { 
                char apptId[16];
                cout << "Enter Appointment ID to delete: ";
                cin >> apptId;
                long offset = indexManager.findAppointmentById(apptId);
                if (offset != -1) {
                    Appointment appt = fileManager.readAppointment(offset);
                    fileManager.deleteAppointment(offset);
                    indexManager.removeAppointmentIndex(appt.appointmentId, appt.doctorId);
                    cout << "Appointment deleted.\n";
                } else {
                    cout << "Appointment not found.\n";
                }
                break;
            }
            case 6: { 
                char doctorId[16];
                cout << "Enter Doctor ID to delete: ";
                cin >> doctorId;
                long offset = indexManager.findDoctorById(doctorId);
                if (offset != -1) {
                    Doctor doc = fileManager.readDoctor(offset);
                    fileManager.deleteDoctor(offset);
                    indexManager.removeDoctorIndex(doc.doctorId, doc.doctorName);
                    cout << "Doctor deleted.\n";
                } else {
                    cout << "Doctor not found.\n";
                }
                break;
            }
            case 7:
                // Print Doctor Info
                break;
            case 8:
                // Print Appointment Info
                break;
            case 9:
                // Write Query
                break;
            case 10:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 10);
    return 0;
}
