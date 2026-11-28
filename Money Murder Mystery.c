#include<stdio.h>
#include<string.h>

struct Expense
{
    char name[50];
    float amount;
    int day, month, year;
};

struct Expense expenses[100];
int total = 0;

void addExpense()
{
    if(total >= 100)
    {
        printf("Full!\n");
        return;
    }

    printf("\nDescription: ");
    scanf(" %[^\n]", expenses[total].name);

    printf("Amount (BDT): ");
    scanf("%f", &expenses[total].amount);

    printf("Date (DD MM YYYY): ");
    scanf("%d %d %d", &expenses[total].day, &expenses[total].month, &expenses[total].year);

    total++;
    printf("Added!\n");
}

void viewAll()
{
    if(total == 0)
    {
        printf("\nNo expenses.\n");
        return;
    }

    printf("\n--- All Expenses ---\n");
    float sum = 0;

    for(int i=0; i<total; i++)
    {
        printf("%d. %s - %.2f BDT (%02d/%02d/%04d)\n",i+1,expenses[i].name,expenses[i].amount,expenses[i].day,expenses[i].month,expenses[i].year);
        sum += expenses[i].amount;
    }

    printf("Total: %.2f BDT\n", sum);
}

void deleteExpense()
{
    if(total == 0)
    {
        printf("\nNo expenses to delete.\n");
        return;
    }

    viewAll();

    int num;
    printf("\nDelete which (1-%d): ", total);
    scanf("%d", &num);

    if(num < 1 || num > total)
    {
        printf("Invalid.\n");
        return;
    }

    for(int i=num-1; i<total-1; i++)
    {
        expenses[i] = expenses[i+1];
    }
    total--;

    printf("Deleted!\n");
}

void monthlySummary()
{
    if(total == 0)
    {
        printf("\nNo expenses.\n");
        return;
    }

    int m, y;
    printf("\nMonth Year (MM YYYY): ");
    scanf("%d %d", &m, &y);

    float sum = 0;
    int count = 0;

    for(int i=0; i<total; i++)
    {
        if(expenses[i].month == m && expenses[i].year == y)
        {
            printf("%s - %.2f BDT (%02d/%02d/%04d)\n",expenses[i].name,expenses[i].amount,expenses[i].day,expenses[i].month,expenses[i].year);
            sum += expenses[i].amount;
            count++;
        }
    }

    if(count == 0)
    {
        printf("No expenses for %02d/%04d.\n", m, y);
    }
    else
    {
        printf("Count: %d\n", count);
        printf("Total: %.2f BDT\n", sum);
    }
}

void searchExpense()
{
    if(total == 0)
    {
        printf("\nNo expenses.\n");
        return;
    }
    char keyword[50];
    printf("\nSearch description: ");
    scanf(" %[^\n]", keyword);

    float sum = 0;
    int count = 0;

    printf("\n--- Search Results ---\n");

    for(int i=0; i<total; i++)
    {
        if(strstr(expenses[i].name, keyword) !=0)
        {
            printf("%d. %s - %.2f BDT (%02d/%02d/%04d)\n",count+1,expenses[i].name,expenses[i].amount,expenses[i].day,expenses[i].month,expenses[i].year);
            sum += expenses[i].amount;
            count++;
        }
    }

    if(count == 0)
    {
        printf("No results for '%s'.\n", keyword);
    }
    else
    {
        printf("Found: %d\n", count);
        printf("Total: %.2f BDT\n", sum);
    }
}

int main()
{
    int choice;

    printf("============================\n");
    printf("   Expense Tracker\n");
    printf("============================\n");

    while(1)
    {
        printf("\n1. Add\n");
        printf("2. View All\n");
        printf("3. Monthly Summary\n");
        printf("4. Delete\n");
        printf("5. Search\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if(choice == 1)
            addExpense();
        else if(choice == 2)
            viewAll();
        else if(choice == 3)
            monthlySummary();
        else if(choice == 4)
            deleteExpense();
        else if(choice == 5)
            searchExpense();
        else if(choice == 6)
        {
            printf("Bye!\n");
            break;
        }
        else
            printf("Invalid.\n");
    }
    return 0;
}



