/* fileio.c - loading and saving the four text files.
   Each line is one record and the fields are separated by the | character. */
#include <stdlib.h>
#include "tracker.h"

/* Opens a file inside the data folder. Returns NULL on failure. */
static FILE *openDataFile(const char *name, const char *mode) {
    char path[100];
    snprintf(path, sizeof path, DATA_DIR "%s", name);
    FILE *fp = fopen(path, mode);
    if (fp == NULL && mode[0] == 'w')
        printf("Warning: could not save %s. Does the data folder exist?\n", path);
    return fp;
}

/* Turns text such as "15-12-2026" into a Date. */
static Date parseDate(const char *text) {
    Date d = {0, 0, 0};
    sscanf(text, "%d-%d-%d", &d.day, &d.month, &d.year);
    return d;
}

/* ---------- loading ---------- */

static void loadUsers(void) {
    FILE *fp = openDataFile("users.txt", "r");
    char line[LINE_LEN], *f[3];
    if (fp == NULL)
        return;                                   /* first run: file does not exist yet */
    while (fgets(line, sizeof line, fp) != NULL && userCount < MAX_USERS) {
        line[strcspn(line, "\r\n")] = '\0';
        if (splitLine(line, f, 3) < 3)
            continue;                             /* skip a damaged line */
        User *u = &users[userCount++];
        snprintf(u->studentId, sizeof u->studentId, "%s", f[0]);
        snprintf(u->email, sizeof u->email, "%s", f[1]);
        snprintf(u->password, sizeof u->password, "%s", f[2]);
    }
    fclose(fp);
}

static void loadSubjects(void) {
    FILE *fp = openDataFile("subjects.txt", "r");
    char line[LINE_LEN], *f[3];
    if (fp == NULL)
        return;
    while (fgets(line, sizeof line, fp) != NULL && subjectCount < MAX_SUBJECTS) {
        line[strcspn(line, "\r\n")] = '\0';
        if (splitLine(line, f, 3) < 3)
            continue;
        Subject *s = &subjects[subjectCount++];
        s->subjectId = atoi(f[0]);
        snprintf(s->ownerId, sizeof s->ownerId, "%s", f[1]);
        snprintf(s->name, sizeof s->name, "%s", f[2]);
        if (s->subjectId >= nextSubjectId)
            nextSubjectId = s->subjectId + 1;     /* continue after the highest ID */
    }
    fclose(fp);
}

static void loadDeadlines(void) {
    FILE *fp = openDataFile("deadlines.txt", "r");
    char line[LINE_LEN], *f[8];
    if (fp == NULL)
        return;
    while (fgets(line, sizeof line, fp) != NULL && deadlineCount < MAX_DEADLINES) {
        line[strcspn(line, "\r\n")] = '\0';
        if (splitLine(line, f, 8) < 8)
            continue;
        Deadline *d = &deadlines[deadlineCount++];
        d->deadlineId = atoi(f[0]);
        snprintf(d->ownerId, sizeof d->ownerId, "%s", f[1]);
        d->subjectId = atoi(f[2]);
        snprintf(d->type, sizeof d->type, "%s", f[3]);
        snprintf(d->title, sizeof d->title, "%s", f[4]);
        d->dueDate = parseDate(f[5]);
        snprintf(d->notes, sizeof d->notes, "%s", f[6]);
        d->isDone = atoi(f[7]);
        if (d->deadlineId >= nextDeadlineId)
            nextDeadlineId = d->deadlineId + 1;
    }
    fclose(fp);
}

static void loadShares(void) {
    FILE *fp = openDataFile("shared.txt", "r");
    char line[LINE_LEN], *f[9];
    if (fp == NULL)
        return;
    while (fgets(line, sizeof line, fp) != NULL && shareCount < MAX_SHARES) {
        line[strcspn(line, "\r\n")] = '\0';
        if (splitLine(line, f, 9) < 9)
            continue;
        SharedItem *s = &shares[shareCount++];
        s->shareId = atoi(f[0]);
        snprintf(s->fromId, sizeof s->fromId, "%s", f[1]);
        snprintf(s->toId, sizeof s->toId, "%s", f[2]);
        snprintf(s->subjectName, sizeof s->subjectName, "%s", f[3]);
        snprintf(s->type, sizeof s->type, "%s", f[4]);
        snprintf(s->title, sizeof s->title, "%s", f[5]);
        s->dueDate = parseDate(f[6]);
        snprintf(s->notes, sizeof s->notes, "%s", f[7]);
        s->status = atoi(f[8]);
        if (s->shareId >= nextShareId)
            nextShareId = s->shareId + 1;
    }
    fclose(fp);
}

void loadAll(void) {
    loadUsers();
    loadSubjects();
    loadDeadlines();
    loadShares();
}

/* ---------- saving ---------- */

static void saveUsers(void) {
    FILE *fp = openDataFile("users.txt", "w");
    if (fp == NULL)
        return;
    for (int i = 0; i < userCount; i++)
        fprintf(fp, "%s|%s|%s\n", users[i].studentId, users[i].email, users[i].password);
    fclose(fp);
}

static void saveSubjects(void) {
    FILE *fp = openDataFile("subjects.txt", "w");
    if (fp == NULL)
        return;
    for (int i = 0; i < subjectCount; i++)
        fprintf(fp, "%d|%s|%s\n", subjects[i].subjectId, subjects[i].ownerId, subjects[i].name);
    fclose(fp);
}

static void saveDeadlines(void) {
    FILE *fp = openDataFile("deadlines.txt", "w");
    if (fp == NULL)
        return;
    for (int i = 0; i < deadlineCount; i++) {
        Deadline *d = &deadlines[i];
        fprintf(fp, "%d|%s|%d|%s|%s|%02d-%02d-%04d|%s|%d\n", d->deadlineId, d->ownerId, d->subjectId,
                d->type, d->title, d->dueDate.day, d->dueDate.month, d->dueDate.year, d->notes, d->isDone);
    }
    fclose(fp);
}

static void saveShares(void) {
    FILE *fp = openDataFile("shared.txt", "w");
    if (fp == NULL)
        return;
    for (int i = 0; i < shareCount; i++) {
        SharedItem *s = &shares[i];
        fprintf(fp, "%d|%s|%s|%s|%s|%s|%02d-%02d-%04d|%s|%d\n", s->shareId, s->fromId, s->toId,
                s->subjectName, s->type, s->title, s->dueDate.day, s->dueDate.month, s->dueDate.year,
                s->notes, s->status);
    }
    fclose(fp);
}

void saveAll(void) {
    saveUsers();
    saveSubjects();
    saveDeadlines();
    saveShares();
}
