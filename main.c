#include <stdio.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    float marks[3];
    float average;
    char grade;
};

// Helper: calculate grade from average - so we don't repeat code
char calculateGrade(float avg)
{
    if (avg >= 70) return 'A';
    else if (avg >= 60) return 'B';
    else if (avg >= 50) return 'C';
    else if (avg >= 40) return 'D';
    else return 'F';
}

void addStudent(struct Student students[], int *count)
{
    printf("\n--- Add New Student ---\n");
    printf("Enter Student ID: ");
    scanf("%d", &students[*count].id);
    getchar();
    printf("Enter Student FULL Name: ");
    fgets(students[*count].name, 50, stdin);
    students[*count].name[strcspn(students[*count].name, "\n")] = '\0';

    printf("Enter Marks for C Programming: ");
    scanf("%f", &students[*count].marks[0]);
    printf("Enter Marks for Math: ");
    scanf("%f", &students[*count].marks[1]);
    printf("Enter Marks for Cyber: ");
    scanf("%f", &students[*count].marks[2]);

    students[*count].average = (students[*count].marks[0] + students[*count].marks[1] + students[*count].marks[2]) / 3;
    students[*count].grade = calculateGrade(students[*count].average);

    printf("Student Added! Name = %s, Average = %.2f, Grade = %c\n", students[*count].name, students[*count].average, students[*count].grade);
    (*count)++;
}

void viewAllStudents(struct Student students[], int count)
{
    printf("\n--- All Students ---\n");
    if (count == 0) { printf("No students added yet!\n"); return; }
    printf("%-5s %-30s %-10s %-10s %-10s %-10s %-5s\n", "ID", "Name", "C prog", "Math", "Cyber", "Average", "Grade");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-30s %-10.2f %-10.2f %-10.2f %-10.2f %-5c\n",
               students[i].id, students[i].name, students[i].marks[0],
               students[i].marks[1], students[i].marks[2],
               students[i].average, students[i].grade);
    }
    printf("Total Students: %d\n", count);
}

void searchStudent(struct Student students[], int count)
{
    printf("\n--- Search Student ---\n");
    if (count == 0) { printf("No students yet!\n"); return; }
    int searchId;
    printf("Enter ID to search: ");
    scanf("%d", &searchId);
    for (int i = 0; i < count; i++)
    {
        if (students[i].id == searchId)
        {
            printf("FOUND! ID: %d, Name: %s, Average: %.2f, Grade: %c\n",
                   students[i].id, students[i].name, students[i].average, students[i].grade);
            return;
        }
    }
    printf("Student with ID %d NOT FOUND!\n", searchId);
}

void classStats(struct Student students[], int count)
{
    printf("\n--- Class Average & Topper ---\n");
    if (count == 0) { printf("No students yet!\n"); return; }
    float total = 0;
    int topperIndex = 0;
    for (int i = 0; i < count; i++)
    {
        total += students[i].average;
        if (students[i].average > students[topperIndex].average) topperIndex = i;
    }
    printf("Total Students: %d\n", count);
    printf("Class Average: %.2f\n", total / count);
    printf("Topper: %s (ID: %d) with Average %.2f, Grade %c\n",
           students[topperIndex].name, students[topperIndex].id,
           students[topperIndex].average, students[topperIndex].grade);
}

// V3 NEW: Delete Student
void deleteStudent(struct Student students[], int *count)
{
    printf("\n--- Delete Student ---\n");
    if (*count == 0) { printf("No students yet!\n"); return; }
    int delId;
    printf("Enter ID to delete: ");
    scanf("%d", &delId);
    for (int i = 0; i < *count; i++)
    {
        if (students[i].id == delId)
        {
            // Shift everyone left to fill the gap
            for (int j = i; j < *count - 1; j++) students[j] = students[j + 1];
            (*count)--;
            printf("Student with ID %d deleted!\n", delId);
            return;
        }
    }
    printf("Student with ID %d NOT FOUND!\n", delId);
}

