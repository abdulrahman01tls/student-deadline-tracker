/* views.c - sorted upcoming list, text calendar and the notification bar */
#include "tracker.h"

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Bubble sort: puts the positions in idx[] in order of due date (earliest first). */
void sortDeadlines(int idx[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (compareDates(deadlines[idx[j]].dueDate, deadlines[idx[j + 1]].dueDate) > 0)
                swap(&idx[j], &idx[j + 1]);
}

/* Shows all pending deadlines of all subjects, earliest first. */
void showUpcoming(void) {
    int idx[MAX_DEADLINES];
    int count = collectDeadlines(0, 1, idx);

    printf("\n--- Upcoming Deadlines ---\n");
    if (count == 0) {
        printf("No pending deadlines.\n");
        return;
    }
    printDeadlineList(idx, count);

    int choice = readInt("Enter a number to mark it as done (0 to go back): ", 0, count);
    if (choice > 0) {
        deadlines[idx[choice - 1]].isDone = 1;
        saveAll();
        printf("Marked as done.\n");
    }
}

/* Returns 1 if the current student has a deadline on this day. */
static int hasDeadlineOn(int day, int month, int year) {
    for (int i = 0; i < deadlineCount; i++) {
        Deadline *d = &deadlines[i];
        if (strcmp(d->ownerId, currentUser->studentId) == 0 &&
            d->dueDate.day == day && d->dueDate.month == month && d->dueDate.year == year)
            return 1;
    }
    return 0;
}

/* Prints a Mon-Sun calendar for a month. Days with a deadline get a * mark. */
void showCalendar(void) {
    const char *monthNames[] = {"January", "February", "March", "April", "May", "June", "July",
                                "August", "September", "October", "November", "December"};
    int idx[MAX_DEADLINES];

    int month = readInt("Month (1-12): ", 1, 12);
    int year = readInt("Year (2000-2100): ", 2000, 2100);

    printf("\n        %s %d\n", monthNames[month - 1], year);
    printf(" Mon  Tue  Wed  Thu  Fri  Sat  Sun\n");

    int start = dayOfWeek(1, month, year);        /* weekday of the 1st */
    for (int i = 0; i < start; i++)
        printf("     ");                          /* empty cells before the 1st */
    for (int day = 1; day <= daysInMonth(month, year); day++) {
        printf(" %2d%c ", day, hasDeadlineOn(day, month, year) ? '*' : ' ');
        if ((start + day) % 7 == 0)               /* Sunday: start a new row */
            printf("\n");
    }
    printf("\n* = deadline on this day\n\nDeadlines in this month:\n");

    int count = collectDeadlines(0, 0, idx), found = 0;
    for (int k = 0; k < count; k++) {
        Deadline *d = &deadlines[idx[k]];
        if (d->dueDate.month == month && d->dueDate.year == year) {
            printf(" %02d  [%s] %s (%s)\n", d->dueDate.day, d->type, d->title, getSubjectName(d->subjectId));
            found++;
        }
    }
    if (found == 0)
        printf(" None.\n");
}

/* The reminder: shows pending deadlines that are overdue, due today or due tomorrow. */
void showNotifications(void) {
    Date today = getToday();
    Date tomorrow = nextDay(today);
    int idx[MAX_DEADLINES];
    int count = collectDeadlines(0, 1, idx), shown = 0;

    printf("\n---------- NOTIFICATIONS ----------\n");
    for (int k = 0; k < count; k++) {
        Deadline *d = &deadlines[idx[k]];
        const char *label = NULL;
        if (compareDates(d->dueDate, today) < 0)
            label = "OVERDUE";
        else if (compareDates(d->dueDate, today) == 0)
            label = "TODAY";
        else if (compareDates(d->dueDate, tomorrow) == 0)
            label = "TOMORROW";

        if (label != NULL) {
            printf(" [%-8s] %s - %s, ", label, d->title, getSubjectName(d->subjectId));
            printDate(d->dueDate);
            printf("\n");
            shown++;
        }
    }
    if (shown == 0)
        printf(" No pending reminders.\n");
    printf("-----------------------------------\n");
}
