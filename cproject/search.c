#include <windows.h>
#include <string.h>
#include <stdio.h>

char *search_student_class(const char *name)
{
    static char result[100];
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
        strcpy(result, class);
    }
    else
    {
        strcpy(result, "not found");
    }
    return result;
}