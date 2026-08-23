# Healthcare File Management System

A C++ course assignment implementing a healthcare records system built directly on top of binary files rather than a database — doctors and appointments are stored as fixed-length binary records with manual free-space (avail-list) reuse for deletions, and located via hand-built primary and secondary indexes with binary search. It's a practical demonstration of classic file-organization techniques: direct-access files, index structures, and deleted-space reclamation.

![Last Commit](https://img.shields.io/github/last-commit/OmarElzero/Files_Assignment)
![Top Language](https://img.shields.io/github/languages/top/OmarElzero/Files_Assignment)
![Repo Size](https://img.shields.io/github/repo-size/OmarElzero/Files_Assignment)

## Features

- **Console menu** to add, update, delete, and print doctors and appointments, plus a free-form "Write Query" option.
- **Binary record storage** (`FileManager`) — doctors and appointments are written as fixed-size structs directly to `data/doctors.dat` and `data/appointments.dat`; each write/read is addressed by byte offset.
- **Free-space reuse** — deleted record slots are pushed onto a per-file linked "avail list" (tracked via a head-pointer file) so future inserts reuse freed space instead of growing the file forever.
- **Primary indexes** (`doc_id_pk.idx`, `appt_id_pk.idx`) — sorted arrays of `{key, offset}` pairs enabling binary-search lookup by doctor ID or appointment ID.
- **Secondary indexes** (`doc_name_sk.idx`, `appt_doc_id_sk.idx`) — sorted arrays mapping a secondary key (doctor name, or a doctor's ID) to a list of matching primary keys, e.g. finding every appointment for a given doctor.
- **Seed data** — on first run, the program auto-populates 5 sample doctors and 10 sample appointments if the data files are empty.

## Tech Stack

- **C++11** (`std::array`, `std::map`, fixed-size char-array structs for binary layout stability)
- **GNU Make** for the build (`Makefile`)
- Raw **binary file I/O** (`<fstream>`) — no external database or serialization library

## Project Structure

- `src/main.cpp` — console menu and program entry point; wires up `FileManager` and `IndexManager` and seeds initial data.
- `src/Doctor.h` / `src/Appointment.h` — fixed-layout record structs (`char[]` fields for stable binary sizes).
- `src/FileManager.h/.cpp` — reads/writes doctor and appointment records by offset; manages the avail (free-space) list for each data file.
- `src/IndexManager.h/.cpp` — loads/saves primary and secondary index files; binary-search lookup by ID, name, or doctor ID (for appointments).
- `data/` — binary data and index files (`*.dat`, `*.idx`) produced/consumed at runtime.
- `Makefile` — builds `build/healthcare_system` from all `src/*.cpp` files.

## Architecture

```mermaid
classDiagram
    class Doctor {
        +char[16] doctorId
        +char[31] doctorName
        +char[31] address
    }
    class Appointment {
        +char[16] appointmentId
        +char[31] appointmentDate
        +char[16] doctorId
    }
    class FileManager {
        +writeDoctor(Doctor) long
        +writeAppointment(Appointment) long
        +readDoctor(long) Doctor
        +readAppointment(long) Appointment
        +deleteDoctor(long)
        +deleteAppointment(long)
        -pushToAvailList(long, file, headFile)
        -popFromAvailList(file, headFile) long
    }
    class IndexManager {
        +addDoctorIndex(id, name, offset)
        +addAppointmentIndex(id, doctorId, offset)
        +removeDoctorIndex(id, name)
        +removeAppointmentIndex(id, doctorId)
        +findDoctorById(id) long
        +findDoctorByName(name) long
        +findAppointmentById(id) long
        +findAppointmentsByDoctorId(id) vector~long~
        -binarySearchPrimary()
        -binarySearchSecondary()
    }
    class PrimaryIndex {
        +array~16~ key
        +long offset
    }
    class SecondaryIndex {
        +array~31~ key
        +vector~array~16~~ primaryKeys
    }

    FileManager ..> Doctor : reads/writes
    FileManager ..> Appointment : reads/writes
    IndexManager o-- PrimaryIndex
    IndexManager o-- SecondaryIndex
    IndexManager --> FileManager : offsets resolve records in
```

`main.cpp` drives both managers: `FileManager` is the source of truth for record bytes (with offset-based access and free-space reuse), while `IndexManager` maintains sorted, binary-searchable indexes that map keys to those offsets.

## Installation

Requires `g++` (C++11) and `make`.

```bash
make
```

## Usage

```bash
./build/healthcare_system
```

On first run the program seeds 5 sample doctors and 10 sample appointments into `data/`. Use the console menu to add, update, delete, or print doctor and appointment records.

To rebuild from scratch:

```bash
make clean
make
```

## Demo

No live demo is available for this project.

---

**Author:** OmarElzero · [GitHub](https://github.com/OmarElzero)

_Last updated: 2026-08-23_
