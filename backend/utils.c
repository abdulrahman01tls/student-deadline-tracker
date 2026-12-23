/* utils.c - input reading, date helpers and other small helper functions */
#include <stdlib.h>
#include <time.h>
#include "tracker.h"

/* Reads one line of text into buf. Keeps asking if the line is empty (unless allowEmpty). */
void readLine(const char *prompt, char *buf, int size, int allowEmpty) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin) == NULL)
            exit(0);                              /* input closed: stop the program */

        char *newline = strchr(buf, '\n');
        if (newline != NULL)
            *newline = '\0';                      /* remove the Enter key */
        else {
            int c;                                /* line was too long: throw away the rest */
            while ((c = getchar()) != '\n' && c != EOF);
        }

        for (char *p = buf; *p != '\0'; p++)      /* '|' separates fields in our files */
            if (*p == '|')
                *p = '-';

        if (buf[0] != '\0' || allowEmpty)
            return;
        printf("This field cannot be empty.\n");
    }
}

/* Asks for a whole number between min and max and keeps asking until it gets one. */
int readInt(const char *prompt, int min, int max) {
    char buf[20], extra;
    int number;
    while (1) {
        readLine(prompt, buf, sizeof buf, 0);
        if (sscanf(buf, "%d %c", &number, &extra) == 1 && number >= min && number <= max)
            return number;
        printf("Invalid choice. Enter a number from %d to %d.\n", min, max);
    }
}

/* Asks for a date typed as DD-MM-YYYY and keeps asking until it is a real date. */
Date readDate(const char *prompt) {
    char buf[20];
    Date d;
    while (1) {
        readLine(prompt, buf, sizeof buf, 0);
        if (sscanf(buf, "%d-%d-%d", &d.day, &d.month, &d.year) == 3 &&
            isValidDate(d.day, d.month, d.year))
            return d;
        printf("Invalid date. Use DD-MM-YYYY, for example 15-12-2026.\n");
    }
}

/* Cuts a line at every '|' and stores a pointer to each piece in fields[].
   Returns how many pieces were found (empty pieces are kept). */
int splitLine(char *line, char *fields[], int max) {
    int count = 0;
    fields[count++] = line;
    for (char *p = line; *p != '\0' && count < max; p++) {
        if (*p == '|') {
            *p = '\0';
            fields[count++] = p + 1;
        }
    }
    return count;
}

/* Asks a yes/no question. Returns 1 for yes, 0 for no. */
int confirm(const char *message) {
    printf("%s\n", message);
    return readInt("1 = Yes, 0 = No: ", 0, 1);
}

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}

int isValidDate(int day, int month, int year) {
    return year >= 2000 && year <= 2100 && month >= 1 && month <= 12 &&
           day >= 1 && day <= daysInMonth(month, year);
}

/* Returns the weekday of a date: 0 = Monday ... 6 = Sunday. */
int dayOfWeek(int day, int month, int year) {
    int offset[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (month < 3)
        year--;
    int weekday = (year + year / 4 - year / 100 + year / 400 + offset[month - 1] + day) % 7;
    return (weekday + 6) % 7;                     /* shift so that Monday is 0 */
}

/* Turns each date into one number (YYYYMMDD) so dates can be compared.
   Result < 0: a is earlier, 0: same day, > 0: a is later. */
int compareDates(Date a, Date b) {
    return (a.year * 10000 + a.month * 100 + a.day) -
           (b.year * 10000 + b.month * 100 + b.day);
}

/* Returns the date of the following day. */
Date nextDay(Date d) {
    d.day++;
    if (d.day > daysInMonth(d.month, d.year)) {
        d.day = 1;
        d.month++;
        if (d.month > 12) {
            d.month = 1;
            d.year++;
        }
    }
    return d;
}

/* Reads today's date from the computer clock. */
Date getToday(void) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    Date today = {t->tm_mday, t->tm_mon + 1, t->tm_year + 1900};
    return today;
}

void printDate(Date d) {
    printf("%02d-%02d-%04d", d.day, d.month, d.year);
}

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen(void) {
    char buf[10];
    readLine("\nPress Enter to continue...", buf, sizeof buf, 1);
}
