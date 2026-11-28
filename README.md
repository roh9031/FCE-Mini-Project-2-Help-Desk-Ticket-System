# helpdesk-queue-cpp

A university IT help desk ticket system in C++, built on our own queue and stack classes
(no `std::queue` / `std::stack`).

## Problem

A university IT help desk gets requests all day: password resets, broken printers, Wi-Fi
problems. The desk has three rules:

1. **First come, first served.** Tickets are handled in the order they arrive, so the waiting line
   is a **queue**.
2. **Mistakes can be undone.** An agent who adds the wrong ticket, serves one too early or cancels
   the wrong one can press `undo`, and the most recent action is reversed first. That is a
   **stack** of actions.
3. **The manager can look at the line any time.** They can print it, search for a ticket by id
   or student name (position in line and estimated wait), cancel a ticket from the middle without
   reordering everyone else, and load a day of tickets from a CSV file or save the line at closing.

Both structures are written from scratch on circular arrays (`TicketQueue`, `ActionStack`);
the program does not use `std::queue` or `std::stack`. A simulation then serves a whole day of
tickets with 1 and 2 agents to show how much a second agent cuts the waiting time.

## Class Design

| Class | Built on | Role |
|---|---|---|
| `Ticket` | — | One request: id, student name, category, minutes needed, arrival minute. |
| `TicketQueue` | **queue** (circular array, fixed capacity) | The waiting line, front to rear. |
| `ActionStack` | **stack** (circular array, fixed capacity) | Undo history of `Action { type, ticket, position }`. |
| `HelpDesk` | `TicketQueue` + `ActionStack` | Runs add / serve / cancel / undo and keeps the served list. |
| `Simulation` | `TicketQueue` | Serves a whole day with 1 or 2 agents and measures waiting times. |
| `FileIO` | `TicketQueue` | `loadCSV` / `saveCSV`: reads a day of tickets, writes the line at closing. |
| `Reports` | `TicketQueue` | `print`, `search id`, `search name` and the tables printed by the session. |

**Which operation uses which structure**

| Command | Queue | Stack |
|---|---|---|
| `add` | `enqueue` at the rear | push `Add` |
| `serve` | `dequeue` from the front | push `Serve` |
| `cancel id` | `findById` + `removeAt` (others keep their order) | push `Cancel` with the old position |
| `undo` | reverse the action: `removeRear` (add), `pushFront` (serve), `insertAt` old position (cancel) | `pop` |
| `print` | read front → rear, `totalMinutes` | — |
| `search id` / `search name` | `findById` / scan, `waitBefore(pos)` = estimated wait | — |
| `load` / `save` | rebuild / read the queue | `load` clears the history |
| `simulate` | `dequeue` a copy of the day in arrival order | — |

**Design notes**

- **Circular array queue.** `front_` and `count_` with `index(pos) = (front_ + pos) % capacity`,
  so enqueue, dequeue, `pushFront` and `removeRear` are O(1). `removeAt` / `insertAt` shift only
  the tickets behind the position, O(n), and keep everyone else's order.
- **Why undo is always safe.** Undo runs in reverse order, so when an action is undone the queue
  is exactly as it was right after that action: an added ticket is still at the rear, a served
  ticket is the newest in the served list, and a cancelled ticket's old position is valid again.
  Undoing an add also gives its id back, so the queue is restored exactly.
- **Full undo stack.** The stack is also a circular array. When it is full, a new action
  overwrites the oldest one, so the most recent actions can always be undone.
- **Load** replaces the queue, clears the undo history and sets the next id to the highest id + 1.

## Build and Run

You need a C++17 compiler (g++). Run every command from the repository's root folder.

**Repository layout**

