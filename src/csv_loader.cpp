#include "csv_loader.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <cctype>

static std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        end--;
    }
    return s.substr(start, end - start);
}

static bool isInteger(const std::string& s) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[i] == '-' || s[i] == '+') i++;
    if (i >= s.size()) return false;
    for (; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}

static bool isNumber(const std::string& s) {
    if (s.empty()) return false;
    bool hasDigit = false;
    bool hasDot = false;
    size_t i = 0;
    if (s[i] == '-' || s[i] == '+') i++;
    for (; i < s.size(); ++i) {
        if (std::isdigit(static_cast<unsigned char>(s[i]))) {
            hasDigit = true;
        } else if (s[i] == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

static std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> cols;
    std::string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    cur += '"';
                    i++;
                } else {
                    inQuotes = false;
                }
            } else {
                cur += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                cols.push_back(trim(cur));
                cur.clear();
            } else {
                cur += ch;
            }
        }
    }
    cols.push_back(trim(cur));
    return cols;
}

std::string csvEscape(const std::string& field) {
    bool needQuotes = false;
    for (size_t i = 0; i < field.size(); ++i) {
        if (field[i] == ',' || field[i] == '"' || field[i] == '\n' || field[i] == '\r') {
            needQuotes = true;
            break;
        }
    }
    if (!needQuotes) return field;
    std::string out = "\"";
    for (size_t i = 0; i < field.size(); ++i) {
        if (field[i] == '"') out += '"';
        out += field[i];
    }
    out += "\"";
    return out;
}

static bool validateLevel(int v) {
    return v >= 0 && v <= 4;
}

LoadResult loadCsvToList(const std::string& path, LinkedList& list) {
    LoadResult res;
    std::ifstream in(path);
    if (!in) {
        res.ok = false;
        res.message = "Gagal membuka file: " + path;
        return res;
    }

    LinkedList temp;
    initList(temp);

    std::string line;
    int lineNo = 0;
    bool headerSeen = false;

    while (std::getline(in, line)) {
        lineNo++;
        std::string raw = trim(line);
        if (raw.empty()) {
            continue;
        }
        if (!headerSeen) {
            headerSeen = true;
            continue; // skip header
        }
        res.total_rows++;

        std::vector<std::string> cols = splitCsvLine(raw);
        if (cols.size() < 12) {
            res.ok = false;
            res.message = "Baris " + std::to_string(lineNo) + ": jumlah kolom kurang (" + std::to_string(cols.size()) + ")";
            clearList(temp);
            return res;
        }

        Candidate c;
        c.id = cols[0];
        c.nama_fiktif = cols[1];

        if (c.id.empty() || c.nama_fiktif.empty()) {
            res.ok = false;
            res.message = "Baris " + std::to_string(lineNo) + ": id/nama kosong (DATA_INCOMPLETE)";
            clearList(temp);
            return res;
        }

        if (!isInteger(cols[2]) || !isInteger(cols[3]) || !isInteger(cols[4]) || !isInteger(cols[6])) {
            res.ok = false;
            res.message = "Baris " + std::to_string(lineNo) + ": level harus integer";
            clearList(temp);
            return res;
        }
        if (!isNumber(cols[5]) || !isNumber(cols[7])) {
            res.ok = false;
            res.message = "Baris " + std::to_string(lineNo) + ": waiting/resource harus numerik";
            clearList(temp);
            return res;
        }

        c.urgency_level = std::stoi(cols[2]);
        c.severity_level = std::stoi(cols[3]);
        c.vulnerability_level = std::stoi(cols[4]);
        c.waiting_minutes = std::stod(cols[5]);
        c.service_need_level = std::stoi(cols[6]);
        c.resource_available_units = std::stod(cols[7]);
        c.status = cols[8].empty() ? "DATA_INCOMPLETE" : cols[8];
        c.note = cols[9];
        c.data_origin = cols[10];
        c.seed = isInteger(cols[11]) ? std::stoi(cols[11]) : 42;
        c.m1 = 0.0;
        c.m2 = 0.0;
        c.s = 0.0;
        c.alasan_status = "";

        if (!validateLevel(c.urgency_level) || !validateLevel(c.severity_level) ||
            !validateLevel(c.vulnerability_level) || !validateLevel(c.service_need_level)) {
            c.status = "INVALID";
            c.alasan_status = "level di luar 0-4";
        } else if (c.waiting_minutes < 0.0 || c.resource_available_units < 0.0) {
            c.status = "INVALID";
            c.alasan_status = "nilai negatif";
        } else {
            if (c.status != "VALID" && c.status != "DATA_INCOMPLETE" && c.status != "INVALID") {
                c.status = "INVALID";
                c.alasan_status = "status tidak dikenal";
            }
            if (c.status == "DATA_INCOMPLETE" && c.alasan_status.empty()) {
                c.alasan_status = "field tidak lengkap";
            }
        }

        if (findById(temp, c.id) != nullptr) {
            res.ok = false;
            res.message = "Baris " + std::to_string(lineNo) + ": ID duplikat " + c.id;
            clearList(temp);
            return res;
        }

        insertBack(temp, c);
        res.loaded++;
    }

    if (!headerSeen) {
        res.ok = false;
        res.message = "File kosong atau tidak memiliki header";
        clearList(temp);
        return res;
    }
    if (res.total_rows == 0) {
        res.ok = false;
        res.message = "File kosong (hanya header, tidak ada data)";
        clearList(temp);
        return res;
    }

    // transactional commit: replace active list only after all valid
    clearList(list);
    list.head = temp.head;
    temp.head = nullptr;

    res.ok = true;
    res.message = "OK";
    return res;
}

SaveResult saveListToCsv(const std::string& path, const LinkedList& list) {
    SaveResult res;
    std::ofstream out(path);
    if (!out) {
        res.ok = false;
        res.message = "Gagal membuka file untuk tulis: " + path;
        return res;
    }
    out << "id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,note,data_origin,seed\n";
    const Node* cur = list.head;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        out << csvEscape(c.id) << ','
            << csvEscape(c.nama_fiktif) << ','
            << c.urgency_level << ','
            << c.severity_level << ','
            << c.vulnerability_level << ','
            << c.waiting_minutes << ','
            << c.service_need_level << ','
            << c.resource_available_units << ','
            << csvEscape(c.status) << ','
            << csvEscape(c.note) << ','
            << csvEscape(c.data_origin) << ','
            << c.seed << "\n";
        if (!out) {
            res.ok = false;
            res.message = "Gagal menulis ke file: " + path;
            return res;
        }
        res.saved++;
        cur = cur->next;
    }
    out.flush();
    if (!out) {
        res.ok = false;
        res.message = "Gagal flush file: " + path;
        return res;
    }
    res.ok = true;
    res.message = "OK";
    return res;
}
