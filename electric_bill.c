#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50
#define FILE_NAME "consumers.dat"

/* Shared variables declared in config.c */
float RATE1=2.0;
float RATE2=3.0;
float RATE3=4.0;
float HIGH_CONSUMPTION_LIMIT=200.0;

/* Union: alternative meter identification */
union MeterID
{
    char digitalID[20];
    char conventionalID[20];
};

/* Structure for consumer details */
struct Consumer
{
    int id;
    char name[30];

    float previous;
    float current;
    float units;
    float bill;

    int hasReading;
    int meterType;

    union MeterID meter;
};

/* Array of consumer records */
struct Consumer c[MAX];
int count = 0;

/* ---------- Input Helper Functions ---------- */

void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

int readInt(const char *prompt, int *out)
{
    int result;

    printf("%s", prompt);
    result = scanf("%d", out);

    clearInput();

    return result == 1;
}

int readFloat(const char *prompt, float *out)
{
    int result;

    printf("%s", prompt);
    result = scanf("%f", out);

    clearInput();

    return result == 1;
}

/* ---------- File Handling ---------- */

void saveRecords(void)
{
    FILE *fp;

    fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("Error saving records!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(c, sizeof(struct Consumer), count, fp);

    fclose(fp);
}

void loadRecords(void)
{
    FILE *fp;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return;

    if (fread(&count, sizeof(int), 1, fp) != 1)
    {
        count = 0;
        fclose(fp);
        return;
    }

    if (count < 0 || count > MAX)
    {
        count = 0;
        fclose(fp);
        return;
    }

    if (fread(c, sizeof(struct Consumer), count, fp) != count)
    {
        count = 0;
    }

    fclose(fp);

    printf("%d consumer records loaded successfully.\n", count);
}

/* ---------- Search Consumer ---------- */

int findConsumer(int id)
{
    register int i;

    for (i = 0; i < count; i++)
    {
        if (c[i].id == id)
            return i;
    }

    return -1;
}

/* ---------- Module 1: Consumer Registration ---------- */

void addConsumer(void)
{
    int id;

    /* static variable retains its value */
    static int registrationCount = 0;

    if (count >= MAX)
    {
        printf("Consumer list is full!\n");
        return;
    }

    if (!readInt("\nEnter Consumer ID: ", &id) || id <= 0)
    {
        printf("Invalid ID!\n");
        return;
    }

    if (findConsumer(id) != -1)
    {
        printf("Consumer ID already exists!\n");
        return;
    }

    c[count].id = id;

    printf("Enter Consumer Name: ");

    if (scanf(" %29[^\n]", c[count].name) != 1)
    {
        clearInput();
        printf("Invalid name!\n");
        return;
    }

    clearInput();

    printf("\nSelect Meter Type:\n");
    printf("1. Digital Meter\n");
    printf("2. Conventional Meter\n");

    if (!readInt("Enter choice: ", &c[count].meterType) ||
        (c[count].meterType != 1 && c[count].meterType != 2))
    {
        printf("Invalid meter type!\n");
        return;
    }

    if (c[count].meterType == 1)
    {
        printf("Enter Digital Meter ID: ");

        if (scanf(" %19s", c[count].meter.digitalID) != 1)
        {
            clearInput();
            printf("Invalid meter ID!\n");
            return;
        }
    }
    else
    {
        printf("Enter Conventional Meter ID: ");

        if (scanf(" %19s", c[count].meter.conventionalID) != 1)
        {
            clearInput();
            printf("Invalid meter ID!\n");
            return;
        }
    }

    clearInput();

    c[count].previous = 0;
    c[count].current = 0;
    c[count].units = 0;
    c[count].bill = 0;
    c[count].hasReading = 0;

    count++;
    registrationCount++;

    saveRecords();

    printf("\nConsumer Added Successfully!\n");
    printf("Total registrations in this session: %d\n",
           registrationCount);
}

/* ---------- Module 2: Meter Reading ---------- */

void meterReading(void)
{
    int id, i;
    float prev, curr;

    if (!readInt("\nEnter Consumer ID: ", &id))
    {
        printf("Invalid input!\n");
        return;
    }

    i = findConsumer(id);

    if (i == -1)
    {
        printf("Consumer Not Found!\n");
        return;
    }

    if (!readFloat("Enter Previous Reading: ", &prev) ||
        !readFloat("Enter Current Reading: ", &curr))
    {
        printf("Invalid reading!\n");
        return;
    }

    if (prev < 0 || curr < prev)
    {
        printf("Invalid Reading! Current reading must not be smaller.\n");
        return;
    }

    c[i].previous = prev;
    c[i].current = curr;
    c[i].units = curr - prev;
    c[i].hasReading = 1;

    c[i].bill = 0;

    saveRecords();

    printf("\nMeter Reading Saved Successfully!\n");
    printf("Units Consumed = %.2f\n", c[i].units);
}

/* ---------- Module 3: Unit Calculation ---------- */

void calculateUnits(void)
{
    int id, i;

    if (!readInt("\nEnter Consumer ID: ", &id))
    {
        printf("Invalid input!\n");
        return;
    }

    i = findConsumer(id);

    if (i == -1)
    {
        printf("Consumer Not Found!\n");
        return;
    }

    if (!c[i].hasReading)
    {
        printf("Please enter meter reading first!\n");
        return;
    }

    c[i].units = c[i].current - c[i].previous;

    printf("\nUnits Consumed = %.2f\n", c[i].units);
}

/* ---------- Module 4: Bill Calculation ---------- */

void calculateBill(void)
{
    int id, i;

    /* auto variable for local calculation */
    auto float bill;

    if (!readInt("\nEnter Consumer ID: ", &id))
    {
        printf("Invalid input!\n");
        return;
    }

    i = findConsumer(id);

    if (i == -1)
    {
        printf("Consumer Not Found!\n");
        return;
    }

    if (!c[i].hasReading)
    {
        printf("Please enter meter reading first!\n");
        return;
    }

    c[i].units = c[i].current - c[i].previous;

    if (c[i].units <= 100)
    {
        bill = c[i].units * RATE1;
    }
    else if (c[i].units <= 200)
    {
        bill = 100 * RATE1 +
               (c[i].units - 100) * RATE2;
    }
    else
    {
        bill = 100 * RATE1 +
               100 * RATE2 +
               (c[i].units - 200) * RATE3;
    }

    c[i].bill = bill;

    saveRecords();

    printf("\n========== ELECTRICITY BILL ==========\n");
    printf("Consumer ID       : %d\n", c[i].id);
    printf("Consumer Name     : %s\n", c[i].name);
    printf("Previous Reading  : %.2f\n", c[i].previous);
    printf("Current Reading   : %.2f\n", c[i].current);
    printf("Units Consumed    : %.2f\n", c[i].units);
    printf("Electricity Bill  : Rs. %.2f\n", c[i].bill);
    printf("======================================\n");
}

/* ---------- Unique Feature 1: High Consumption Alert ---------- */

void highConsumptionAlert(void)
{
    int i, found = 0;

    printf("\n===== HIGH CONSUMPTION ALERT =====\n");

    for (i = 0; i < count; i++)
    {
        if (c[i].hasReading &&
            c[i].units > HIGH_CONSUMPTION_LIMIT)
        {
            printf("\nConsumer ID: %d", c[i].id);
            printf("\nName: %s", c[i].name);
            printf("\nUnits Consumed: %.2f", c[i].units);
            printf("\nWarning: High Electricity Consumption!\n");

            found = 1;
        }
    }

    if (!found)
        printf("No high consumption records found.\n");
}

/* ---------- Unique Feature 2: Saving Suggestions ---------- */

void savingSuggestions(void)
{
    int id, i;

    if (!readInt("\nEnter Consumer ID: ", &id))
    {
        printf("Invalid input!\n");
        return;
    }

    i = findConsumer(id);

    if (i == -1)
    {
        printf("Consumer Not Found!\n");
        return;
    }

    if (!c[i].hasReading)
    {
        printf("Enter meter reading first!\n");
        return;
    }

    printf("\n===== ELECTRICITY SAVING SUGGESTIONS =====\n");

    if (c[i].units > HIGH_CONSUMPTION_LIMIT)
    {
        printf("1. Switch off unused electrical appliances.\n");
        printf("2. Use energy-efficient LED lights.\n");
        printf("3. Avoid unnecessary use of air conditioners.\n");
        printf("4. Monitor electricity consumption regularly.\n");
    }
    else
    {
        printf("1. Continue monitoring electricity usage.\n");
        printf("2. Switch off appliances when not in use.\n");
        printf("3. Use energy-efficient appliances.\n");
    }
}

/* ---------- Module 5: Report Generation ---------- */

void generateReport(void)
{
    int i;

    float totalUnits = 0;
    float totalRevenue = 0;

    printf("\n========== ELECTRICITY REPORT ==========\n");

    if (count == 0)
    {
        printf("No consumer records found.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        printf("\nConsumer ID: %d", c[i].id);
        printf("\nName: %s", c[i].name);

        if (c[i].meterType == 1)
            printf("\nDigital Meter ID: %s",
                   c[i].meter.digitalID);
        else
            printf("\nConventional Meter ID: %s",
                   c[i].meter.conventionalID);

        if (c[i].hasReading)
        {
            printf("\nUnits Consumed: %.2f", c[i].units);
            printf("\nBill: Rs. %.2f\n", c[i].bill);

            totalUnits += c[i].units;
            totalRevenue += c[i].bill;
        }
        else
        {
            printf("\nMeter reading not entered.\n");
        }
    }

    printf("\n========== SUMMARY ==========\n");
    printf("Total Consumers: %d\n", count);
    printf("Total Units Consumed: %.2f\n", totalUnits);
    printf("Total Calculated Bills: Rs. %.2f\n", totalRevenue);
}

/* ---------- Main Program ---------- */

int main(void)
{
    int choice;

    loadRecords();

    do
    {
        printf("\n======================================");
        printf("\n       ELECTRICITY BILLING SYSTEM");
        printf("\n======================================");

        printf("\n1. Add Consumer");
        printf("\n2. Enter Meter Reading");
        printf("\n3. Calculate Units");
        printf("\n4. Calculate Bill");
        printf("\n5. Generate Report");
        printf("\n6. High Consumption Alert");
        printf("\n7. Electricity Saving Suggestions");
        printf("\n0. Exit");

        if (!readInt("\n\nEnter Your Choice: ", &choice))
        {
            printf("Invalid Choice! Enter a number.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                addConsumer();
                break;

            case 2:
                meterReading();
                break;

            case 3:
                calculateUnits();
                break;

            case 4:
                calculateBill();
                break;

            case 5:
                generateReport();
                break;

            case 6:
                highConsumptionAlert();
                break;

            case 7:
                savingSuggestions();
                break;

            case 0:
                printf("\nThank You for Using the System!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 0);

    return 0;
}