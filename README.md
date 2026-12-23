# Student Deadline Tracker

A deadline tracker for university students. Add your subjects, record quizzes, assignments, projects, OHTs and finals, see what is due next, and share a deadline with a classmate who missed class.

Built by first-year BS Computer Science students at NUST PNEC as a course project. It is not an official NUST product.

## Current status

The two halves work separately and are **not connected yet**.

| Part | Folder | Status |
|---|---|---|
| Console app in C | `backend/` | Working. Data is saved in text files. |
| Web pages in HTML and CSS | `frontend/` | Design only. The buttons and forms do nothing yet and the data shown is sample data. |
| Online version | - | Planned. See [the deployment plan](docs/DEPLOYMENT_PLAN.md). |

## What the C app does

- Register and log in with a student ID
- Add, view and delete subjects
- Add, view, edit, delete and complete deadlines
- List upcoming deadlines sorted by date
- Show a monthly calendar in the terminal
- Remind you after login about deadlines that are due or overdue
- Share a deadline with a classmate, who can accept or ignore it

## Run the C app

You need `gcc` (MinGW on Windows).

```
cd backend
gcc *.c -o deadline_tracker
```

Then run `.\deadline_tracker.exe` on Windows or `./deadline_tracker` on Linux and Mac. Run it from inside `backend`, so it can find the `data` folder.

> Passwords are only hidden with a Caesar shift, which we used as a course exercise. It is not secure, so do not use a real password.

## See the web pages

Open `frontend/index.html` in a browser. The login button is not active yet, so open `frontend/dashboard.html` to see the inside pages.

## Code layout

| File | Job |
|---|---|
| `main.c` | Global data, start menu and main menu |
| `auth.c` | Register, login, Caesar shift |
| `subject.c` | Subjects |
| `deadline.c` | Deadlines |
| `views.c` | Upcoming list, calendar, notifications |
| `share.c` | Sharing and the inbox |
| `fileio.c` | Loading and saving the text files |
| `utils.c` | Input and date helpers |
| `tracker.h` | Structures, constants and prototypes |

## Team

Built by Abdul Rahman and three classmates.
