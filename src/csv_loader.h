#ifndef CSV_LOADER_H
#define CSV_LOADER_H

#include "linked_list.h"
#include <string>

struct LoadResult {
    bool ok;
    int total_rows;
    int loaded;
    int skipped;
    std::string message;
    LoadResult() : ok(false), total_rows(0), loaded(0), skipped(0), message("") {}
};

struct SaveResult {
    bool ok;
    int saved;
    std::string message;
    SaveResult() : ok(false), saved(0), message("") {}
};

std::string csvEscape(const std::string& field);
LoadResult loadCsvToList(const std::string& path, LinkedList& list);
SaveResult saveListToCsv(const std::string& path, const LinkedList& list);

#endif
