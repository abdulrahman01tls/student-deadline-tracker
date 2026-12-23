/* Student Deadline Tracker - academic deadline manager (console application in C)
   Programming Fundamentals project, NUST PNEC.
   main.c: global data, the Start menu and the Main menu. */
#include "tracker.h"

/* All records live in these global arrays while the program runs. */
User       users[MAX_USERS];
Subject    subjects[MAX_SUBJECTS];
Deadline   deadlines[MAX_DEADLINES];
SharedItem shares[MAX_SHARES];
int userCount = 0, subjectCount = 0, deadlineCount = 0, shareCount = 0;
int nextSubjectId = 1, nextDeadlineId = 1, nextShareId = 1;
User *currentUser = NULL;                         /* points to the logged-in student */

/* Prints the Start menu and returns the student's choice. */
int showStartMenu(void) {
    printf("\n========== STUDENT DEADLINE TRACKER ==========\n");
    printf("1. Register\n2. Login\n0. Exit\n");
    return readInt("Enter your choice: ", 0, 2);
}

/* Main menu shown after login. It repeats until the student logs out. */
void showMainMenu(void) {
    int choice;
    do {
        clearScreen();
        printf("===== STUDENT DEADLINE TRACKER | Student %s =====\n", currentUser->studentId);
        showNotifications();                      /* reminder bar */
        printf("\n1. Manage Subjects\n2. Manage Deadlines\n3. Upcoming Deadlines\n");
        printf("4. Calendar View\n5. Shared Deadlines (%d new)\n0. Logout\n", countNewShares());

        choice = readInt("Enter your choice: ", 0, 5);
        switch (choice) {
            case 1: subjectMenu();                      break;
            case 2: deadlineMenu();                     break;
            case 3: showUpcoming(); pauseScreen();      break;
            case 4: showCalendar(); pauseScreen();      break;
            case 5: shareMenu();                        break;
        }
    } while (choice != 0);

    currentUser = NULL;
    printf("You have been logged out.\n");
}

int main(void) {
    loadAll();                                    /* read the text files into the arrays */

    while (1) {
        switch (showStartMenu()) {
            case 1: registerUser();                     break;
            case 2: if (loginUser()) showMainMenu();    break;
            case 0: saveAll(); printf("Goodbye!\n");    return 0;
        }
    }
}
