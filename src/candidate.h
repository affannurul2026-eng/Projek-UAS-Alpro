#ifndef CANDIDATE_H
#define CANDIDATE_H

#include <string>

struct Candidate {
    std::string id;
    std::string nama_fiktif;
    int urgency_level;
    int severity_level;
    int vulnerability_level;
    double waiting_minutes;
    int service_need_level;
    double resource_available_units;
    std::string status;
    std::string alasan_status;
    std::string note;
    std::string data_origin;
    int seed;
    double m1;
    double m2;
    double s;

    Candidate()
        : urgency_level(0), severity_level(0), vulnerability_level(0),
          waiting_minutes(0.0), service_need_level(0), resource_available_units(0.0),
          status("DATA_INCOMPLETE"), alasan_status(""), note(""), data_origin("SYNTHETIC"), seed(42),
          m1(0.0), m2(0.0), s(0.0) {}
};

#endif
