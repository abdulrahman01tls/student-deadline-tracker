/* deadline.c - add, view, edit, delete and complete deadlines */
#include "tracker.h"

static const char *typeNames[] = {"Quiz", "Assignment", "Project", "OHT", "Final Exam"};

/* Fills idx[] with the positions (in the deadlines array) of the current student's
   deadlines, sorted by date. subjectId 0 = all subjects. onlyPending 1 = skip done ones.
   Returns how many were found. */
int collectDeadlines(int subjectId, int onlyPending, int idx[]) {
    int count = 0;
    for (int i = 0; i < deadlineCount; i++) {
        Deadline *d = &deadlines[i];
        if (strcmp(d->ownerId, currentUser->studentId) != 0)
            continue;
        if (subjectId != 0 && d->subjectId != subjectId)
            continue;
        if (onlyPending && d->isDone)
            continue;
        idx[count++] = i;
    }
    sortDeadlines(idx, count);
    return count;
}

/* Prints a numbered list of the deadlines whose positions are in idx[]. */
void printDeadlineList(const int idx[], int n) {
    for (int k = 0; k < n; k++) {
        const Deadline *d = &deadlines[idx[k]];
        printf("%2d. [%s] %s (%s) - due ", k + 1, d->type, d->title, getSubjectName(d->subjectId));
        printDate(d->dueDate);
        printf(" - %s\n", d->isDone ? "Done" : "Pending");
        if (d->notes[0] != '\0')
            printf("      Notes: %s\n", d->notes);
    }
}

/* Shows the deadlines and lets the student choose one.
   Returns its position in the deadlines array, or -1 if none / cancelled. */
static int pickDeadline(int subjectId) {
    int idx[MAX_DEADLINES];
    int count = collectDeadlines(subjectId, 0, idx);
    if (count == 0) {
        printf("No deadlines yet.\n");
        return -1;
    }
    printDeadlineList(idx, count);
    int choice = readInt("Choose deadline number (0 to cancel): ", 0, count);
    return choice == 0 ? -1 : idx[choice - 1];
}

/* Removes one deadline from the array by shifting the others one place left. */
void removeDeadlineAt(int index) {
    for (int j = index; j < deadlineCount - 1; j++)
        deadlines[j] = deadlines[j + 1];
    deadlineCount--;
}

void addDeadline(int subjectId) {
    if (deadlineCount >= MAX_DEADLINES) {
        printf("Sorry, the deadline limit has been reached.\n");
        return;
    }
    Deadline *d = &deadlines[deadlineCount];

    printf("1. Quiz  2. Assignment  3. Project  4. OHT  5. Final Exam\n");
    int type = readInt("Choose type: ", 1, 5);
    strcpy(d->type, typeNames[type - 1]);
    readLine("Title: ", d->title, sizeof d->title, 0);
    d->dueDate = readDate("Due date (DD-MM-YYYY): ");
    readLine("Notes (optional): ", d->notes, sizeof d->notes, 1);

    d->deadlineId = nextDeadlineId++;
    strcpy(d->ownerId, currentUser->studentId);
    d->subjectId = subjectId;
    d->isDone = 0;
    deadlineCount++;

    saveAll();
    printf("Deadline added.\n");
}

void viewDeadlines(int subjectId) {
    int idx[MAX_DEADLINES];
    int count = collectDeadlines(subjectId, 0, idx);
    if (count == 0)
        printf("No deadlines yet.\n");
    else
        printDeadlineList(idx, count);
}

void editDeadline(int subjectId) {
    int i = pickDeadline(subjectId);
    if (i < 0)
        return;

    printf("1. Title  2. Due date  3. Notes\n");
    switch (readInt("What do you want to change? ", 1, 3)) {
        case 1: readLine("New title: ", deadlines[i].title, sizeof deadlines[i].title, 0); break;
        case 2: deadlines[i].dueDate = readDate("New due date (DD-MM-YYYY): ");            break;
        case 3: readLine("New notes: ", deadlines[i].notes, sizeof deadlines[i].notes, 1); break;
    }
    saveAll();
    printf("Deadline updated.\n");
}

void deleteDeadline(int subjectId) {
    int i = pickDeadline(subjectId);
    if (i < 0 || !confirm("Delete this deadline?"))
        return;
    removeDeadlineAt(i);
    saveAll();
    printf("Deadline deleted.\n");
}

void markDone(int subjectId) {
    int i = pickDeadline(subjectId);
    if (i < 0)
        return;
    deadlines[i].isDone = 1;
    saveAll();
    printf("Marked as done.\n");
}

/* Menu for the deadlines of one subject. */
void deadlineMenu(void) {
    int subjectId = chooseSubject();
    if (subjectId == 0)
        return;

    while (1) {
        printf("\n--- Deadlines: %s ---\n", getSubjectName(subjectId));
        printf("1. Add deadline\n2. View deadlines\n3. Edit deadline\n");
        printf("4. Delete deadline\n5. Mark as done\n0. Back\n");
        switch (readInt("Enter your choice: ", 0, 5)) {
            case 1: addDeadline(subjectId);    break;
            case 2: viewDeadlines(subjectId);  break;
            case 3: editDeadline(subjectId);   break;
            case 4: deleteDeadline(subjectId); break;
            case 5: markDone(subjectId);       break;
            case 0: return;
        }
    }
}
