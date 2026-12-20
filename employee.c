#include "employee.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void init_employee_list(EmployeeList *list) {
    list->count = 0;
}

int find_employee_index(const EmployeeList *list, int id) {
    for (int i = 0; i < list->count; ++i) {
        if (list->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void print_header(void) {
    printf("\n%-8s %-22s %-18s %-18s %12s\n", "ID", "Name", "Department", "Role", "Salary");
    printf("------------------------------------------------------------------------------------\n");
}

static void print_employee(const Employee *emp) {
    printf("%-8d %-22.22s %-18.18s %-18.18s %12.2f\n",
           emp->id, emp->name, emp->department, emp->role, emp->salary);
}

void add_employee(EmployeeList *list) {
    if (list->count >= MAX_EMPLOYEES) {
        printf("Cannot add more employees (limit %d reached).\n", MAX_EMPLOYEES);
        return;
    }

    Employee emp;
    int status = read_int("Enter Employee ID: ", &emp.id);
    if (status != 1 || emp.id <= 0) {
        printf("Invalid ID. Please enter a positive integer.\n");
        return;
    }
    if (find_employee_index(list, emp.id) != -1) {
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

    list->items[list->count++] = emp;
    save_employees(list);
    printf("Employee added successfully.\n");
}

void list_employees(const EmployeeList *list) {
    if (list->count == 0) {
        printf("No employee records found.\n");
        return;
    }
    print_header();
    for (int i = 0; i < list->count; ++i) {
        print_employee(&list->items[i]);
    }
    printf("Total employees: %d\n", list->count);
}

void search_employee(const EmployeeList *list) {
    int id;
    if (read_int("Enter Employee ID to search: ", &id) != 1) {
        printf("Invalid ID.\n");
        return;
    }
    int idx = find_employee_index(list, id);
    if (idx == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }
    print_header();
    print_employee(&list->items[idx]);
}

void update_employee(EmployeeList *list) {
    int id;
    if (read_int("Enter Employee ID to update: ", &id) != 1) {
        printf("Invalid ID.\n");
        return;
    }
    int idx = find_employee_index(list, id);
    if (idx == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }

    Employee *emp = &list->items[idx];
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

    save_employees(list);
    printf("Employee updated successfully.\n");
}

void delete_employee(EmployeeList *list) {
    int id;
    if (read_int("Enter Employee ID to delete: ", &id) != 1) {
        printf("Invalid ID.\n");
        return;
    }
    int idx = find_employee_index(list, id);
    if (idx == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }

    for (int i = idx; i < list->count - 1; ++i) {
        list->items[i] = list->items[i + 1];
    }
    --list->count;
    save_employees(list);
    printf("Employee with ID %d deleted successfully.\n", id);
}
