#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char class_choice;
    printf("Possible classes: a, b, c, d, e, f\n");
    printf("Choose a class: ");
    scanf(" %c", &class_choice);
    if (class_choice < 'a' || class_choice > 'f')
    {
        printf("Invalid class\n");
        return 1;
    }
    // Map to file: c -> indp1c.txt, d->indp1d.txt, e->indp1E.txt
    char filename[100];
    if (class_choice == 'c')
        strcpy(filename, "database/supcom/schedule/indp1c.txt");
    else if (class_choice == 'd')
        strcpy(filename, "database/supcom/schedule/indp1d.txt");
    else if (class_choice == 'e')
        strcpy(filename, "database/supcom/schedule/indp1E.txt");
    else
    {
        printf("Schedule not available for this class\n");
        return 1;
    }
    printf("Choose a day (1 for Monday, 2 for Tuesday, 3 for Wednesday, 4 for Thursday, 5 for Friday): ");
    int day;
    scanf("%d", &day);
    if (day < 1 || day > 5)
    {
        printf("Invalid day\n");
        return 1;
    }
    printf("Choose an hour (8 to 16): ");
    int hour;
    scanf("%d", &hour);
    if (hour < 8 || hour > 16)
    {
        printf("Invalid hour\n");
        return 1;
    }
    // Now, read the file and find the slot
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Error opening file\n");
        return 1;
    }
    char line[256];
    char day_names[5][20] = {"MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY"};
    char day_names_fr[5][20] = {"LUNDI", "MARDI", "MERCREDI", "JEUDI", "VENDREDI"};
    int current_day = -1;
    int found = 0;
    while (fgets(line, sizeof(line), fp))
    {
        // Check if line starts with day
        for (int i = 0; i < 5; i++)
        {
            if (strstr(line, day_names[i]) || strstr(line, day_names_fr[i]))
            {
                current_day = i;
                break;
            }
        }
        if (current_day == day - 1)
        { // day 1 is monday, index 0
            // Look for time slots
            if (strstr(line, "- "))
            {
                int start_hour;
                if (sscanf(line, "- %d:", &start_hour) == 1)
                {
                    if (start_hour == hour)
                    {
                        // Extract subject and prof
                        char *colon = strstr(line, ": ");
                        if (colon)
                        {
                            char *subject_start = colon + 2;
                            char *prof_start = strstr(subject_start, "(Prof. ");
                            if (prof_start)
                            {
                                *prof_start = '\0'; // null terminate subject
                                prof_start += 7;    // skip "(Prof. "
                                char *prof_end = strstr(prof_start, ")");
                                if (prof_end)
                                    *prof_end = '\0';
                                printf("Subject: %s\nTeacher: %s\n", subject_start, prof_start);
                                found = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!found)
    {
        printf("No class at that time\n");
    }
    fclose(fp);
    return 0;
}
