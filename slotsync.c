/*
 * Project Title : SlotSync - Lab & Extra-Class Timetable Clash Detector
 *                 and Fatigue-Aware Free-Slot Finder
 * Course        : C Programming Lab - Mini Hackathon (Batch 39)
 * Team Members  : Neelima Kondur, Yashaswi Dixit, Rahil Surana
 * Syllabus Used : Variables, Operators, Conditionals, Loops, 1D/2D Arrays,
 *                 Strings, Functions, Structures, Pointers, File Handling
 * Compile       : gcc -Wall -Wextra slotsync.c -o slotsync
 * Run           : ./slotsync  (macOS/Linux) | slotsync.exe (Windows)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DAYS 5
#define PERIODS 7

#define NUM_BATCHES 2
#define NUM_FACULTY 4
#define NUM_ROOMS 6
#define MAX_SLOTS 35

/* Slot Status Constants */
#define STATUS_FREE 0
#define STATUS_REGULAR 1
#define STATUS_EXTRA 2

/* Structure 1: Represents a single 1-hour slot in a timetable */
struct TimeSlot {
    int isBooked;       /* 0 = Free, 1 = Regular Class, 2 = Extra/Makeup Class */
    char code[10];      /* Short label displayed in grid, e.g., CPRO or C-MKP* */
    char details[120];   /* Full description shown when a clash occurs */
    int pairedBatch;    /* Index of linked batch (-1 if free) */
    int pairedFaculty;  /* Index of linked faculty (-1 if free) */
    int pairedRoom;     /* Index of linked room (-1 if free) */
    int isTwoHour;      /* 1 if part of a 2-hour lab, 0 if 1-hour lecture */
    int blockStart;     /* Starting period index (0 to 6) of the class */
};

/* Structure 2: Represents a full 5x7 weekly timetable */
struct Timetable {
    char name[35];
    struct TimeSlot grid[DAYS][PERIODS];
};

/* Structure 3: Represents a clash-free slot candidate with comfort score */
struct SlotOption {
    int day;
    int startPeriod;
    int comfortScore;   /* 10 to 100 based on fatigue streak & lunch gap */
    char tag[50];       /* Human-readable quality note */
};

/* Day and Period Display Labels */
char DAY_NAMES[DAYS][5] = {"Tue", "Wed", "Thu", "Fri", "Sat"};
char PERIOD_LABELS[PERIODS][8] = {
    "10-11", "11-12", "12-13", "13-14", "14-15", "15-16", "16-17"
};

/* ==================== FUNCTION PROTOTYPES ==================== */
/* Module 1 (Neelima Kondur): Structures, Initialization & Visual Grid */
void initTimetable(struct Timetable *tt, char name[]);
void assignClass(struct Timetable batches[], struct Timetable faculty[],
                 struct Timetable rooms[], int d, int p, int duration,
                 int bIdx, int fIdx, int rIdx, char code[], int status);
void loadCampusTimetable(struct Timetable batches[], struct Timetable faculty[],
                         struct Timetable rooms[]);
void printTimetableGrid(struct Timetable *tt);
void viewTimetableMenu(struct Timetable batches[], struct Timetable faculty[],
                       struct Timetable rooms[]);

/* Module 2 (Yashaswi Dixit): Clash Detection, Booking & Atomic Cancel */
int isSlotFreeAll(struct Timetable batches[], struct Timetable faculty[],
                  struct Timetable rooms[], int d, int p, int duration,
                  int bIdx, int fIdx, int rIdx);
void reportClashes(struct Timetable batches[], struct Timetable faculty[],
                   struct Timetable rooms[], int d, int p, int duration,
                   int bIdx, int fIdx, int rIdx);
void scheduleExtraClass(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[]);
void clearCell(struct TimeSlot *slot, int periodIdx);
void cancelExtraClass(struct Timetable batches[], struct Timetable faculty[],
                      struct Timetable rooms[]);

/* Module 3 (Rahil Surana): Smart Ranking, Input Validation, Analytics & File Save */
int getValidInt(char prompt[], int min, int max);
void readShortCode(char prompt[], char outCode[]);
int selectResource(char title[], struct Timetable list[], int count);
int evaluateComfortScore(struct Timetable *batchTT, int d, int p,
                         int duration, char tagOut[]);
int findRankedFreeSlots(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[], int duration,
                        int bIdx, int fIdx, int rIdx,
                        struct SlotOption results[]);
void printRankedList(struct SlotOption list[], int count, int duration, int limit);
void searchOptimalSlots(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[]);
void printResourceBar(struct Timetable *tt);
void displayWorkloadReport(struct Timetable batches[], struct Timetable faculty[],
                           struct Timetable rooms[]);
void exportReportToFile(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[]);
void printMainMenu(void);

