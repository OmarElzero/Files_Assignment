#include "FileManager.h"
#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>
using namespace std;

FileManager::FileManager(const string& doctorsFile, const string& appointmentsFile)
    : doctorsFilename(doctorsFile), appointmentsFilename(appointmentsFile),
      doctorsAvailListHeadFile("data/doctors_avail.dat"), 
      appointmentsAvailListHeadFile("data/appointments_avail.dat") {}

long FileManager::getAvailListHead(const string& headFile) {
    ifstream file(headFile, ios::binary);
    if (!file) {
        return -1; // No avail list yet
    }
    long head;
    file.read(reinterpret_cast<char*>(&head), sizeof(head));
    return file.gcount() == sizeof(head) ? head : -1;
}

void FileManager::setAvailListHead(const string& headFile, long head) {
    ofstream file(headFile, ios::binary | ios::trunc);
    file.write(reinterpret_cast<const char*>(&head), sizeof(head));
}

void FileManager::pushToAvailList(long offset, const string& dataFile, const string& headFile) {
    long currentHead = getAvailListHead(headFile);
    fstream file(dataFile, ios::in | ios::out | ios::binary);
    file.seekp(offset);
    file.put('*'); // Deletion marker
    file.write(reinterpret_cast<const char*>(&currentHead), sizeof(currentHead));
    setAvailListHead(headFile, offset);
}

long FileManager::popFromAvailList(const string& dataFile, const string& headFile) {
    long headOffset = getAvailListHead(headFile);
    if (headOffset == -1) {
        return -1; // Avail list is empty
    }

    fstream file(dataFile, ios::in | ios::out | ios::binary);
    file.seekg(headOffset + 1); // Move past deletion marker
    long nextAvail;
    file.read(reinterpret_cast<char*>(&nextAvail), sizeof(nextAvail));
    
    setAvailListHead(headFile, nextAvail);
    return headOffset;
}

long FileManager::writeDoctor(const Doctor& doctor) {
    long offset = popFromAvailList(doctorsFilename, doctorsAvailListHeadFile);
    fstream file(doctorsFilename, ios::in | ios::out | ios::binary | (offset == -1 ? ios::app : ios::out));

    if (offset == -1) {
        file.seekp(0, ios::end);
        offset = file.tellp();
    } else {
        file.seekp(offset);
    }
    
    string data = string(doctor.doctorId) + "|" + doctor.doctorName + "|" + doctor.address;
    short len = data.length();
    
    file.put(' '); // Space for marker
    file.write(reinterpret_cast<const char*>(&len), sizeof(len));
    file.write(data.c_str(), len);
    
    return offset;
}


long FileManager::writeAppointment(const Appointment& appointment) {
    long offset = popFromAvailList(appointmentsFilename, appointmentsAvailListHeadFile);
    fstream file(appointmentsFilename, ios::in | ios::out | ios::binary | (offset == -1 ? ios::app : ios::out));

    if (offset == -1) {
        file.seekp(0, ios::end);
        offset = file.tellp();
    } else {
        file.seekp(offset);
    }

    string data = string(appointment.appointmentId) + "|" + appointment.appointmentDate + "|" + appointment.doctorId;
    short len = data.length();
    
    file.put(' '); // Space for marker
    file.write(reinterpret_cast<const char*>(&len), sizeof(len));
    file.write(data.c_str(), len);
    
    return offset;
}


Doctor FileManager::readDoctor(long offset) {
    ifstream file(doctorsFilename, ios::binary);
    file.seekg(offset);
    
    Doctor doc;
    char marker;
    file.get(marker);

    if (marker == '*') {
        // This is a deleted record, handle appropriately
        strcpy(doc.doctorId, ""); // Empty doctor ID
        return doc;
    }

    short len;
    file.read(reinterpret_cast<char*>(&len), sizeof(len));
    
    vector<char> buffer(len + 1, '\0');
    file.read(buffer.data(), len);
    
    string data(buffer.data());
    size_t first_pipe = data.find('|');
    size_t second_pipe = data.find('|', first_pipe + 1);
    
    strcpy(doc.doctorId, data.substr(0, first_pipe).c_str());
    strcpy(doc.doctorName, data.substr(first_pipe + 1, second_pipe - first_pipe - 1).c_str());
    strcpy(doc.address, data.substr(second_pipe + 1).c_str());
    
    return doc;
}
    short len;

    file.get(marker);
    if (marker == '*') {
        strcpy(doc.doctorId, "DELETED");
        return doc;
    }

    file.read(reinterpret_cast<char*>(&len), sizeof(len));
    vector<char> buffer(len);
    file.read(buffer.data(), len);

    string data(buffer.begin(), buffer.end());
    size_t first_pipe = data.find('|');
    size_t second_pipe = data.find('|', first_pipe + 1);

    strcpy(doc.doctorId, data.substr(0, first_pipe).c_str());
    strcpy(doc.doctorName, data.substr(first_pipe + 1, second_pipe - first_pipe - 1).c_str());
    strcpy(doc.address, data.substr(second_pipe + 1).c_str());

    return doc;
}

Appointment FileManager::readAppointment(long offset) {
    ifstream file(appointmentsFilename, ios::binary);
    file.seekg(offset);
    
    Appointment app;
    char marker;
    short len;

    file.get(marker);
    if (marker == '*') {
        strcpy(app.appointmentId, "DELETED");
        return app;
    }
    
    file.read(reinterpret_cast<char*>(&len), sizeof(len));
    vector<char> buffer(len);
    file.read(buffer.data(), len);

    string data(buffer.begin(), buffer.end());
    size_t first_pipe = data.find('|');
    size_t second_pipe = data.find('|', first_pipe + 1);

    strcpy(app.appointmentId, data.substr(0, first_pipe).c_str());
    strcpy(app.appointmentDate, data.substr(first_pipe + 1, second_pipe - first_pipe - 1).c_str());
    strcpy(app.doctorId, data.substr(second_pipe + 1).c_str());

    return app;
}

void FileManager::deleteDoctor(long offset) {
    pushToAvailList(offset, doctorsFilename, doctorsAvailListHeadFile);
}

void FileManager::deleteAppointment(long offset) {
    pushToAvailList(offset, appointmentsFilename, appointmentsAvailListHeadFile);
}
