#include "FileIO.h"
#include <fstream>
#include <vector>

bool loadCSV(const std::string& path, TicketQueue& out, LoadReport& report, int capacity) {
    std::ifstream in(path);
    if (!in) return false;

    report = LoadReport();
    TicketQueue fresh(capacity);
    std::vector<int> seenIds;
    std::string line;
    bool first = true;

    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.find_first_not_of(" \t") == std::string::npos) continue;   // blank line
        if (first) {
            first = false;
            if (line.rfind("id,", 0) == 0) continue;   // header
        }

        Ticket t;
        bool ok = Ticket::fromCSV(line, t);
        for (int i = 0; ok && i < static_cast<int>(seenIds.size()); ++i) {
            if (seenIds[i] == t.getId()) ok = false;   // repeated id
        }
        if (!ok) {
            ++report.skipped;
            continue;
        }
        if (!fresh.enqueue(t)) {
            report.tooMany = true;
            break;
        }
        seenIds.push_back(t.getId());
        ++report.loaded;
    }

    out = fresh;
    return true;
}

bool saveCSV(const std::string& path, const TicketQueue& q) {
    std::ofstream file(path);
    if (!file) return false;
    file << "id,name,category,minutes,arrival\n";
    for (int i = 0; i < q.size(); ++i) {
        file << q.at(i).toCSV() << "\n";
    }
    return static_cast<bool>(file);
}