/* ==================== MAIN FUNCTION ==================== */
int main(void) {
    struct Timetable batches[NUM_BATCHES];
    struct Timetable faculty[NUM_FACULTY];
    struct Timetable rooms[NUM_ROOMS];
    int choice;

    loadCampusTimetable(batches, faculty, rooms);

    printf("\n=====================================================================\n");
    printf("  SLOTSYNC: TIMETABLE CLASH DETECTOR & SMART FREE-SLOT RECOMMENDER\n");
    printf("=====================================================================\n");
    printf("  Schedule Window : Tue - Sat | 10:00 AM - 05:00 PM (7 Hourly Slots)\n");
    printf("  Synced Grids    : %d Batches | %d Faculty | %d Campus Rooms/Labs\n",
           NUM_BATCHES, NUM_FACULTY, NUM_ROOMS);
    printf("  Smart Feature   : 3-Way Clash Check + Fatigue & Lunch-Gap Scoring\n");
    printf("=====================================================================\n");

    do {
        printMainMenu();
        choice = getValidInt("Select an option (1-7): ", 1, 7);

        switch (choice) {
            case 1:
                viewTimetableMenu(batches, faculty, rooms);
                break;
            case 2:
                scheduleExtraClass(batches, faculty, rooms);
                break;
            case 3:
                searchOptimalSlots(batches, faculty, rooms);
                break;
            case 4:
                cancelExtraClass(batches, faculty, rooms);
                break;
            case 5:
                displayWorkloadReport(batches, faculty, rooms);
                break;
            case 6:
                exportReportToFile(batches, faculty, rooms);
                break;
            case 7:
                printf("\n=====================================================================\n");
                printf("  Exiting SlotSync. All timetables remain synchronized. Goodbye!\n");
                printf("=====================================================================\n");
                break;
        }
    } while (choice != 7);

    return 0;
}

void printMainMenu(void) {
    printf("\n----------------------------- MAIN MENU -----------------------------\n");
    printf("  1. View Weekly Timetable (Batch / Faculty / Campus Room)\n");
    printf("  2. Schedule Extra Class or 2-Hr Makeup Lab (Clash Check + Auto-Fix)\n");
    printf("  3. Smart Free-Slot Finder (Ranked by Comfort & Lunch-Gap Score)\n");
    printf("  4. Cancel a Scheduled Extra/Makeup Class (Atomic 3-Grid Cleanup)\n");
    printf("  5. View Weekly Workload & Schedule Fatigue Report\n");
    printf("  6. Export Updated Timetables to File (slotsync_report.txt)\n");
    printf("  7. Exit Program\n");
    printf("---------------------------------------------------------------------\n");
}

/* ==================== MODULE 1: INIT & DISPLAY ==================== */
void initTimetable(struct Timetable *tt, char name[]) {
    int d, p;
    strcpy(tt->name, name);
    for (d = 0; d < DAYS; d++) {
        for (p = 0; p < PERIODS; p++) {
            tt->grid[d][p].isBooked = STATUS_FREE;
            strcpy(tt->grid[d][p].code, " --- ");
            strcpy(tt->grid[d][p].details, "");
            tt->grid[d][p].pairedBatch = -1;
            tt->grid[d][p].pairedFaculty = -1;
            tt->grid[d][p].pairedRoom = -1;
            tt->grid[d][p].isTwoHour = 0;
            tt->grid[d][p].blockStart = p;
        }
    }
}

