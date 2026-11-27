# SlotSync — Lab & Extra-Class Timetable Clash Detector & Fatigue-Aware Free-Slot Finder

## 1. Project & Team Details
- **Course:** C Programming Lab — Mini Hackathon
- **Batch:** Batch 39 (B.Tech CSE — Semester 1)
- **Repository:** `Mini_Hackathon`
- **Problem Statement (Faculty-Approved Custom Topic):** Lab & Extra-Class Timetable Clash Detector + Fatigue-Aware Free-Slot Finder
- **Team Members & Module Ownership:**
  1. **Neelima Kondur** — Data Structures (`TimeSlot`, `Timetable`, `SlotOption`), 3-Grid Synchronization (`initTimetable`, `assignClass`, `loadCampusTimetable`), Weekly ASCII Grid Renderer (`printTimetableGrid`, `viewTimetableMenu`)
  2. **Yashaswi Dixit** — 3-Way Clash Detection (`isSlotFreeAll`, `reportClashes`), Interactive Booking & Fatigue Warning (`scheduleExtraClass`), Core Protection & Atomic 3-Grid Cancellation (`clearCell`, `cancelExtraClass`)
  3. **Rahil Surana** — Buffer-Safe Input Validation (`getValidInt`, `readShortCode`), Comfort-Score Evaluator & Selection Sort Ranker (`evaluateComfortScore`, `findRankedFreeSlots`, `searchOptimalSlots`), Workload Analytics (`displayWorkloadReport`), Unit-5 File Export (`exportReportToFile`)

---

## 2. Problem Statement
Scheduling makeup lectures and 2-hour extra labs—especially after holiday breaks or faculty leave—frequently causes hidden double-bookings across Student Batches, Faculty, and Campus Rooms, or stacks back-to-back sessions that eliminate lunch breaks. **SlotSync** is a menu-driven C application that synchronizes Student Batch, Faculty, and Room/Lab weekly timetables (`Tue–Sat`, `10:00–17:00`), detects exact 3-way clashes, ranks all clash-free openings by a Comfort Score, supports one-click auto-booking and atomic cancellation, and exports updated timetables to a text file.

---

## 3. Objectives & Key Features
- **3-Grid Synchronization:** Maintains linked `5 × 7` 2D schedules for 2 Student Batches (`Batch-39`, `Batch-40`), 4 Faculty Members, and 6 Campus Rooms/Labs (`Lab-6205`, `Lab-3003`, `Room-9107`, `Room-9108`, `Room-5205`, `Room-10206`).
- **1-Hour Lectures & 2-Hour Consecutive Labs:** Validates consecutive lab spans and blocks out-of-bounds starts (e.g., 2-hour lab starting at `16–17`).
- **Pinpoint Clash Diagnostics:** Inspects Batch, Faculty, and Room independently and identifies *which* resource is busy and *what* class occupies that slot.
- **Fatigue & Lunch-Gap Comfort Scoring:** Evaluates every clash-free slot from `10` to `100` (penalizing `>= 4` consecutive hours, missing `12–2 PM` lunch gap, and `16–17` late slots) and sorts candidates with Selection Sort.
- **Atomic 3-Grid Cancellation & Core Protection:** Frees Batch, Faculty, and Room grids together when cancelling an extra class (`*`) while protecting core semester classes from accidental deletion.
- **Analytics & File Persistence:** Renders ASCII workload/fatigue bars and exports all synchronized timetables to `slotsync_report.txt` via standard C File Handling.

---

## 4. Algorithm & Flowchart
See [`flowchart.png`](flowchart.png) for the full visual diagram.

