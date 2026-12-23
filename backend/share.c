/* share.c - sharing deadlines with classmates and the "Shared with me" inbox */
#include "tracker.h"

/* How many new (not yet accepted or ignored) items are waiting for the current student. */
int countNewShares(void) {
    int count = 0;
    for (int i = 0; i < shareCount; i++)
        if (shares[i].status == 0 && strcmp(shares[i].toId, currentUser->studentId) == 0)
            count++;
    return count;
}

/* Sends a copy of one of my deadlines to a classmate's inbox. */
void shareDeadline(void) {
    char target[50];
    int pick, idx[MAX_DEADLINES];

    if (shareCount >= MAX_SHARES) {
        printf("Sorry, the sharing limit has been reached.\n");
        return;
    }
    int count = collectDeadlines(0, 0, idx);
    if (count == 0) {
        printf("You have no deadlines to share.\n");
        return;
    }
    printDeadlineList(idx, count);
    pick = readInt("Choose deadline number (0 to cancel): ", 0, count);
    if (pick == 0)
        return;

    readLine("Classmate's student ID or email: ", target, sizeof target, 0);
    User *to = findUserById(target);
    if (to == NULL)
        to = findUserByEmail(target);
    if (to == NULL) {
        printf("No student found with that ID or email.\n");
        return;
    }
    if (to == currentUser) {
        printf("You cannot share a deadline with yourself.\n");
        return;
    }

    Deadline *d = &deadlines[idx[pick - 1]];
    SharedItem *s = &shares[shareCount++];
    s->shareId = nextShareId++;
    strcpy(s->fromId, currentUser->studentId);
    strcpy(s->toId, to->studentId);
    snprintf(s->subjectName, sizeof s->subjectName, "%s", getSubjectName(d->subjectId));
    strcpy(s->type, d->type);
    strcpy(s->title, d->title);
    s->dueDate = d->dueDate;
    strcpy(s->notes, d->notes);
    s->status = 0;

    saveAll();
    printf("Deadline shared with %s.\n", to->studentId);
}

/* Accepting copies the item into my own deadlines (the subject is created if I do not have it). */
void acceptShared(int index) {
    SharedItem *s = &shares[index];

    if (deadlineCount >= MAX_DEADLINES || subjectCount >= MAX_SUBJECTS) {
        printf("Sorry, the program limit has been reached.\n");
        return;
    }
    Subject *subject = findSubjectByName(s->subjectName);
    int subjectId = (subject != NULL) ? subject->subjectId : createSubject(s->subjectName);

    Deadline *d = &deadlines[deadlineCount++];
    d->deadlineId = nextDeadlineId++;
    strcpy(d->ownerId, currentUser->studentId);
    d->subjectId = subjectId;
    strcpy(d->type, s->type);
    strcpy(d->title, s->title);
    d->dueDate = s->dueDate;
    strcpy(d->notes, s->notes);
    d->isDone = 0;

    s->status = 1;
    saveAll();
    printf("Accepted. The deadline was added to your subject \"%s\".\n", s->subjectName);
}

void ignoreShared(int index) {
    shares[index].status = 2;
    saveAll();
    printf("Ignored.\n");
}

/* Lists the new items for the current student and lets them accept or ignore one. */
void viewInbox(void) {
    int idx[MAX_SHARES], count = 0;

    printf("\n--- Shared with me ---\n");
    for (int i = 0; i < shareCount; i++) {
        if (shares[i].status == 0 && strcmp(shares[i].toId, currentUser->studentId) == 0) {
            const SharedItem *s = &shares[i];
            idx[count++] = i;
            printf("%d. From %s: [%s] %s (%s) - due ", count, s->fromId, s->type, s->title, s->subjectName);
            printDate(s->dueDate);
            printf("\n");
            if (s->notes[0] != '\0')
                printf("      Notes: %s\n", s->notes);
        }
    }
    if (count == 0) {
        printf("No new shared deadlines.\n");
        return;
    }

    int choice = readInt("Choose a number (0 to go back): ", 0, count);
    if (choice == 0)
        return;
    printf("1. Accept  2. Ignore\n");
    if (readInt("Enter your choice: ", 1, 2) == 1)
        acceptShared(idx[choice - 1]);
    else
        ignoreShared(idx[choice - 1]);
}

void shareMenu(void) {
    while (1) {
        printf("\n--- Shared Deadlines ---\n1. Share a deadline\n2. Shared with me (%d new)\n0. Back\n",
               countNewShares());
        switch (readInt("Enter your choice: ", 0, 2)) {
            case 1: shareDeadline(); break;
            case 2: viewInbox();     break;
            case 0: return;
        }
    }
}
