#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

FILE *file;

void routine(int class_count, char day_name[])
{
    long long hour, min, time;
    char sub[50];

    for (int i = 1; i <= class_count; i++)
    {

        printf("Subject name: ");
        scanf("%49s", sub);

        printf("Class time(hour): ");
        scanf("%lld", &hour);

        printf("Class time(minute): ");
        scanf("%lld", &min);

        time = ((hour * 60) + min) * 60;
        fprintf(file, "%s,%lld,%s\n", day_name, time, sub);
    }
}

int main()
{

    char day_name[20];
    int class_count;

    file = fopen("routine.txt", "w");

    printf("Submit your routine: \n");

    for (int i = 1; i <= 7; i++)
    {
    fool1:
    {
        printf("Enter the day(exam:Saturday): ");
        scanf("%19s", day_name);

        if (islower(day_name[0]))
        {
            printf("First letter must be capital.\n");

            goto fool1;
        }
    }

    fool2:
    {
        printf("Do you have any class today(yes/no)?\n");
        char ans[5];
        scanf("%4s", ans);

        if (!strcmp(ans, "yes"))
        {
            printf("Class count: ");
            scanf("%d", &class_count);

            routine(class_count, day_name);
        }

        else if (!strcmp(ans, "no"))
            fprintf(file, "%s,%lld,%s\n", day_name, 900, ans);

        else
        {
            printf("Follow instruction.\n");
            goto fool2;
        }
    }
    }

    fclose(file);

    return 0;
}
