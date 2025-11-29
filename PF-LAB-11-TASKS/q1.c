#include <stdio.h>
#include <string.h>

#define MAX 100

struct student {
    char name[50];
    int roll;
    float marks[3];
    float per;
    char grade[3];
};

struct student s[MAX];
int n = 0;

void add();
void makegrade(struct student *st);
void showall();
void searchroll();
void searchname();
void findgrade();
void avg();
void ranklist();
void sortper();

int main() {
    int ch;

    while (1) {
        printf("\n1. Add Student\n");
        printf("2. Display All\n");
        printf("3. Search by Roll\n");
        printf("4. Search by Name\n");
        printf("5. Find by Grade\n");
        printf("6. Class Average\n");
        printf("7. Ranking\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        if (ch == 1) add();
        else if (ch == 2) showall();
        else if (ch == 3) searchroll();
        else if (ch == 4) searchname();
        else if (ch == 5) findgrade();
        else if (ch == 6) avg();
        else if (ch == 7) ranklist();
        else if (ch == 8) return 0;
        else printf("Invalid\n");
    }
}

void add() {
    if (n >= MAX) return;

    struct student *st = &s[n];

    printf("Enter name: ");
    getchar();
    fgets(st->name, 50, stdin);
    st->name[strcspn(st->name, "\n")] = '\0';

    printf("Enter roll: ");
    scanf("%d", &st->roll);

    float t = 0;
    for (int i = 0; i < 3; i++) {
        do {
            printf("Enter marks %d: ", i + 1);
            scanf("%f", &st->marks[i]);
        } while (st->marks[i] < 0 || st->marks[i] > 100);
        t += st->marks[i];
    }

    st->per = t / 3.0;
    makegrade(st);

    n++;
}

void makegrade(struct student *st) {
    if (st->per >= 90) strcpy(st->grade, "A+");
    else if (st->per >= 80) strcpy(st->grade, "A");
    else if (st->per >= 70) strcpy(st->grade, "B+");
    else if (st->per >= 60) strcpy(st->grade, "B");
    else if (st->per >= 50) strcpy(st->grade, "C");
    else strcpy(st->grade, "F");
}

void showall() {
    if (n == 0) {
        printf("No data\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\nName: %s\nRoll: %d\nPer: %.2f\nGrade: %s\n",
               s[i].name, s[i].roll, s[i].per, s[i].grade);
    }
}

void searchroll() {
    int r, f = 0;
    printf("Enter roll: ");
    scanf("%d", &r);

    for (int i = 0; i < n; i++) {
        if (s[i].roll == r) {
            printf("\nName: %s\nRoll: %d\nPer: %.2f\nGrade: %s\n",
                   s[i].name, s[i].roll, s[i].per, s[i].grade);
            f = 1;
        }
    }
    if (!f) printf("Not found\n");
}

void searchname() {
    char nm[50];
    int f = 0;

    printf("Enter name: ");
    getchar();
    fgets(nm, 50, stdin);
    nm[strcspn(nm, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcasecmp(s[i].name, nm) == 0) {
            printf("\nName: %s\nRoll: %d\nPer: %.2f\nGrade: %s\n",
                   s[i].name, s[i].roll, s[i].per, s[i].grade);
            f = 1;
        }
    }

    if (!f) printf("Not found\n");
}

void findgrade() {
    char g[3];
    int f = 0;

    printf("Enter grade: ");
    getchar();
    fgets(g, 3, stdin);
    g[strcspn(g, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(s[i].grade, g) == 0) {
            printf("\nName: %s\nRoll: %d\nPer: %.2f\n",
                   s[i].name, s[i].roll, s[i].per);
            f = 1;
        }
    }

    if (!f) printf("Not found\n");
}

void avg() {
    if (n == 0) {
        printf("No data\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++) sum += s[i].per;

    float a = sum / n;
    printf("Class Avg: %.2f\n", a);

    printf("\nAbove Avg:\n");
    for (int i = 0; i < n; i++)
        if (s[i].per > a)
            printf("%s %.2f\n", s[i].name, s[i].per);

    printf("\nBelow Avg:\n");
    for (int i = 0; i < n; i++)
        if (s[i].per < a)
            printf("%s %.2f\n", s[i].name, s[i].per);
}

void sortper() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (s[i].per < s[j].per) {
                struct student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
}

void ranklist() {
    if (n == 0) {
        printf("No data\n");
        return;
    }

    sortper();

    for (int i = 0; i < n; i++) {
        printf("%d) %s %.2f %s\n",
               i + 1, s[i].name, s[i].per, s[i].grade);
    }
}
