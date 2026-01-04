#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h> // Pour INT_MAX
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
int get_data_int(int n, char *ligne)
{
    char copie[1056];
    strcpy(copie, ligne); // On copie car strtok modifie la chaîne originale

    char *separateur = ",";
    char *token = strtok(copie, separateur);
    int i = 0;

    while (token != NULL)
    {
        if (i == n)
        {
            // On a trouvé la n-ième colonne
            return atoi(token); // Convertit la chaîne en entier
        }
        token = strtok(NULL, separateur);
        i++;
    }

    return -1; // Si la colonne n'existe pas
}
char *get_data_string(int n, char *ligne)
{
    static char resultat[256]; // static pour qu'elle survive après le return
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
void ajouter_sort(celluleligne **tete, char *nouveauligne, int n)
{
    celluleligne *nouveau = malloc(sizeof(celluleligne));
    if (!nouveau)
        return; // Sécurité malloc
    strcpy(nouveau->donnee, nouveauligne);

    int val_nouveau = get_data_int(n, nouveauligne);

    // Cas 1 : Liste vide ou insertion au tout début
    if (*tete == NULL || get_data_int(n, (*tete)->donnee) >= val_nouveau)
    {
        nouveau->suivant = *tete;
        *tete = nouveau;
    }
    else
    {
        // Cas 2 : Insertion au milieu ou à la fin
        celluleligne *actuel = *tete;
        while (actuel->suivant != NULL && get_data_int(n, actuel->suivant->donnee) < val_nouveau)
        {
            actuel = actuel->suivant;
        }
        nouveau->suivant = actuel->suivant;
        actuel->suivant = nouveau;
    }
}
// --- FONCTION 1 : AJOUTER EN QUEUE ---
void ajouterEnQueue(Cellule **tete, char *nouveauNom)
{
    // Création du nouvel élément
    Cellule *nouveau = malloc(sizeof(Cellule));
    if (nouveau == NULL)
        return;

    strcpy(nouveau->colone, nouveauNom);
    nouveau->suivant = NULL; // Il sera le dernier, donc pointe sur NULL

    // Si la liste est vide, il devient le premier
    if (*tete == NULL)
    {
        *tete = nouveau;
    }
    else
    {
        // Sinon, on cherche le dernier élément actuel
        Cellule *temp = *tete;
        while (temp->suivant != NULL)
        {
            temp = temp->suivant;
        }
        // On accroche le nouveau à la suite du dernier
        temp->suivant = nouveau;
    }
}

// --- FONCTION 2 : TROUVER LA POSITION ---
// Retourne l'index (0, 1, 2...) ou -1 si non trouvé
int trouverPosition(Cellule *tete, char *nomCherche)
{
    int index = 0;
    Cellule *courant = tete;

    while (courant != NULL)
    {
        if (_stricmp(courant->colone, nomCherche) == 0)
        {
            return index; // On a trouvé le nom
        }
        courant = courant->suivant;
        index++;
    }
    return -1; // Le nom n'est pas dans la liste
}
int numero_colonne(char *nom_cherche)
{
    // 1. Initialisation de la liste (Tête vide)
    Cellule *maListe = NULL;

    // 2. Remplissage de la liste (Ordre du fichier CSV)
    // On utilise votre fonction ajouterEnQueue
    ajouterEnQueue(&maListe, "Nom");
    ajouterEnQueue(&maListe, "Prenom");
    ajouterEnQueue(&maListe, "Niveau");
    ajouterEnQueue(&maListe, "Classe");
    ajouterEnQueue(&maListe, "Moyenne");
    ajouterEnQueue(&maListe, "Pt");

    // 3. Utiliser votre fonction trouverPosition pour obtenir l'index
    int position = trouverPosition(maListe, nom_cherche);

    Cellule *courant = maListe;
    while (courant != NULL)
    {
        Cellule *aSupprimer = courant;
        courant = courant->suivant;
        free(aSupprimer);
    }

    return position;
}

int compter_sous_chaine(char *cond)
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

char **les_condition(char *cond)
{
    // 1. Calculer le nombre de conditions
    int nb_cond = compter_sous_chaine(cond);

    // 2. Allouer le tableau de pointeurs
    char **list = malloc(nb_cond * sizeof(char *));
    if (list == NULL)
        return NULL;

    // 3. Travailler sur une copie pour ne pas détruire l'originale
    char *copie_cond = strdup(cond);
    char *separateur = "and";
    char *token;
    int i = 0;

    // 4. Découpage avec strtok (attention, strtok ne gère pas les mots,
    // on va donc utiliser une méthode plus robuste pour "and")
    char *curseur = copie_cond;
    char *suivant;

    while ((suivant = strstr(curseur, " and ")) != NULL && i < nb_cond)
    {
        int taille = suivant - curseur;
        list[i] = malloc((taille + 1) * sizeof(char));
        strncpy(list[i], curseur, taille);
        list[i][taille] = '\0'; // Fin de chaîne

        curseur = suivant + 5; // On saute " and " (5 caractères avec espaces)
        i++;
    }

    // Ajouter la dernière partie
    list[i] = strdup(curseur);

    free(copie_cond);
    return list;
}
int estEntierValide(const char *chaine)
{
    char *fin;
    // On essaie de convertir
    long val = strtol(chaine, &fin, 10);

    if (fin == chaine || (*fin != '\0'))
    {
        return 0;
    }
    return 1;
}
void filtre(char *cond)
{
    char colone[50], compa[5], nombre[20];
    // Parsing de la condition (ex: "Moyenne > 12")
    sscanf(cond, "%49s %4s %19s", colone, compa, nombre);

    printf("--> Application filtre : [%s] %s [%s]\n", colone, compa, nombre);

    int n = numero_colonne(colone);
    if (n == -1)
    {
        printf("Erreur : Colonne '%s' introuvable.\n", colone);
        return;
    }

    FILE *f_in = fopen("supcom1.txt", "r");  // Lecture (Liste courante)
    FILE *f_out = fopen("supcom2.txt", "w"); // Ecriture (Résultat temporaire)

    if (!f_in || !f_out)
    {
        perror("Erreur ouverture fichiers temp");
        return;
    }

    char ligne[1056];
    while (fgets(ligne, sizeof(ligne), f_in) != NULL)
    {
        int garde_ligne = 0; // Booléen : 1 si on garde, 0 sinon

        // 1. Comparaison EGALITE (String ou Int)
        if (strcmp(compa, "==") == 0)
        {
            if (estEntierValide(nombre))
            {
                if (get_data_int(n, ligne) == atoi(nombre))
                    garde_ligne = 1;
            }
            else
            {
                char *s = get_data_string(n, ligne);
                if (s && strcmp(s, nombre) == 0)
                    garde_ligne = 1;
            }
        }
        // 2. Comparaisons NUMERIQUES (Int seulement)
        else
        {
            int val_ligne = get_data_int(n, ligne);
            int val_cond = atoi(nombre); // Conversion du critère en int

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

        // Si la ligne respecte la condition, on l'écrit dans le fichier de sortie
        if (garde_ligne)
        {
            fputs(ligne, f_out);
        }
    }

    fclose(f_in);
    fclose(f_out);

    // --- ETAPE CRUCIALE ---
    // On met à jour supcom1 avec le contenu filtré de supcom2
    // Pour que le prochain filtre travaille sur la liste réduite
    f_out = fopen("supcom2.txt", "r");
    f_in = fopen("supcom1.txt", "w"); // On écrase supcom1

    while (fgets(ligne, sizeof(ligne), f_out) != NULL)
    {
        fputs(ligne, f_in);
    }

    fclose(f_in);
    fclose(f_out);
}
void cond(char *conditions)
{
    // 1. Initialisation : On copie le fichier source (supcom.txt) vers le fichier de travail (supcom1.txt)
    FILE *f_src = fopen("supcom.txt", "r");
    FILE *f_work = fopen("supcom1.txt", "w");

    if (!f_src)
    {
        perror("Erreur : Impossible d'ouvrir supcom.txt");
        return;
    }

    char buffer[1056];
    while (fgets(buffer, sizeof(buffer), f_src) != NULL)
    {
        fputs(buffer, f_work);
    }
    fclose(f_src);
    fclose(f_work);

    // 2. Découpage des conditions
    char **liste_condition = les_condition(conditions);
    int nb = compter_sous_chaine(conditions);

    // 3. Application des filtres les uns après les autres
    for (int i = 0; i < nb; i++)
    {
        filtre(liste_condition[i]);
        free(liste_condition[i]); // Nettoyage
    }
    free(liste_condition);

    printf("\nTraitements termines. Resultat final dans 'supcom1.txt'.\n");
}
void min(char *colone)
{
    int n = numero_colonne(colone);
    if (n == -1)
    {
        printf("Erreur : Colonne '%s' introuvable.\n", colone);
        return;
    }
    FILE *f = fopen("supcom.txt", "r");
    if (!f)
    {
        perror("Erreur ouverture fichier");
        return;
    }
    char ligne[1056];
    int min_val = INT_MAX;
    int first = 1;
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        int val = get_data_int(n, ligne);
        if (first || val < min_val)
        {
            min_val = val;
            first = 0;
        }
    }
    fclose(f);
    if (first)
    {
        printf("No data found.\n");
    }
    else
    {
        printf("Minimum in %s: %d\n", colone, min_val);
    }
}
void max(char *colone)
{
    int n = numero_colonne(colone);
    if (n == -1)
    {
        printf("Erreur : Colonne '%s' introuvable.\n", colone);
        return;
    }
    FILE *f = fopen("supcom.txt", "r");
    if (!f)
    {
        perror("Erreur ouverture fichier");
        return;
    }
    char ligne[1056];
    int max_val = INT_MIN;
    int first = 1;
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        int val = get_data_int(n, ligne);
        if (first || val > max_val)
        {
            max_val = val;
            first = 0;
        }
    }
    fclose(f);
    if (first)
    {
        printf("No data found.\n");
    }
    else
    {
        printf("Maximum in %s: %d\n", colone, max_val);
    }
}
void sort(char *colone)
{
    int n = numero_colonne(colone);
    if (n == -1)
    {
        printf("Erreur : Colonne '%s' introuvable.\n", colone);
        return;
    }
    celluleligne *tete = NULL;
    FILE *f = fopen("supcom.txt", "r");
    if (!f)
    {
        perror("Erreur ouverture fichier");
        return;
    }
    char ligne[1056];
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        ligne[strcspn(ligne, "\n")] = 0; // remove newline
        ajouter_sort(&tete, ligne, n);
    }
    fclose(f);
    FILE *f_out = fopen("supcom1.txt", "w");
    celluleligne *courant = tete;
    while (courant != NULL)
    {
        fprintf(f_out, "%s\n", courant->donnee);
        courant = courant->suivant;
    }
    fclose(f_out);
    // Free memory
    while (tete != NULL)
    {
        celluleligne *temp = tete;
        tete = tete->suivant;
        free(temp);
    }
    printf("Sorted by %s, result in supcom1.txt\n", colone);
}
int main()
{
    int choice;
    do
    {
        printf("\nChoose an option:\n");
        printf("1. cond (filter with conditions)\n");
        printf("2. min (find minimum in column)\n");
        printf("3. max (find maximum in column)\n");
        printf("4. sort (sort by column)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1)
        {
            char conditions[256];
            printf("Enter conditions (e.g., 'Moyenne > 12 and Pt < 5'): ");
            getchar(); // consume newline
            fgets(conditions, sizeof(conditions), stdin);
            conditions[strcspn(conditions, "\n")] = 0;
            cond(conditions);
        }
        else if (choice == 2)
        {
            char col[50];
            printf("Enter column name for min: ");
            scanf("%s", col);
            min(col);
        }
        else if (choice == 3)
        {
            char col[50];
            printf("Enter column name for max: ");
            scanf("%s", col);
            max(col);
        }
        else if (choice == 4)
        {
            char col[50];
            printf("Enter column name for sort: ");
            scanf("%s", col);
            sort(col);
        }
        else if (choice != 0)
        {
            printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    return 0;
}