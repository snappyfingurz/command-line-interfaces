#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

#define FILENAME "employees.dat"

struct Employee {
    int id;
    char name[50];
    char department[30];
    double salary;
};

void create_file() {
    int fd = open(FILENAME, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Failed to create file");
        return;
    }
    printf("File '%s' created successfully.\n", FILENAME);
    close(fd);
}

void add_employee() {
    struct Employee emp;

    printf("Enter employee ID: ");
    scanf("%d", &emp.id);
    getchar();

    printf("Enter name: ");
    fgets(emp.name, sizeof(emp.name), stdin);
    emp.name[strcspn(emp.name, "\n")] = '\0';

    printf("Enter department: ");
    fgets(emp.department, sizeof(emp.department), stdin);
    emp.department[strcspn(emp.department, "\n")] = '\0';

    printf("Enter salary: ");
    scanf("%lf", &emp.salary);

    int fd = open(FILENAME, O_WRONLY | O_APPEND);
    if (fd < 0) {
        perror("Failed to open file for writing");
        return;
    }

    ssize_t bytes = write(fd, &emp, sizeof(struct Employee));
    if (bytes != sizeof(struct Employee)) {
        perror("Write failed");
        close(fd);
        return;
    }

    printf("Employee '%s' added successfully.\n", emp.name);
    close(fd);
}

void update_employee() {
    int target_id;
    printf("Enter employee ID to update: ");
    scanf("%d", &target_id);

    int fd = open(FILENAME, O_RDWR);
    if (fd < 0) {
        perror("Failed to open file");
        return;
    }

    struct Employee emp;
    int found = 0;
    int position = 0;

    while (read(fd, &emp, sizeof(struct Employee)) == sizeof(struct Employee)) {
        if (emp.id == target_id) {
            found = 1;
            break;
        }
        position++;
    }

    if (!found) {
        printf("Employee with ID %d not found.\n", target_id);
        close(fd);
        return;
    }

    printf("Current record -> ID: %d, Name: %s, Dept: %s, Salary: %.2f\n",
           emp.id, emp.name, emp.department, emp.salary);

    printf("Enter new salary: ");
    scanf("%lf", &emp.salary);

    off_t offset = position * sizeof(struct Employee);
    lseek(fd, offset, SEEK_SET);

    write(fd, &emp, sizeof(struct Employee));
    printf("Record updated.\n");

    close(fd);
}

void retrieve_employee() {
    int target_id;
    printf("Enter employee ID to retrieve: ");
    scanf("%d", &target_id);

    int fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open file");
        return;
    }

    struct Employee emp;
    int found = 0;

    while (read(fd, &emp, sizeof(struct Employee)) == sizeof(struct Employee)) {
        if (emp.id == target_id) {
            found = 1;
            printf("\n--- Employee Record ---\n");
            printf("ID:         %d\n", emp.id);
            printf("Name:       %s\n", emp.name);
            printf("Department: %s\n", emp.department);
            printf("Salary:     %.2f\n", emp.salary);
            printf("-----------------------\n");
            break;
        }
    }

    if (!found) {
        printf("Employee with ID %d not found.\n", target_id);
    }

    close(fd);
}

void list_all() {
    int fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open file");
        return;
    }

    struct Employee emp;
    int count = 0;

    printf("\n%-5s %-20s %-15s %s\n", "ID", "Name", "Department", "Salary");
    printf("-----------------------------------------------------------\n");

    while (read(fd, &emp, sizeof(struct Employee)) == sizeof(struct Employee)) {
        printf("%-5d %-20s %-15s %.2f\n", emp.id, emp.name, emp.department, emp.salary);
        count++;
    }

    printf("-----------------------------------------------------------\n");
    printf("Total records: %d\n", count);

    close(fd);
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Employee Record System =====\n");
        printf("1. Create new file\n");
        printf("2. Add employee\n");
        printf("3. Update employee salary\n");
        printf("4. Retrieve employee\n");
        printf("5. List all employees\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: create_file(); break;
            case 2: add_employee(); break;
            case 3: update_employee(); break;
            case 4: retrieve_employee(); break;
            case 5: list_all(); break;
            case 6:
                printf("Goodbye.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
