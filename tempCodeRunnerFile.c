/*
 * ============================================================
 *  BST SPELL CHECKER — Team 13
 *  Data Structures | Sem II 2025-26
 * ============================================================
 *  Features:
 *   - Binary Search Tree with 50 common words + meanings
 *   - Word search with full BST path trace (like the HTML viz)
 *   - Edit distance based suggestions ("Did you mean?")
 *   - Interactive menu-driven interface
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD    50
#define MAX_MEANING 120
#define MAX_SUGG    4
#define DICT_SIZE   50

/* ── Node structure ─────────────────────────────────────── */
typedef struct Node {
    char word[MAX_WORD];
    char meaning[MAX_MEANING];
    struct Node *left, *right;
} Node;

/* ── Suggestion structure ───────────────────────────────── */
typedef struct {
    char word[MAX_WORD];
    char meaning[MAX_MEANING];
    int  dist;
} Suggestion;

/* ── Dictionary (word + meaning pairs) ─────────────────── */
typedef struct { char w[MAX_WORD]; char m[MAX_MEANING]; } Entry;

Entry dictionary[DICT_SIZE] = {
    {"abandon",    "to leave behind or give up completely"},
    {"ability",    "the power or skill to do something"},
    {"abstract",   "existing in thought or idea, not concrete"},
    {"accept",     "to receive or agree to something"},
    {"accurate",   "free from errors; correct"},
    {"achieve",    "to successfully reach a goal"},
    {"action",     "the process of doing something"},
    {"adapt",      "to adjust to new conditions"},
    {"balance",    "an even distribution of weight or amount"},
    {"barrier",    "something that blocks passage or progress"},
    {"benefit",    "an advantage or profit gained"},
    {"biology",    "the study of living organisms"},
    {"calendar",   "a chart showing days and months"},
    {"capable",    "having the ability to do something"},
    {"challenge",  "a difficult task; to dispute"},
    {"climate",    "the typical weather of a region over time"},
    {"collapse",   "to fall down suddenly"},
    {"combine",    "to merge or join together"},
    {"compete",    "to take part in a contest"},
    {"concept",    "an abstract idea"},
    {"conflict",   "a serious disagreement or struggle"},
    {"control",    "to have power over something"},
    {"create",     "to bring something into existence"},
    {"culture",    "the customs and arts of a group"},
    {"damage",     "physical harm reducing value or quality"},
    {"debate",     "a formal discussion of opposing views"},
    {"decide",     "to make a choice or come to a conclusion"},
    {"define",     "to state the meaning of; to determine"},
    {"deliver",    "to bring or take something to a destination"},
    {"design",     "a plan or drawing; to plan or create"},
    {"develop",    "to grow or cause to grow gradually"},
    {"digital",    "relating to computer technology or data"},
    {"divide",     "to separate into parts"},
    {"economy",    "the system of production and trade"},
    {"effort",     "a vigorous attempt to do something"},
    {"element",    "a basic part or component of something"},
    {"energy",     "the strength and vitality to do things"},
    {"ensure",     "to make certain that something happens"},
    {"error",      "a mistake or inaccuracy"},
    {"evidence",   "available facts indicating truth"},
    {"examine",    "to look at carefully and in detail"},
    {"expand",     "to become or make larger in size"},
    {"explore",    "to travel through to learn about"},
    {"factor",     "a circumstance that contributes to a result"},
    {"failure",    "the lack of success; not achieving a goal"},
    {"feature",    "a distinctive part or quality of something"},
    {"freedom",    "the power to act without restraint"},
    {"general",    "relating to or affecting the whole"},
    {"generate",   "to cause or produce something"},
    {"global",     "relating to the whole world"}
};

/* ── BST helpers ────────────────────────────────────────── */
Node* newNode(const char *w, const char *m) {
    Node *n = (Node*)malloc(sizeof(Node));
    strncpy(n->word,    w, MAX_WORD - 1);
    strncpy(n->meaning, m, MAX_MEANING - 1);
    n->word[MAX_WORD - 1] = '\0';
    n->meaning[MAX_MEANING - 1] = '\0';
    n->left = n->right = NULL;
    return n;
}

