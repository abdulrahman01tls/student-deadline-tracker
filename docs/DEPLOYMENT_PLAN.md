# Deployment plan

Goal: a free app that students open from a link and install on their phone.

## Chosen setup

| Need | Tool | Free limit that matters |
|---|---|---|
| Web pages | Cloudflare Pages | 500 builds a month |
| Accounts and database | Supabase | 500 MB database; project pauses after a week without activity |
| Phone app | Progressive Web App (PWA) | No app store needed |

Pages (HTML, CSS, JavaScript) -> Supabase (login and database)

## Where the C code fits

The C program waits for typed input in a terminal and saves to local text files, so a web page cannot call it directly. We keep it as the working reference and move its rules into JavaScript.

| C today | Online version |
|---|---|
| `auth.c` with Caesar shift | Supabase Auth |
| `fileio.c` with text files | Supabase tables |
| `subject.c`, `deadline.c`, `share.c` | JavaScript calls to the database |
| `views.c` | JavaScript for the list, calendar and reminders |

## Database tables

- `profiles`: id, student_id, full_name, program
- `subjects`: id, owner_id, name, code, semester
- `deadlines`: id, owner_id, subject_id, type, title, due_date, notes, is_done
- `shares`: id, from_id, to_id, subject_name, type, title, due_date, notes, status

Row Level Security must be on for every table, so each student can read only their own rows and shares sent to them.

## Steps

1. Prepare the pages: move the repeated CSS into one `style.css` and make the layout fit phones.
2. Create the Supabase project, tables and security rules.
3. Connect register and login.
4. Connect subjects and deadlines.
5. Connect dashboard, calendar and sharing.
6. Add the PWA files (manifest, icon, service worker).
7. Put it online with Cloudflare Pages, connected to this repository.
8. Test with 5 to 10 classmates, fix problems, then share the link widely.

## Before real students use it

- Test with two accounts that one cannot see the other's data.
- Never put the Supabase `service_role` key in the pages or this repository.
- Do not use the NUST name or logo as if this were an official university app.
- Export a backup of the database regularly.

## Later

- Email reminders one day before a deadline (needs an email service).
- Android app store release (Google Play charges a registration fee).
