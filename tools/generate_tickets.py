"""Generate a fake day of help desk tickets as CSV

Usage:
    python tools/generate_tickets.py                     # writes data/day1.csv
    python tools/generate_tickets.py -n 40 -s 7 -o data/day2.csv

CSV format (matches Ticket::fromCSV / loadCSV):
    id,name,category,minutes,arrival
arrival = minutes after opening (0 = 9:00), increasing, within an 8-hour day
"""
import argparse
import csv
import random
from pathlib import Path

FIRST = ["Alice", "Bob", "Chen", "Diya", "Ethan", "Fatima", "George", "Hana",
         "Ivan", "Jia", "Kofi", "Lena", "Mateo", "Nina", "Omar", "Priya",
         "Quinn", "Rosa", "Sam", "Tara", "Uma", "Victor", "Wei", "Yusuf", "Zoe"]
LAST = ["Smith", "Lee", "Patel", "Garcia", "Nguyen", "Kim", "Brown", "Silva",
        "Khan", "Lopez", "Wang", "Rossi", "Okafor", "Novak", "Murphy"]

# category -> (min minutes, max minutes)
CATEGORIES = {
    "Password": (3, 8),
    "Wi-Fi": (5, 20),
    "Printer": (10, 30),
    "Software": (10, 25),
    "Account": (5, 15),
    "Email": (5, 12),
}

DAY_LENGTH = 480          # 8 hours
RUSHES = [(5, 15), (240, 20)]  # (start minute, window): opening rush, lunch-break rush


def make_arrivals(n, rng):
    """Most tickets spread over the day plus clusters during the rushes"""
    rush_count = n // 3
    arrivals = []
    for i in range(rush_count):
        start, window = RUSHES[i % len(RUSHES)]
        arrivals.append(start + rng.randint(0, window))
    for _ in range(n - rush_count):
        arrivals.append(rng.randint(0, DAY_LENGTH - 30))
    return sorted(arrivals)


def make_tickets(n, rng):
    tickets = []
    for ticket_id, arrival in enumerate(make_arrivals(n, rng), start=1):
        name = f"{rng.choice(FIRST)} {rng.choice(LAST)}"
        category = rng.choice(list(CATEGORIES))
        lo, hi = CATEGORIES[category]
        tickets.append([ticket_id, name, category, rng.randint(lo, hi), arrival])
    return tickets


def main():
    root = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(description="Generate fake help desk tickets.")
    parser.add_argument("-n", "--count", type=int, default=30, help="number of tickets")
    parser.add_argument("-s", "--seed", type=int, default=42, help="random seed (same seed = same file)")
    parser.add_argument("-o", "--output", default=str(root / "data" / "day1.csv"), help="output CSV path")
    args = parser.parse_args()

    rng = random.Random(args.seed)
    out = Path(args.output)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", newline="") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(["id", "name", "category", "minutes", "arrival"])
        writer.writerows(make_tickets(args.count, rng))
    print(f"Wrote {args.count} tickets to {out}")


if __name__ == "__main__":
    main()
