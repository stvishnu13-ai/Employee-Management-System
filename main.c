#include "employee.h"

#include <stdio.h>

int main(void) {
    EmployeeList list;
    init_employee_list(&list);
    load_employees(&list);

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
                add_employee(&list);
                break;
            case 2:
                list_employees(&list);
                break;
            case 3:
                search_employee(&list);
                break;
            case 4:
                update_employee(&list);
                break;
            case 5:
                delete_employee(&list);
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