/* Synchronizes a booking across Batch, Faculty, and Room 2D arrays */
void assignClass(struct Timetable batches[], struct Timetable faculty[],
                 struct Timetable rooms[], int d, int p, int duration,
                 int bIdx, int fIdx, int rIdx, char code[], int status) {
    char label[10];
    int off, cp;

    if (status == STATUS_EXTRA) {
        sprintf(label, "%.5s*", code);
    } else {
        sprintf(label, "%.6s", code);
    }

    for (off = 0; off < duration; off++) {
        cp = p + off;

        /* 1. Update Student Batch Grid */
        batches[bIdx].grid[d][cp].isBooked = status;
        strcpy(batches[bIdx].grid[d][cp].code, label);
        sprintf(batches[bIdx].grid[d][cp].details, "%s in %s (%s)",
                label, rooms[rIdx].name, faculty[fIdx].name);
        batches[bIdx].grid[d][cp].pairedBatch = bIdx;
        batches[bIdx].grid[d][cp].pairedFaculty = fIdx;
        batches[bIdx].grid[d][cp].pairedRoom = rIdx;
        batches[bIdx].grid[d][cp].isTwoHour = (duration == 2);
        batches[bIdx].grid[d][cp].blockStart = p;

        /* 2. Update Faculty Grid */
        faculty[fIdx].grid[d][cp].isBooked = status;
        strcpy(faculty[fIdx].grid[d][cp].code, label);
        sprintf(faculty[fIdx].grid[d][cp].details, "Teaching %s (%s) in %s",
                batches[bIdx].name, label, rooms[rIdx].name);
        faculty[fIdx].grid[d][cp].pairedBatch = bIdx;
        faculty[fIdx].grid[d][cp].pairedFaculty = fIdx;
        faculty[fIdx].grid[d][cp].pairedRoom = rIdx;
        faculty[fIdx].grid[d][cp].isTwoHour = (duration == 2);
        faculty[fIdx].grid[d][cp].blockStart = p;

        /* 3. Update Campus Room / Lab Grid */
        rooms[rIdx].grid[d][cp].isBooked = status;
        strcpy(rooms[rIdx].grid[d][cp].code, label);
        sprintf(rooms[rIdx].grid[d][cp].details, "Occupied by %s (%s)",
                batches[bIdx].name, label);
        rooms[rIdx].grid[d][cp].pairedBatch = bIdx;
        rooms[rIdx].grid[d][cp].pairedFaculty = fIdx;
        rooms[rIdx].grid[d][cp].pairedRoom = rIdx;
        rooms[rIdx].grid[d][cp].isTwoHour = (duration == 2);
        rooms[rIdx].grid[d][cp].blockStart = p;
    }
}

/* Pre-loads authentic Tue-Sat Batch-39 baseline + companion Batch-40 */
void loadCampusTimetable(struct Timetable batches[], struct Timetable faculty[],
                         struct Timetable rooms[]) {
    initTimetable(&batches[0], "Batch-39");
    initTimetable(&batches[1], "Batch-40");

    initTimetable(&faculty[0], "Dr. A. Sharma (CPRO)");
    initTimetable(&faculty[1], "Prof. R. Verma (MATH)");
    initTimetable(&faculty[2], "Ms. N. Iyer (PSLV)");
    initTimetable(&faculty[3], "Dr. K. Nair (EVS)");

    initTimetable(&rooms[0], "Lab-6205");
    initTimetable(&rooms[1], "Lab-3003");
    initTimetable(&rooms[2], "Room-9107");
    initTimetable(&rooms[3], "Room-9108");
    initTimetable(&rooms[4], "Room-5205");
    initTimetable(&rooms[5], "Room-10206");

    /* --- BATCH-39 REGULAR TIMETABLE (Tue=0 .. Sat=4, 10-11=0 .. 16-17=6) --- */
    /* Tuesday */
    assignClass(batches, faculty, rooms, 0, 0, 2, 0, 0, 0, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 0, 3, 1, 0, 3, 5, "EVS",  STATUS_REGULAR);

    /* Wednesday */
    assignClass(batches, faculty, rooms, 1, 0, 1, 0, 1, 3, "MATH", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 1, 1, 1, 0, 0, 2, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 1, 2, 2, 0, 0, 1, "CPRO", STATUS_REGULAR);

    /* Thursday */
    assignClass(batches, faculty, rooms, 2, 0, 1, 0, 1, 4, "MATH", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 2, 3, 1, 0, 2, 5, "PSLV", STATUS_REGULAR);

    /* Friday */
    assignClass(batches, faculty, rooms, 3, 4, 1, 0, 1, 2, "MATH", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 3, 5, 1, 0, 0, 2, "CPRO", STATUS_REGULAR);

    /* Saturday */
    assignClass(batches, faculty, rooms, 4, 0, 1, 0, 0, 2, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 4, 1, 1, 0, 2, 2, "PSLV", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 4, 3, 1, 0, 1, 2, "MATH", STATUS_REGULAR);

    /* --- BATCH-40 COMPANION TIMETABLE (Shared Faculty & Labs) --- */
    assignClass(batches, faculty, rooms, 0, 0, 1, 1, 1, 3, "MATH", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 0, 2, 1, 1, 0, 2, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 0, 4, 2, 1, 0, 0, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 1, 0, 1, 1, 2, 5, "PSLV", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 1, 4, 1, 1, 1, 4, "MATH", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 2, 1, 2, 1, 0, 1, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 2, 4, 1, 1, 3, 5, "EVS",  STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 3, 2, 2, 1, 0, 0, "CPRO", STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 4, 2, 1, 1, 3, 5, "EVS",  STATUS_REGULAR);
    assignClass(batches, faculty, rooms, 4, 4, 1, 1, 0, 3, "CPRO", STATUS_REGULAR);
}

