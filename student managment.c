#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[50];
    float grade;
} Student;

void addStudent() {
    Student s;
    FILE *f = fopen("students.dat", "ab");
    printf("Enter ID: "); scanf("%d", &s.id);
    printf("Enter Name: "); scanf("%s", s.name);
    printf("Enter Grade: "); scanf("%f", &s.grade);
    fwrite(&s, sizeof(Student), 1, f);
    fclose(f);
    printf("✅ Student added successfully!\n");
}

void listStudents() {
    Student s;
    FILE *f = fopen("students.dat", "rb");
    printf("\n📋 STUDENT LIST:\n");
    while (fread(&s, sizeof(Student), 1, f))
        printf("ID: %d | Name: %s | Grade: %.2f\n", s.id, s.name, s.grade);
    fclose(f);
}

void searchStudent() {
    int id, found = 0;
    Student s;
    FILE *f = fopen("students.dat", "rb");
    printf("Enter ID to search: "); scanf("%d", &id);
    while (fread(&s, sizeof(Student), 1, f)) {
        if (s.id == id) {
            printf("Found: %s (Grade: %.2f)\n", s.name, s.grade);
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Student not found!\n");
    fclose(f);
}

int main() {
    int choice;
    while (1) {
        printf("\n📚 STUDENT MANAGEMENT SYSTEM\n");
        printf("1. Add Student\n2. List Students\n3. Search Student\n4. Exit\nChoose: ");
        scanf("%d", &choice);

        if (choice == 1) addStudent();
        else if (choice == 2) listStudents();
        else if (choice == 3) searchStudent();
        else if (choice == 4) break;
        else printf("Invalid option!\n");
    }
    return 0;
}
