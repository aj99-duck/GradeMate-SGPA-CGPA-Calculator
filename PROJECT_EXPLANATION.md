# GradeMate Project Explanation

## What the project does

GradeMate is a terminal-based C program for entering semester subjects, their credits, and their letter grades. It converts grades to points, calculates semester SGPA and overall CGPA, converts CGPA to a percentage, and lists subjects with an F grade as backlogs.

## Grade conversion

The function `getGradePoint` checks the grade using an `if` / `else if` ladder. It assigns the point value below:

| Grade | O | A+ | A | B+ | B | C | P | F |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Points | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 0 |

Before comparing, the function changes each grade character to uppercase, so `a+` and `A+` are treated the same.

## SGPA and CGPA calculations

For each subject, the program multiplies the credit value by the grade points. These products are called weighted grade points.

```text
SGPA = semester weighted grade points / semester credits
CGPA = weighted grade points from all subjects / credits from all subjects
Percentage = CGPA * 9.5
```

The program calculates CGPA directly from all subjects across all semesters. This is important because a plain average of semester SGPAs would give a small semester the same influence as a large semester, even when their credit totals differ.

## Arrays and structures

An array is a fixed-size group of values of the same type. `semesters` is an array that can hold up to 10 semester records. Each semester has a `subjects` array that can hold up to 20 subjects.

The `Subject` structure groups related details: subject name, credits, letter grade, and grade points. The `Semester` structure groups the semester name, its subjects, and calculated totals. Using these two structures keeps each record's information together and makes the loops easier to follow.

## Functions in the project

- `displayMenu` prints the menu and uses a `switch` to call the requested action.
- `readLine` reads a complete line of text and discards input that is too long.
- `readInteger` repeatedly asks until a whole number within the allowed range is entered.
- `readName` trims spaces and rejects an empty name.
- `getGradePoint` validates a grade and returns its point value.
- `enterSemesterDetails` collects semester and subject information.
- `calculateSGPA` totals the credits and weighted points for one semester.
- `calculateCGPA` loops over all subjects in all semesters and calculates the cumulative weighted average.
- `calculatePercentage` multiplies CGPA by 9.5.
- `countBacklogs` counts subjects whose stored grade is F.
- `displayBacklogs` prints the F-grade subjects and their semester names.
- `displayAcademicReport` prints detailed subject rows and calls the overall and backlog reports.

## Backlog detection

When a grade is entered, it is normalized to uppercase and saved in the subject record. `countBacklogs` checks each subject's grade with `strcmp`. Every grade equal to `F` increases the backlog count. `displayBacklogs` uses similar nested loops to print the subject name, semester, and credits for each F-grade subject.

## Program algorithm

1. Start the program and display the menu.
2. Ask for the user's menu choice and validate it.
3. When entering semester data, ask for a semester name and a positive number of subjects.
4. For each subject, validate its name, positive whole-number credits, and letter grade.
5. Convert the grade to points and save all information in the arrays.
6. Calculate SGPA by summing `credits * grade points` and dividing by semester credits.
7. For the overall report, loop over every subject in every semester and calculate CGPA from cumulative totals.
8. Find F grades by checking each subject record and display backlog details.
9. Return to the menu until the user selects Exit.

## Important parts of `main.c`

- The `#define` lines set the fixed capacities for the arrays and input strings.
- `Subject` and `Semester` describe the data stored while the program is running.
- `readInteger` and `readName` keep incorrect or blank input from being saved.
- `getGradePoint` maps the accepted grades to points.
- `calculateSGPA` and `calculateCGPA` implement the weighted formulas.
- The nested loops in `calculateCGPA` include every subject, even when semesters have unequal credit totals.
- The `switch` in `displayMenu` selects among the six required options.

## Viva questions and short answers

1. **What does GradeMate calculate?** — Semester SGPA, overall CGPA, percentage, and F-grade backlogs.
2. **What is SGPA?** — A semester's credit-weighted grade point average.
3. **What is CGPA?** — The credit-weighted grade point average across all entered semesters.
4. **Why are credits used as weights?** — A subject with more credits should contribute more to the average.
5. **Why not average semester SGPAs for CGPA?** — Semesters can have different credit totals, so their influence should not automatically be equal.
6. **What does a grade point represent?** — The numeric value assigned to a letter grade.
7. **How many points does O have?** — 10 points.
8. **What grade is treated as a backlog?** — F.
9. **What is an array?** — A fixed-size collection of values of the same data type.
10. **Why does the program use an array of semesters?** — To store multiple semester records using a simple loop.
11. **What is a structure?** — A C type that groups related variables, possibly of different types.
12. **Why is `Subject` a structure?** — Its name, credits, grade, and points describe one subject and belong together.
13. **What does a function do?** — It groups a task under a name so it can be called from another part of the program.
14. **What does `getGradePoint` return when a grade is invalid?** — It returns 0 to indicate that the grade was not accepted.
15. **Why is the grade converted to uppercase?** — To accept lowercase input such as `a+` consistently.
16. **How does the program avoid division by zero?** — It validates positive subject counts and credits and checks the total credits before dividing.
17. **What does `switch` do in the menu?** — It selects the function associated with the user's menu choice.
18. **Why does `readInteger` use a loop?** — It can ask again until the user enters a valid number.
19. **What does `strcmp` do?** — It compares two strings, such as an entered grade and `F`.
20. **What does `float` allow here?** — It stores averages that can have digits after the decimal point.
21. **What is the percentage formula in this project?** — CGPA multiplied by 9.5.
22. **Does the program save data after it closes?** — No. This beginner version stores records in arrays while it is running.
23. **What happens if more than 10 semesters are requested?** — The program limits entry to the remaining available semester slots.
24. **Why are maximum array sizes defined with `#define`?** — Named constants make capacity limits clear and easy to update.
