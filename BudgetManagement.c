#include <stdio.h>
#include <string.h>

struct TripBudget {
    float total;
    float hotel, food, travel, shopping, others;
    float spent;
};

int login() {
    char user[20], pass[20];
    int attempts = 3;

    while(attempts--) {
        printf("\nUsername: ");
        scanf("%s", user);
        printf("Password: ");
        scanf("%s", pass);

        if(strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0) {
            printf("Login successful!\n");
            return 1;
        } else {
            printf("Wrong! Attempts left: %d\n", attempts);
        }
    }
    return 0;
}

void saveToFile(struct TripBudget t) {
    FILE *fp = fopen("budget.txt", "w");
    if(fp == NULL) return;
    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);
}

int loadFromFile(struct TripBudget *t) {
    FILE *fp = fopen("budget.txt", "r");
    if(fp == NULL) return 0;
    fread(t, sizeof(*t), 1, fp);
    fclose(fp);
    return 1;
}

void resetData(struct TripBudget *t) {
    t->total = 0;
    t->hotel = t->food = t->travel = t->shopping = t->others = 0;
    t->spent = 0;
}

void addExpense(struct TripBudget *t) {
    int choice;
    float amt;

    printf("\n1.Hotel 2.Food 3.Travel 4.Shopping 5.Others\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter amount: ");
    scanf("%f", &amt);

    switch(choice) {
        case 1: t->hotel += amt; break;
        case 2: t->food += amt; break;
        case 3: t->travel += amt; break;
        case 4: t->shopping += amt; break;
        case 5: t->others += amt; break;
        default: return;
    }

    t->spent += amt;

    if(t->spent > t->total)
        printf("Budget exceeded!\n");
    else
        printf("Remaining: %.2f\n", t->total - t->spent);
}

void show(struct TripBudget t) {
    printf("\nTotal Budget: %.2f\n", t.total);
    printf("Spent: %.2f\n", t.spent);
    printf("Remaining: %.2f\n", t.total - t.spent);
}

int main() {
    struct TripBudget t = {0};
    int ch, option;

    if(!login()) return 0;

    if(loadFromFile(&t)) {
        printf("\n1. Use previous data\n2. Enter new budget\n3. Reset all\nChoice: ");
        scanf("%d", &option);

        if(option == 2) {
            printf("Enter total budget: ");
            scanf("%f", &t.total);
            t.hotel = t.food = t.travel = t.shopping = t.others = t.spent = 0;
        }
        else if(option == 3) {
            resetData(&t);
            printf("Enter total budget: ");
            scanf("%f", &t.total);
        }
    } else {
        printf("Enter total budget: ");
        scanf("%f", &t.total);
    }

    while(1) {
        printf("\n1.Add Expense\n2.Show Report\n3.Save & Exit\n");
        printf("Choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1: addExpense(&t); break;
            case 2: show(t); break;
            case 3:
                saveToFile(t);
                printf("Data saved. Exiting...\n");
                return 0;
            default: printf("Invalid choice\n");
        }
    }
}