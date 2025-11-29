#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define MAXT 100

struct trans {
    char type[10];
    float amt;
    char date[30];
};

struct acc {
    int id;
    char name[50];
    char type[20];
    float bal;
    float rate;
    float min;
    char cdate[30];
    char ldate[30];
    struct trans t[MAXT];
    int tn;
};

struct acc a[MAX];
int n = 0;

void now(char *d) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(d, 30, "%d-%m-%Y", tm);
}

void add() {
    if (n >= MAX) return;

    struct acc *p = &a[n];
    char d[30];

    printf("ID: ");
    scanf("%d", &p->id);

    printf("Name: ");
    getchar();
    fgets(p->name, 50, stdin);
    p->name[strcspn(p->name, "\n")] = '\0';

    printf("Type (S/C/F): ");
    char c;
    scanf(" %c", &c);

    if (c=='S' || c=='s') {
        strcpy(p->type,"Savings");
        p->rate = 4.0;
        p->min = 1000;
    } else if (c=='C' || c=='c') {
        strcpy(p->type,"Current");
        p->rate = 0.0;
        p->min = 5000;
    } else {
        strcpy(p->type,"Fixed");
        p->rate = 7.0;
        p->min = 10000;
    }

    do {
        printf("Initial Amount: ");
        scanf("%f",&p->bal);
    } while(p->bal < p->min);

    now(d);
    strcpy(p->cdate,d);
    strcpy(p->ldate,d);

    p->tn = 0;
    n++;
}

void show() {
    for (int i=0;i<n;i++) {
        printf("\nID: %d\nName: %s\nType: %s\nBal: %.2f\nRate: %.2f\nMin: %.2f\n",
               a[i].id,a[i].name,a[i].type,a[i].bal,a[i].rate,a[i].min);
        printf("Created: %s\nLast: %s\n",a[i].cdate,a[i].ldate);
    }
}

int find(int id) {
    for (int i=0;i<n;i++)
        if (a[i].id == id) return i;
    return -1;
}

void depo() {
    int id;
    float amt;
    char d[30];

    printf("ID: ");
    scanf("%d",&id);

    int i = find(id);
    if (i < 0) return;

    printf("Amount: ");
    scanf("%f",&amt);

    a[i].bal += amt;

    now(d);
    strcpy(a[i].ldate,d);

    int t = a[i].tn;
    strcpy(a[i].t[t].type, "Deposit");
    a[i].t[t].amt = amt;
    strcpy(a[i].t[t].date,d);
    a[i].tn++;
}

void with() {
    int id;
    float amt;
    char d[30];

    printf("ID: ");
    scanf("%d",&id);

    int i = find(id);
    if (i < 0) return;

    printf("Amount: ");
    scanf("%f",&amt);

    if (a[i].bal - amt < a[i].min) {
        printf("Below min balance\n");
        return;
    }

    a[i].bal -= amt;

    now(d);
    strcpy(a[i].ldate,d);

    int t = a[i].tn;
    strcpy(a[i].t[t].type, "Withdraw");
    a[i].t[t].amt = amt;
    strcpy(a[i].t[t].date,d);
    a[i].tn++;
}

void showt() {
    int id;
    printf("ID: ");
    scanf("%d",&id);

    int i = find(id);
    if (i < 0) return;

    for (int j=0;j<a[i].tn;j++) {
        printf("%s %.2f %s\n",
               a[i].t[j].type,
               a[i].t[j].amt,
               a[i].t[j].date);
    }
}

int main() {
    int ch;

    while (1) {
        printf("\n1. Create Account\n");
        printf("2. Show Accounts\n");
        printf("3. Deposit\n");
        printf("4. Withdraw\n");
        printf("5. Show History\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d",&ch);

        if (ch == 1) add();
        else if (ch == 2) show();
        else if (ch == 3) depo();
        else if (ch == 4) with();
        else if (ch == 5) showt();
        else if (ch == 6) return 0;
        else printf("Invalid\n");
    }
}
