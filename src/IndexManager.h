#ifndef INDEX_MANAGER_H
#define INDEX_MANAGER_H

#include <vector>
#include <string>
#include <array>
#include <map>
using namespace std;

struct PrimaryIndex {
    array<char, 16> key;
    long offset;
};

struct SecondaryIndex {
    array<char, 31> key;
    vector<array<char, 16>> primaryKeys;
};

class IndexManager {
public:
    IndexManager(const string& doctorIdIndexFile, const string& doctorNameIndexFile,
                 const string& appointmentIdIndexFile, const string& appointmentDoctorIdIndexFile);
    ~IndexManager();

    void addDoctorIndex(const char* doctorId, const char* doctorName, long offset);
    void addAppointmentIndex(const char* appointmentId, const char* doctorId, long offset);

    void removeDoctorIndex(const char* doctorId, const char* doctorName);
    void removeAppointmentIndex(const char* appointmentId, const char* doctorId);

    long findDoctorById(const char* doctorId);
    vector<long> findAppointmentsByDoctorId(const char* doctorId);
    long findDoctorByName(const char* doctorName);
    long findAppointmentById(const char* appointmentId);

private:
    string doctorIdIndexFilename;
    string doctorNameIndexFilename;
    string appointmentIdIndexFilename;
    string appointmentDoctorIdIndexFilename;

    vector<PrimaryIndex> doctorIdIndex;
    vector<SecondaryIndex> doctorNameIndex;
    vector<PrimaryIndex> appointmentIdIndex;
    vector<SecondaryIndex> appointmentDoctorIdIndex;

    void loadIndexes();
    void saveIndexes();

    template<typename T>
    long binarySearchPrimary(const vector<T>& index, const char* key);

    template<typename T>
    int binarySearchSecondary(const vector<T>& index, const char* key);
};

#endif // INDEX_MANAGER_H
