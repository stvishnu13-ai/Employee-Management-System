#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define NAME_LEN 64
#define DEPT_LEN 48
#define ROLE_LEN 48
#define DATA_FILE "employees.txt"

typedef struct {
    int id;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    char role[ROLE_LEN];
    double salary;
} Employee;

static Employee employees[MAX_EMPLOYEES];
static int employee_count = 0;

static void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

static void sanitize_delimiter(char *str) {
    for (size_t i = 0; str[i] != '\0'; ++i) {
        if (str[i] == '|') {
            str[i] = '/';
        }
    }
}

static int read_line(const char *prompt, char *buffer, size_t size) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    trim_newline(buffer);
    return 1;
}

static int read_int(const char *prompt, int *out) {
    char buf[64];
    char *end = NULL;
    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (buf[0] == '\0') {
        return -1;
    }
    long val = strtol(buf, &end, 10);
    if (*end != '\0' || val < 0 || val > 1000000000L) {
        return -1;
    }
    *out = (int)val;
    return 1;
}

static int read_double(const char *prompt, double *out) {
    char buf[64];
    char *end = NULL;
    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (buf[0] == '\0') {
        return -1;
    }
    double val = strtod(buf, &end);
    if (*end != '\0' || val < 0.0) {
        return -1;
    }
    *out = val;
    return 1;
}