// V3 NEW: Update Marks
void updateStudent(struct Student students[], int count)
{
    printf("\n--- Update Student Marks ---\n");
    if (count == 0) { printf("No students yet!\n"); return; }
    int upId;
    printf("Enter ID to update: ");
    scanf("%d", &upId);
    for (int i = 0; i < count; i++)
    {
        if (students[i].id == upId)
        {
            printf("Updating %s (Current Avg %.2f)\n", students[i].name, students[i].average);
            printf("Enter NEW Marks for C Programming: ");
            scanf("%f", &students[i].marks[0]);
            printf("Enter NEW Marks for Math: ");
            scanf("%f", &students[i].marks[1]);
            printf("Enter NEW Marks for Cyber: ");
            scanf("%f", &students[i].marks[2]);
            students[i].average = (students[i].marks[0] + students[i].marks[1] + students[i].marks[2]) / 3;
            students[i].grade = calculateGrade(students[i].average);
            printf("Updated! New Average = %.2f, Grade = %c\n", students[i].average, students[i].grade);
            return;
        }
    }
    printf("Student with ID %d NOT FOUND!\n", upId);
}

// V3 NEW: Sort by Average (Bubble Sort, High to Low)
void sortByAverage(struct Student students[], int count)
{
    printf("\n--- Ranking: Sorted by Average (High to Low) ---\n");
    if (count == 0) { printf("No students yet!\n"); return; }
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (students[j].average < students[j + 1].average)
            {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    viewAllStudents(students, count);
}

void saveToFile(struct Student students[], int count)
{
    printf("\n--- Save to File ---\n");
    FILE *file = fopen("students.txt", "w");
    if (file == NULL) { printf("Error! Could not save file!\n"); return; }
    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%d\n", students[i].id);
        fprintf(file, "%s\n", students[i].name);
        fprintf(file, "%.2f %.2f %.2f %.2f %c\n",
                students[i].marks[0], students[i].marks[1], students[i].marks[2],
                students[i].average, students[i].grade);
    }
    fclose(file);
    printf("Saved %d students to students.txt successfully!\n", count);
}

void loadFromFile(struct Student students[], int *count)
{
    printf("\n--- Load from File ---\n");
    FILE *file = fopen("students.txt", "r");
    if (file == NULL) { printf("No saved file found! Save first.\n"); return; }
    *count = 0;
    while (fscanf(file, "%d", &students[*count].id) == 1)
    {
        fgetc(file);
        fgets(students[*count].name, 50, file);
        students[*count].name[strcspn(students[*count].name, "\n")] = '\0';
        fscanf(file, "%f %f %f %f %c",
               &students[*count].marks[0], &students[*count].marks[1],
               &students[*count].marks[2], &students[*count].average,
               &students[*count].grade);
        (*count)++;
    }
    fclose(file);
    printf("Loaded %d students from students.txt successfully!\n", *count);
}

int main()
{
    struct Student students[100];
    int count = 0;
    int choice;
    do
    {
        printf("\n--- CYBER CAMPUS - STUDENT SYSTEM V3 ---\n");
        printf("1. Add New Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Calculate Class Average & Topper\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Delete Student\n");
        printf("8. Update Student Marks\n");
        printf("9. Sort by Average (Ranking)\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1: addStudent(students, &count); break;
            case 2: viewAllStudents(students, count); break;
            case 3: searchStudent(students, count); break;
            case 4: classStats(students, count); break;
            case 5: saveToFile(students, count); break;
            case 6: loadFromFile(students, &count); break;
            case 7: deleteStudent(students, &count); break;
            case 8: updateStudent(students, count); break;
            case 9: sortByAverage(students, count); break;
            case 10: printf("Goodbye! Exiting...\n"); break;
            default: printf("Invalid choice! Try 1-10\n");
        }
    } while (choice != 10);
    return 0;
}
