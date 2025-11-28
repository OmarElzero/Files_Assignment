#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include <string>

struct Appointment {
    char appointmentId[16];
    char appointmentDate[31];
    char doctorId[16];
};

#endif // APPOINTMENT_H
