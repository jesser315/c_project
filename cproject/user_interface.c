#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "raylib-5.5_win64_mingw-w64\include\raylib.h"

typedef struct
{
    char nom[40];
    float poids;
} Epreuve;

typedef struct
{
    char code[10];
    char nom[50];
    int nb_epreuves;
    Epreuve epreuves[10];
} Module;

char *search_student_class(const char *name);

typedef struct Etudiant
{
    char colone[20];
    struct Etudiant *suivant;
} Cellule;

typedef struct ligne
{
    char donnee[1024];
    struct ligne *suivant;
} celluleligne;

int logique_get_data_int(int n, char *ligne)
{
    char copie[1056];
    strcpy(copie, ligne);

    char *separateur = ",";
    char *token = strtok(copie, separateur);
    int i = 0;

    while (token != NULL)
    {
        if (i == n)
        {
            return atoi(token);
        }
        token = strtok(NULL, separateur);
        i++;
    }

    return -1;
}

char *logique_get_data_string(int n, char *ligne)
{
    static char resultat[256];
    char copie[1056];
    strcpy(copie, ligne);

    char *token = strtok(copie, ",");
    int i = 0;

    while (token != NULL)
    {
        if (i == n)
        {
            strcpy(resultat, token);
            return resultat;
        }
        token = strtok(NULL, ",");
        i++;
    }
    return NULL;
}

