#include "Ticket.h"
#include <vector>

Ticket::Ticket() : id_(0), minutes_(0), arrival_(0) {}

Ticket::Ticket(int id, const std::string& name, const std::string& category,
               int minutes, int arrival)
    : id_(id), name_(name), category_(category), minutes_(minutes), arrival_(arrival) {}

int Ticket::getId() const { return id_; }
std::string Ticket::getName() const { return name_; }
std::string Ticket::getCategory() const { return category_; }
int Ticket::getMinutes() const { return minutes_; }
int Ticket::getArrival() const { return arrival_; }

// Quote a field only if it needs it; a quote inside becomes two quotes
static std::string csvField(const std::string& s) {
    if (s.find_first_of(",\"") == std::string::npos) return s;
    std::string out = "\"";
    for (char c : s) {
        if (c == '"') out += "\"\"";
        else out += c;
    }
    out += "\"";
    return out;
}

std::string Ticket::toCSV() const {
    return std::to_string(id_) + "," + csvField(name_) + "," + csvField(category_) + "," +
           std::to_string(minutes_) + "," + std::to_string(arrival_);
}

// Split a CSV line; commas inside double quotes do not split, "" inside quotes is one quote
static std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                current += '"';   // escaped quote
                ++i;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == ',' && !inQuotes) {
            fields.push_back(current);
            current.clear();
        } else if (c != '\r') {   // ignore Windows line endings
            current += c;
        }
    }
    fields.push_back(current);
    return fields;
}

static std::string trim(const std::string& s) {
    size_t b = s.find_first_not_of(" \t");
    if (b == std::string::npos) return "";
    size_t e = s.find_last_not_of(" \t");
    return s.substr(b, e - b + 1);
}

// Whole number only: "12" ok, "12a", "", "1.5" rejected
static bool toInt(const std::string& s, int& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    size_t i = (t[0] == '-' || t[0] == '+') ? 1 : 0;
    if (i == t.size()) return false;
    for (size_t k = i; k < t.size(); ++k) {
        if (t[k] < '0' || t[k] > '9') return false;
    }
    if (t.size() > 9) return false;   // keeps the value inside int
    out = std::stoi(t);
    return true;
}

bool Ticket::fromCSV(const std::string& line, Ticket& out) {
    std::vector<std::string> f = splitCSV(line);
    if (f.size() != 5) return false;

    int id, minutes, arrival;
    if (!toInt(f[0], id) || !toInt(f[3], minutes) || !toInt(f[4], arrival)) return false;
    std::string name = trim(f[1]);
    std::string category = trim(f[2]);
    if (id <= 0 || minutes <= 0 || arrival < 0 || name.empty()) return false;

    out = Ticket(id, name, category, minutes, arrival);
    return true;
}

std::string Ticket::toString() const {
    return "#" + std::to_string(id_) + "  " + name_ + "  [" + category_ + "]  " +
           std::to_string(minutes_) + " min";
}
