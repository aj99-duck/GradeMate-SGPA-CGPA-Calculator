# GradeMate – Student SGPA & CGPA Calculator

GradeMate is a small, menu-driven terminal program for recording subjects, credits, and letter grades. It calculates each semester's SGPA, a credit-weighted CGPA across all entered subjects, the percentage conversion, and a report of F-grade backlogs. The project is intended for first-year students learning basic C programming.

## Features

- Enter up to 10 semesters and 20 subjects in each semester.
- Record subject names, positive whole-number credits, and grades.
- Accept grades in uppercase or lowercase: O, A+, A, B+, B, C, P, F.
- Calculate semester-wise SGPA and overall credit-weighted CGPA.
- Convert CGPA to percentage using the requested multiplier of 9.5.
- Find every F-grade subject and list its semester and credits.
- Menu options for semester results, overall results, backlogs, and a complete report.
- Re-prompt for blank names, invalid grades, invalid menu entries, and invalid counts or credits.
- Uses standard C libraries only; no database, framework, or third-party library.

## Technology

- C99 (standard C libraries)
- GCC compiler
- Terminal or command prompt

## Grade points

| Grade | O | A+ | A | B+ | B | C | P | F |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Points | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 0 |

## Formulas

```text
SGPA = sum(subject credits * subject grade points) / total semester credits
CGPA = sum(all subject credits * their grade points) / total credits across all semesters
Percentage = CGPA * 9.5
```

CGPA is calculated directly from all subjects. The program does not average the semester SGPAs, because semesters can have different credit totals.

## Compile and run

### Linux or macOS

From this folder, run:

```bash
gcc main.c -o grademate
./grademate
```

For a stricter compile that also checks common warnings, use `gcc -std=c99 -Wall -Wextra -pedantic main.c -o grademate`.

### Windows (GCC / MinGW)

From Command Prompt or PowerShell in this folder, run:

```powershell
gcc main.c -o grademate.exe
grademate.exe
```

For a stricter compile that also checks common warnings, use `gcc -std=c99 -Wall -Wextra -pedantic main.c -o grademate.exe`.

You need GCC installed and available on your PATH. The `.gitignore` excludes the compiled executable.

## Sample calculation

For the sample subjects below, the total credits are 13. The weighted points are 113, giving an SGPA of about 8.6923.

| Subject | Credits | Grade | Weighted points |
|---|---:|---|---:|
| Mathematics | 4 | O | 40 |
| Physics | 3 | A+ | 27 |
| Programming | 4 | A | 32 |
| English | 2 | B+ | 14 |
| **Total** | **13** |  | **113** |

The prompt example sometimes states 114 weighted points and 8.7692 SGPA. Those values do not match the listed subjects: 40 + 27 + 32 + 14 = 113, and 113 / 13 = 8.6923. GradeMate uses the formula and the listed subject data.

## Sample output

```text
Semester credits: 13 | Weighted points: 113 | SGPA: 8.6923
Cumulative credits      : 13
Weighted grade points   : 113
CGPA                    : 8.6923
Percentage (CGPA x 9.5): 82.58%
```

## Screenshots

This project is a terminal application. Add terminal screenshots here after compiling and running it, for example:

```text
![GradeMate menu](screenshots/menu.png)
```

## Possible future improvements

- Save and load student records from a text file.
- Allow users to edit or remove a previously entered semester.
- Let users configure the percentage multiplier for their university.
- Add more input and calculation test cases.

## GitHub profile

Create a repository named `GradeMate-SGPA-CGPA-Calculator`, upload the files in this folder, and push the `main` branch. To pin it on your profile, open your GitHub profile, choose **Customize your pins**, select the repository, and save.
