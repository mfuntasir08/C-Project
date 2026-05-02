#include <stdio.h>
#include <string.h>

/* --- Blueprint for one student --- */
struct Student {
    int   id;
    char  name[50];
    float marks[3];
    float average;
    char  grade[5];
    char  remark[50];
    int   scholarship;
};

/* --- Storage for up to 30 students --- */
struct Student list[30];
int total = 0;

/* --- Calculate average, grade, remark, scholarship --- */
void setGrade(struct Student *s) {
    (*s).average = ((*s).marks[0] + (*s).marks[1] + (*s).marks[2]) / 3.0;

    if      ((*s).average >= 80) strcpy((*s).grade, "A+");
    else if ((*s).average >= 70) strcpy((*s).grade, "A");
    else if ((*s).average >= 60) strcpy((*s).grade, "B");
    else if ((*s).average >= 50) strcpy((*s).grade, "C");
    else                         strcpy((*s).grade, "F");

    if      ((*s).average >= 80) strcpy((*s).remark, "Excellent");
    else if ((*s).average >= 70) strcpy((*s).remark, "Very Good");
    else if ((*s).average >= 60) strcpy((*s).remark, "Good");
    else if ((*s).average >= 50) strcpy((*s).remark, "Pass");
    else                         strcpy((*s).remark, "Fail");

    (*s).scholarship = ((*s).average >= 75) ? 1 : 0;
}

/* --- Add a new student --- */
void addStudent() {
    struct Student *s = &list[total];
    printf("ID: ");   scanf("%d", &(*s).id);
    printf("Name: "); scanf(" %[^\n]", (*s).name);

    char *subjects[3] = {"Bangla", "English", "Math"};
    for (int i = 0; i < 3; i++) {
        printf("%s mark: ", subjects[i]);
        scanf("%f", &(*s).marks[i]);
    }

    setGrade(s);
    total++;
    printf("Added!\n");
}

/* --- Show all students --- */
void showAll() {
    printf("\nID  Name            Bangla  English  Math   Avg    Grade  Remark     Scholarship\n");
    printf("---------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%d   %-15s %-7.2f %-8.2f %-6.2f %.2f   %-4s   %-10s %s\n",
            list[i].id, list[i].name,
            list[i].marks[0], list[i].marks[1], list[i].marks[2],
            list[i].average, list[i].grade,
            list[i].remark,
            list[i].scholarship ? "Yes" : "No");
    }
}

/* --- Search student by ID --- */
void search() {
    int id;
    printf("Enter ID: "); scanf("%d", &id);
    for (int i = 0; i < total; i++) {
        if (list[i].id == id) {
            printf("Name    : %s\n",  list[i].name);
            printf("Bangla  : %.2f\n", list[i].marks[0]);
            printf("English : %.2f\n", list[i].marks[1]);
            printf("Math    : %.2f\n", list[i].marks[2]);
            printf("Average : %.2f\n", list[i].average);
            printf("Grade   : %s\n",  list[i].grade);
            printf("Remark  : %s\n",  list[i].remark);
            printf("Scholarship: %s\n", list[i].scholarship ? "Yes" : "No");
            return;
        }
    }
    printf("Not found.\n");
}

/* --- Statistics --- */
void showStats() {
    if (total == 0) { printf("No students yet.\n"); return; }

    float highest = list[0].average;
    float lowest  = list[0].average;
    float sum     = 0;
    int   passing = 0;
    int   failing = 0;
    int   scholars = 0;

    for (int i = 0; i < total; i++) {
        float avg = list[i].average;
        sum += avg;
        if (avg > highest) highest = avg;
        if (avg < lowest)  lowest  = avg;
        if (avg >= 50) passing++; else failing++;
        if (list[i].scholarship) scholars++;
    }

    printf("\n--- Statistics ---\n");
    printf("Total students : %d\n", total);
    printf("Highest average: %.2f\n", highest);
    printf("Lowest average : %.2f\n", lowest);
    printf("Class average  : %.2f\n", sum / total);
    printf("Passing        : %d\n", passing);
    printf("Failing        : %d\n", failing);
    printf("Scholarship    : %d\n", scholars);
}

/* --- Main menu --- */
int main() {
    int choice;
    for (;;) {
        printf("\n1.Add  2.Show  3.Search  4.Stats  5.Exit\n");
        printf("Choice: "); scanf("%d", &choice);
        if      (choice == 1) addStudent();
        else if (choice == 2) showAll();
        else if (choice == 3) search();
        else if (choice == 4) showStats();
        else break;
    }
    return 0;
}