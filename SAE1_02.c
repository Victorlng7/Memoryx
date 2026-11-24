/* ==================================================================================
   Fichier : SAE 1.02.c
   Description : Programme principal du jeu MemoryX.
   Organisation : Ordre chronologique d'exÃ©cution (Main -> Menus -> Jeu -> Outils -> BOTS)
   ================================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#include "fonction.h"


/* ==================================================================================
   SECTION 1 : POINT D'ENTRÃ‰E ET MENUS
   C'est ici que tout commence.
   ================================================================================== */

/* * Fonction : main
 * RÃ´le : Le chef d'orchestre. C'est la premiÃ¨re fonction exÃ©cutÃ©e.
 * Elle initialise l'alÃ©atoire et gÃ¨re la boucle infinie du menu.
 */
int main(){
    srand(time(NULL)); // On "sÃ¨me" la graine alÃ©atoire avec l'heure actuelle
    int tr = 0, ch;    // tr : variable boolÃ©enne pour la triche (0 ou 1)

    while(1){
        menuPrincipal(tr); // Etape 1 : Afficher le menu
        printf("Action : ");

        // SÃ©curisation : on vÃ©rifie qu'on lit bien un nombre
        if(scanf("%d", &ch) != 1){
            while(getchar() != '\n'); // On vide le tampon clavier (flush)
            continue; // On retourne au dÃ©but
        }

        if(ch == 1){ 
            // Choix 1 : Lancer le jeu
            int m = menuJeu(); 
            // Si le mode est 2 (Bot), on demande le niveau, sinon on met 0
            int difficulte = (m == 2) ? menuBot() : 0;
            lancerJeu(tr, m, difficulte); // On part dans le moteur de jeu
        }
        else if(ch == 2) tr = !tr; // Choix 2 : Inverse triche (Active/DÃ©sactive)
        else if(ch == 3) break;    // Choix 3 : On quitte la boucle -> Fin du programme
    }

    return 0;
}


/* * Fonction : menuPrincipal
 * RÃ´le : Affiche le titre et les options globales.
 */
void menuPrincipal(int triche){
    printf(MAGENTA"====================================\n");
    printf("        APPLICATION MEMORYX\n");
    printf("====================================\n"RESET);
    printf(CYAN"1. Jouer une partie\n");
    printf("2. Mode Triche : %s\n", triche ? "ACTIVE" : "DESACTIVE");
    printf("3. Quitter le programme\n"RESET);
    printf(MAGENTA"====================================\n"RESET);
}


/* * Fonction : menuJeu
 * RÃ´le : Demande le mode de jeu (Duel, Bot, Solitaire).
 */
int menuJeu(){
    int choix;
    while(1){ 
        printf("\n"JAUNE"--- MODES DE JEU ---\n"RESET);
        printf("1. Duel (2 joueurs humains)\n");
        printf("2. Joueur contre Bot (Ordinateur)\n");
        printf("3. Mode Solitaire (Contre la montre)\n");
        printf("Choix : ");
        scanf("%d", &choix);
        if(choix >= 1 && choix <= 3) return choix;
    }
}


/* * Fonction : menuBot
 * RÃ´le : Si on joue contre un bot, on demande son niveau.
 */
int menuBot(){
    int choix;
    while(1){
        printf("\n"CYAN"--- DIFFICULTE DU BOT ---\n"RESET);
        printf("1. Facile\n");
        printf("2. Normal\n");
        printf("3. Dieu\n");
        printf("Choix : ");
        scanf("%d", &choix);
        if(choix >= 1 && choix <= 3) return choix;
    }
}


/* ==================================================================================
   SECTION 2 : MOTEUR DE JEU (GAME LOOP)
   La fonction qui gÃ¨re le dÃ©roulement d'une partie entiÃ¨re.
   ================================================================================== */

/* * Fonction : lancerJeu
 * RÃ´le : GÃ¨re les tours, les scores, l'appel aux fonctions d'affichage et le bot.
 */