void printTimetableGrid(struct Timetable *tt) {
    int d, p;
    printf("\n================= TIMETABLE: %-22s =================\n", tt->name);
    printf("Day | 10-11  | 11-12  | 12-13  | 13-14  | 14-15  | 15-16  | 16-17  |\n");
    printf("----+--------+--------+--------+--------+--------+--------+--------+\n");
    for (d = 0; d < DAYS; d++) {
        printf("%-3s |", DAY_NAMES[d]);
        for (p = 0; p < PERIODS; p++) {
            printf(" %-6s |", tt->grid[d][p].code);
        }
        printf("\n");
    }
    printf("====================================================================\n");
    printf("  Legend: [---] Free Slot  |  [CODE*] Newly Scheduled Extra/Makeup\n");
}

void viewTimetableMenu(struct Timetable batches[], struct Timetable faculty[],
                       struct Timetable rooms[]) {
    int type, idx;
    printf("\n  View Timetable For:\n");
    printf("    1. Student Batch\n");
    printf("    2. Faculty Member\n");
    printf("    3. Campus Room / Lab\n");
    type = getValidInt("  Select category (1-3): ", 1, 3);

    if (type == 1) {
        idx = selectResource("Batch", batches, NUM_BATCHES);
        printTimetableGrid(&batches[idx]);
    } else if (type == 2) {
        idx = selectResource("Faculty", faculty, NUM_FACULTY);
        printTimetableGrid(&faculty[idx]);
    } else {
        idx = selectResource("Campus Room / Lab", rooms, NUM_ROOMS);
        printTimetableGrid(&rooms[idx]);
    }
}

/* ==================== MODULE 2: CLASH, BOOK & CANCEL ==================== */
int isSlotFreeAll(struct Timetable batches[], struct Timetable faculty[],
                  struct Timetable rooms[], int d, int p, int duration,
                  int bIdx, int fIdx, int rIdx) {
    int off, cp;
    if (d < 0 || d >= DAYS || p < 0 || p + duration > PERIODS) {
        return 0;
    }
    for (off = 0; off < duration; off++) {
        cp = p + off;
        if (batches[bIdx].grid[d][cp].isBooked != STATUS_FREE ||
            faculty[fIdx].grid[d][cp].isBooked != STATUS_FREE ||
            rooms[rIdx].grid[d][cp].isBooked != STATUS_FREE) {
            return 0;
        }
    }
    return 1;
}

void reportClashes(struct Timetable batches[], struct Timetable faculty[],
                   struct Timetable rooms[], int d, int p, int duration,
                   int bIdx, int fIdx, int rIdx) {
    int off, cp;
    printf("\n  [!] CLASH DETECTED - CANNOT BOOK REQUESTED SLOT:\n");

    if (p + duration > PERIODS) {
        printf("      - Boundary Error: A 2-hour lab cannot start at 16-17.\n");
        return;
    }

    for (off = 0; off < duration; off++) {
        cp = p + off;
        printf("    * %s %s:\n", DAY_NAMES[d], PERIOD_LABELS[cp]);

        if (batches[bIdx].grid[d][cp].isBooked != STATUS_FREE) {
            printf("        - Batch   %-12s : BUSY -> %s\n",
                   batches[bIdx].name, batches[bIdx].grid[d][cp].details);
        } else {
            printf("        - Batch   %-12s : FREE\n", batches[bIdx].name);
        }

        if (faculty[fIdx].grid[d][cp].isBooked != STATUS_FREE) {
            printf("        - Faculty %-21s : BUSY -> %s\n",
                   faculty[fIdx].name, faculty[fIdx].grid[d][cp].details);
        } else {
            printf("        - Faculty %-21s : FREE\n", faculty[fIdx].name);
        }

        if (rooms[rIdx].grid[d][cp].isBooked != STATUS_FREE) {
            printf("        - Room    %-12s : BUSY -> %s\n",
                   rooms[rIdx].name, rooms[rIdx].grid[d][cp].details);
        } else {
            printf("        - Room    %-12s : FREE\n", rooms[rIdx].name);
        }
    }
}