void logique_ajouterEnQueue(Cellule **tete, char *nouveauNom)
{
    Cellule *nouveau = malloc(sizeof(Cellule));
    if (nouveau == NULL)
        return;

    strcpy(nouveau->colone, nouveauNom);
    nouveau->suivant = NULL;

    if (*tete == NULL)
    {
        *tete = nouveau;
    }
    else
    {
        Cellule *temp = *tete;
        while (temp->suivant != NULL)
        {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
    }
}

int logique_trouverPosition(Cellule *tete, char *nomCherche)
{
    int index = 0;
    Cellule *courant = tete;

    while (courant != NULL)
    {
        if (strcmp(courant->colone, nomCherche) == 0)
        {
            return index;
        }
        courant = courant->suivant;
        index++;
    }
    return -1;
}

int logique_numero_colonne(char *nom_cherche)
{
    Cellule *maListe = NULL;

    logique_ajouterEnQueue(&maListe, "Nom");
    logique_ajouterEnQueue(&maListe, "Prenom");
    logique_ajouterEnQueue(&maListe, "Niveau");
    logique_ajouterEnQueue(&maListe, "Classe");
    logique_ajouterEnQueue(&maListe, "Moyenne");
    logique_ajouterEnQueue(&maListe, "Pt");

    int position = logique_trouverPosition(maListe, nom_cherche);

    Cellule *courant = maListe;
    while (courant != NULL)
    {
        Cellule *aSupprimer = courant;
        courant = courant->suivant;
        free(aSupprimer);
    }

    return position;
}

int logique_compter_sous_chaine(char *cond)
{
    int count = 1;
    char *temp = cond;
    while ((temp = strstr(temp, " and ")) != NULL)
    {
        count++;
        temp += 5;
    }
    return count;
}

char **logique_les_condition(char *cond)
{
    int nb_cond = logique_compter_sous_chaine(cond);

    char **list = malloc(nb_cond * sizeof(char *));
    if (list == NULL)
        return NULL;

    char *copie_cond = strdup(cond);
    char *curseur = copie_cond;
    char *suivant;

    int i = 0;
    while ((suivant = strstr(curseur, " and ")) != NULL && i < nb_cond)
    {
        int taille = suivant - curseur;
        list[i] = malloc((taille + 1) * sizeof(char));
        strncpy(list[i], curseur, taille);
        list[i][taille] = '\0';

        curseur = suivant + 5;
        i++;
    }

    list[i] = strdup(curseur);

    free(copie_cond);
    return list;
}

int logique_estEntierValide(const char *chaine)
{
    char *fin;
    long val = strtol(chaine, &fin, 10);

    if (fin == chaine || (*fin != '\0'))
    {
        return 0;
    }
    return 1;
}

void logique_filtre(char *cond, char *result)
{
    char colone[50], compa[5], nombre[20];
    sscanf(cond, "%49s %4s %19s", colone, compa, nombre);

    int n = logique_numero_colonne(colone);
    if (n == -1)
    {
        sprintf(result, "Erreur : Colonne '%s' introuvable.\n", colone);
        return;
    }

    FILE *f_in = fopen("logiqueSQL/intermidiaire.txt", "r");
    FILE *f_out = fopen("logiqueSQL/output.txt", "w");

    if (!f_in || !f_out)
    {
        sprintf(result, "Erreur ouverture fichiers temp\n");
        return;
    }

    char ligne[1056];
    while (fgets(ligne, sizeof(ligne), f_in) != NULL)
    {
        int garde_ligne = 0;

        if (strcmp(compa, "==") == 0)
        {
            if (logique_estEntierValide(nombre))
            {
                if (logique_get_data_int(n, ligne) == atoi(nombre))
                    garde_ligne = 1;
            }
            else
            {
                char *s = logique_get_data_string(n, ligne);
                if (s && strcmp(s, nombre) == 0)
                    garde_ligne = 1;
            }
        }
        else
        {
            int val_ligne = logique_get_data_int(n, ligne);
            int val_cond = atoi(nombre);

            if (strcmp(compa, "<=") == 0)
            {
                if (val_ligne <= val_cond)
                    garde_ligne = 1;
            }
            else if (strcmp(compa, ">=") == 0)
            {
                if (val_ligne >= val_cond)
                    garde_ligne = 1;
            }
            else if (strcmp(compa, "<") == 0)
            {
                if (val_ligne < val_cond)
                    garde_ligne = 1;
            }
            else if (strcmp(compa, ">") == 0)
            {
                if (val_ligne > val_cond)
                    garde_ligne = 1;
            }
        }

        if (garde_ligne)
        {
            fputs(ligne, f_out);
        }
    }

    fclose(f_in);
    fclose(f_out);

    f_out = fopen("logiqueSQL/output.txt", "r");
    f_in = fopen("logiqueSQL/intermidiaire.txt", "w");

    while (fgets(ligne, sizeof(ligne), f_out) != NULL)
    {
        fputs(ligne, f_in);
    }

    fclose(f_in);
    fclose(f_out);
}

void logique_sql_process(char *conditions, char *result)
{
    FILE *f_src = fopen("logiqueSQL/supcom.txt", "r");
    FILE *f_work = fopen("logiqueSQL/intermidiaire.txt", "w");

    if (!f_src)
    {
        sprintf(result, "Erreur : Impossible d'ouvrir logiqueSQL/supcom.txt\n");
        return;
    }

    char buffer[1056];
    while (fgets(buffer, sizeof(buffer), f_src) != NULL)
    {
        fputs(buffer, f_work);
    }
    fclose(f_src);
    fclose(f_work);

    char **liste_condition = logique_les_condition(conditions);
    int nb = logique_compter_sous_chaine(conditions);

    for (int i = 0; i < nb; i++)
    {
        logique_filtre(liste_condition[i], result);
        free(liste_condition[i]);
    }
    free(liste_condition);

    // Copy final result to output.txt
    FILE *f_final = fopen("logiqueSQL/intermidiaire.txt", "r");
    FILE *f_out_final = fopen("logiqueSQL/output.txt", "w");
    while (fgets(buffer, sizeof(buffer), f_final) != NULL)
    {
        fputs(buffer, f_out_final);
    }
    fclose(f_final);
    fclose(f_out_final);

    // Now read the final result from output.txt
    FILE *f_result = fopen("logiqueSQL/output.txt", "r");
    if (!f_result)
    {
        sprintf(result, "Erreur lecture resultat\n");
        return;
    }

    result[0] = '\0';
    while (fgets(buffer, sizeof(buffer), f_result) != NULL)
    {
        if (strlen(result) + strlen(buffer) < 19999)
        {
            strcat(result, buffer);
        }
        else
        {
            break;
        }
    }
    fclose(f_result);
}

void get_schedule(char class_choice, int day, int hour, char *subject, char *teacher)
{
    char filename[100];
    if (class_choice == 'c')
        strcpy(filename, "database/supcom/schedule/indp1c.txt");
    else if (class_choice == 'd')
        strcpy(filename, "database/supcom/schedule/indp1d.txt");
    else if (class_choice == 'e')
        strcpy(filename, "database/supcom/schedule/indp1E.txt");
    else
    {
        strcpy(subject, "Schedule not available");
        strcpy(teacher, "");
        return;
    }
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        strcpy(subject, "Error opening file");
        strcpy(teacher, "");
        return;
    }
    char line[256];
    char day_names[5][20] = {"MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY"};
    char day_names_fr[5][20] = {"LUNDI", "MARDI", "MERCREDI", "JEUDI", "VENDREDI"};
    int current_day = -1;
    while (fgets(line, sizeof(line), fp))
    {
        for (int i = 0; i < 5; i++)
        {
            if (strstr(line, day_names[i]) || strstr(line, day_names_fr[i]))
            {
                current_day = i;
                break;
            }
        }
        if (current_day == day - 1)
        {
            if (strstr(line, "- "))
            {
                int start_hour;
                if (sscanf(line, "- %d:", &start_hour) == 1)
                {
                    if (start_hour == hour)
                    {
                        char *colon = strstr(line, ": ");
                        if (colon)
                        {
                            char *subject_start = colon + 2;
                            char *prof_start = strstr(subject_start, "(Prof. ");
                            if (prof_start)
                            {
                                *prof_start = '\0';
                                prof_start += 7;
                                char *prof_end = strstr(prof_start, ")");
                                if (prof_end)
                                    *prof_end = '\0';
                                strcpy(subject, subject_start);
                                strcpy(teacher, prof_start);
                                fclose(fp);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    strcpy(subject, "No class at that time");
    strcpy(teacher, "");
    fclose(fp);
}

typedef enum
{
    MAIN,
    SEARCH,
    MIN_GRADE,
    YEAR_SELECT,
    SEMESTER_SELECT,
    MODULE_SELECT,
    EPREUVE_SELECT,
    GRADE_INPUT,
    RESULT_DISPLAY,
    SCHEDULE,
    LOGIQUE_SQL,
    LOGIQUE_INPUT,
    LOGIQUE_RESULT
} State;

int main()
{
    // Initialize the window
    InitWindow(1000, 600, "Student Class Search");

    // Load custom font
    Font customFont = LoadFont("C:/Windows/Fonts/arial.ttf");

    State currentState = MAIN;
    char inputText[100] = "";
    char resultText[100] = "";

    // Load logo texture
    Texture2D logo = LoadTexture("assets/supcom.png");

    // Variables for minimum grade
    int selectedYear = 0;
    int selectedSemester = 0;
    Module *currentModules;
    int nbModules;
    Module selectedModule;
    int selectedEpreuve = -1;
    float inputGrades[10];
    int currentInputIndex = 0;
    char inputBuffer[20] = "";
    char resultDisplay[200] = "";
    float moduleScrollY = 0.0f;
    float epreuveScrollY = 0.0f;
    int inputIndices[10];
    int numInputs;

    // Schedule variables
    int scheduleStep = 0;
    char selectedClass = '\0';
    int selectedDay = 0;
    int selectedHour = 0;
    char scheduleSubject[100] = "";
    char scheduleTeacher[100] = "";

    // LogiqueSQL variables
    char logiqueCondition[256] = "";
    char logiqueResult[20000] = "";

    // Module definitions
    Module inf01 = {"INF01", "Algorithmique & Prog", 4, {{"Examen Algo", 0.35}, {"DS Algo", 0.15}, {"TP Atelier", 0.25}, {"Examen Archi", 0.25}}};

    Module scs01 = {"SCS01", "Management & Droit", 6, {{"Manag Examen", 0.2}, {"Manag CC", 0.133}, {"Macro Examen", 0.2}, {"Macro CC", 0.133}, {"Droit Examen", 0.233}, {"Droit CC", 0.1}}};

    Module mdi01 = {"MDI01", "Maths & Probas", 4, {{"Maths TIC", 0.25}, {"Signal", 0.25}, {"Examen Proba", 0.3}, {"DS Proba", 0.2}}};

    Module elc01 = {"ELC01", "Electronique", 6, {{"Exam Numeriq", 0.25}, {"CC Numeriq", 0.25}, {"Exam Hyperfr", 0.175}, {"CC Hyperfr", 0.075}, {"Exam Antenne", 0.175}, {"CC Antenne", 0.075}}};

    Module lcg01 = {"LCG01", "Langues & Com", 5, {{"Exam Anglais", 0.21}, {"CC Anglais", 0.09}, {"Exam Francais", 0.48}, {"CC Francais", 0.12}, {"Seminaire", 0.1}}};

    Module res01 = {"RES01", "Reseaux", 3, {{"Intro Techno", 0.3333}, {"Telecom", 0.3333}, {"Reseaux Loc", 0.3333}}};

    Module modules_s1[6] = {elc01, inf01, res01, mdi01, scs01, lcg01};

    // For semester 2
    Module elc02 = {"ELC02-01", "Traitement Embarque", 4, {{"Archi & Prog (Examen)", 0.25}, {"Archi & Prog (TP)", 0.25}, {"Theorie Info (Examen)", 0.25}, {"Projet RF (TP)", 0.25}}};

    Module inf02 = {"INF02-01", "Bases de Donnees & Sys", 6, {{"Concept BDR (Examen)", 0.35}, {"Concept BDR (CC)", 0.15}, {"POO C++ (Examen)", 0.175}, {"POO C++ (CC)", 0.075}, {"Linux Sys (Examen)", 0.075}, {"Linux Sys (TP/CC)", 0.175}}};

    Module res02 = {"RES02-01", "Reseaux IP", 3, {{"Routage (Examen)", 0.6}, {"Routage (DS)", 0.15}, {"Pratique Res (TP)", 0.25}}};

    Module mdi02 = {"MDI02-01", "Optimisation & Signal", 4, {{"Rech. Operationnelle", 0.25}, {"Optimisation Convex", 0.25}, {"Traitement Signal (Ex)", 0.2}, {"Traitement Signal (TP)", 0.3}}};

    Module scs02 = {"SCS02-01", "Management & Projets", 3, {{"Management (Examen)", 0.198}, {"Management (CC)", 0.132}, {"Projet PACTE", 0.66}}};

    Module lcg02 = {"LCG02-01", "Tech de Com (Langues)", 4, {{"Anglais (Examen)", 0.36}, {"Anglais (CC)", 0.24}, {"Francais (Examen)", 0.3}, {"Seminaires (CC)", 0.1}}};

    Module modules_s2[6] = {elc02, inf02, res02, mdi02, scs02, lcg02};

    // For semester 3 (Year 2, Semester 1)
    Module elc03 = {"ELC03-01", "Comm. Haut-Debit", 5, {{"Optique (Examen)", 0.30}, {"Optique (DS)", 0.20}, {"Trans. Num (Examen)", 0.30}, {"Trans. Num (DS)", 0.125}, {"Trans. Num (TP)", 0.075}}};

    Module inf03 = {"INF03-01", "Conception & Dev", 4, {{"UML (Examen)", 0.25}, {"Web/Mobile (Examen)", 0.30}, {"Web/Mobile (CC)", 0.20}, {"Projet Dev (PR)", 0.25}}};

    Module res03 = {"RES03-01", "Reseaux Sans Fil", 4, {{"Propagation (Examen)", 0.198}, {"Propagation (CC)", 0.132}, {"Reseau Cell (Examen)", 0.33}, {"WLAN & IP (Examen)", 0.33}}};

    Module mdi03 = {"MDI03-01", "Data Science", 4, {{"Inference Stat (Examen)", 0.35}, {"Inference Stat (DS)", 0.15}, {"Atelier Opti (TP)", 0.25}, {"Data Engineer (Examen)", 0.25}}};

    Module scs03 = {"SCS03-01", "Finance & Entrep.", 5, {{"Compta (Examen)", 0.264}, {"Compta (CC)", 0.066}, {"Finance Ent (Examen)", 0.264}, {"Finance Ent (CC)", 0.066}, {"Culture Entrep (CC)", 0.33}}};

    Module lcg03 = {"LCG03-01", "Tech Communication", 4, {{"Anglais (Examen)", 0.36}, {"Anglais (CC)", 0.24}, {"Francais (Examen)", 0.3}, {"Seminaires (CC)", 0.1}}};

    Module modules_s3[6] = {elc03, inf03, res03, mdi03, scs03, lcg03};

    // For semester 4 (Year 2, Semester 2)
    Module inf04 = {"INF04-01", "Ingenierie & Data", 5, {{"Intro Ingenierie (Exam)", 0.175}, {"Intro Ingenierie (CC)", 0.075}, {"Tech Services (Exam)", 0.25}, {"Fondement IA (Exam)", 0.25}, {"Big Data (Exam)", 0.25}}};

    Module res04 = {"RES04-01", "IoT, Cloud & Mobile", 6, {{"IoT Devices (Exam)", 0.25}, {"Cloud (Exam)", 0.175}, {"Cloud (CC)", 0.075}, {"Reseaux LTE (Exam)", 0.25}, {"Migration 6G (Exam)", 0.175}, {"Migration 6G (CC)", 0.075}}};

    Module sec04 = {"INFSCS04", "Securite & Eco", 6, {{"Crypto (Exam)", 0.25}, {"Cyber Security (Exam)", 0.25}, {"Plateformes (Exam)", 0.15}, {"Plateformes (CC)", 0.1}, {"Droit Num. (Exam)", 0.15}, {"Droit Num. (CC)", 0.1}}};

    Module uec04 = {"UEC04", "Unites au Choix", 4, {{"Culture Gen (CC)", 0.25}, {"Sys Avances (CC)", 0.25}, {"Certifications (CC)", 0.25}, {"Digital/Eco (CC)", 0.25}}};

    Module prj04 = {"PRJ04", "Projets & Challenges", 2, {{"Challenge Entrep (CC)", 0.4}, {"Projet P2M", 0.6}}};

    Module modules_s4[5] = {inf04, res04, sec04, uec04, prj04};

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        if (IsKeyPressed(KEY_ESCAPE))
            break;

        if (currentState == MAIN)
        {
            Rectangle buttonRect = {300, 200, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), buttonRect))
            {
                currentState = SEARCH;
                inputText[0] = '\0';
                resultText[0] = '\0';
            }
            Rectangle minGradeButton = {300, 260, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), minGradeButton))
            {
                currentState = YEAR_SELECT;
            }
            Rectangle scheduleButton = {300, 320, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), scheduleButton))
            {
                currentState = SCHEDULE;
                scheduleStep = 0;
                selectedClass = '\0';
                selectedDay = 0;
                selectedHour = 0;
                scheduleSubject[0] = '\0';
                scheduleTeacher[0] = '\0';
            }
            Rectangle logiqueButton = {300, 380, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), logiqueButton))
            {
                currentState = LOGIQUE_INPUT;
                logiqueCondition[0] = '\0';
                logiqueResult[0] = '\0';
            }
        }
        else if (currentState == SEARCH)
        {
            // Handle input
            int charPressed = GetCharPressed();
            if (charPressed >= 32 && charPressed <= 126 && strlen(inputText) < 99)
            {
                int len = strlen(inputText);
                inputText[len] = (char)charPressed;
                inputText[len + 1] = '\0';
            }
            if (IsKeyPressed(KEY_BACKSPACE) && strlen(inputText) > 0)
            {
                inputText[strlen(inputText) - 1] = '\0';
            }

            Rectangle searchButton = {300, 230, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), searchButton))
            {
                strcpy(resultText, search_student_class(inputText));
            }

            Rectangle backButton = {300, 380, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backButton))
            {
                currentState = MAIN;
            }
        }
        else if (currentState == YEAR_SELECT)
        {
            Rectangle b1 = {200, 200, 50, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b1))
            {
                selectedYear = 1;
                currentState = SEMESTER_SELECT;
            }
            Rectangle b2 = {260, 200, 50, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b2))
            {
                selectedYear = 2;
                currentState = SEMESTER_SELECT;
            }
            Rectangle b3 = {320, 200, 50, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b3))
            {
                selectedYear = 3;
                currentState = SEMESTER_SELECT;
            }
        }
        else if (currentState == SEMESTER_SELECT)
        {
            Rectangle b1 = {200, 200, 50, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b1))
            {
                selectedSemester = 1;
                if (selectedYear == 1 && selectedSemester == 1)
                {
                    currentModules = modules_s1;
                    nbModules = 6;
                }
                else if (selectedYear == 1 && selectedSemester == 2)
                {
                    currentModules = modules_s2;
                    nbModules = 6;
                }
                else if (selectedYear == 2 && selectedSemester == 1)
                {
                    currentModules = modules_s3;
                    nbModules = 6;
                }
                currentState = MODULE_SELECT;
            }
            Rectangle b2 = {260, 200, 50, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b2))
            {
                selectedSemester = 2;
                if (selectedYear == 1 && selectedSemester == 1)
                {
                    currentModules = modules_s1;
                    nbModules = 6;
                }
                else if (selectedYear == 1 && selectedSemester == 2)
                {
                    currentModules = modules_s2;
                    nbModules = 6;
                }
                else if (selectedYear == 2 && selectedSemester == 2)
                {
                    currentModules = modules_s4;
                    nbModules = 5;
                }
                currentState = MODULE_SELECT;
            }
        }
        else if (currentState == MODULE_SELECT)
        {
            // Update scroll
            float wheel = GetMouseWheelMove();
            moduleScrollY -= wheel * 20.0f;
            if (moduleScrollY > 0)
                moduleScrollY = 0;
            float maxScroll = (nbModules * 60.0f) - 400.0f; // visible area height
            if (maxScroll < 0)
                maxScroll = 0;
            if (moduleScrollY < -maxScroll)
                moduleScrollY = -maxScroll;

            for (int i = 0; i < nbModules; i++)
            {
                Rectangle b = {200, 50 + i * 60 + moduleScrollY, 400, 50};
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b))
                {
                    selectedModule = currentModules[i];
                    currentState = EPREUVE_SELECT;
                }
            }
        }
        else if (currentState == EPREUVE_SELECT)
        {
            // Update scroll
            float wheel = GetMouseWheelMove();
            epreuveScrollY -= wheel * 20.0f;
            if (epreuveScrollY > 0)
                epreuveScrollY = 0;
            float maxScroll = (selectedModule.nb_epreuves * 60.0f) - 400.0f;
            if (maxScroll < 0)
                maxScroll = 0;
            if (epreuveScrollY < -maxScroll)
                epreuveScrollY = -maxScroll;

            for (int i = 0; i < selectedModule.nb_epreuves; i++)
            {
                Rectangle b = {200, 50 + i * 60 + epreuveScrollY, 400, 50};
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b))
                {
                    selectedEpreuve = i;
                    currentInputIndex = 0;
                    numInputs = 0;
                    for (int j = 0; j < selectedModule.nb_epreuves; j++)
                    {
                        if (j != selectedEpreuve)
                        {
                            inputIndices[numInputs++] = j;
                        }
                    }
                    currentState = GRADE_INPUT;
                }
            }
        }
        else if (currentState == GRADE_INPUT)
        {
            // Handle input for grade
            int charPressed = GetCharPressed();
            if (charPressed >= 32 && charPressed <= 126 && strlen(inputBuffer) < 19)
            {
                int len = strlen(inputBuffer);
                inputBuffer[len] = (char)charPressed;
                inputBuffer[len + 1] = '\0';
            }
            if (IsKeyPressed(KEY_BACKSPACE) && strlen(inputBuffer) > 0)
            {
                inputBuffer[strlen(inputBuffer) - 1] = '\0';
            }

            Rectangle nextButton = {300, 230, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), nextButton))
            {
                inputGrades[inputIndices[currentInputIndex]] = atof(inputBuffer);
                currentInputIndex++;
                inputBuffer[0] = '\0';
                if (currentInputIndex >= numInputs)
                {
                    // Calculate result
                    float points_acquis = 0.0;
                    for (int i = 0; i < selectedModule.nb_epreuves; i++)
                    {
                        if (i != selectedEpreuve)
                            points_acquis += inputGrades[i] * selectedModule.epreuves[i].poids;
                    }
                    float poids_cible = selectedModule.epreuves[selectedEpreuve].poids;
                    float resultat = (10.0 - points_acquis) / poids_cible;
                    if (resultat <= 0)
                        sprintf(resultDisplay, "BRAVO ! Module DEJA VALIDE.");
                    else if (resultat > 20)
                        sprintf(resultDisplay, "IMPOSSIBLE... (Il faudrait %.2f/20)", resultat);
                    else
                        sprintf(resultDisplay, "NOTE REQUISE : %.2f / 20", resultat);
                    currentState = RESULT_DISPLAY;
                }
            }
        }
        else if (currentState == RESULT_DISPLAY)
        {
            Rectangle backButton = {300, 380, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backButton))
            {
                currentState = MAIN;
            }
        }
        else if (currentState == SCHEDULE)
        {
            if (scheduleStep == 0)
            {
                // Class selection
                char classes[6] = {'a', 'b', 'c', 'd', 'e', 'f'};
                for (int i = 0; i < 6; i++)
                {
                    Rectangle b = {200 + i * 60, 200, 50, 50};
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b))
                    {
                        selectedClass = classes[i];
                        scheduleStep = 1;
                    }
                }
            }
            else if (scheduleStep == 1)
            {
                // Day selection
                for (int i = 0; i < 5; i++)
                {
                    Rectangle b = {200 + i * 60, 200, 50, 50};
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b))
                    {
                        selectedDay = i + 1;
                        scheduleStep = 2;
                    }
                }
            }
            else if (scheduleStep == 2)
            {
                // Hour selection
                for (int i = 0; i < 9; i++)
                {
                    Rectangle b = {150 + i * 50, 200, 40, 50};
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), b))
                    {
                        selectedHour = 8 + i;
                        // Now get the schedule
                        // Call a function to get subject and teacher
                        get_schedule(selectedClass, selectedDay, selectedHour, scheduleSubject, scheduleTeacher);
                        scheduleStep = 3;
                    }
                }
            }
            else if (scheduleStep == 3)
            {
                // Result displayed, back handled in draw
            }
        }
        else if (currentState == LOGIQUE_INPUT)
        {
            // Handle input for condition
            int charPressed = GetCharPressed();
            if (charPressed >= 32 && charPressed <= 126 && strlen(logiqueCondition) < 255)
            {
                int len = strlen(logiqueCondition);
                logiqueCondition[len] = (char)charPressed;
                logiqueCondition[len + 1] = '\0';
            }
            if (IsKeyPressed(KEY_BACKSPACE) && strlen(logiqueCondition) > 0)
            {
                logiqueCondition[strlen(logiqueCondition) - 1] = '\0';
            }

            Rectangle okButton = {300, 230, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), okButton))
            {
                // Process the condition and get result
                logique_sql_process(logiqueCondition, logiqueResult);
                currentState = LOGIQUE_RESULT;
            }

            Rectangle backButton = {300, 290, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backButton))
            {
                currentState = MAIN;
            }
        }
        else if (currentState == LOGIQUE_RESULT)
        {
            Rectangle backButton = {300, 500, 200, 50};
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backButton))
            {
                currentState = MAIN;
            }
        }

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw logo
        float logoScale = 150.0f / logo.width;
        DrawTextureEx(logo, (Vector2){0, 0}, 0.0f, logoScale, WHITE);

        if (currentState == MAIN)
        {
            DrawTextEx(customFont, "SUPCom-Easier", (Vector2){280, 150}, 32, 1, BLACK);
            Rectangle buttonRect = {300, 200, 200, 50};
            DrawRectangleRec(buttonRect, BLUE);
            DrawTextEx(customFont, "Search Class", (Vector2){330, 215}, 24, 1, WHITE);
            Rectangle minGradeButton = {300, 260, 200, 50};
            DrawRectangleRec(minGradeButton, GREEN);
            DrawTextEx(customFont, "Minimum Grade", (Vector2){320, 275}, 24, 1, WHITE);
            Rectangle scheduleButton = {300, 320, 200, 50};
            DrawRectangleRec(scheduleButton, PURPLE);
            DrawTextEx(customFont, "Schedule", (Vector2){350, 335}, 24, 1, WHITE);
            Rectangle logiqueButton = {300, 380, 200, 50};
            DrawRectangleRec(logiqueButton, ORANGE);
            DrawTextEx(customFont, "LogiqueSQL", (Vector2){340, 395}, 24, 1, WHITE);
        }
        else if (currentState == SEARCH)
        {
            DrawTextEx(customFont, "Enter student name:", (Vector2){200, 150}, 24, 1, BLACK);
            Rectangle inputRect = {200, 180, 400, 30};
            DrawRectangleRec(inputRect, LIGHTGRAY);
            DrawRectangleLinesEx(inputRect, 2, BLACK);
            DrawTextEx(customFont, inputText, (Vector2){210, 185}, 20, 1, BLACK);

            Rectangle searchButton = {300, 230, 200, 50};
            DrawRectangleRec(searchButton, GREEN);
            DrawTextEx(customFont, "Search", (Vector2){360, 245}, 24, 1, WHITE);

            if (resultText[0] != '\0')
            {
                DrawTextEx(customFont, "Result:", (Vector2){200, 300}, 24, 1, BLACK);
                DrawTextEx(customFont, resultText, (Vector2){200, 330}, 24, 1, BLACK);
            }

            Rectangle backButton = {300, 380, 200, 50};
            DrawRectangleRec(backButton, RED);
            DrawTextEx(customFont, "Back", (Vector2){370, 395}, 24, 1, WHITE);
        }
        else if (currentState == YEAR_SELECT)
        {
            DrawTextEx(customFont, "Select Year: 1, 2, or 3", (Vector2){200, 150}, 24, 1, BLACK);
            Rectangle b1 = {200, 200, 50, 50};
            DrawRectangleRec(b1, BLUE);
            DrawTextEx(customFont, "1", (Vector2){215, 215}, 20, 1, WHITE);
            Rectangle b2 = {260, 200, 50, 50};
            DrawRectangleRec(b2, BLUE);
            DrawTextEx(customFont, "2", (Vector2){275, 215}, 20, 1, WHITE);
            Rectangle b3 = {320, 200, 50, 50};
            DrawRectangleRec(b3, BLUE);
            DrawTextEx(customFont, "3", (Vector2){335, 215}, 20, 1, WHITE);
        }
        else if (currentState == SEMESTER_SELECT)
        {
            DrawTextEx(customFont, "Select Semester: 1 or 2", (Vector2){200, 150}, 24, 1, BLACK);
            Rectangle b1 = {200, 200, 50, 50};
            DrawRectangleRec(b1, BLUE);
            DrawTextEx(customFont, "1", (Vector2){215, 215}, 20, 1, WHITE);
            Rectangle b2 = {260, 200, 50, 50};
            DrawRectangleRec(b2, BLUE);
            DrawTextEx(customFont, "2", (Vector2){275, 215}, 20, 1, WHITE);
        }
        else if (currentState == MODULE_SELECT)
        {
            DrawTextEx(customFont, "Select Module:", (Vector2){200, 20}, 24, 1, BLACK);
            BeginScissorMode(190, 50, 420, 400); // clip to button area
            for (int i = 0; i < nbModules; i++)
            {
                Rectangle b = {200, 50 + i * 60 + moduleScrollY, 400, 50};
                DrawRectangleRec(b, BLUE);
                DrawTextEx(customFont, currentModules[i].nom, (Vector2){210, 65 + i * 60 + moduleScrollY}, 20, 1, WHITE);
            }
            EndScissorMode();
        }
        else if (currentState == EPREUVE_SELECT)
        {
            DrawTextEx(customFont, "Select Epreuve to calculate:", (Vector2){200, 20}, 24, 1, BLACK);
            BeginScissorMode(190, 50, 420, 400);
            for (int i = 0; i < selectedModule.nb_epreuves; i++)
            {
                Rectangle b = {200, 50 + i * 60 + epreuveScrollY, 400, 50};
                DrawRectangleRec(b, BLUE);
                DrawTextEx(customFont, selectedModule.epreuves[i].nom, (Vector2){210, 65 + i * 60 + epreuveScrollY}, 20, 1, WHITE);
            }
            EndScissorMode();
        }
        else if (currentState == GRADE_INPUT)
        {
            DrawTextEx(customFont, selectedModule.epreuves[inputIndices[currentInputIndex]].nom, (Vector2){200, 150}, 24, 1, BLACK);
            Rectangle inputRect = {200, 180, 400, 30};
            DrawRectangleRec(inputRect, LIGHTGRAY);
            DrawRectangleLinesEx(inputRect, 2, BLACK);
            DrawTextEx(customFont, inputBuffer, (Vector2){210, 185}, 20, 1, BLACK);

            Rectangle nextButton = {300, 230, 200, 50};
            DrawRectangleRec(nextButton, GREEN);
            DrawTextEx(customFont, "Next", (Vector2){360, 245}, 24, 1, WHITE);
        }
        else if (currentState == RESULT_DISPLAY)
        {
            DrawTextEx(customFont, "Result:", (Vector2){200, 150}, 24, 1, BLACK);
            DrawTextEx(customFont, resultDisplay, (Vector2){200, 180}, 24, 1, BLACK);
            Rectangle backButton = {300, 380, 200, 50};
            DrawRectangleRec(backButton, RED);
            DrawTextEx(customFont, "Back", (Vector2){370, 395}, 24, 1, WHITE);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backButton))
            {
                currentState = MAIN;
            }
        }
        else if (currentState == SCHEDULE)
        {
            if (scheduleStep == 0)
            {
                DrawTextEx(customFont, "Select Class: a, b, c, d, e, f", (Vector2){200, 150}, 24, 1, BLACK);
                char classes[6] = {'a', 'b', 'c', 'd', 'e', 'f'};
                for (int i = 0; i < 6; i++)
                {
                    Rectangle b = {200 + i * 60, 200, 50, 50};
                    DrawRectangleRec(b, BLUE);
                    char text[2] = {classes[i], '\0'};
                    DrawTextEx(customFont, text, (Vector2){215 + i * 60, 215}, 20, 1, WHITE);
                }
            }
            else if (scheduleStep == 1)
            {
                DrawTextEx(customFont, "Select Day: 1=Monday, 2=Tuesday, 3=Wednesday, 4=Thursday, 5=Friday", (Vector2){100, 150}, 24, 1, BLACK);
                for (int i = 0; i < 5; i++)
                {
                    Rectangle b = {200 + i * 60, 200, 50, 50};
                    DrawRectangleRec(b, BLUE);
                    char text[2] = {'1' + i, '\0'};
                    DrawTextEx(customFont, text, (Vector2){215 + i * 60, 215}, 20, 1, WHITE);
                }
            }
            else if (scheduleStep == 2)
            {
                DrawTextEx(customFont, "Select Hour: 8 to 16", (Vector2){200, 150}, 24, 1, BLACK);
                for (int i = 0; i < 9; i++)
                {
                    Rectangle b = {150 + i * 50, 200, 40, 50};
                    DrawRectangleRec(b, BLUE);
                    char text[3];
                    sprintf(text, "%d", 8 + i);
                    DrawTextEx(customFont, text, (Vector2){155 + i * 50, 215}, 20, 1, WHITE);
                }
            }
            else if (scheduleStep == 3)
            {
                DrawTextEx(customFont, "Schedule Info:", (Vector2){200, 150}, 24, 1, BLACK);
                DrawTextEx(customFont, TextFormat("Subject: %s", scheduleSubject), (Vector2){200, 180}, 24, 1, BLACK);
                DrawTextEx(customFont, TextFormat("Teacher: %s", scheduleTeacher), (Vector2){200, 210}, 24, 1, BLACK);
                Rectangle backButton = {300, 380, 200, 50};
                DrawRectangleRec(backButton, RED);
                DrawTextEx(customFont, "Back", (Vector2){370, 395}, 24, 1, WHITE);
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backButton))
                {
                    currentState = MAIN;
                }
            }
        }
        else if (currentState == LOGIQUE_INPUT)
        {
            DrawTextEx(customFont, "Enter condition (e.g., Moyenne > 12 and Classe == A):", (Vector2){150, 150}, 20, 1, BLACK);
            Rectangle inputRect = {150, 180, 500, 30};
            DrawRectangleRec(inputRect, LIGHTGRAY);
            DrawRectangleLinesEx(inputRect, 2, BLACK);
            DrawTextEx(customFont, logiqueCondition, (Vector2){160, 185}, 20, 1, BLACK);

            Rectangle okButton = {300, 230, 200, 50};
            DrawRectangleRec(okButton, GREEN);
            DrawTextEx(customFont, "OK", (Vector2){370, 245}, 24, 1, WHITE);

            Rectangle backButton = {300, 290, 200, 50};
            DrawRectangleRec(backButton, RED);
            DrawTextEx(customFont, "Back", (Vector2){370, 305}, 24, 1, WHITE);
        }
        else if (currentState == LOGIQUE_RESULT)
        {
            DrawTextEx(customFont, "Results:", (Vector2){200, 150}, 24, 1, BLACK);
            // Display the result text, perhaps with scrolling if long
            DrawTextEx(customFont, logiqueResult, (Vector2){200, 180}, 16, 1, BLACK);
            Rectangle backButton = {300, 500, 200, 50};
            DrawRectangleRec(backButton, RED);
            DrawTextEx(customFont, "Back", (Vector2){370, 515}, 24, 1, WHITE);
        }

        EndDrawing();
    }

    // Unload font
    UnloadFont(customFont);

    // Unload texture
    UnloadTexture(logo);

    // Close the window
    CloseWindow();

    return 0;
}
