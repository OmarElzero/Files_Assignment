#include "IndexManager.h"
#include <fstream>
#include <algorithm>
#include <cstring>
using namespace std;

IndexManager::IndexManager(const string& doctorIdIndexFile, const string& doctorNameIndexFile,
                           const string& appointmentIdIndexFile, const string& appointmentDoctorIdIndexFile)
    : doctorIdIndexFilename(doctorIdIndexFile), doctorNameIndexFilename(doctorNameIndexFile),
      appointmentIdIndexFilename(appointmentIdIndexFile), appointmentDoctorIdIndexFilename(appointmentDoctorIdIndexFile) {
    loadIndexes();
}

IndexManager::~IndexManager() {
    saveIndexes();
}

void IndexManager::loadIndexes() {
    ifstream docIdFile(doctorIdIndexFilename, ios::binary);
    if (docIdFile) {
        docIdFile.seekg(0, ios::end);
        size_t size = docIdFile.tellg();
        docIdFile.seekg(0, ios::beg);
        if (size > 0) {
            doctorIdIndex.resize(size / sizeof(PrimaryIndex));
            docIdFile.read(reinterpret_cast<char*>(doctorIdIndex.data()), size);
        }
    }

    ifstream docNameFile(doctorNameIndexFilename, ios::binary);
    if (docNameFile) {
        SecondaryIndex temp;
        while (docNameFile.read(reinterpret_cast<char*>(&temp.key), sizeof(temp.key))) {
            size_t count;
            docNameFile.read(reinterpret_cast<char*>(&count), sizeof(count));
            temp.primaryKeys.resize(count);
            docNameFile.read(reinterpret_cast<char*>(temp.primaryKeys.data()), count * sizeof(array<char, 16>));
            doctorNameIndex.push_back(temp);
        }
    }

    ifstream apptIdFile(appointmentIdIndexFilename, ios::binary);
    if (apptIdFile) {
        apptIdFile.seekg(0, ios::end);
        size_t size = apptIdFile.tellg();
        apptIdFile.seekg(0, ios::beg);
        if (size > 0) {
            appointmentIdIndex.resize(size / sizeof(PrimaryIndex));
            apptIdFile.read(reinterpret_cast<char*>(appointmentIdIndex.data()), size);
        }
    }

    ifstream apptDocIdFile(appointmentDoctorIdIndexFilename, ios::binary);
    if (apptDocIdFile) {
        SecondaryIndex temp;
        while (apptDocIdFile.read(reinterpret_cast<char*>(&temp.key), sizeof(temp.key))) {
            size_t count;
            apptDocIdFile.read(reinterpret_cast<char*>(&count), sizeof(count));
            temp.primaryKeys.resize(count);
            apptDocIdFile.read(reinterpret_cast<char*>(temp.primaryKeys.data()), count * sizeof(array<char, 16>));
            appointmentDoctorIdIndex.push_back(temp);
        }
    }
}

void IndexManager::saveIndexes() {
    ofstream docIdFile(doctorIdIndexFilename, ios::binary | ios::trunc);
    if (!doctorIdIndex.empty()) {
        docIdFile.write(reinterpret_cast<const char*>(doctorIdIndex.data()), doctorIdIndex.size() * sizeof(PrimaryIndex));
    }

    ofstream docNameFile(doctorNameIndexFilename, ios::binary | ios::trunc);
    for (const auto& index : doctorNameIndex) {
        docNameFile.write(reinterpret_cast<const char*>(&index.key), sizeof(index.key));
        size_t count = index.primaryKeys.size();
        docNameFile.write(reinterpret_cast<const char*>(&count), sizeof(count));
        docNameFile.write(reinterpret_cast<const char*>(index.primaryKeys.data()), count * sizeof(array<char, 16>));
    }

    ofstream apptIdFile(appointmentIdIndexFilename, ios::binary | ios::trunc);
    if (!appointmentIdIndex.empty()) {
        apptIdFile.write(reinterpret_cast<const char*>(appointmentIdIndex.data()), appointmentIdIndex.size() * sizeof(PrimaryIndex));
    }

    ofstream apptDocIdFile(appointmentDoctorIdIndexFilename, ios::binary | ios::trunc);
    for (const auto& index : appointmentDoctorIdIndex) {
        apptDocIdFile.write(reinterpret_cast<const char*>(&index.key), sizeof(index.key));
        size_t count = index.primaryKeys.size();
        apptDocIdFile.write(reinterpret_cast<const char*>(&count), sizeof(count));
        apptDocIdFile.write(reinterpret_cast<const char*>(index.primaryKeys.data()), count * sizeof(array<char, 16>));
    }
}

void IndexManager::addDoctorIndex(const char* doctorId, const char* doctorName, long offset) {
    // Add to primary index
    PrimaryIndex docIdEntry;
    strcpy(docIdEntry.key.data(), doctorId);
    docIdEntry.offset = offset;
    doctorIdIndex.push_back(docIdEntry);
    sort(doctorIdIndex.begin(), doctorIdIndex.end(), [](const PrimaryIndex& a, const PrimaryIndex& b) {
        return strcmp(a.key.data(), b.key.data()) < 0;
    });

    // Add to secondary index
    int nameIndex = binarySearchSecondary(doctorNameIndex, doctorName);
    if (nameIndex != -1) {
        doctorNameIndex[nameIndex].primaryKeys.emplace_back();
        strcpy(doctorNameIndex[nameIndex].primaryKeys.back().data(), doctorId);
    } else {
        SecondaryIndex docNameEntry;
        strcpy(docNameEntry.key.data(), doctorName);
        docNameEntry.primaryKeys.emplace_back();
        strcpy(docNameEntry.primaryKeys.back().data(), doctorId);
        doctorNameIndex.push_back(docNameEntry);
        sort(doctorNameIndex.begin(), doctorNameIndex.end(), [](const SecondaryIndex& a, const SecondaryIndex& b) {
            return strcmp(a.key.data(), b.key.data()) < 0;
        });
    }
}


