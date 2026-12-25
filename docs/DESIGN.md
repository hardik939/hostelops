# Design notes

- `Store` owns three dynamic arrays (students, rooms, complaints) that grow
  by doubling — the same idea as a vector in C++.
- Occupancy is derived by counting students per room, never stored, so it
  cannot drift out of sync with allocations.
- Priority selection is a linear scan (highest priority, oldest first).
  For thousands of tickets a binary heap would be the next step.
- CSV was chosen over a binary format so data files stay human-readable
  and diff-friendly in Git.
