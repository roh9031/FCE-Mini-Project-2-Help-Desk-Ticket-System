#include "Reports.h"
#include <cctype>
#include <iomanip>

static std::string lower(const std::string& s) {
    std::string out = s;
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

bool searchById(const TicketQueue& q, int id, SearchHit& hit) {
    int pos = q.findById(id);
    if (pos < 0) return false;
    hit.position = pos;
    hit.wait = q.waitBefore(pos);
    hit.ticket = q.at(pos);
    return true;
}

std::vector<SearchHit> searchByName(const TicketQueue& q, const std::string& text) {
    std::vector<SearchHit> hits;
    std::string key = lower(text);
    if (key.empty()) return hits;

    int wait = 0;   // running sum, so the whole search is one pass over the line
    for (int pos = 0; pos < q.size(); ++pos) {
        const Ticket& t = q.at(pos);
        if (lower(t.getName()).find(key) != std::string::npos) {
            SearchHit h;
            h.position = pos;
            h.wait = wait;
            h.ticket = t;
            hits.push_back(h);
        }
        wait += t.getMinutes();
    }
    return hits;
}

void printQueue(std::ostream& os, const TicketQueue& q) {
    if (q.isEmpty()) {
        os << "The queue is empty.\n";
        return;
    }
    os << std::left
       << std::setw(5) << "Pos" << std::setw(6) << "ID" << std::setw(20) << "Name"
       << std::setw(11) << "Category" << std::right << std::setw(5) << "Min"
       << std::setw(7) << "Wait" << "\n";
    int wait = 0;
    for (int pos = 0; pos < q.size(); ++pos) {
        const Ticket& t = q.at(pos);
        os << std::left
           << std::setw(5) << (pos + 1) << std::setw(6) << ("#" + std::to_string(t.getId()))
           << std::setw(20) << t.getName() << std::setw(11) << t.getCategory()
           << std::right << std::setw(5) << t.getMinutes() << std::setw(7) << wait << "\n";
        wait += t.getMinutes();
    }
    os << q.size() << (q.size() == 1 ? " ticket" : " tickets") << " waiting, "
       << q.totalMinutes() << " minutes of work in total.\n";
}

void printHit(std::ostream& os, const SearchHit& hit) {
    os << hit.ticket.toString() << "  ->  position " << (hit.position + 1)
       << ", estimated wait " << hit.wait << " min\n";
}

void printServed(std::ostream& os, const HelpDesk& desk) {
    if (desk.servedCount() == 0) {
        os << "No tickets served yet.\n";
        return;
    }
    int total = 0;
    for (int i = 0; i < desk.servedCount(); ++i) {
        os << (i + 1) << ". " << desk.servedAt(i).toString() << "\n";
        total += desk.servedAt(i).getMinutes();
    }
    os << desk.servedCount() << " served, " << total << " minutes of work.\n";
}

void printSimulation(std::ostream& os, const std::vector<int>& agents,
                     const std::vector<SimResult>& results) {
    os << std::left << std::setw(8) << "Agents" << std::right << std::setw(8) << "Served"
       << std::setw(14) << "Average wait" << std::setw(14) << "Longest wait" << "\n";
    for (size_t i = 0; i < agents.size() && i < results.size(); ++i) {
        os << std::left << std::setw(8) << agents[i] << std::right
           << std::setw(8) << results[i].served
           << std::setw(10) << std::fixed << std::setprecision(2) << results[i].averageWait << " min"
           << std::setw(10) << results[i].longestWait << " min" << "\n";
    }
    os.unsetf(std::ios::fixed);
    os << std::setprecision(6);
}
