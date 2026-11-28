// Help desk ticket system: interactive session
// Reads one command per line from the keyboard (or from a file: ./helpdesk < commands.txt)
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "HelpDesk.h"
#include "FileIO.h"
#include "Reports.h"
#include "Simulation.h"

#ifdef _WIN32
#include <io.h>
#define STDIN_IS_TERMINAL() (_isatty(_fileno(stdin)) != 0)
#else
#include <unistd.h>
#define STDIN_IS_TERMINAL() (isatty(fileno(stdin)) != 0)
#endif

static const int CAPACITY = 100;   // tickets the line can hold

static std::string trim(const std::string& s) {
    size_t b = s.find_first_not_of(" \t\r");
    if (b == std::string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r");
    return s.substr(b, e - b + 1);
}

static bool toInt(const std::string& s, int& out) {
    std::string t = trim(s);
    if (t.empty() || t.size() > 9) return false;
    for (char c : t) {
        if (c < '0' || c > '9') return false;
    }
    out = std::stoi(t);
    return true;
}

static std::vector<std::string> splitCommas(const std::string& s) {
    std::vector<std::string> parts;
    std::stringstream ss(s);
    std::string part;
    while (std::getline(ss, part, ',')) parts.push_back(trim(part));
    return parts;
}

static void printHelp() {
    std::cout
        << "Commands:\n"
        << "  add NAME, CATEGORY, MINUTES   add a ticket at the rear (e.g. add Ana Ruiz, Wi-Fi, 15)\n"
        << "  serve                         serve the ticket at the front\n"
        << "  print                         waiting tickets front to rear, with total minutes\n"
        << "  search id ID                  position and estimated wait of a ticket\n"
        << "  search name TEXT              same, for every ticket whose name contains TEXT\n"
        << "  cancel ID                     remove a ticket from anywhere in the line\n"
        << "  undo                          reverse the last add, serve or cancel\n"
        << "  served                        tickets served so far\n"
        << "  load FILE                     replace the line with the tickets in a CSV file\n"
        << "  save FILE                     write the waiting tickets to a CSV file\n"
        << "  simulate FILE [AGENTS]        serve a whole day from a CSV file (default: 1 and 2 agents)\n"
        << "  help                          this list\n"
        << "  quit                          exit\n";
}

int main() {
    HelpDesk desk(CAPACITY);
    const bool echo = !STDIN_IS_TERMINAL();   // show the commands when they come from a file

    std::cout << "Help Desk Ticket System. Type 'help' for the commands.\n";
    std::string line;
    while (true) {
        std::cout << "\n> " << std::flush;
        if (!std::getline(std::cin, line)) break;
        line = trim(line);
        if (echo) std::cout << line << "\n";
        if (line.empty()) continue;

        std::istringstream in(line);
        std::string cmd;
        in >> cmd;
        std::string rest;
        std::getline(in, rest);
        rest = trim(rest);

        if (cmd == "quit" || cmd == "exit") {
            break;

        } else if (cmd == "help") {
            printHelp();

        } else if (cmd == "add") {
            std::vector<std::string> p = splitCommas(rest);
            int minutes = 0;
            if (p.size() != 3 || p[0].empty() || !toInt(p[2], minutes) || minutes <= 0) {
                std::cout << "Usage: add NAME, CATEGORY, MINUTES   (minutes must be a whole number > 0)\n";
                continue;
            }
            int id = desk.addTicket(p[0], p[1], minutes);
            if (id < 0) {
                std::cout << "The queue is full (" << CAPACITY << " tickets). Serve someone first.\n";
            } else {
                SearchHit hit;
                searchById(desk.queue(), id, hit);
                std::cout << "Added ";
                printHit(std::cout, hit);
            }

        } else if (cmd == "serve") {
            Ticket t;
            if (desk.serveNext(t)) {
                std::cout << "Served " << t.toString() << ". "
                          << desk.queue().size() << " still waiting.\n";
            } else {
                std::cout << "Nobody is waiting.\n";
            }

        } else if (cmd == "print") {
            printQueue(std::cout, desk.queue());

        } else if (cmd == "search") {
            std::istringstream r(rest);
            std::string kind;
            r >> kind;
            std::string value;
            std::getline(r, value);
            value = trim(value);
            if (kind == "id") {
                int id;
                SearchHit hit;
                if (!toInt(value, id)) {
                    std::cout << "Usage: search id ID\n";
                } else if (searchById(desk.queue(), id, hit)) {
                    printHit(std::cout, hit);
                } else {
                    std::cout << "No waiting ticket has id " << id << ".\n";
                }
            } else if (kind == "name" && !value.empty()) {
                std::vector<SearchHit> hits = searchByName(desk.queue(), value);
                if (hits.empty()) std::cout << "No waiting ticket matches \"" << value << "\".\n";
                for (const SearchHit& h : hits) printHit(std::cout, h);
            } else {
                std::cout << "Usage: search id ID   or   search name TEXT\n";
            }

        } else if (cmd == "cancel") {
            int id;
            Ticket t;
            if (!toInt(rest, id)) {
                std::cout << "Usage: cancel ID\n";
            } else {
                int pos = desk.queue().findById(id);
                if (desk.cancelTicket(id, t)) {
                    std::cout << "Cancelled " << t.toString() << " (was at position "
                              << (pos + 1) << ").\n";
                } else {
                    std::cout << "No waiting ticket has id " << id << ".\n";
                }
            }

        } else if (cmd == "undo") {
            std::string msg;
            desk.undo(msg);
            std::cout << msg << "\n";

        } else if (cmd == "served") {
            printServed(std::cout, desk);

        } else if (cmd == "load") {
            if (rest.empty()) { std::cout << "Usage: load FILE\n"; continue; }
            TicketQueue q(CAPACITY);
            LoadReport rep;
            if (!loadCSV(rest, q, rep, CAPACITY)) {
                std::cout << "Could not open " << rest << ".\n";
                continue;
            }
            desk.replaceQueue(q);
            std::cout << "Loaded " << rep.loaded << " tickets from " << rest;
            if (rep.skipped > 0) std::cout << " (" << rep.skipped << " bad lines skipped)";
            std::cout << ". Undo history cleared; next id is " << desk.nextId() << ".\n";
            if (rep.tooMany) std::cout << "Warning: the file has more than " << CAPACITY
                                       << " tickets; only the first " << CAPACITY << " were loaded.\n";

        } else if (cmd == "save") {
            if (rest.empty()) { std::cout << "Usage: save FILE\n"; continue; }
            if (saveCSV(rest, desk.queue())) {
                std::cout << "Saved " << desk.queue().size() << " waiting tickets to " << rest << ".\n";
            } else {
                std::cout << "Could not write " << rest << ".\n";
            }

        } else if (cmd == "simulate") {
            std::istringstream r(rest);
            std::string file;
            r >> file;
            std::vector<int> agents;
            int a;
            while (r >> a) agents.push_back(a);
            if (file.empty() || !r.eof()) {
                std::cout << "Usage: simulate FILE [AGENTS ...]\n";
                continue;
            }
            if (agents.empty()) agents = {1, 2};
            bool badAgents = false;
            for (int n : agents) {
                if (n < 1) badAgents = true;
            }
            if (badAgents) {
                std::cout << "The number of agents must be 1 or more.\n";
                continue;
            }

            TicketQueue day(1000);
            LoadReport rep;
            if (!loadCSV(file, day, rep, 1000)) {
                std::cout << "Could not open " << file << ".\n";
                continue;
            }
            std::vector<SimResult> results;
            for (int n : agents) results.push_back(simulate(day, n));
            std::cout << "Simulated " << rep.loaded << " tickets from " << file
                      << " (first come, first served):\n";
            printSimulation(std::cout, agents, results);

        } else {
            std::cout << "Unknown command \"" << cmd << "\". Type 'help' for the commands.\n";
        }
    }
    std::cout << "Bye.\n";
    return 0;
}