```
helpdesk-queue-cpp/
├── src/
│   ├── Ticket.h / .cpp          one ticket and its CSV line
│   ├── TicketQueue.h / .cpp     circular array queue
│   ├── ActionStack.h / .cpp     circular array undo stack
│   ├── HelpDesk.h / .cpp        add / serve / cancel / undo
│   ├── FileIO.h / .cpp          load and save CSV
│   ├── Reports.h / .cpp         print and search
│   ├── Simulation.h / .cpp      1 and 2 agent day simulation
│   └── main.cpp                 interactive session
├── tests/                       one test program per class
├── data/day1.csv                a sample day of 30 tickets
├── tools/generate_tickets.py    makes more sample days
├── docs/
│   ├── session_commands.txt     commands for the full sample run
│   └── sample_output.txt        output of that run
└── README.md
```

**Build:**

```
g++ -std=c++17 -Wall -Wextra src/*.cpp -o helpdesk
```

**Run** (Git Bash, macOS or Linux):

```
./helpdesk
```

**Run** (Windows PowerShell):

```
.\helpdesk.exe
```

**Save a full run to a file** (feeds `docs/session_commands.txt` to the session; the commands are
echoed in the output when they come from a file):

```
./helpdesk < docs/session_commands.txt > docs/sample_output.txt                          # Git Bash
cmd /c "helpdesk.exe < docs\session_commands.txt > docs\sample_output.txt"                # PowerShell
```

### Session commands

| Command | What it does |
|---|---|
| `add NAME, CATEGORY, MINUTES` | Adds a ticket at the rear with the next id, e.g. `add Ana Ruiz, Wi-Fi, 15` |
| `serve` | Serves the ticket at the front |
| `print` | Waiting tickets front to rear, each one's wait, and the total minutes |
| `search id ID` | Position in line and estimated wait (minutes of everyone in front) |
| `search name TEXT` | Same, for every ticket whose name contains TEXT (upper/lower case ignored) |
| `cancel ID` | Removes a ticket from anywhere in the line; the others keep their order |
| `undo` | Reverses the last add, serve or cancel |
| `served` | Tickets served so far, in order |
| `load FILE` | Replaces the line with the tickets in a CSV file (clears the undo history) |
| `save FILE` | Writes the waiting tickets to a CSV file |
| `simulate FILE [AGENTS ...]` | Serves a whole day from a CSV file; default 1 and 2 agents |
| `help` / `quit` | Lists the commands / exits |

**CSV format** (header line optional): `id,name,category,minutes,arrival`, where `arrival` is
minutes after opening. A name with a comma is written in double quotes. When loading, lines with
a bad field (not a whole number, minutes ≤ 0, empty name) or a repeated id are skipped and counted.

### Tests

Each test program prints `all tests passed` or stops at the first failed `assert`.

```
g++ -std=c++17 tests/test_ticket.cpp     src/Ticket.cpp -o test_ticket
g++ -std=c++17 tests/test_queue.cpp      src/Ticket.cpp src/TicketQueue.cpp -o test_queue
g++ -std=c++17 tests/test_stack.cpp      src/Ticket.cpp src/ActionStack.cpp -o test_stack
g++ -std=c++17 tests/test_helpdesk.cpp   src/Ticket.cpp src/TicketQueue.cpp src/ActionStack.cpp src/HelpDesk.cpp -o test_helpdesk
g++ -std=c++17 tests/test_fileio.cpp     src/Ticket.cpp src/TicketQueue.cpp src/ActionStack.cpp src/HelpDesk.cpp src/FileIO.cpp -o test_fileio
g++ -std=c++17 tests/test_reports.cpp    src/Ticket.cpp src/TicketQueue.cpp src/ActionStack.cpp src/HelpDesk.cpp src/Reports.cpp -o test_reports
g++ -std=c++17 tests/test_simulation.cpp src/Ticket.cpp src/TicketQueue.cpp src/Simulation.cpp -o test_simulation
```

