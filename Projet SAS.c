#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TEXT 2000
#define MAX_WORDS 500
#define MAX_LEN 50
#define MAX_POS 100

typedef struct {
    char mot[MAX_LEN];
    int occ;
    int positions[MAX_POS];
    int nbPos;
} Mot;

Mot dictionnaire[MAX_WORDS];
int nbMots = 0;

void nettoyerTexte(char *texte) {
    for (int i = 0; texte[i]; i++) {
        if (ispunct((unsigned char)texte[i])) {
            texte[i] = ' ';
        } else {
            texte[i] = tolower((unsigned char)texte[i]);
        }
    }
}

void ajouterMot(char *mot, int pos) {
    if (strlen(mot) == 0) return;

    for (int i = 0; i < nbMots; i++) {
        if (strcmp(dictionnaire[i].mot, mot) == 0) {
            dictionnaire[i].occ++;
            if (dictionnaire[i].nbPos < MAX_POS)
                dictionnaire[i].positions[dictionnaire[i].nbPos++] = pos;
            return;
        }
    }

    if (nbMots >= MAX_WORDS) return;

    strcpy(dictionnaire[nbMots].mot, mot);
    dictionnaire[nbMots].occ = 1;
    dictionnaire[nbMots].positions[0] = pos;
    dictionnaire[nbMots].nbPos = 1;
    nbMots++;
}

void analyserTexte(char *texte) {
    char *mot = strtok(texte, " \n\t");
    int pos = 1;
    while (mot != NULL) {
        ajouterMot(mot, pos);
        mot = strtok(NULL, " \n\t");
        pos++;
    }
}

void afficherDictionnaire() {
    printf("\n--- Dictionnaire ---\n");
    for (int i = 0; i < nbMots; i++) {
        printf("%-12s : %3d [long=%2d] positions: ",
               dictionnaire[i].mot,
               dictionnaire[i].occ,
               (int)strlen(dictionnaire[i].mot));
        for (int j = 0; j < dictionnaire[i].nbPos; j++) {
            printf("%d ", dictionnaire[i].positions[j]);
        }
        printf("\n");
    }
}

void strtolower_inplace(char *s) {
    for (int i = 0; s[i]; i++) s[i] = tolower((unsigned char)s[i]);
}

void rechercherMotExact(char *mot) {
    strtolower_inplace(mot);
    for (int i = 0; i < nbMots; i++) {
        if (strcmp(dictionnaire[i].mot, mot) == 0) {
            printf("Mot '%s' trouve %d fois\n", mot, dictionnaire[i].occ);
            return;
        }
    }
    printf("Mot '%s' introuvable\n", mot);
}

void rechercherMotPartiel(char *chaine) {
    strtolower_inplace(chaine);
    printf("Resultats contenant '%s' :\n", chaine);
    for (int i = 0; i < nbMots; i++) {
        if (strstr(dictionnaire[i].mot, chaine) != NULL) {
            printf("%s : %d\n", dictionnaire[i].mot, dictionnaire[i].occ);
        }
    }
}

void statistiques() {
    int total = 0, sommeLong = 0;
    int maxOcc = 0, minLong = 999, maxLong = 0;
    char motFreq[MAX_LEN] = "", motCourt[MAX_LEN] = "", motLong[MAX_LEN] = "";

    for (int i = 0; i < nbMots; i++) {
        total += dictionnaire[i].occ;
        int len = strlen(dictionnaire[i].mot);
        sommeLong += len;

        if (dictionnaire[i].occ > maxOcc) {
            maxOcc = dictionnaire[i].occ;
            strcpy(motFreq, dictionnaire[i].mot);
        }
        if (len < minLong) {
            minLong = len;
            strcpy(motCourt, dictionnaire[i].mot);
        }
        if (len > maxLong) {
            maxLong = len;
            strcpy(motLong, dictionnaire[i].mot);
        }
    }

    printf("\n--- Statistiques ---\n");
    printf("Nombre total de mots : %d\n", total);
    printf("Nombre de mots uniques : %d\n", nbMots);
    if (nbMots > 0) {
        printf("Longueur moyenne (par mot unique) : %.2f\n", (double)sommeLong / nbMots);
        printf("Mot le plus frequent : %s (%d fois)\n", motFreq, maxOcc);
        printf("Mot le plus court : %s (%d lettres)\n", motCourt, minLong);
        printf("Mot le plus long : %s (%d lettres)\n", motLong, maxLong);
    }
}

void nuageMots() {
    printf("\n--- Nuage de mots ---\n");
    for (int i = 0; i < nbMots; i++) {
        printf("%-12s : ", dictionnaire[i].mot);
        for (int j = 0; j < dictionnaire[i].occ && j < 50; j++) {
            printf("*");
        }
        if (dictionnaire[i].occ > 50) printf("(%d)", dictionnaire[i].occ);
        printf("\n");
    }
}