void scheduleExtraClass(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[]) {
    int bIdx, fIdx, rIdx, duration, day, period;
    int score, total, showCount, pick, proceed;
    char code[10], tag[50];
    struct SlotOption ranked[MAX_SLOTS];

    printf("\n============== SCHEDULE EXTRA CLASS / MAKEUP LAB ==============\n");
    bIdx = selectResource("Batch", batches, NUM_BATCHES);
    fIdx = selectResource("Faculty", faculty, NUM_FACULTY);
    rIdx = selectResource("Campus Room / Lab", rooms, NUM_ROOMS);
    duration = getValidInt("\n  Duration [1 = 1-Hr Lecture, 2 = 2-Hr Lab]: ", 1, 2);

    readShortCode("  Short Subject Code (2-5 chars, e.g., C-MKP): ", code);

    printf("\n  Day  [1=Tue, 2=Wed, 3=Thu, 4=Fri, 5=Sat]:\n");
    day = getValidInt("  Select Day (1-5): ", 1, 5) - 1;
    printf("  Slot [1=10-11, 2=11-12, 3=12-13, 4=13-14, 5=14-15, 6=15-16, 7=16-17]:\n");
    period = getValidInt("  Select Starting Slot (1-7): ", 1, 7) - 1;

    if (isSlotFreeAll(batches, faculty, rooms, day, period, duration, bIdx, fIdx, rIdx)) {
        score = evaluateComfortScore(&batches[bIdx], day, period, duration, tag);

        /* Fatigue safeguard even when a slot is technically clash-free */
        if (score < 60) {
            printf("\n  [!] NO CLASH, BUT FATIGUE WARNING (Score: %d/100 - %s)\n", score, tag);
            total = findRankedFreeSlots(batches, faculty, rooms, duration,
                                        bIdx, fIdx, rIdx, ranked);
            if (total > 0 && ranked[0].comfortScore > score) {
                printf("      Better slot available: %s %s (Score: %d/100 - %s)\n",
                       DAY_NAMES[ranked[0].day], PERIOD_LABELS[ranked[0].startPeriod],
                       ranked[0].comfortScore, ranked[0].tag);
            }
            proceed = getValidInt("  Book requested slot anyway? [1 = Yes, 0 = View Better]: ", 0, 1);
            if (proceed == 0) {
                showCount = (total < 5) ? total : 5;
                printf("\n  >>> TOP %d RANKED SLOTS:\n", showCount);
                printRankedList(ranked, total, duration, showCount);
                pick = getValidInt("\n  Auto-book option (1-5, or 0 to cancel): ", 0, showCount);
                if (pick > 0) {
                    assignClass(batches, faculty, rooms, ranked[pick - 1].day,
                                ranked[pick - 1].startPeriod, duration,
                                bIdx, fIdx, rIdx, code, STATUS_EXTRA);
                    printf("\n  [AUTO-BOOKED] '%s*' confirmed on %s %s across all 3 grids!\n",
                           code, DAY_NAMES[ranked[pick - 1].day],
                           PERIOD_LABELS[ranked[pick - 1].startPeriod]);
                }
                return;
            }
        }

        assignClass(batches, faculty, rooms, day, period, duration,
                    bIdx, fIdx, rIdx, code, STATUS_EXTRA);
        printf("\n  [SUCCESS] Booked '%s*' for %s | %s | %s\n",
               code, batches[bIdx].name, faculty[fIdx].name, rooms[rIdx].name);
        if (duration == 1) {
            printf("            Slot: %s %s | Comfort Score: %d/100\n",
                   DAY_NAMES[day], PERIOD_LABELS[period], score);
        } else {
            printf("            Slot: %s %s & %s | Comfort Score: %d/100\n",
                   DAY_NAMES[day], PERIOD_LABELS[period], PERIOD_LABELS[period + 1], score);
        }
        return;
    }

    /* Clash occurred -> Report pinpoint causes & rank clash-free alternatives */
    reportClashes(batches, faculty, rooms, day, period, duration, bIdx, fIdx, rIdx);

    total = findRankedFreeSlots(batches, faculty, rooms, duration,
                                bIdx, fIdx, rIdx, ranked);
    if (total == 0) {
        printf("\n  [NONE] No common clash-free %d-hr slots remain this week.\n", duration);
        return;
    }

    showCount = (total < 5) ? total : 5;
    printf("\n  >>> TOP %d CLASH-FREE COMMON SLOTS (RANKED BY COMFORT SCORE):\n", showCount);
    printRankedList(ranked, total, duration, showCount);

    pick = getValidInt("\n  Auto-book a recommended slot? (1-5, or 0 to cancel): ", 0, showCount);
    if (pick > 0) {
        assignClass(batches, faculty, rooms, ranked[pick - 1].day,
                    ranked[pick - 1].startPeriod, duration,
                    bIdx, fIdx, rIdx, code, STATUS_EXTRA);
        printf("\n  [AUTO-BOOKED] '%s*' confirmed on %s starting %s across all 3 grids!\n",
               code, DAY_NAMES[ranked[pick - 1].day],
               PERIOD_LABELS[ranked[pick - 1].startPeriod]);
    }
}

void clearCell(struct TimeSlot *slot, int periodIdx) {
    slot->isBooked = STATUS_FREE;
    strcpy(slot->code, " --- ");
    strcpy(slot->details, "");
    slot->pairedBatch = -1;
    slot->pairedFaculty = -1;
    slot->pairedRoom = -1;
    slot->isTwoHour = 0;
    slot->blockStart = periodIdx;
}

