#include "employee.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void save_employees(const EmployeeList *list) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        perror("Failed to save employee records");
        return;
    }
    for (int i = 0; i < list->count; ++i) {
        const Employee *emp = &list->items[i];
        fprintf(fp, "%d|%s|%s|%s|%.2f\n",
                emp->id,
                emp->name,
                emp->department,
                emp->role,
                emp->salary);
    }
    fclose(fp);
}

void load_employees(EmployeeList *list) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return;
    }

    char line[256];
    list->count = 0;
    while (fgets(line, sizeof(line), fp) != NULL && list->count < MAX_EMPLOYEES) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }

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

        Employee *emp = &list->items[list->count++];
        emp->id = (int)id_val;
        strncpy(emp->name, name_tok, NAME_LEN - 1);
        emp->name[NAME_LEN - 1] = '\0';
        strncpy(emp->department, dept_tok, DEPT_LEN - 1);
        emp->department[DEPT_LEN - 1] = '\0';
        strncpy(emp->role, role_tok, ROLE_LEN - 1);
        emp->role[ROLE_LEN - 1] = '\0';
        emp->salary = sal_val;
    }

    fclose(fp);
}