Node* insert(Node *root, const char *w, const char *m) {
    if (!root) return newNode(w, m);
    int cmp = strcmp(w, root->word);
    if      (cmp < 0) root->left  = insert(root->left,  w, m);
    else if (cmp > 0) root->right = insert(root->right, w, m);
    return root;
}

/* ── BST Search — prints path like the HTML visualiser ─── */
int bstSearch(Node *root, const char *word) {
    Node *cur = root;
    int   step = 1, found = 0, depth = 0;

    printf("\n  %-6s %-16s %-10s %s\n", "Step", "Node", "Direction", "Meaning");
    printf("  ");
    for (int i = 0; i < 70; i++) printf("-");
    printf("\n");

    while (cur) {
        int cmp = strcmp(word, cur->word);

        if (cmp == 0) {
            printf("  %-6d %-16s %-10s %s\n",
                   step, cur->word, ">>> MATCH", cur->meaning);
            found = 1;
            break;
        }

        const char *dir = (cmp < 0) ? "Go LEFT" : "Go RIGHT";
        printf("  %-6d %-16s %-10s %s\n",
               step, cur->word, dir, cur->meaning);

        cur = (cmp < 0) ? cur->left : cur->right;
        step++; depth++;
    }

    if (!found) {
        printf("  %-6d %-16s %-10s %s\n",
               step, "NULL", "DEAD END", "(word not in dictionary)");
    }

    printf("  ");
    for (int i = 0; i < 70; i++) printf("-");
    printf("\n");
    printf("  Steps taken: %d\n", step);
    return found;
}

/* ── Edit Distance (Levenshtein) ────────────────────────── */
int editDist(const char *a, const char *b) {
    int la = strlen(a), lb = strlen(b);
    int dp[MAX_WORD + 1][MAX_WORD + 1];

    for (int i = 0; i <= la; i++) dp[i][0] = i;
    for (int j = 0; j <= lb; j++) dp[0][j] = j;

    for (int i = 1; i <= la; i++)
        for (int j = 1; j <= lb; j++) {
            int cost = (a[i-1] == b[j-1]) ? 0 : 1;
            int del  = dp[i-1][j] + 1;
            int ins  = dp[i][j-1] + 1;
            int sub  = dp[i-1][j-1] + cost;
            dp[i][j] = del < ins ? (del < sub ? del : sub)
                                 : (ins < sub ? ins : sub);
        }
    return dp[la][lb];
}

/* ── Suggestion Engine ──────────────────────────────────── */
void getSuggestions(const char *word) {
    Suggestion sugg[DICT_SIZE];
    int count = 0;

    for (int i = 0; i < DICT_SIZE; i++) {
        sugg[count].dist = editDist(word, dictionary[i].w);
        strncpy(sugg[count].word,    dictionary[i].w, MAX_WORD - 1);
        strncpy(sugg[count].meaning, dictionary[i].m, MAX_MEANING - 1);
        count++;
    }

    /* Bubble sort by edit distance */
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (sugg[j].dist > sugg[j+1].dist) {
                Suggestion tmp = sugg[j];
                sugg[j] = sugg[j+1];
                sugg[j+1] = tmp;
            }

    printf("\n  Did you mean?\n");
    printf("  %-18s %-8s %s\n", "Word", "Distance", "Meaning");
    printf("  ");
    for (int i = 0; i < 60; i++) printf("-");
    printf("\n");

    int shown = 0;
    for (int i = 0; i < count && shown < MAX_SUGG; i++) {
        if (sugg[i].dist > 0) {  /* skip exact match */
            printf("  %-18s %-8d %s\n",
                   sugg[i].word, sugg[i].dist, sugg[i].meaning);
            shown++;
        }
    }
}

/* ── In-order display ───────────────────────────────────── */
void inorder(Node *root, int *count) {
    if (!root) return;
    inorder(root->left, count);
    (*count)++;
    printf("  %3d. %-16s %s\n", *count, root->word, root->meaning);
    inorder(root->right, count);
}

