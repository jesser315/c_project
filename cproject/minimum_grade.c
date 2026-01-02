#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- 1. DEFINITION DES STRUCTURES (Le "Moule") ---

typedef struct
{
    char nom[40]; // Nom de l'epreuve (ex: "Examen Algo")
    float poids;  // Poids dans la moyenne du module (ex: 0.35 pour 35%)
} Epreuve;

typedef struct
{
    char code[10];        // Code (ex: "INF01")
    char nom[50];         // Nom complet
    int nb_epreuves;      // Combien de notes dans ce module ?
    Epreuve epreuves[10]; // Tableau des epreuves (max 10)
} Module;

// --- 2. PROTOTYPES ---
void traiter_module(Module M);
void afficher_resultat(float points_acquis, float poids_cible);
void menu_semestre_1();
void menu_semestre_2();
void menu_semestre_3();
void menu_semestre_4();
// Tu pourras ajouter void menu_semestre_3(); etc.

// --- 3. MAIN ---
int main()
{
    int annee = 0, semestre = 0;

    printf("\n################################################\n");
    printf("###   CALCULATEUR UNIVERSEL (VERSION PRO)    ###\n");
    printf("################################################\n\n");

    // Choix Annee
    while (annee < 1 || annee > 3)
    {
        printf(">> Annee (1, 2, 3) : ");
        scanf("%d", &annee);
    }
    // Choix Semestre2
    while (semestre != 1 && semestre != 2)
    {
        printf(">> Semestre (1 ou 2) : ");
        scanf("%d", &semestre);
    }

    // Aiguillage
    if (annee == 1)
    {
        if (semestre == 1)
            menu_semestre_1();
        else
            menu_semestre_2();
    }
    else if (annee == 2)
    {
        if (semestre == 1)
            menu_semestre_3();
        else
            menu_semestre_4(); // <--- C'est ajoute !
    }

    printf("\nAppuyez sur une touche pour quitter...");
    char temp;
    scanf(" %c", &temp);
    return 0;
}

// --- 4. LE MOTEUR DE CALCUL (LA FONCTION MAGIQUE) ---
// Cette fonction marche pour N'IMPORTE QUEL module de N'IMPORTE QUEL semestre
void traiter_module(Module M)
{
    int cible;
    float points_acquis = 0.0;
    float poids_cible = 0.0;
    float note_temp;

    printf("\n------------------------------------------------\n");
    printf(" MODULE : [%s] %s\n", M.code, M.nom);
    printf("------------------------------------------------\n");
    printf("Quelle note cherchez-vous a calculer ?\n");

    // Génération automatique du menu
    for (int i = 0; i < M.nb_epreuves; i++)
    {
        printf(" %d. %s (Poids global: %.1f%%)\n", i + 1, M.epreuves[i].nom, M.epreuves[i].poids * 100);
    }
    printf(">> Votre choix : ");
    scanf("%d", &cible);

    // Correction index (l'utilisateur tape 1, le tableau commence a 0)
    cible--;

    if (cible < 0 || cible >= M.nb_epreuves)
    {
        printf("Choix invalide.\n");
        return;
    }

    printf("\n--> Saisie des notes DEJA CONNUES :\n");

    // Boucle de saisie automatique
    for (int i = 0; i < M.nb_epreuves; i++)
    {
        if (i == cible)
        {
            // C'est la note qu'on cherche, on sauvegarde son poids
            poids_cible = M.epreuves[i].poids;
        }
        else
        {
            // C'est une autre note, on la demande
            printf("   Note [%s] : ", M.epreuves[i].nom);
            scanf("%f", &note_temp);
            points_acquis += note_temp * M.epreuves[i].poids;
        }
    }

    // Affichage final
    afficher_resultat(points_acquis, poids_cible);
}

// Fonction d'affichage pure (Design)
void afficher_resultat(float points_acquis, float poids_cible)
{
    float resultat = (10.0 - points_acquis) / poids_cible;

    printf("\n   +---------------- RESULTAT ----------------+\n");
    if (resultat <= 0)
    {
        printf("   |  BRAVO ! Module DEJA VALIDE.             |\n");
    }
    else if (resultat > 20)
    {
        printf("   |  IMPOSSIBLE... (Il faudrait %.2f/20)   |\n", resultat);
    }
    else
    {
        printf("   |  NOTE REQUISE : %5.2f / 20               |\n", resultat);
    }
    printf("   +------------------------------------------+\n");
}

