#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <stddef.h>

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

typedef struct {
    Employee items[MAX_EMPLOYEES];
    int count;
} EmployeeList;

/* input.c */
void trim_newline(char *str);
void sanitize_delimiter(char *str);
int read_line(const char *prompt, char *buffer, size_t size);
int read_int(const char *prompt, int *out);
int read_double(const char *prompt, double *out);

/* employee.c */
void init_employee_list(EmployeeList *list);
int find_employee_index(const EmployeeList *list, int id);
void add_employee(EmployeeList *list);
void list_employees(const EmployeeList *list);
void search_employee(const EmployeeList *list);
void update_employee(EmployeeList *list);
void delete_employee(EmployeeList *list);

/* storage.c */
void save_employees(const EmployeeList *list);
void load_employees(EmployeeList *list);

#endif /* EMPLOYEE_H */
