# HostelOps — Smart Hostel Management System in C

A modular, terminal-based hostel management system written in C11. It manages student records, room allocation with capacity checks, mess-fee tracking, and complaint tickets ordered by priority — with CSV persistence, sorting/searching algorithms, input validation, and unit tests.

> **Honest note:** This is a student learning project by a first-year engineering student studying C programming. It is built to learn data structures, modular design, file handling, and testing — not a production system used by any hostel.

## Features
- Student records (id, name, branch, year, room, mess dues/paid)
- Room allocation that refuses to overfill a room
- Mess-fee payments and total outstanding calculation
- Complaint tickets with priority (1–5); next ticket = highest priority, oldest first
- Algorithms module: `qsort` by name / by dues, binary search by student id
- CSV save/load round-trip persistence
- Input validation (duplicate ids, invalid years/priorities/amounts, comma-safe text)
- Reports: summary with occupancy %, students, rooms, complaints
- Interactive menu CLI plus `--demo`, `--data <file>`, and `--help` modes
- Unit tests covering allocation, payments, priority, search, sort, and CSV round-trip

## Architecture
```
include/hostelops.h   Public types + API (Store, Student, Room, Complaint)
src/store.c           Core store: dynamic arrays, validation, allocation, payments
src/algorithms.c      Sorting, binary search, priority-ticket selection
src/persistence.c     CSV save/load
src/report.c          Terminal reports
src/main.c            CLI: demo seed data, menu, argument handling
tests/                Assertion-based unit tests
data/sample.csv       Sample dataset
```

## Build and run
```bash
make            # builds build/hostelops with -Wall -Wextra -Wpedantic
make test       # runs unit tests
make demo       # runs with built-in sample data
./build/hostelops --data data/sample.csv
./build/hostelops            # interactive menu
```

## Demo output (abridged)
```
=== HostelOps Summary ===
Students: 4
Rooms: 3  Beds: 7  Occupied: 4  Occupancy: 57.1%
Mess outstanding: Rs 26500
Open complaints: 3
Next priority ticket: #1 No water in washroom
```

## CSV format
```
R,id,block,capacity
S,id,name,branch,year,room_id,mess_due,mess_paid
C,id,student_id,category,priority,status,title,created_day
```
Text fields must not contain commas (validated on input).

## Roadmap
- [ ] Edit/delete student and room records
- [ ] Date-based mess billing cycles
- [ ] Export reports to HTML
- [ ] Hash-table index for O(1) student lookup

## Contributing
See [CONTRIBUTING.md](CONTRIBUTING.md). Issues and pull requests are welcome.

## License
MIT — see [LICENSE](LICENSE).