// --- 5. CONFIGURATION DES SEMESTRES (C'est ici qu'on remplit les données) ---

void menu_semestre_1()
{
    // --- CREATION DES DONNEES (DATA) ---
    // INF01 : Algo(0.5)[Ex0.7, DS0.3] + Atelier(0.25) + Archi(0.25)
    Module inf01 = {"INF01", "Algorithmique & Prog", 4, {{"Examen Algo", 0.35}, {"DS Algo", 0.15}, {"TP Atelier", 0.25}, {"Examen Archi", 0.25}}};

    // SCS01 : 3 matieres x 0.3333. Dans chaque matiere: Ex(0.6 ou 0.7) / CC(0.4 ou 0.3)
    // Manag(0.33)[Ex0.6, CC0.4] -> Ex=0.20, CC=0.133
    // Droit(0.33)[Ex0.7, CC0.3] -> Ex=0.233, CC=0.10
    float k = 0.3333;
    Module scs01 = {"SCS01", "Management & Droit", 6, {{"Manag Examen", 0.60 * k}, {"Manag CC", 0.40 * k}, {"Macro Examen", 0.60 * k}, {"Macro CC", 0.40 * k}, {"Droit Examen", 0.70 * k}, {"Droit CC", 0.30 * k}}};

    // MDI01 : Maths(0.25), Signal(0.25), Proba(0.5)[Ex0.6, DS0.4]
    Module mdi01 = {"MDI01", "Maths & Probas", 4, {{"Maths TIC", 0.25}, {"Signal", 0.25}, {"Examen Proba", 0.5 * 0.6}, {"DS Proba", 0.5 * 0.4}}};

    // ELC01 : Num(0.5)[Ex0.5,CC0.5], Hyp(0.25)[Ex0.7,CC0.3], Ant(0.25)[Ex0.7,CC0.3]
    Module elc01 = {"ELC01", "Electronique", 6, {{"Exam Numeriq", 0.25}, {"CC Numeriq", 0.25}, {"Exam Hyperfr", 0.25 * 0.7}, {"CC Hyperfr", 0.25 * 0.3}, {"Exam Antenne", 0.25 * 0.7}, {"CC Antenne", 0.25 * 0.3}}};

    // LCG01 : Ang(0.3)[Ex0.7,CC0.3], Fr(0.6)[Ex0.8,CC0.2], Sem(0.1)
    Module lcg01 = {"LCG01", "Langues & Com", 5, {{"Exam Anglais", 0.3 * 0.7}, {"CC Anglais", 0.3 * 0.3}, {"Exam Francais", 0.6 * 0.8}, {"CC Francais", 0.6 * 0.2}, {"Seminaire", 0.1}}};

    // RES01 : 3 matieres egales
    Module res01 = {"RES01", "Reseaux", 3, {{"Intro Techno", 0.3333}, {"Telecom", 0.3333}, {"Reseaux Loc", 0.3333}}};

    // --- MENU D'AFFICHAGE ---
    int choix;
    do
    {
        printf("\n=== SEMESTRE 1 : LISTE DES MODULES ===\n");
        printf("1. %s\n", elc01.nom);
        printf("2. %s\n", inf01.nom);
        printf("3. %s\n", res01.nom);
        printf("4. %s\n", mdi01.nom);
        printf("5. %s\n", scs01.nom);
        printf("6. %s\n", lcg01.nom);
        printf("0. Retour\n");
        printf(">> Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            traiter_module(elc01);
            break;
        case 2:
            traiter_module(inf01);
            break;
        case 3:
            traiter_module(res01);
            break;
        case 4:
            traiter_module(mdi01);
            break;
        case 5:
            traiter_module(scs01);
            break;
        case 6:
            traiter_module(lcg01);
            break;
        case 0:
            break;
        default:
            printf("Invalide.\n");
        }
    } while (choix != 0);
}

