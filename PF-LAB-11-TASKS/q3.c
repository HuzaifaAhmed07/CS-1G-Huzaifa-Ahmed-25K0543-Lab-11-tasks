#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100

struct Employee {
    int id;
    char name[50];
    char dept[20];
    char desig[20];
    float salary;
    int join_d, join_m, join_y;
    char phone[20];
    char email[50];
};

struct Employee emp[MAX];
int count = 0;

int years_of_exp(int d, int m, int y) {
    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int years = now->tm_year + 1900 - y;
    if (m > now->tm_mon + 1 || (m == now->tm_mon + 1 && d > now->tm_mday))
        years--;
    return years;
}

void add_employee() {
    struct Employee e;
    printf("ID: "); scanf("%d", &e.id);
    printf("Name: "); scanf(" %[^\n]", e.name);
    printf("Department (IT/HR/Finance/Marketing/Operations): ");
    scanf(" %s", e.dept);
    printf("Designation (Intern/Junior/Senior/Manager/Director): ");
    scanf(" %s", e.desig);
    printf("Salary: "); scanf("%f", &e.salary);
    printf("Joining Date (d m y): "); scanf("%d %d %d", &e.join_d, &e.join_m, &e.join_y);
    printf("Phone: "); scanf(" %s", e.phone);
    printf("Email: "); scanf(" %s", e.email);

    emp[count++] = e;
}

void search_department() {
    char d[20];
    printf("Enter department: "); scanf(" %s", d);
    for (int i = 0; i < count; i++)
        if (!strcmp(emp[i].dept, d))
            printf("%d %s %.2f\n", emp[i].id, emp[i].name, emp[i].salary);
}

void search_designation() {
    char d[20];
    printf("Enter designation: "); scanf(" %s", d);
    for (int i = 0; i < count; i++)
        if (!strcmp(emp[i].desig, d))
            printf("%d %s %.2f\n", emp[i].id, emp[i].name, emp[i].salary);
}

void search_experience() {
    int exp;
    printf("Minimum years of experience: "); scanf("%d", &exp);
    for (int i = 0; i < count; i++)
        if (years_of_exp(emp[i].join_d, emp[i].join_m, emp[i].join_y) >= exp)
            printf("%d %s Exp:%d yrs\n", emp[i].id, emp[i].name,
                   years_of_exp(emp[i].join_d, emp[i].join_m, emp[i].join_y));
}

void department_salary_stats() {
    char d[20];
    printf("Enter department: "); scanf(" %s", d);
    int n = 0; float sum = 0;
    for (int i = 0; i < count; i++)
        if (!strcmp(emp[i].dept, d)) {
            sum += emp[i].salary;
            n++;
        }
    if (n == 0) return;
    printf("Employees: %d\n", n);
    printf("Total Salary: %.2f\n", sum);
    printf("Average Salary: %.2f\n", sum / n);
}

void annual_appraisal() {
    int id; float inc;
    printf("Employee ID: "); scanf("%d", &id);
    printf("Increment %% (5–15): "); scanf("%f", &inc);
    for (int i = 0; i < count; i++)
        if (emp[i].id == id) {
            emp[i].salary += emp[i].salary * inc / 100;
            printf("New Salary: %.2f\n", emp[i].salary);
            return;
        }
}

void promotion_eligibility() {
    for (int i = 0; i < count; i++) {
        int exp = years_of_exp(emp[i].join_d, emp[i].join_m, emp[i].join_y);
        if (exp >= 3)
            printf("%d %s eligible for promotion\n", emp[i].id, emp[i].name);
    }
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Add Employee\n2.Search Dept\n3.Search Designation\n4.Search Experience\n5.Salary Stats\n6.Appraisal\n7.Promotion Eligibility\n8.Exit\n");
        scanf("%d", &ch);

        if (ch == 1) add_employee();
        else if (ch == 2) search_department();
        else if (ch == 3) search_designation();
        else if (ch == 4) search_experience();
        else if (ch == 5) department_salary_stats();
        else if (ch == 6) annual_appraisal();
        else if (ch == 7) promotion_eligibility();
        else if (ch == 8) break;
    }
}