### High-Level Pseudocode
1. **START** and initialize `batches[2]`, `faculty[4]`, and `rooms[6]` (`5 × 7` grids).
2. Pre-load baseline `Tue–Sat` regular schedules across all three synchronized grids.
3. **LOOP** until user selects `7 (Exit)`:
   - Display Main Menu and read validated choice (`1–7`) via `getValidInt()`.
   - **Option 1 (View Timetable):** Select Batch, Faculty, or Room and display formatted `5 × 7` ASCII grid.
   - **Option 2 (Schedule Extra Class / Makeup Lab):**
     - Select Batch, Faculty, Room, Duration (`1` or `2` hrs), Subject Code, Day (`1–5`), Slot (`1–7`).
     - Check `isSlotFreeAll()` across all three grids for `duration` consecutive periods.
     - If **Free**: compute `comfortScore`; if `< 60`, warn user and offer better ranked alternatives; otherwise book all 3 grids with `CODE*`.
     - If **Clash**: run `reportClashes()` to list exact bottlenecks, run `findRankedFreeSlots()` (3-grid scan + Selection Sort), display Top 5 ranked slots, and allow one-click auto-booking.
   - **Option 3 (Smart Free-Slot Finder):** Scan all 35 slots directly, rank by Comfort Score, and allow instant booking.
   - **Option 4 (Cancel Extra Class):** Reject free slots or core regular classes (`[PROTECTED]`); for extra (`*`) classes, clear all linked periods across Batch, Faculty, and Room grids simultaneously.
   - **Option 5 (Workload & Fatigue Report):** Calculate weekly occupancy percentage, extra hours, and max consecutive streak (`[!] if >= 4h`).
   - **Option 6 (Export Report):** Write all synchronized grids to `slotsync_report.txt` using `fopen()`, `fprintf()`, and `fclose()`.
4. **END**.

---

## 5. C Programming Concepts Used (1st-Semester Syllabus)
| C Concept | Implementation in `slotsync.c` |
| :--- | :--- |
| **Variables & Operators** | `int`, `char`, arithmetic, relational, logical (`&&`, `||`), ternary (`?:`) |
| **Conditionals** | `switch-case` menu dispatch, `if-else if-else` clash and fatigue rules |
| **Loops & Nested Loops** | `do-while` menu loop, nested `for` loops for `5×7` traversal & Selection Sort |
| **1D & 2D Arrays** | `struct TimeSlot grid[5][7]`, `batches[2]`, `faculty[4]`, `rooms[6]` |
| **Strings (`<string.h>`, `<ctype.h>`)** | `strcpy`, `sprintf`, `isalnum`, `toupper` |
| **Functions & Pointers** | 19 modular functions; struct pointers (`struct Timetable *tt`, `->` operator) |
| **Structures (`struct`)** | `struct TimeSlot`, `struct Timetable`, `struct SlotOption` |
| **File Handling (Unit 5)** | `FILE *fp`, `fopen()`, `fprintf()`, `fclose()` |

---

## 6. Compilation & Execution Instructions
```bash
# Compile with warnings enabled (zero warnings verified)
gcc -Wall -Wextra slotsync.c -o slotsync

# Run on macOS / Linux
./slotsync

# Run on Windows
slotsync.exe
```

---

## 7. Sample Test Cases (Verified on Compiled Binary)
See [`screenshots/sample_output.png`](screenshots/sample_output.png) for terminal output.

| Test ID | Type | Input Scenario | Expected Output | Actual Output | Status |
| :--- | :--- | :--- | :--- | :--- | :---: |
| **TC-01** | Normal (Clash) | Book `Batch-39`, `Dr. Sharma`, `Room-9108`, `1-hr`, `C-REV`, `Wed 10-11` | Flags Batch-39 & Room-9108 clash; ranks Top 5 `100/100` slots; auto-books selected slot across all 3 grids | Matches expected | Pass |
| **TC-02** | Normal (Fatigue) | Book `Batch-39`, `Dr. Sharma`, `Lab-6205`, `2-hr`, `C-MKP`, `Wed 14-16` | Triggers `30/100 FATIGUE (6h streak + No lunch gap)`; suggests & auto-books `Fri 10-12 (100/100)` | Matches expected | Pass |
| **TC-03** | Boundary | Book `2-hr` lab starting at Slot 7 (`16-17`) | Prints `Boundary Error: A 2-hour lab cannot start at 16-17.` and lists valid 2-hr slots | Matches expected | Pass |
| **TC-04** | Normal (Cancel) | Cancel newly added 2-hr `C-MKP*` on `Fri 10-11` | Clears both periods atomically in `Batch-39`, `Dr. Sharma` & `Lab-6205` | Matches expected | Pass |
| **TC-05** | Invalid (Protect) | Attempt to cancel regular `CPRO` on `Tue 10-11` | Blocks deletion with `[PROTECTED]` message | Matches expected | Pass |
| **TC-06** | Invalid (Buffer) | Enter `"abc"` and `"99"` at Main Menu | Prints clean validation error and re-prompts without crashing or looping | Matches expected | Pass |
| **TC-07** | Normal (File I/O) | Select Option `6` (Export Report) | Creates `slotsync_report.txt` with all synchronized grids | Matches expected | Pass |