void cancelExtraClass(struct Timetable batches[], struct Timetable faculty[],
                      struct Timetable rooms[]) {
    int bIdx, day, period, startP, duration, pb, pf, pr, off, cp;
    char removed[10];
    struct TimeSlot target;

    printf("\n============== CANCEL EXTRA / MAKEUP CLASS ==============\n");
    bIdx = selectResource("Batch", batches, NUM_BATCHES);
    printTimetableGrid(&batches[bIdx]);

    day = getValidInt("  Day to Cancel (1=Tue .. 5=Sat): ", 1, 5) - 1;
    period = getValidInt("  Slot to Cancel (1=10-11 .. 7=16-17): ", 1, 7) - 1;

    target = batches[bIdx].grid[day][period];

    if (target.isBooked == STATUS_FREE) {
        printf("\n  [!] %s %s is already FREE.\n", DAY_NAMES[day], PERIOD_LABELS[period]);
        return;
    }
    if (target.isBooked == STATUS_REGULAR) {
        printf("\n  [PROTECTED] '%s' is a regular timetable class and cannot be deleted.\n",
               target.code);
        printf("              Only Extra/Makeup classes (marked '*') can be cancelled.\n");
        return;
    }

    startP = target.blockStart;
    duration = (target.isTwoHour == 1) ? 2 : 1;
    pb = target.pairedBatch;
    pf = target.pairedFaculty;
    pr = target.pairedRoom;
    strcpy(removed, target.code);

    for (off = 0; off < duration; off++) {
        cp = startP + off;
        clearCell(&batches[pb].grid[day][cp], cp);
        clearCell(&faculty[pf].grid[day][cp], cp);
        clearCell(&rooms[pr].grid[day][cp], cp);
    }

    printf("\n  [CANCELLED] Removed '%s' (%d-hr) on %s starting %s.\n",
           removed, duration, DAY_NAMES[day], PERIOD_LABELS[startP]);
    printf("              Freed atomically from %s, %s & %s!\n",
           batches[pb].name, faculty[pf].name, rooms[pr].name);
}

/* ==================== MODULE 3: VALIDATION, RANKING & FILE I/O ==================== */
int getValidInt(char prompt[], int min, int max) {
    int value, status, ch, hasExtra;
    while (1) {
        printf("%s", prompt);
        status = scanf("%d", &value);
        hasExtra = 0;

        /* Flush rest of input line and check for trailing junk like "2abc" */
        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t') {
                hasExtra = 1;
            }
        }

        if (status == 1 && hasExtra == 0 && value >= min && value <= max) {
            return value;
        }
        if (status == 1 && hasExtra == 0) {
            printf("  [!] Out of range. Enter a number between %d and %d.\n", min, max);
        } else {
            printf("  [!] Invalid input. Please enter digits only.\n");
        }
    }
}

void readShortCode(char prompt[], char outCode[]) {
    char raw[50];
    int i, j, valid, ch;

    while (1) {
        printf("%s", prompt);
        if (scanf("%49s", raw) != 1) {
            strcpy(outCode, "EXTRA");
            return;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) { }

        j = 0;
        valid = 1;
        for (i = 0; raw[i] != '\0'; i++) {
            if (!isalnum(raw[i]) && raw[i] != '-') {
                valid = 0;
                break;
            }
            if (j < 5) {
                outCode[j] = (char)toupper(raw[i]);
                j++;
            }
        }
        outCode[j] = '\0';

        if (valid == 0 || j < 2) {
            printf("  [!] Use 2 to 5 letters/digits (e.g., C-MKP, LAB1).\n");
        } else {
            return;
        }
    }
}

int selectResource(char title[], struct Timetable list[], int count) {
    int i;
    printf("\n  Select %s:\n", title);
    for (i = 0; i < count; i++) {
        printf("    %d. %s\n", i + 1, list[i].name);
    }
    return getValidInt("  Choice: ", 1, count) - 1;
}