void lancerJeu(int triche, int mode, int diff){
    int L, C;

    // --- 1. Configuration de la grille ---
    while(1){
        printf("Saisir dimensions L et C (impairs) : ");
        scanf("%d %d", &L, &C);
        if(dimensionsImpaires(L, C)) break;
        printf(ROUGE"Dimensions non conformes. Il faut des impairs (ex: 3x3, 5x5).\n"RESET);
    }

    // --- 2. Initialisation des variables ---
    int R = L * C;              
    int T[MAX];                 // Solution (cachÃ©e)
    int visible[MAX];           // Ã‰tat visible (0 ou 1)
    int score1 = 0, score2 = 0; 
    int reste = (R - 1) / 2;    // Paires Ã  trouver
    int tour = 0;               
    
    // MÃ©moire du Bot
    int mPos[MAX], mVal[MAX], mNb = 0;
    
    time_t debut = time(NULL); // Chrono

    for(int i = 0; i < R; i++) visible[i] = 0; // Tout cacher
    initialiserTableau(T, L, C); // MÃ©langer et remplir

    // --- 3. Boucle principale (Tant qu'il reste des paires) ---
    while(reste > 0){
        int j = (mode == 3) ? 0 : tour % 2; // Qui joue ?

        afficherPlateau(T, visible, L, C, triche);

        if(mode == 3) printf(CYAN"ChronomÃ¨tre : %lds\n"RESET, time(NULL) - debut);
        else printf(JAUNE"Score J1: %d | J2/Bot: %d\n"RESET, score1, score2);

        int p1, p2;

        // --- CARTE 1 ---
        if(mode == 2 && j == 1){ // Bot
            sleep(1);
            p1 = botChoisit(diff, T, visible, R, mPos, mVal, mNb, -1);
            printf("Le bot choisit la position : %d\n", p1);
        }
        else { // Humain
            do{ 
                printf("Joueur %d, Pos 1 : ", j + 1); 
                scanf("%d", &p1); 
            } while(p1 < 0 || p1 >= R || T[p1] == -1 || visible[p1] == 1);
        }

        // Gestion Joker Carte 1
        if(T[p1] == 0){ 
            printf(ROUGE"JOKER ! Permutation en cours...\n"RESET);
            permuterJoker(T, p1, R); 
            tour++; sleep(2); continue;
        }

        visible[p1] = 1;
        if(mode == 2) memoriserCarte(mPos, mVal, &mNb, p1, T[p1]);
        afficherPlateau(T, visible, L, C, triche);

        // --- CARTE 2 ---
        if(mode == 2 && j == 1){ // Bot
            sleep(1);
            p2 = botChoisit(diff, T, visible, R, mPos, mVal, mNb, p1);
            printf("Le bot choisit la position : %d\n", p2);
        }
        else { // Humain
            do{ 
                printf("Joueur %d, Pos 2 : ", j + 1); 
                scanf("%d", &p2); 
            } while(p2 < 0 || p2 >= R || T[p2] == -1 || visible[p2] == 1 || p2 == p1);
        }

        // Gestion Joker Carte 2
        if(T[p2] == 0){ 
            printf(ROUGE"JOKER ! Permutation et masquage...\n"RESET);
            visible[p1] = 0; 
            permuterJoker(T, p2, R); 
            tour++; sleep(2); continue;
        }

        visible[p2] = 1;
        if(mode == 2) memoriserCarte(mPos, mVal, &mNb, p2, T[p2]);
        afficherPlateau(T, visible, L, C, triche);
        sleep(2); 

        // --- VALIDATION ---
        if(T[p1] == T[p2]){ // GagnÃ©
            printf(VERT"Paire trouvee !\n"RESET);
            int v = T[p1]; 
            T[p1] = -1; T[p2] = -1; // On retire les cartes
            if(j == 0) score1++; else score2++;
            reste--;
            if(mode == 2) nettoyerMemoire(mPos, mVal, &mNb, v); // Bot oublie
        }
        else{ // Perdu
            printf(ROUGE"Echec.\n"RESET);
            visible[p1] = 0; visible[p2] = 0; 
            tour++;
        }
    }

    printf(VERT"\n--- FIN DE LA PARTIE ---\n"RESET);
    if(mode == 3) printf("Duree totale : %lds\n", time(NULL) - debut);
    else printf("Score final : J1 %d - J2 %d\n", score1, score2);
}


/* ==================================================================================
   SECTION 3 : OUTILS, AFFICHAGE ET LOGIQUE PLATEAU
   Les fonctions appelÃ©es par lancerJeu pour gÃ©rer la grille.
   ================================================================================== */

/* * Fonction : dimensionsImpaires
 * RÃ´le : VÃ©rifie L et C. Il faut un total impair de cases pour le Joker.
 */
bool dimensionsImpaires(int L, int C){
    if((L % 2) != 0 && (C % 2) != 0 && (L * C) > 1) return true;
    return false;
}

/* * Fonction : initialiserTableau
 * RÃ´le : Remplit le tableau, mÃ©lange, place le Joker et les paires.
 */
void initialiserTableau(int T[], int L, int C){
    int i, R = L * C, P[MAX];

    for(i = 0; i < R; i++) P[i] = i; // Remplissage indices

    for(i = 0; i < R; i++){ // MÃ©lange Fisher-Yates
        int r = rand() % R;
        int tmp = P[i]; P[i] = P[r]; P[r] = tmp;
    }

    T[P[0]] = 0; // Joker
    int val = 1;

    for(i = 1; i < R; i += 2){ // Paires
        T[P[i]] = val;
        T[P[i+1]] = val;
        val++;
    }
}