| Test program | What it checks |
|---|---|
| `test_ticket` | Constructors, getters, CSV write/read round trip (commas and quotes in names), 14 kinds of bad line |
| `test_queue` | Empty, one element, full and wrapped-around queue; `removeAt` / `insertAt` at front, middle, rear |
| `test_stack` | Empty, one element, full stack (oldest action dropped), LIFO order |
| `test_helpdesk` | add / serve / cancel at front, middle and rear; undo of each; three undos restore the queue (M3) |
| `test_fileio` | Save then load gives the same queue; missing file; header, blank, bad and repeated-id lines; full queue; `data/day1.csv` loads 30 tickets in arrival order |
| `test_reports` | `search id` / `search name` positions and waits (also after wrap-around); `print` order and totals |
| `test_simulation` | Hand-checked days for 1 and 2 agents; idle agent; 2 agents never worse than 1 |

`test_fileio` reads `data/day1.csv`, so run it from the repository's root folder.

### Sample data

`data/day1.csv` is a fake day of 30 tickets made by `tools/generate_tickets.py`
(`python tools/generate_tickets.py -n 40 -s 7 -o data/day2.csv` makes another one).

## Sample Session

```
> add Ana Ruiz, Wi-Fi, 15
Added #1  Ana Ruiz  [Wi-Fi]  15 min  ->  position 1, estimated wait 0 min

> add Ben Ortiz, Printer, 25
Added #2  Ben Ortiz  [Printer]  25 min  ->  position 2, estimated wait 15 min

> add Chen Wu, Password, 5
Added #3  Chen Wu  [Password]  5 min  ->  position 3, estimated wait 40 min

> add Ana Lopez, Email, 10
Added #4  Ana Lopez  [Email]  10 min  ->  position 4, estimated wait 45 min

> print
Pos  ID    Name                Category     Min   Wait
1    #1    Ana Ruiz            Wi-Fi         15      0
2    #2    Ben Ortiz           Printer       25     15
3    #3    Chen Wu             Password       5     40
4    #4    Ana Lopez           Email         10     45
4 tickets waiting, 55 minutes of work in total.

> search id 3
#3  Chen Wu  [Password]  5 min  ->  position 3, estimated wait 40 min

> search name ana
#1  Ana Ruiz  [Wi-Fi]  15 min  ->  position 1, estimated wait 0 min
#4  Ana Lopez  [Email]  10 min  ->  position 4, estimated wait 45 min

> cancel 2
Cancelled #2  Ben Ortiz  [Printer]  25 min (was at position 2).

> serve
Served #1  Ana Ruiz  [Wi-Fi]  15 min. 2 still waiting.

> undo
Undid serve: ticket #1 (Ana Ruiz) is back at the front.

> undo
Undid cancel: ticket #2 (Ben Ortiz) is back at position 2.

> undo
Undid add of ticket #4 (Ana Lopez).

> print
Pos  ID    Name                Category     Min   Wait
1    #1    Ana Ruiz            Wi-Fi         15      0
2    #2    Ben Ortiz           Printer       25     15
3    #3    Chen Wu             Password       5     40
3 tickets waiting, 45 minutes of work in total.

> save closing.csv
Saved 3 waiting tickets to closing.csv.

> simulate data/day1.csv
Simulated 30 tickets from data/day1.csv (first come, first served):
Agents    Served  Average wait  Longest wait
1             30     43.97 min        88 min
2             30      5.73 min        27 min
```

The three undos run in reverse order (serve, then cancel, then add), and the line is back to
exactly what it was before the last three commands: Ben Ortiz is back at position 2, not at the
rear. A longer run that loads `data/day1.csv`, adds, serves, cancels and undoes is in
[docs/sample_output.txt](docs/sample_output.txt).

## Simulation Results

`simulate data/day1.csv` — 30 tickets over an 8-hour day, served first come first served.
Wait = minutes from arrival until an agent starts on the ticket.

| Agents | Tickets served | Average wait | Longest wait |
|---|---|---|---|
| 1 | 30 | 43.97 min | 88 min |
| 2 | 30 | 5.73 min | 27 min |

With one agent the opening rush (8 tickets in the first 16 minutes, about 2 hours of work)
backs the line up and the delay carries into the afternoon. A second agent clears the rushes
quickly, cutting the average wait by about 87% and the longest wait from 88 to 27 minutes.