// --- MENU DU SEMESTRE 2 (Version Finale) ---
void menu_semestre_2()
{

    // 1. [ELC02-01] Technologies de traitement embarqué
    // Archi(0.5)[TP 50%, EX 50%] - Theo(0.25)[EX 100%] - Projet(0.25)[TP 100%]
    Module elc02 = {"ELC02-01", "Traitement Embarque", 4, {
                                                              {"Archi & Prog (Examen)", 0.50 * 0.50}, // 0.25
                                                              {"Archi & Prog (TP)", 0.50 * 0.50},     // 0.25
                                                              {"Theorie Info (Examen)", 0.25 * 1.00}, // 0.25
                                                              {"Projet RF (TP)", 0.25 * 1.00}         // 0.25
                                                          }};

    // 2. [INF02-01] Bases de données et système
    // BDR(0.5)[CC 30, EX 70] - POO(0.25)[CC 30, EX 70] - Linux(0.25)[CC 70, EX 30]
    Module inf02 = {"INF02-01", "Bases de Donnees & Sys", 6, {
                                                                 {"Concept BDR (Examen)", 0.50 * 0.70}, // 0.35
                                                                 {"Concept BDR (CC)", 0.50 * 0.30},     // 0.15
                                                                 {"POO C++ (Examen)", 0.25 * 0.70},     // 0.175
                                                                 {"POO C++ (CC)", 0.25 * 0.30},         // 0.075
                                                                 {"Linux Sys (Examen)", 0.25 * 0.30},   // 0.075 (Attention: inversé!)
                                                                 {"Linux Sys (TP/CC)", 0.25 * 0.70}     // 0.175
                                                             }};

    // 3. [RES02-01] Réseaux IP
    // Routage(0.75)[DS 20, EX 80] - Pratique(0.25)[TP 100]
    Module res02 = {"RES02-01", "Reseaux IP", 3, {
                                                     {"Routage (Examen)", 0.75 * 0.80}, // 0.60
                                                     {"Routage (DS)", 0.75 * 0.20},     // 0.15
                                                     {"Pratique Res (TP)", 0.25 * 1.00} // 0.25
                                                 }};

    // 4. [MDI02-01] Optimisation et Signal
    // RO(0.25)[EX 100] - Opti(0.25)[EX 100] - Signal(0.5)[TP 50, EX 50]
    Module mdi02 = {"MDI02-01", "Optimisation & Signal", 4, {{"Rech. Operationnelle", 0.25 * 1.00}, {"Optimisation Convex", 0.25 * 1.00}, {"Traitement Signal (Ex)", 0.50 * 0.50}, {"Traitement Signal (TP)", 0.50 * 0.50}}};

    // 5. [SCS02-01] Management et projets sociétaux
    // Manag(0.33)[CC 40, EX 60] - Pacte(0.66)[PR 100]
    Module scs02 = {"SCS02-01", "Management & Projets", 3, {
                                                               {"Management (Examen)", 0.33 * 0.60}, // ~0.198
                                                               {"Management (CC)", 0.33 * 0.40},     // ~0.132
                                                               {"Projet PACTE", 0.66 * 1.00}         // 0.66
                                                           }};

    // 6. [LCG02-01] Techniques de communications
    // Ang(0.6)[CC 40, EX 60] - Fr(0.3)[EX 100] - Sem(0.1)[CC 100]
    Module lcg02 = {"LCG02-01", "Tech de Com (Langues)", 4, {
                                                                {"Anglais (Examen)", 0.60 * 0.60},  // 0.36
                                                                {"Anglais (CC)", 0.60 * 0.40},      // 0.24
                                                                {"Francais (Examen)", 0.30 * 1.00}, // 0.30
                                                                {"Seminaires (CC)", 0.10 * 1.00}    // 0.10
                                                            }};

    // --- MENU D'AFFICHAGE ---
    int choix;
    do
    {
        printf("\n==========================================\n");
        printf("       SEMESTRE 2 : CHOIX DE L'UE       \n");
        printf("==========================================\n");
        printf(" 1. %s\n", elc02.nom);
        printf(" 2. %s\n", inf02.nom);
        printf(" 3. %s\n", res02.nom);
        printf(" 4. %s\n", mdi02.nom);
        printf(" 5. %s\n", scs02.nom);
        printf(" 6. %s\n", lcg02.nom);
        printf(" 0. Retour au menu principal\n");
        printf("------------------------------------------\n");
        printf(">> Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            traiter_module(elc02);
            break;
        case 2:
            traiter_module(inf02);
            break;
        case 3:
            traiter_module(res02);
            break;
        case 4:
            traiter_module(mdi02);
            break;
        case 5:
            traiter_module(scs02);
            break;
        case 6:
            traiter_module(lcg02);
            break;
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
}
// --- MENU DU SEMESTRE 3 (S3) ---
void menu_semestre_3()
{

    // 1. [ELC03-01] Systèmes de communication haut-débit
    // Optique(0.5)[DS 40, EX 60] - TransNum(0.5)[TP 15, DS 25, EX 60]
    Module elc03 = {"ELC03-01", "Comm. Haut-Debit", 5, {
                                                           {"Optique (Examen)", 0.50 * 0.60},    // 0.30
                                                           {"Optique (DS)", 0.50 * 0.40},        // 0.20
                                                           {"Trans. Num (Examen)", 0.50 * 0.60}, // 0.30
                                                           {"Trans. Num (DS)", 0.50 * 0.25},     // 0.125
                                                           {"Trans. Num (TP)", 0.50 * 0.15}      // 0.075
                                                       }};

    // 2. [INF03-01] Conception et Développement avancés
    // UML(0.25)[EX 100] - Web(0.5)[CC 40, EX 60] - Projet(0.25)[PR 100]
    Module inf03 = {"INF03-01", "Conception & Dev", 4, {
                                                           {"UML (Examen)", 0.25 * 1.00},        // 0.25
                                                           {"Web/Mobile (Examen)", 0.50 * 0.60}, // 0.30
                                                           {"Web/Mobile (CC)", 0.50 * 0.40},     // 0.20
                                                           {"Projet Dev (PR)", 0.25 * 1.00}      // 0.25
                                                       }};

    // 3. [RES03-01] Réseaux sans fil et Mobiles
    // Propag(0.33)[CC 40, EX 60] - Cell(0.33)[EX 100] - WLAN(0.33)[EX 100]
    Module res03 = {"RES03-01", "Reseaux Sans Fil", 4, {
                                                           {"Propagation (Examen)", 0.33 * 0.60}, // ~0.198
                                                           {"Propagation (CC)", 0.33 * 0.40},     // ~0.132
                                                           {"Reseau Cell (Examen)", 0.33 * 1.00}, // 0.33
                                                           {"WLAN & IP (Examen)", 0.33 * 1.00}    // 0.33
                                                       }};

    // 4. [MDI03-01] Éléments des sciences de données
    // Inference(0.5)[DS 30, EX 70] - Atelier(0.25)[CC 100] - DataEng(0.25)[EX 100]
    Module mdi03 = {"MDI03-01", "Data Science", 4, {
                                                       {"Inference Stat (Examen)", 0.50 * 0.70}, // 0.35
                                                       {"Inference Stat (DS)", 0.50 * 0.30},     // 0.15
                                                       {"Atelier Opti (TP)", 0.25 * 1.00},       // 0.25
                                                       {"Data Engineer (Examen)", 0.25 * 1.00}   // 0.25
                                                   }};

    // 5. [SCS03-01] Entrepreneuriat et Finance
    // Compta(0.33)[CC 20, EX 80] - Finance(0.33)[CC 20, EX 80] - Culture(0.33)[CC 100]
    Module scs03 = {"SCS03-01", "Finance & Entrep.", 5, {{"Compta (Examen)", 0.33 * 0.80}, // ~0.264
                                                         {"Compta (CC)", 0.33 * 0.20},     // ~0.066
                                                         {"Finance Ent (Examen)", 0.33 * 0.80},
                                                         {"Finance Ent (CC)", 0.33 * 0.20},
                                                         {"Culture Entrep (CC)", 0.33 * 1.00}}};

    // 6. [LCG03-01] Techniques de communications
    // Ang(0.6)[CC 40, EX 60] - Fr(0.3)[EX 100] - Sem(0.1)[CC 100]
    Module lcg03 = {"LCG03-01", "Tech Communication", 4, {{"Anglais (Examen)", 0.60 * 0.60}, {"Anglais (CC)", 0.60 * 0.40}, {"Francais (Examen)", 0.30 * 1.00}, {"Seminaires (CC)", 0.10 * 1.00}}};

    // --- AFFICHAGE MENU ---
    int choix;
    do
    {
        printf("\n==========================================\n");
        printf("       SEMESTRE 3 (2eme Annee)           \n");
        printf("==========================================\n");
        printf(" 1. %s\n", elc03.nom);
        printf(" 2. %s\n", inf03.nom);
        printf(" 3. %s\n", res03.nom);
        printf(" 4. %s\n", mdi03.nom);
        printf(" 5. %s\n", scs03.nom);
        printf(" 6. %s\n", lcg03.nom);
        printf(" 0. Retour\n");
        printf("------------------------------------------\n");
        printf(">> Choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            traiter_module(elc03);
            break;
        case 2:
            traiter_module(inf03);
            break;
        case 3:
            traiter_module(res03);
            break;
        case 4:
            traiter_module(mdi03);
            break;
        case 5:
            traiter_module(scs03);
            break;
        case 6:
            traiter_module(lcg03);
            break;
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

// --- MENU DU SEMESTRE 4 (S4) ---
void menu_semestre_4()
{

    // 1. [INF04-01] Ingénierie, Big Data & IA
    // 4 matieres de coeff 0.25 chacune
    Module inf04 = {"INF04-01", "Ingenierie & Data", 5, {
                                                            {"Intro Ingenierie (Exam)", 0.25 * 0.70}, {"Intro Ingenierie (CC)", 0.25 * 0.30}, {"Tech Services (Exam)", 0.25 * 1.00}, {"Fondement IA (Exam)", 0.25 * 1.00}, {"Big Data (Exam)", 0.25 * 1.00} // Note: j'ai mis 5 entrees car Intro a 2 notes, les autres 1
                                                        }};

    // 2. [RES04-01] IoT, Cloud, Mobile
    // IoT(0.25)[100%] - Cloud(0.25)[30/70] - LTE(0.25)[100%] - 6G(0.25)[30/70]
    Module res04 = {"RES04-01", "IoT, Cloud & Mobile", 6, {{"IoT Devices (Exam)", 0.25 * 1.00}, {"Cloud (Exam)", 0.25 * 0.70}, {"Cloud (CC)", 0.25 * 0.30}, {"Reseaux LTE (Exam)", 0.25 * 1.00}, {"Migration 6G (Exam)", 0.25 * 0.70}, {"Migration 6G (CC)", 0.25 * 0.30}}};

    // 3. [INFSCS04-03] Securite & Economie
    // Crypto(0.25)[100] - Cyber(0.25)[100] - Plateforme(0.25)[40/60] - Droit(0.25)[40/60]
    Module sec04 = {"INFSCS04", "Securite & Eco", 6, {{"Crypto (Exam)", 0.25 * 1.00}, {"Cyber Security (Exam)", 0.25 * 1.00}, {"Plateformes (Exam)", 0.25 * 0.60}, {"Plateformes (CC)", 0.25 * 0.40}, {"Droit Num. (Exam)", 0.25 * 0.60}, {"Droit Num. (CC)", 0.25 * 0.40}}};

    // 4. [UEC04] Unites aux choix (Tout en CC)
    Module uec04 = {"UEC04", "Unites au Choix", 4, {{"Culture Gen (CC)", 0.25 * 1.00}, {"Sys Avances (CC)", 0.25 * 1.00}, {"Certifications (CC)", 0.25 * 1.00}, {"Digital/Eco (CC)", 0.25 * 1.00}}};

    // 5. [PRJ04] Challenge et Projet
    // Challenge(0.4)[100] - P2M(0.6)[100]
    Module prj04 = {"PRJ04", "Projets & Challenges", 2, {{"Challenge Entrep (CC)", 0.40 * 1.00}, {"Projet P2M", 0.60 * 1.00}}};

    // --- AFFICHAGE ---
    int choix;
    do
    {
        printf("\n==========================================\n");
        printf("       SEMESTRE 4 (Fin 2eme Annee)       \n");
        printf("==========================================\n");
        printf(" 1. %s\n", inf04.nom);
        printf(" 2. %s\n", res04.nom);
        printf(" 3. %s\n", sec04.nom);
        printf(" 4. %s\n", uec04.nom);
        printf(" 5. %s\n", prj04.nom);
        printf(" 0. Retour\n");
        printf("------------------------------------------\n");
        printf(">> Choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            traiter_module(inf04);
            break;
        case 2:
            traiter_module(res04);
            break;
        case 3:
            traiter_module(sec04);
            break;
        case 4:
            traiter_module(uec04);
            break;
        case 5:
            traiter_module(prj04);
            break;
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
}