/* Evaluates candidate slot quality (10-100) based on streaks & lunch gap */
int evaluateComfortScore(struct Timetable *batchTT, int d, int p,
                         int duration, char tagOut[]) {
    int busy[PERIODS];
    int k, totalHrs = 0, currStreak = 0, maxStreak = 0;
    int noLunchGap, lateEvening, score = 100;

    for (k = 0; k < PERIODS; k++) {
        if (batchTT->grid[d][k].isBooked != STATUS_FREE ||
            (k >= p && k < p + duration)) {
            busy[k] = 1;
            totalHrs++;
            currStreak++;
            if (currStreak > maxStreak) {
                maxStreak = currStreak;
            }
        } else {
            busy[k] = 0;
            currStreak = 0;
        }
    }

    noLunchGap = (busy[2] == 1 && busy[3] == 1);      /* Both 12-13 & 13-14 busy */
    lateEvening = (p + duration - 1 == PERIODS - 1);  /* Uses 16-17 slot */

    if (maxStreak >= 5) score -= 40;
    else if (maxStreak == 4) score -= 25;
    else if (maxStreak == 3) score -= 10;

    if (noLunchGap) score -= 20;
    if (lateEvening) score -= 10;
    if (totalHrs >= 5) score -= 10;
    if (score < 10) score = 10;

    if (score >= 95) {
        strcpy(tagOut, "OPTIMAL (Balanced day, lunch free)");
    } else if (score >= 75) {
        sprintf(tagOut, "GOOD (%d-hr max streak)", maxStreak);
    } else if (maxStreak >= 4 && noLunchGap) {
        sprintf(tagOut, "FATIGUE: %dh streak + No lunch gap", maxStreak);
    } else if (maxStreak >= 4) {
        sprintf(tagOut, "FATIGUE: %d consecutive hrs", maxStreak);
    } else if (noLunchGap) {
        strcpy(tagOut, "WARNING: No 12-2 PM lunch gap");
    } else {
        strcpy(tagOut, "MODERATE (Heavy day)");
    }
    return score;
}

/* 3-Grid Intersection Scan + Selection Sort by Comfort Score */
int findRankedFreeSlots(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[], int duration,
                        int bIdx, int fIdx, int rIdx,
                        struct SlotOption results[]) {
    int d, p, i, j, best, count = 0;
    struct SlotOption temp;

    for (d = 0; d < DAYS; d++) {
        for (p = 0; p <= PERIODS - duration; p++) {
            if (isSlotFreeAll(batches, faculty, rooms, d, p, duration, bIdx, fIdx, rIdx)) {
                results[count].day = d;
                results[count].startPeriod = p;
                results[count].comfortScore = evaluateComfortScore(
                    &batches[bIdx], d, p, duration, results[count].tag
                );
                count++;
            }
        }
    }

    /* Selection Sort: Highest Comfort Score first */
    for (i = 0; i < count - 1; i++) {
        best = i;
        for (j = i + 1; j < count; j++) {
            if (results[j].comfortScore > results[best].comfortScore) {
                best = j;
            }
        }
        if (best != i) {
            temp = results[i];
            results[i] = results[best];
            results[best] = temp;
        }
    }
    return count;
}

void printRankedList(struct SlotOption list[], int count, int duration, int limit) {
    int i, d, p;
    int show = (count < limit) ? count : limit;
    for (i = 0; i < show; i++) {
        d = list[i].day;
        p = list[i].startPeriod;
        if (duration == 1) {
            printf("    [%d] %-3s %s        | Score: %3d/100 | %s\n",
                   i + 1, DAY_NAMES[d], PERIOD_LABELS[p],
                   list[i].comfortScore, list[i].tag);
        } else {
            printf("    [%d] %-3s %s & %s | Score: %3d/100 | %s\n",
                   i + 1, DAY_NAMES[d], PERIOD_LABELS[p], PERIOD_LABELS[p + 1],
                   list[i].comfortScore, list[i].tag);
        }
    }
}

void searchOptimalSlots(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[]) {
    int bIdx, fIdx, rIdx, duration, total, showCount, pick;
    char code[10];
    struct SlotOption ranked[MAX_SLOTS];

    printf("\n============= SMART FREE-SLOT FINDER (COMFORT RANKED) =============\n");
    bIdx = selectResource("Batch", batches, NUM_BATCHES);
    fIdx = selectResource("Faculty", faculty, NUM_FACULTY);
    rIdx = selectResource("Campus Room / Lab", rooms, NUM_ROOMS);
    duration = getValidInt("\n  Duration [1 = 1-Hr Lecture, 2 = 2-Hr Lab]: ", 1, 2);

    total = findRankedFreeSlots(batches, faculty, rooms, duration,
                                bIdx, fIdx, rIdx, ranked);
    if (total == 0) {
        printf("\n  [NONE] No common clash-free %d-hr slots found.\n", duration);
        return;
    }

    showCount = (total < 6) ? total : 6;
    printf("\n  Found %d clash-free slot(s). Top %d by Comfort Score:\n", total, showCount);
    printRankedList(ranked, total, duration, showCount);

    pick = getValidInt("\n  Book one now? (Enter slot number, or 0 to return): ", 0, showCount);
    if (pick > 0) {
        readShortCode("  Short Subject Code (2-5 chars, e.g., C-MKP): ", code);
        assignClass(batches, faculty, rooms, ranked[pick - 1].day,
                    ranked[pick - 1].startPeriod, duration,
                    bIdx, fIdx, rIdx, code, STATUS_EXTRA);
        printf("\n  [BOOKED] '%s*' confirmed on %s starting %s across all 3 grids!\n",
               code, DAY_NAMES[ranked[pick - 1].day],
               PERIOD_LABELS[ranked[pick - 1].startPeriod]);
    }
}

