
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for student records
struct Student
{
    int roll;
    char name[50];
    float marks;
};

// Function declarations
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
int rollExists(int roll);
void clearInputBuffer();

// Clear unwanted input
void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Check whether roll number exists
int rollExists(int roll)
{
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;

    if (fp == NULL)
        return 0;

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Add student
void addStudent()
{
    FILE *fp;
    struct Student s;

    printf("\nEnter Roll Number: ");

    if (scanf("%d", &s.roll) != 1 || s.roll <= 0)
    {
        printf("Invalid roll number!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    if (rollExists(s.roll))
    {
        printf("Roll number already exists!\n");
        return;
    }

    printf("Enter Student Name: ");

    if (fgets(s.name, sizeof(s.name), stdin) == NULL)
    {
        printf("Input error!\n");
        return;
    }

    s.name[strcspn(s.name, "\n")] = '\0';

    if (strlen(s.name) == 0)
    {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter Marks (0-100): ");

    if (scanf("%f", &s.marks) != 1 ||
        s.marks < 0 || s.marks > 100)
    {
        printf("Invalid marks!\n");
        clearInputBuffer();
        return;
    }

    fp = fopen("students.dat", "ab");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    if (fwrite(&s, sizeof(s), 1, fp) != 1)
    {
        printf("Error saving student!\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    printf("\nStudent added successfully!\n");
}

// View all students
void viewStudents()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n------ Student Records ------\n");

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("\nRoll Number: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks);
    }

    if (ferror(fp))
        printf("Error reading file!\n");

    fclose(fp);
}

// Search student
void searchStudent()
{
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("\nEnter Roll Number to Search: ");

    if (scanf("%d", &roll) != 1 || roll <= 0)
    {
        printf("Invalid roll number!\n");
        clearInputBuffer();
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            printf("\nStudent Found!");
            printf("\nName: %s", s.name);
            printf("\nRoll Number: %d", s.roll);
            printf("\nMarks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (ferror(fp))
        printf("Error reading file!\n");
    else if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

// Update student
void updateStudent()
{
    FILE *fp;
    struct Student s;
    int roll, found = 0;

    fp = fopen("students.dat", "rb+");

    if (fp == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    printf("\nEnter Roll Number to Update: ");

    if (scanf("%d", &roll) != 1 || roll <= 0)
    {
        printf("Invalid roll number!\n");
        clearInputBuffer();
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            found = 1;

            clearInputBuffer();

            printf("Enter New Name: ");

            if (fgets(s.name, sizeof(s.name), stdin) == NULL)
            {
                printf("Input error!\n");
                fclose(fp);
                return;
            }

            s.name[strcspn(s.name, "\n")] = '\0';

            if (strlen(s.name) == 0)
            {
                printf("Name cannot be empty!\n");
                fclose(fp);
                return;
            }

            printf("Enter New Marks: ");

            if (scanf("%f", &s.marks) != 1 ||
                s.marks < 0 || s.marks > 100)
            {
                printf("Invalid marks!\n");
                clearInputBuffer();
                fclose(fp);
                return;
            }

            // Move back to the record position
            if (fseek(fp, -(long)sizeof(s), SEEK_CUR) != 0)
            {
                printf("File positioning error!\n");
                fclose(fp);
                return;
            }

            if (fwrite(&s, sizeof(s), 1, fp) != 1)
                printf("Error updating record!\n");
            else
                printf("Student updated successfully!\n");

            break;
        }
    }

    if (ferror(fp))
        printf("Error reading file!\n");
    else if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

// Delete student
void deleteStudent()
{
    FILE *fp, *temp;
    struct Student s;
    int roll, found = 0;
    int error = 0;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    printf("\nEnter Roll Number to Delete: ");

    if (scanf("%d", &roll) != 1 || roll <= 0)
    {
        printf("Invalid roll number!\n");
        clearInputBuffer();
        fclose(fp);
        fclose(temp);
        remove("temp.dat");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            found = 1;
            continue;
        }

        if (fwrite(&s, sizeof(s), 1, temp) != 1)
        {
            error = 1;
            break;
        }
    }

    if (ferror(fp))
        error = 1;

    if (fclose(fp) != 0)
        error = 1;

    if (fclose(temp) != 0)
        error = 1;

    if (error)
    {
        printf("File error! Original data was not replaced.\n");
        remove("temp.dat");
        return;
    }

    if (!found)
    {
        printf("Student not found!\n");
        remove("temp.dat");
        return;
    }

    if (remove("students.dat") != 0)
    {
        printf("Error removing old file!\n");
        remove("temp.dat");
        return;
    }

    if (rename("temp.dat", "students.dat") != 0)
    {
        printf("Error renaming temporary file!\n");
        return;
    }

    printf("Student deleted successfully!\n");
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n\n===== STUDENT MANAGEMENT SYSTEM =====");
        printf("\n1. Add Student");
        printf("\n2. View Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nThank you for using the system!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
