#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define CAT_LEN 20
#define DESC_LEN 50

struct Date {
    int day, month, year;
};

struct Expense {
    struct Date date;
    char category[CAT_LEN];
    double amount;
    char description[DESC_LEN];
};

/* Reads one line, dropping any overflow. Exits cleanly at end of input. */
static void readLine(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) {
        putchar('\n');
        exit(0);
    }
    if (strchr(buf, '\n')) {
        buf[strcspn(buf, "\n")] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

static int isValidDate(struct Date d)
{
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (d.year < 1900 || d.year > 9999 || d.month < 1 || d.month > 12)
        return 0;
    if ((d.year % 4 == 0 && d.year % 100 != 0) || d.year % 400 == 0)
        days[1] = 29;
    return d.day >= 1 && d.day <= days[d.month - 1];
}

static int sameCategory(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

double totalSpending(const struct Expense list[], int count)
{
    double sum = 0.0;
    for (int i = 0; i < count; i++)
        sum += list[i].amount;
    return sum;
}

double categoryTotal(const struct Expense list[], int count, const char *category)
{
    double sum = 0.0;
    for (int i = 0; i < count; i++)
        if (sameCategory(list[i].category, category))
            sum += list[i].amount;
    return sum;
}

/* Returns 1 if list[i] is the first entry with its category. */
static int isFirstOfCategory(const struct Expense list[], int i)
{
    for (int j = 0; j < i; j++)
        if (sameCategory(list[j].category, list[i].category))
            return 0;
    return 1;
}

/* Writes to any stream, so screen and file output share one format. */
void writeLedger(FILE *out, const struct Expense list[], int count)
{
    fprintf(out, "\n%-10s %-9s %-12s %9s\n",
            "DATE", "CATEGORY", "DESCRIPTION", "AMOUNT");
    for (int i = 0; i < count; i++)
        fprintf(out, "%04d-%02d-%02d %-9.9s %-12.12s %9.2f\n",
                list[i].date.year, list[i].date.month, list[i].date.day,
                list[i].category, list[i].description, list[i].amount);
    fprintf(out, "\nTOTALS BY CATEGORY\n");
    for (int i = 0; i < count; i++)
        if (isFirstOfCategory(list, i))
            fprintf(out, "%-19s  %12.2f\n", list[i].category,
                    categoryTotal(list, count, list[i].category));

    fprintf(out, "%-19s  %12.2f\n", "OVERALL TOTAL", totalSpending(list, count));
}

int exportLedger(const char *filename, const struct Expense list[], int count)
{
    FILE *fp = fopen(filename, "w");
    if (!fp)
        return 0;

    fprintf(fp, "EXPENSE LEDGER\n");
    writeLedger(fp, list, count);

    int failed = ferror(fp);
    if (fclose(fp) != 0)
        failed = 1;
    return !failed;
}

static void addExpense(struct Expense list[], int *count)
{
    struct Expense e;
    char buf[100];
    char extra;

    if (*count >= MAX_EXPENSES) {
        printf("The tracker is full.\n");
        return;
    }

    for (;;) {
        readLine("Date (YYYY-MM-DD): ", buf, sizeof buf);
        if (sscanf(buf, "%d-%d-%d %c", &e.date.year, &e.date.month,
                   &e.date.day, &extra) == 3 && isValidDate(e.date))
            break;
        printf("Invalid date.\n");
    }

    do {
        readLine("Category: ", e.category, sizeof e.category);
    } while (e.category[0] == '\0');

    for (;;) {
        readLine("Amount: ", buf, sizeof buf);
        if (sscanf(buf, "%lf %c", &e.amount, &extra) == 1 &&
            isfinite(e.amount) && e.amount > 0 && e.amount <= 1e9)
            break;
        printf("Enter a positive number up to 1 billion.\n");
    }

    readLine("Description: ", e.description, sizeof e.description);

    list[(*count)++] = e;
    printf("Expense added.\n");
}

int main(void)
{
    struct Expense list[MAX_EXPENSES];
    int count = 0;
    char choice[16], name[100];

    for (;;) {
        printf("\n1) Add  2) Ledger  3) Category total  4) Export  5) Quit\n");
        readLine("Choice: ", choice, sizeof choice);

        switch (choice[0]) {
        case '1':
            addExpense(list, &count);
            break;
        case '2':
            writeLedger(stdout, list, count);
            break;
        case '3':
            readLine("Category: ", name, sizeof name);
            printf("Total for %s: %.2f\n", name,
                   categoryTotal(list, count, name));
            break;
        case '4':
            readLine("File name (e.g. ledger.txt): ", name, sizeof name);
            if (exportLedger(name, list, count))
                printf("Saved to %s\n", name);
            else
                printf("Could not write the file.\n");
            break;
        case '5':
            return 0;
        default:
            printf("Choose 1-5.\n");
        }
    }
}
