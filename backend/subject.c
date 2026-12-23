/* subject.c - add, view and delete the subjects of the logged-in student */
#include "tracker.h"

/* Finds one of the current student's subjects by name. Returns NULL if none. */
Subject *findSubjectByName(const char *name) {
    for (int i = 0; i < subjectCount; i++)
        if (strcmp(subjects[i].ownerId, currentUser->studentId) == 0 &&
            strcmp(subjects[i].name, name) == 0)
            return &subjects[i];
    return NULL;
}

/* Returns the name of a subject from its ID. */
const char *getSubjectName(int subjectId) {
    for (int i = 0; i < subjectCount; i++)
        if (subjects[i].subjectId == subjectId)
            return subjects[i].name;
    return "Unknown";
}

/* Adds a subject for the current student and returns its new ID. */
int createSubject(const char *name) {
    Subject *s = &subjects[subjectCount++];
    s->subjectId = nextSubjectId++;
    strcpy(s->ownerId, currentUser->studentId);
    snprintf(s->name, sizeof s->name, "%s", name);
    return s->subjectId;
}

void addSubject(void) {
    char name[40];

    if (subjectCount >= MAX_SUBJECTS) {
        printf("Sorry, the subject limit has been reached.\n");
        return;
    }
    readLine("Subject name: ", name, sizeof name, 0);
    if (findSubjectByName(name) != NULL) {
        printf("You already have this subject.\n");
        return;
    }
    createSubject(name);
    saveAll();
    printf("Subject added.\n");
}

/* Prints the current student's subjects as a numbered list.
   The subject IDs are stored in ids[] (position 0 = number 1). Returns how many there are. */
int viewSubjects(int ids[]) {
    int count = 0;
    for (int i = 0; i < subjectCount; i++) {
        if (strcmp(subjects[i].ownerId, currentUser->studentId) == 0) {
            ids[count++] = subjects[i].subjectId;
            printf("%d. %s\n", count, subjects[i].name);
        }
    }
    if (count == 0)
        printf("You have no subjects yet. Add one first.\n");
    return count;
}

/* Lets the student pick a subject. Returns its ID, or 0 if there is none / cancelled. */
int chooseSubject(void) {
    int ids[MAX_SUBJECTS];
    int count = viewSubjects(ids);
    if (count == 0)
        return 0;
    int choice = readInt("Choose subject number (0 to cancel): ", 0, count);
    return choice == 0 ? 0 : ids[choice - 1];
}

void deleteSubject(void) {
    int id = chooseSubject();
    if (id == 0 || !confirm("Delete this subject and all its deadlines?"))
        return;

    for (int i = 0; i < deadlineCount; ) {        /* first remove its deadlines */
        if (deadlines[i].subjectId == id)
            removeDeadlineAt(i);
        else
            i++;
    }
    for (int i = 0; i < subjectCount; i++) {      /* then remove the subject itself */
        if (subjects[i].subjectId == id) {
            for (int j = i; j < subjectCount - 1; j++)
                subjects[j] = subjects[j + 1];    /* shift the rest one place left */
            subjectCount--;
            break;
        }
    }
    saveAll();
    printf("Subject deleted.\n");
}

void subjectMenu(void) {
    int ids[MAX_SUBJECTS];
    while (1) {
        printf("\n--- Manage Subjects ---\n1. Add subject\n2. View subjects\n3. Delete subject\n0. Back\n");
        switch (readInt("Enter your choice: ", 0, 3)) {
            case 1: addSubject();      break;
            case 2: viewSubjects(ids); break;
            case 3: deleteSubject();   break;
            case 0: return;
        }
    }
}