int estPalindrome(const char *mot) {
    int i = 0, j = strlen(mot) - 1;
    while (i < j) {
        if (mot[i] != mot[j]) return 0;
        i++; j--;
    }
    return 1;
}

void analyserPalindromes() {
    printf("\n--- Palindromes ---\n");
    for (int i = 0; i < nbMots; i++) {
        if (estPalindrome(dictionnaire[i].mot)) {
            printf("%s (%d fois)\n", dictionnaire[i].mot, dictionnaire[i].occ);
        }
    }
}

/* trie lettres d'un mot (utile pour anagrammes) */
void trierLettres(const char *mot, char *motTrie) {
    strncpy(motTrie, mot, MAX_LEN-1);
    motTrie[MAX_LEN-1] = '\0';
    int n = strlen(motTrie);
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (motTrie[i] > motTrie[j]) {
                char tmp = motTrie[i];
                motTrie[i] = motTrie[j];
                motTrie[j] = tmp;
            }
        }
    }
}

void analyserAnagrammes() {
    printf("\n--- Anagrammes (paires) ---\n");
    for (int i = 0; i < nbMots; i++) {
        char tri1[MAX_LEN];
        trierLettres(dictionnaire[i].mot, tri1);
        for (int j = i+1; j < nbMots; j++) {
            char tri2[MAX_LEN];
            trierLettres(dictionnaire[j].mot, tri2);
            if (strcmp(tri1, tri2) == 0) {
                printf("%s <-> %s\n", dictionnaire[i].mot, dictionnaire[j].mot);
            }
        }
    }
}

/* --- Fonctions de tri --- */
int cmpAlpha(const void *a, const void *b) {
    Mot *m1 = (Mot *)a;
    Mot *m2 = (Mot *)b;
    return strcmp(m1->mot, m2->mot);
}

int cmpFreq(const void *a, const void *b) {
    Mot *m1 = (Mot *)a;
    Mot *m2 = (Mot *)b;
    return m2->occ - m1->occ;
}

int cmpLongueur(const void *a, const void *b) {
    Mot *m1 = (Mot *)a;
    Mot *m2 = (Mot *)b;
    return strlen(m1->mot) - strlen(m2->mot); // croissant
}

void trierMots() {
    int choix;
    printf("\n--- Trier les mots ---\n");
    printf("1. Par ordre alphabetique\n");
    printf("2. Par frequene (decroissante)\n");
    printf("3. Par longueur (croissante)\n");
    printf("Choix : ");
    if (scanf("%d", &choix) != 1) {
        printf("Entree invalide\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    getchar();

    if (choix == 1) {
        qsort(dictionnaire, nbMots, sizeof(Mot), cmpAlpha);
    } else if (choix == 2) {
        qsort(dictionnaire, nbMots, sizeof(Mot), cmpFreq);
    } else if (choix == 3) {
        qsort(dictionnaire, nbMots, sizeof(Mot), cmpLongueur);
    } else {
        printf("Choix inconnu\n");
        return;
    }

    printf("Tri effectue.\n");
    afficherDictionnaire();
}

int main() {
    char texte[MAX_TEXT];
    int choix;
    char mot[MAX_LEN];

    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Entrer texte et analyser\n");
        printf("2. Afficher dictionnaire\n");
        printf("3. Rechercher mot exact\n");
        printf("4. Rechercher mot partiel\n");
        printf("5. Trier les mots\n");
        printf("6. Statistiques globales\n");
        printf("7. Palindromes\n");
        printf("8. Anagrammes\n");
        printf("9. Nuage de mots\n");
        printf("10. Quitter\n");
        printf("Choix : ");
        if (scanf("%d", &choix) != 1) {
            printf("Entree invalide\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        getchar();

        if (choix == 1) {
            nbMots = 0;
            printf("Entrez le texte:\n");
            if (fgets(texte, sizeof(texte), stdin) != NULL) {
                nettoyerTexte(texte);
                analyserTexte(texte);
            }
        } else if (choix == 2) {
            afficherDictionnaire();
        } else if (choix == 3) {
            printf("Mot a chercher: ");
            if (scanf("%49s", mot) == 1) {
                rechercherMotExact(mot);
            }
            getchar();
        } else if (choix == 4) {
            printf("Chaine partielle: ");
            if (scanf("%49s", mot) == 1) {
                rechercherMotPartiel(mot);
            }
            getchar();
        } else if (choix == 5) {
            trierMots();
        } else if (choix == 6) {
            statistiques();
        } else if (choix == 7) {
            analyserPalindromes();
        } else if (choix == 8) {
            analyserAnagrammes();
        } else if (choix == 9) {
            nuageMots();
        } else if (choix == 10) {
            break;
        } else {
            printf("Choix inconnu\n");
        }
    }

    return 0;
}
