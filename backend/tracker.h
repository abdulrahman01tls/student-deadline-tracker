/* tracker.h - structures, constants and function prototypes for Student Deadline Tracker */
#ifndef TRACKER_H
#define TRACKER_H

#include <stdio.h>
#include <string.h>

/* ---------- limits and settings ---------- */
#define MAX_USERS     100
#define MAX_SUBJECTS  200
#define MAX_DEADLINES 500
#define MAX_SHARES    200
#define LINE_LEN      512        /* longest line we read from a data file */
#define DATA_DIR      "data/"    /* folder that holds the text files */

/* ---------- structures ---------- */
typedef struct {                 /* a calendar date */
    int day, month, year;
} Date;

typedef struct {                 /* one student account */
    char studentId[16];
    char email[50];
    char password[30];           /* stored with Caesar shift */
} User;

typedef struct {                 /* a subject of one student */
    int  subjectId;
    char ownerId[16];            /* studentId of the owner */
    char name[40];
} Subject;

typedef struct {                 /* one quiz, assignment, project, OHT or final */
    int  deadlineId;
    char ownerId[16];
    int  subjectId;
    char type[12];
    char title[40];
    Date dueDate;
    char notes[100];
    int  isDone;                 /* 0 = pending, 1 = done */
} Deadline;

typedef struct {                 /* a deadline sent to a classmate */
    int  shareId;
    char fromId[16];
    char toId[16];
    char subjectName[40];
    char type[12];
    char title[40];
    Date dueDate;
    char notes[100];
    int  status;                 /* 0 = new, 1 = accepted, 2 = ignored */
} SharedItem;

/* ---------- global data (defined in main.c) ---------- */
extern User       users[MAX_USERS];
extern Subject    subjects[MAX_SUBJECTS];
extern Deadline   deadlines[MAX_DEADLINES];
extern SharedItem shares[MAX_SHARES];
extern int userCount, subjectCount, deadlineCount, shareCount;
extern int nextSubjectId, nextDeadlineId, nextShareId;   /* next free ID numbers */
extern User *currentUser;                                /* the logged-in student */

/* ---------- main.c ---------- */
int  showStartMenu(void);
void showMainMenu(void);

/* ---------- auth.c ---------- */
void  registerUser(void);
int   loginUser(void);
User *findUserById(const char *id);
User *findUserByEmail(const char *email);
int   isValidEmail(const char *email);
void  caesarEncrypt(char *text);

/* ---------- subject.c ---------- */
void     subjectMenu(void);
void     addSubject(void);
int      viewSubjects(int ids[]);
void     deleteSubject(void);
int      chooseSubject(void);
int      createSubject(const char *name);
Subject *findSubjectByName(const char *name);
const char *getSubjectName(int subjectId);

/* ---------- deadline.c ---------- */
void deadlineMenu(void);
void addDeadline(int subjectId);
void viewDeadlines(int subjectId);
void editDeadline(int subjectId);
void deleteDeadline(int subjectId);
void markDone(int subjectId);
void removeDeadlineAt(int index);
int  collectDeadlines(int subjectId, int onlyPending, int idx[]);
void printDeadlineList(const int idx[], int n);

/* ---------- views.c ---------- */
void sortDeadlines(int idx[], int n);
void showUpcoming(void);
void showCalendar(void);
void showNotifications(void);

/* ---------- share.c ---------- */
void shareMenu(void);
void shareDeadline(void);
void viewInbox(void);
void acceptShared(int index);
void ignoreShared(int index);
int  countNewShares(void);

/* ---------- fileio.c ---------- */
void loadAll(void);
void saveAll(void);

/* ---------- utils.c ---------- */
void readLine(const char *prompt, char *buf, int size, int allowEmpty);
int  readInt(const char *prompt, int min, int max);
Date readDate(const char *prompt);
int  splitLine(char *line, char *fields[], int max);
int  confirm(const char *message);
int  isLeapYear(int year);
int  daysInMonth(int month, int year);
int  isValidDate(int day, int month, int year);
int  dayOfWeek(int day, int month, int year);
int  compareDates(Date a, Date b);
Date nextDay(Date d);
Date getToday(void);
void printDate(Date d);
void clearScreen(void);
void pauseScreen(void);

#endif
