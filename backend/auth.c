/* auth.c - registration, login and the Caesar shift for passwords */
#include <ctype.h>
#include "tracker.h"

#define SHIFT 3                  /* how many places the password is moved */

/* Moves every letter and digit forward by SHIFT places (z wraps to c, 9 wraps to 2). */
void caesarEncrypt(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char c = (unsigned char)text[i];
        if (islower(c))
            text[i] = (c - 'a' + SHIFT) % 26 + 'a';
        else if (isupper(c))
            text[i] = (c - 'A' + SHIFT) % 26 + 'A';
        else if (isdigit(c))
            text[i] = (c - '0' + SHIFT) % 10 + '0';
    }
}

/* Searches the users array. Returns a pointer to the user, or NULL if not found. */
User *findUserById(const char *id) {
    for (int i = 0; i < userCount; i++)
        if (strcmp(users[i].studentId, id) == 0)
            return &users[i];
    return NULL;
}

User *findUserByEmail(const char *email) {
    for (int i = 0; i < userCount; i++)
        if (strcmp(users[i].email, email) == 0)
            return &users[i];
    return NULL;
}

/* A simple check: there must be an @ with some text before it and a dot after it. */
int isValidEmail(const char *email) {
    const char *at = strchr(email, '@');
    return at != NULL && at != email && strchr(at, '.') != NULL;
}

void registerUser(void) {
    User u;

    if (userCount >= MAX_USERS) {
        printf("Sorry, the user limit has been reached.\n");
        return;
    }

    while (1) {                                   /* student ID must be new */
        readLine("Student ID: ", u.studentId, sizeof u.studentId, 0);
        if (findUserById(u.studentId) == NULL)
            break;
        printf("This student ID is already registered. Try again.\n");
    }

    while (1) {                                   /* email must be valid and new */
        readLine("Email: ", u.email, sizeof u.email, 0);
        if (!isValidEmail(u.email))
            printf("Invalid email. Example: name@example.com\n");
        else if (findUserByEmail(u.email) != NULL)
            printf("This email is already registered. Try again.\n");
        else
            break;
    }

    readLine("Password: ", u.password, sizeof u.password, 0);
    caesarEncrypt(u.password);                    /* never store the real password */

    users[userCount++] = u;
    saveAll();
    printf("Registration successful. You can log in now.\n");
}

/* Gives the student 3 attempts. Returns 1 if login worked, otherwise 0. */
int loginUser(void) {
    char id[16], password[30];

    for (int attempt = 1; attempt <= 3; attempt++) {
        readLine("Student ID: ", id, sizeof id, 0);
        readLine("Password: ", password, sizeof password, 0);
        caesarEncrypt(password);                  /* compare the shifted forms */

        User *u = findUserById(id);
        if (u != NULL && strcmp(u->password, password) == 0) {
            currentUser = u;
            return 1;
        }
        printf("Wrong ID or password. Attempts left: %d\n", 3 - attempt);
    }
    return 0;
}