void IndexManager::addAppointmentIndex(const char* appointmentId, const char* doctorId, long offset) {
    // Add to primary index
    PrimaryIndex apptIdEntry;
    strcpy(apptIdEntry.key.data(), appointmentId);
    apptIdEntry.offset = offset;
    appointmentIdIndex.push_back(apptIdEntry);
    sort(appointmentIdIndex.begin(), appointmentIdIndex.end(), [](const PrimaryIndex& a, const PrimaryIndex& b) {
        return strcmp(a.key.data(), b.key.data()) < 0;
    });

    // Add to secondary index
    int docIdSecondaryIndex = binarySearchSecondary(appointmentDoctorIdIndex, doctorId);
    if (docIdSecondaryIndex != -1) {
        appointmentDoctorIdIndex[docIdSecondaryIndex].primaryKeys.emplace_back();
        strcpy(appointmentDoctorIdIndex[docIdSecondaryIndex].primaryKeys.back().data(), appointmentId);
    } else {
        SecondaryIndex apptDocIdEntry;
        strcpy(apptDocIdEntry.key.data(), doctorId);
        apptDocIdEntry.primaryKeys.emplace_back();
        strcpy(apptDocIdEntry.primaryKeys.back().data(), appointmentId);
        appointmentDoctorIdIndex.push_back(apptDocIdEntry);
        sort(appointmentDoctorIdIndex.begin(), appointmentDoctorIdIndex.end(), [](const SecondaryIndex& a, const SecondaryIndex& b) {
            return strcmp(a.key.data(), b.key.data()) < 0;
        });
    }
}

long IndexManager::findDoctorById(const char* doctorId) {
    return binarySearchPrimary(doctorIdIndex, doctorId);
}

vector<long> IndexManager::findAppointmentsByDoctorId(const char* doctorId) {
    int index = binarySearchSecondary(appointmentDoctorIdIndex, doctorId);
    if (index != -1) {
        vector<long> offsets;
        for (const auto& pk : appointmentDoctorIdIndex[index].primaryKeys) {
            offsets.push_back(findAppointmentById(pk.data()));
        }
        return offsets;
    }
    return {};
}

long IndexManager::findDoctorByName(const char* doctorName) {
    int index = binarySearchSecondary(doctorNameIndex, doctorName);
    if (index != -1 && !doctorNameIndex[index].primaryKeys.empty()) {
        // This assignment assumes one doctor per name for simplicity
        return findDoctorById(doctorNameIndex[index].primaryKeys[0].data());
    }
    return -1;
}

long IndexManager::findAppointmentById(const char* appointmentId) {
    return binarySearchPrimary(appointmentIdIndex, appointmentId);
}

void IndexManager::removeDoctorIndex(const char* doctorId, const char* doctorName) {
    // Remove from primary index
    doctorIdIndex.erase(remove_if(doctorIdIndex.begin(), doctorIdIndex.end(), [&](const PrimaryIndex& entry) {
        return strcmp(entry.key.data(), doctorId) == 0;
    }), doctorIdIndex.end());

    // Remove from secondary index
    int nameIndex = binarySearchSecondary(doctorNameIndex, doctorName);
    if (nameIndex != -1) {
        auto& pks = doctorNameIndex[nameIndex].primaryKeys;
        pks.erase(remove_if(pks.begin(), pks.end(), [&](const array<char,16>& pk) {
            return strcmp(pk.data(), doctorId) == 0;
        }), pks.end());
        if (pks.empty()) {
            doctorNameIndex.erase(doctorNameIndex.begin() + nameIndex);
        }
    }
}

void IndexManager::removeAppointmentIndex(const char* appointmentId, const char* doctorId) {
    // Remove from primary index
    appointmentIdIndex.erase(remove_if(appointmentIdIndex.begin(), appointmentIdIndex.end(), [&](const PrimaryIndex& entry) {
        return strcmp(entry.key.data(), appointmentId) == 0;
    }), appointmentIdIndex.end());

    // Remove from secondary index
    int docIdIndex = binarySearchSecondary(appointmentDoctorIdIndex, doctorId);
    if (docIdIndex != -1) {
        auto& pks = appointmentDoctorIdIndex[docIdIndex].primaryKeys;
        pks.erase(remove_if(pks.begin(), pks.end(), [&](const array<char,16>& pk) {
            return strcmp(pk.data(), appointmentId) == 0;
        }), pks.end());
        if (pks.empty()) {
            appointmentDoctorIdIndex.erase(appointmentDoctorIdIndex.begin() + docIdIndex);
        }
    }
}


template<typename T>
long IndexManager::binarySearchPrimary(const vector<T>& index, const char* key) {
    int l = 0, r = index.size() - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        int cmp = strcmp(index[mid].key.data(), key);
        if (cmp == 0) return index[mid].offset;
        if (cmp < 0) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}

template<typename T>
int IndexManager::binarySearchSecondary(const vector<T>& index, const char* key) {
    int l = 0, r = index.size() - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        int cmp = strcmp(index[mid].key.data(), key);
        if (cmp == 0) return mid;
        if (cmp < 0) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}