static int find_employee_index(int id) {
    for (int i = 0; i < employee_count; ++i) {
        if (employees[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void save_employees(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        perror("Failed to save employee records");
        return;
    }
    for (int i = 0; i < employee_count; ++i) {
        fprintf(fp, "%d|%s|%s|%s|%.2f\n",
                employees[i].id,
                employees[i].name,
                employees[i].department,
                employees[i].role,
                employees[i].salary);
    }
    fclose(fp);
}

static void load_employees(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return;
    }
    char line[256];
    employee_count = 0;
    while (fgets(line, sizeof(line), fp) != NULL && employee_count < MAX_EMPLOYEES) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        Employee emp;
        char *id_tok = strtok(line, "|");
        char *name_tok = strtok(NULL, "|");
        char *dept_tok = strtok(NULL, "|");
        char *role_tok = strtok(NULL, "|");
        char *sal_tok = strtok(NULL, "|");

        if (!id_tok || !name_tok || !dept_tok || !role_tok || !sal_tok) {
            continue;
        }
        char *end = NULL;
        long id_val = strtol(id_tok, &end, 10);
        if (*end != '\0' || id_val <= 0) {
            continue;
        }
        double sal_val = strtod(sal_tok, &end);
        if (*end != '\0' || sal_val < 0.0) {
            continue;
        }

        emp.id = (int)id_val;
        strncpy(emp.name, name_tok, NAME_LEN - 1);
        emp.name[NAME_LEN - 1] = '\0';
        strncpy(emp.department, dept_tok, DEPT_LEN - 1);
        emp.department[DEPT_LEN - 1] = '\0';
        strncpy(emp.role, role_tok, ROLE_LEN - 1);
        emp.role[ROLE_LEN - 1] = '\0';
        emp.salary = sal_val;

        employees[employee_count++] = emp;
    }
    fclose(fp);
}

static void add_employee(void) {
    if (employee_count >= MAX_EMPLOYEES) {
        printf("Cannot add more employees (limit %d reached).\n", MAX_EMPLOYEES);
        return;
    }

    Employee emp;
    int status = read_int("Enter Employee ID: ", &emp.id);
    if (status != 1 || emp.id <= 0) {
        printf("Invalid ID. Please enter a positive integer.\n");
        return;
    }
    if (find_employee_index(emp.id) != -1) {
        printf("An employee with ID %d already exists.\n", emp.id);
        return;
    }

    if (!read_line("Enter Name: ", emp.name, sizeof(emp.name)) || emp.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    sanitize_delimiter(emp.name);

    if (!read_line("Enter Department: ", emp.department, sizeof(emp.department)) || emp.department[0] == '\0') {
        printf("Department cannot be empty.\n");
        return;
    }
    sanitize_delimiter(emp.department);

    if (!read_line("Enter Role: ", emp.role, sizeof(emp.role)) || emp.role[0] == '\0') {
        printf("Role cannot be empty.\n");
        return;
    }
    sanitize_delimiter(emp.role);

    if (read_double("Enter Salary: ", &emp.salary) != 1) {
        printf("Invalid salary.\n");
        return;
    }

    employees[employee_count++] = emp;
    save_employees();
    printf("Employee added successfully.\n");
}

static void print_header(void) {
    printf("\n%-8s %-22s %-18s %-18s %12s\n", "ID", "Name", "Department", "Role", "Salary");
    printf("------------------------------------------------------------------------------------\n");
}

static void print_employee(const Employee *emp) {
    printf("%-8d %-22.22s %-18.18s %-18.18s %12.2f\n",
           emp->id, emp->name, emp->department, emp->role, emp->salary);
}

static void list_employees(void) {
    if (employee_count == 0) {
        printf("No employee records found.\n");
        return;
    }
    print_header();
    for (int i = 0; i < employee_count; ++i) {
        print_employee(&employees[i]);
    }
    printf("Total employees: %d\n", employee_count);
}

static void search_employee(void) {
    int id;
    if (read_int("Enter Employee ID to search: ", &id) != 1) {
        printf("Invalid ID.\n");
        return;
    }
    int idx = find_employee_index(id);
    if (idx == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }
    print_header();
    print_employee(&employees[idx]);
}

static void update_employee(void) {
    int id;
    if (read_int("Enter Employee ID to update: ", &id) != 1) {
        printf("Invalid ID.\n");
        return;
    }
    int idx = find_employee_index(id);
    if (idx == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }

    Employee *emp = &employees[idx];
    char input[NAME_LEN];

    printf("Leave a field blank to keep the current value.\n");

    if (read_line("New Name: ", input, sizeof(input)) && input[0] != '\0') {
        sanitize_delimiter(input);
        strncpy(emp->name, input, NAME_LEN - 1);
        emp->name[NAME_LEN - 1] = '\0';
    }
    if (read_line("New Department: ", input, sizeof(input)) && input[0] != '\0') {
        sanitize_delimiter(input);
        strncpy(emp->department, input, DEPT_LEN - 1);
        emp->department[DEPT_LEN - 1] = '\0';
    }
    if (read_line("New Role: ", input, sizeof(input)) && input[0] != '\0') {
        sanitize_delimiter(input);
        strncpy(emp->role, input, ROLE_LEN - 1);
        emp->role[ROLE_LEN - 1] = '\0';
    }
    if (read_line("New Salary: ", input, sizeof(input)) && input[0] != '\0') {
        char *end = NULL;
        double new_salary = strtod(input, &end);
        if (*end != '\0' || new_salary < 0.0) {
            printf("Invalid salary; keeping previous value.\n");
        } else {
            emp->salary = new_salary;
        }
    }

    save_employees();
    printf("Employee updated successfully.\n");
}

static void delete_employee(void) {
    int id;
    if (read_int("Enter Employee ID to delete: ", &id) != 1) {
        printf("Invalid ID.\n");
        return;
    }
    int idx = find_employee_index(id);
    if (idx == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }

    for (int i = idx; i < employee_count - 1; ++i) {
        employees[i] = employees[i + 1];
    }
    --employee_count;
    save_employees();
    printf("Employee with ID %d deleted successfully.\n", id);
}

int main(void) {
    load_employees();

    for (;;) {
        printf("\n=== Employee Management System ===\n");
        printf("1. Add Employee\n");
        printf("2. List All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Exit\n");

        int choice = 0;
        int status = read_int("Select an option: ", &choice);
        if (status == 0) {
            break;
        }
        if (status == -1) {
            printf("Please enter a valid menu number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                add_employee();
                break;
            case 2:
                list_employees();
                break;
            case 3:
                search_employee();
                break;
            case 4:
                update_employee();
                break;
            case 5:
                delete_employee();
                break;
            case 6:
                printf("Goodbye.\n");
                return 0;
            default:
                printf("Invalid option. Please choose 1-6.\n");
                break;
        }
    }

    return 0;
}
