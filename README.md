# helpdesk-queue-cpp

A university IT help desk ticket system in C++, built on our own queue and stack classes
(no `std::queue` / `std::stack`).

## Problem

_TODO (Catalina)_

## Class Design

| Class | Built on | Role |
|---|---|---|
| `Ticket` | — | One request: id, student name, category, minutes needed, arrival minute. |
| `TicketQueue` | **queue** (circular array, fixed capacity) | The waiting line, front to rear. |
| `ActionStack` | **stack** (circular array, fixed capacity) | Undo history of `Action { type, ticket, position }`. |
| `HelpDesk` | `TicketQueue` + `ActionStack` | Runs add / serve / cancel / undo and keeps the served list. |
| `Simulation` | `TicketQueue` | Serves a whole day with 1 or 2 agents and measures waiting times. |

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

_TODO (Catalina)_

```
g++ -std=c++17 -Wall -Wextra src/*.cpp -o helpdesk
./helpdesk
```

### Tests

```
g++ -std=c++17 tests/test_queue.cpp      src/Ticket.cpp src/TicketQueue.cpp -o test_queue
g++ -std=c++17 tests/test_stack.cpp      src/Ticket.cpp src/ActionStack.cpp -o test_stack
g++ -std=c++17 tests/test_helpdesk.cpp   src/Ticket.cpp src/TicketQueue.cpp src/ActionStack.cpp src/HelpDesk.cpp -o test_helpdesk
g++ -std=c++17 tests/test_simulation.cpp src/Ticket.cpp src/TicketQueue.cpp src/Simulation.cpp -o test_simulation
```

_TODO (Catalina): add test_ticket, test_fileio, test_reports._

### Sample data

`data/day1.csv` is a fake day of 30 tickets made by `tools/generate_tickets.py`
(`python tools/generate_tickets.py -n 40 -s 7 -o data/day2.csv` makes another one).

## Sample Session

_TODO (Catalina)_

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
