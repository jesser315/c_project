/*
 * File: search_class.c
 * Author: Jesser Slimi
 * Description: to search a student's class in supcom u just enter his name
 * Created: 01-01-2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

int main()
{
    char name[100];
    printf("Enter student name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // remove newline

    char *folders[] = {"indp1", "indp2", "indp3"};
    int found = 0;
    char class[50];

    for (int i = 0; i < 3; i++)
    {
        char path[200];
        sprintf(path, "database\\supcom\\%s\\*.txt", folders[i]);
        WIN32_FIND_DATA findData;
        HANDLE hFind = FindFirstFile(path, &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    char filepath[200];
                    sprintf(filepath, "database\\supcom\\%s\\%s", folders[i], findData.cFileName);
                    FILE *f = fopen(filepath, "r");
                    if (f)
                    {
                        char line[100];
                        while (fgets(line, sizeof(line), f))
                        {
                            line[strcspn(line, "\n")] = 0;
                            if (_stricmp(line, name) == 0)
                            {
                                char *dot = strrchr(findData.cFileName, '.');
                                if (dot)
                                    *dot = 0;
                                sprintf(class, "%s %s", folders[i], findData.cFileName);
                                found = 1;
                                break;
                            }
                        }
                        fclose(f);
                    }
                }
            } while (FindNextFile(hFind, &findData) && !found);
            FindClose(hFind);
        }
        if (found)
            break;
    }

    if (found)
    {
        printf("Class: %s\n", class);
    }
    else
    {
        printf("not found\n");
    }

    return 0;
}