/* * Fonction : permuterJoker
 * RÃ´le : Echange le Joker avec une autre carte active.
 */
void permuterJoker(int T[], int posJoker, int R){
    int r;
    do{ r = rand() % R; } while(T[r] == -1); // Trouve une case valide

    int tmp = T[posJoker];
    T[posJoker] = T[r];
    T[r] = tmp;
}

/* * Fonction : afficherPlateau
 * RÃ´le : Dessine la grille. (GRIS=Indices, ROUGE=Joker, VERT=Chiffre, BLEU=CachÃ©)
 */
void afficherPlateau(int T[], int visible[], int L, int C, int triche){
    int i, j, k = 0;

    printf("\n    ");
    for(j = 0; j < C; j++) printf(GRIS" %2d "RESET, j); 
    printf("\n");

    for(i = 0; i < L; i++){
        printf(GRIS"%2d |"RESET, i);
        for(j = 0; j < C; j++){
            if(T[k] == -1) printf("    "); // Case vide
            else if(triche == 1 || visible[k] == 1){
                if(T[k] == 0) printf(ROUGE" JK "RESET);
                else printf(VERT" %2d "RESET, T[k]);
            }
            else printf(BLEU" ## "RESET); // Case cachÃ©e
            k++;
        }
        printf("\n");
    }
}


/* ==================================================================================
   SECTION 4 : BOT & MÃ‰MOIRE
   Toute la logique du "cerveau" du Bot est isolÃ©e ici Ã  la fin.
   ================================================================================== */

/* * Fonction : botChoisit
 * RÃ´le : DÃ©cide quelle carte jouer selon la difficultÃ©.
 */
int botChoisit(int diff, int T[], int visible[], int R, int mPos[], int mVal[], int mNb, int exclure){
    // Niveau Dieu (Triche)
    // --- NIVEAU 3 : DIEU (Triche totale) ---
    if(diff == 3){ 
        // CAS A : C'est le 2Ã¨me choix (exclure est l'index de la 1Ã¨re carte retournÃ©e)
        // Le bot DOIT trouver la carte identique Ã  T[exclure]
        if(exclure != -1){
            for(int i = 0; i < R; i++){
                // Si on trouve la mÃªme valeur ailleurs dans le tableau
                if(i != exclure && T[i] == T[exclure] && T[i] != -1){
                    return i; // C'est gagnÃ©, on retourne l'index du jumeau
                }
            }
        }
        // CAS B : C'est le 1er choix (exclure vaut -1)
        // Le bot cherche juste une carte qui fait partie d'une paire valide (pas un Joker)
        else {
            for(int i = 0; i < R; i++){
                // On prend une carte cachÃ©e, qui n'est pas retirÃ©e (-1) et pas un Joker (0)
                if(T[i] > 0 && visible[i] == 0){
                    // Petite vÃ©rif : on s'assure que son jumeau est aussi dispo (sÃ©curitÃ©)
                    for(int j = 0; j < R; j++){
                        if(i != j && T[j] == T[i] && visible[j] == 0) return i;
                    }
                }
            }
        }
    }
    // Niveau Normal (MÃ©moire)
    if(diff >= 2){ 
        for(int i = 0; i < mNb; i++){
            if(mPos[i] != exclure && visible[mPos[i]] == 0 && T[mPos[i]] != -1){
                for(int j = 0; j < mNb; j++) 
                    if(i != j && mVal[i] == mVal[j]) return mPos[i];
            }
        }
    }
    // Niveau Facile / DÃ©faut (Hazard)
    int p;
    do{ p = rand() % R; } while(T[p] == -1 || visible[p] == 1 || p == exclure);
    return p;
}

/* * Fonction : memoriserCarte
 * RÃ´le : Ajoute une position et une valeur dans la mÃ©moire du Bot.
 */
void memoriserCarte(int mPos[], int mVal[], int *mNb, int pos, int val){
    for(int i = 0; i < *mNb; i++){
        if(mPos[i] == pos){ mVal[i] = val; return; } // DÃ©jÃ  connu
    }
    mPos[*mNb] = pos;
    mVal[*mNb] = val;
    (*mNb)++;
}

/* * Fonction : nettoyerMemoire
 * RÃ´le : Supprime une paire de la mÃ©moire quand elle a Ã©tÃ© trouvÃ©e.
 */
void nettoyerMemoire(int mPos[], int mVal[], int *mNb, int val){
    int i, j;
    for(i = 0; i < *mNb; i++){
        if(mVal[i] == val){
            for(j = i; j < *mNb - 1; j++){
                mPos[j] = mPos[j+1];
                mVal[j] = mVal[j+1];
            }
            (*mNb)--; i--; 
        }
    }
}