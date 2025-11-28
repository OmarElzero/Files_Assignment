#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <fstream>
#include <vector>
#include <string>
#include "Doctor.h"
#include "Appointment.h"

using namespace std;

class FileManager {
public:
    FileManager(const string& doctorsFile, const string& appointmentsFile);
    long writeDoctor(const Doctor& doctor);
    long writeAppointment(const Appointment& appointment);

    Doctor readDoctor(long offset);
    Appointment readAppointment(long offset);

    void deleteDoctor(long offset);
    void deleteAppointment(long offset);
private:
    string doctorsFilename;
    string appointmentsFilename;
    string doctorsAvailListHeadFile;
    string appointmentsAvailListHeadFile;

    long getAvailListHead(const string& headFile);
    void setAvailListHead(const string& headFile, long head);

    void pushToAvailList(long offset, const string& dataFile, const string& headFile);
    long popFromAvailList(const string& dataFile, const string& headFile);
};

#endif // FILE_MANAGER_H