/* ── Free tree ──────────────────────────────────────────── */
void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* ── Utility: lowercase input ───────────────────────────── */
void toLower(char *s) {
    for (; *s; s++) *s = tolower((unsigned char)*s);
}

/* ── Main ───────────────────────────────────────────────── */
int main() {
    /* Build BST */
    Node *root = NULL;
    for (int i = 0; i < DICT_SIZE; i++)
        root = insert(root, dictionary[i].w, dictionary[i].m);

    char input[MAX_WORD];
    int choice;

    printf("\n");
    printf("  +------------------------------------------+\n");
    printf("  |       BST SPELL CHECKER  - Team 13       |\n");
    printf("  |   Data Structures | Sem II 2025-26       |\n");
    printf("  |   Dictionary: %d words loaded            |\n", DICT_SIZE);
    printf("  +------------------------------------------+\n");

    while (1) {
        printf("\n  +-----------------------------+\n");
        printf("  |  1. Check / Search a word   |\n");
        printf("  |  2. View all words (inorder)|\n");
        printf("  |  3. Add a new word          |\n");
        printf("  |  4. Exit                    |\n");
        printf("  +-----------------------------+\n");
        printf("  Enter choice: ");

        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); continue; }
        while (getchar() != '\n'); /* flush newline */

        if (choice == 1) {
            printf("\n  Enter word to check: ");
            fgets(input, MAX_WORD, stdin);
            input[strcspn(input, "\n")] = '\0';
            toLower(input);

            if (strlen(input) == 0) { printf("  (empty input)\n"); continue; }

            printf("\n  Searching for: \"%s\"\n", input);
            printf("  BST Search Path:\n");

            int found = bstSearch(root, input);

            if (found) {
                printf("\n  [OK] \"%s\" is spelled CORRECTLY!\n", input);
            } else {
                printf("\n  [X]  \"%s\" was not found in the dictionary.\n", input);
                printf("  -------------------------------------------------------\n");
                printf("  NOTE: The dictionary does not contain \"%s\".\n", input);
                printf("        It may be misspelled, or simply not in our word\n");
                printf("        list yet. Use option 3 from the menu to add it!\n");
                printf("  -------------------------------------------------------\n");

                /* Find and display the single nearest match prominently */
                char bestWord[MAX_WORD], bestMeaning[MAX_MEANING];
                int  bestDist = 99999;
                for (int i = 0; i < DICT_SIZE; i++) {
                    int d = editDist(input, dictionary[i].w);
                    if (d < bestDist) {
                        bestDist = d;
                        strncpy(bestWord,    dictionary[i].w, MAX_WORD - 1);
                        strncpy(bestMeaning, dictionary[i].m, MAX_MEANING - 1);
                    }
                }
                printf("\n  >> Nearest word  : \"%s\"  (edit distance: %d)\n", bestWord, bestDist);
                printf("  >> Meaning       : %s\n", bestMeaning);

                /* Also show top 4 suggestions table */
                getSuggestions(input);
            }

        } else if (choice == 2) {
            printf("\n  Words in dictionary (sorted A-Z):\n\n");
            int count = 0;
            inorder(root, &count);
            printf("\n  Total: %d words\n", count);

        } else if (choice == 3) {
            char newWord[MAX_WORD], newMeaning[MAX_MEANING];
            printf("\n  Enter new word: ");
            fgets(newWord, MAX_WORD, stdin);
            newWord[strcspn(newWord, "\n")] = '\0';
            toLower(newWord);

            printf("  Enter meaning: ");
            fgets(newMeaning, MAX_MEANING, stdin);
            newMeaning[strcspn(newMeaning, "\n")] = '\0';

            if (strlen(newWord) == 0) { printf("  (empty word)\n"); continue; }

            root = insert(root, newWord, newMeaning);
            printf("  [OK] \"%s\" added to dictionary!\n", newWord);

        } else if (choice == 4) {
            printf("\n  Goodbye! Good luck with your submission!\n\n");
            break;
        } else {
            printf("  Invalid choice. Try again.\n");
        }
    }

    freeTree(root);
    return 0;
}