void printResourceBar(struct Timetable *tt) {
    int d, p, i, total = 0, extra = 0, streak, worstStreak = 0, pct, blocks;
    for (d = 0; d < DAYS; d++) {
        streak = 0;
        for (p = 0; p < PERIODS; p++) {
            if (tt->grid[d][p].isBooked != STATUS_FREE) {
                total++;
                if (tt->grid[d][p].isBooked == STATUS_EXTRA) extra++;
                streak++;
                if (streak > worstStreak) worstStreak = streak;
            } else {
                streak = 0;
            }
        }
    }

    pct = (total * 100) / MAX_SLOTS;
    blocks = (pct + 5) / 10;
    printf("  %-21s [", tt->name);
    for (i = 0; i < 10; i++) {
        printf("%c", (i < blocks) ? '#' : '-');
    }
    printf("] %2d/35 hrs (%2d%%) | Extra:%d | MaxStreak:%dh",
           total, pct, extra, worstStreak);
    if (worstStreak >= 4) {
        printf(" [!]");
    }
    printf("\n");
}

void displayWorkloadReport(struct Timetable batches[], struct Timetable faculty[],
                           struct Timetable rooms[]) {
    int i;
    printf("\n================ WEEKLY WORKLOAD & FATIGUE ANALYTICS ================\n");
    printf("  -- STUDENT BATCHES --\n");
    for (i = 0; i < NUM_BATCHES; i++) printResourceBar(&batches[i]);

    printf("\n  -- FACULTY WORKLOAD --\n");
    for (i = 0; i < NUM_FACULTY; i++) printResourceBar(&faculty[i]);

    printf("\n  -- CAMPUS LABS & ROOMS --\n");
    for (i = 0; i < NUM_ROOMS; i++) printResourceBar(&rooms[i]);
    printf("  Note: [!] flags any schedule with >= 4 consecutive back-to-back hrs.\n");
    printf("=====================================================================\n");
}

/* Unit 5 File Handling: Saves all synchronized timetables to a text file */
void exportReportToFile(struct Timetable batches[], struct Timetable faculty[],
                        struct Timetable rooms[]) {
    FILE *fp;
    int i, d, p;

    fp = fopen("slotsync_report.txt", "w");
    if (fp == NULL) {
        printf("\n  [ERROR] Could not create slotsync_report.txt.\n");
        return;
    }

    fprintf(fp, "=====================================================================\n");
    fprintf(fp, "         SLOTSYNC - SYNCHRONIZED CAMPUS TIMETABLE REPORT\n");
    fprintf(fp, "=====================================================================\n\n");

    for (i = 0; i < NUM_BATCHES; i++) {
        fprintf(fp, "TIMETABLE: %s\n", batches[i].name);
        fprintf(fp, "Day | 10-11  | 11-12  | 12-13  | 13-14  | 14-15  | 15-16  | 16-17  |\n");
        fprintf(fp, "----+--------+--------+--------+--------+--------+--------+--------+\n");
        for (d = 0; d < DAYS; d++) {
            fprintf(fp, "%-3s |", DAY_NAMES[d]);
            for (p = 0; p < PERIODS; p++) {
                fprintf(fp, " %-6s |", batches[i].grid[d][p].code);
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "\n");
    }

    for (i = 0; i < NUM_FACULTY; i++) {
        fprintf(fp, "FACULTY: %s\n", faculty[i].name);
        fprintf(fp, "Day | 10-11  | 11-12  | 12-13  | 13-14  | 14-15  | 15-16  | 16-17  |\n");
        fprintf(fp, "----+--------+--------+--------+--------+--------+--------+--------+\n");
        for (d = 0; d < DAYS; d++) {
            fprintf(fp, "%-3s |", DAY_NAMES[d]);
            for (p = 0; p < PERIODS; p++) {
                fprintf(fp, " %-6s |", faculty[i].grid[d][p].code);
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "\n");
    }

    for (i = 0; i < NUM_ROOMS; i++) {
        fprintf(fp, "ROOM/LAB: %s\n", rooms[i].name);
        fprintf(fp, "Day | 10-11  | 11-12  | 12-13  | 13-14  | 14-15  | 15-16  | 16-17  |\n");
        fprintf(fp, "----+--------+--------+--------+--------+--------+--------+--------+\n");
        for (d = 0; d < DAYS; d++) {
            fprintf(fp, "%-3s |", DAY_NAMES[d]);
            for (p = 0; p < PERIODS; p++) {
                fprintf(fp, " %-6s |", rooms[i].grid[d][p].code);
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    printf("\n  [SAVED] Complete synchronized report exported to 'slotsync_report.txt'!\n");
}
