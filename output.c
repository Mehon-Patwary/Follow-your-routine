#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <time.h>

BOOL CALLBACK block_social(HWND hwnd, LPARAM lparam)
{
    char title[200];

    GetWindowText(hwnd, title, sizeof(title));

    if (strlen(title) > 0)
    {

        if ((strstr(title, "Facebook") != NULL) || (strstr(title, "YouTube") != NULL))
        {
            PostMessage(hwnd, WM_CLOSE, 0, 0);
        }
    }

    return TRUE;
}

int main()
{

    FILE *file;

    time_t now;
    struct tm *current_time;

    char sub[50], day[20], read[100];
    long long time_in_sec;

    char dayofweek[7][20] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    int class_decide[] = {1, 1, 1, 1, 1, 1, 1};

    printf("Checking routine...\n");

    while (1)
    {

        time(&now);
        current_time = localtime(&now);

        file = fopen("routine.txt", "r");

        long long exact_time = (((current_time->tm_hour * 60) + current_time->tm_min) * 60) + current_time->tm_sec;

        if (file != NULL)
        {
            while (fgets(read, sizeof(read), file))
            {

                if (sscanf(read, "%19[^,],%lld,%49[^\n]", day, &time_in_sec, sub) == 3)
                {

                    if (!strcmp(dayofweek[current_time->tm_wday], day) && (exact_time >= (time_in_sec - 900)))
                    {

                        char message[200];

                        if (!strcmp(sub, "no"))
                        {
                            snprintf(message, sizeof(message), "Hurray! It's holiday.");

                            Beep(1000, 500);

                            MessageBox(NULL, message, "ALERT", MB_OK | MB_SETFOREGROUND | MB_SYSTEMMODAL);

                            Sleep((86400 - (exact_time)) * 1000);
                        }

                        else if (exact_time < time_in_sec)
                        {
                            snprintf(message, sizeof(message), "\n\n       Get yourself ready to attend the class\n\n                   Next class is:  %s    ", sub);

                            Beep(1000, 300);

                            MessageBox(NULL, message, "ALERT", MB_OK | MB_SETFOREGROUND | MB_SYSTEMMODAL);

                            long long block_time = exact_time;

                            for (;;)
                            {

                                time(&now);
                                current_time = localtime(&now);

                                exact_time = (((current_time->tm_hour * 60) + current_time->tm_min) * 60) + current_time->tm_sec;

                                if (exact_time <= (block_time + 300))
                                {
                                    EnumWindows(block_social, 0);

                                    Sleep(1000);
                                }

                                else
                                    break;
                            }

                            Sleep(900000);
                        }
                    }
                }
            }

            fclose(file);
        }

        Sleep(60000);
    }

    return 0;
}