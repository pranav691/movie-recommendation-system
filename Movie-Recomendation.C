#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 20

typedef struct Movie {
    char title[50];
    char genre[100];
    float rating;
    struct Movie* next;
} Movie;

typedef struct User {
    char name[30];
    Movie* history;
} User;

User users[MAX_USERS];
int userCount = 0;
int graph[MAX_USERS][MAX_USERS];
char dataPath[300];

void initPath() {
    strcpy(dataPath, __FILE__);
    char *p = strrchr(dataPath, '/');
    if (!p) p = strrchr(dataPath, '\\');
    if (p) *(p + 1) = '\0';
    strcat(dataPath, "database.txt");
}

int splitGenres(char *genreStr, char genres[][20]) {
    int count = 0;
    char buffer[200];
    strcpy(buffer, genreStr);
    char *token = strtok(buffer, ",");
    while (token) {
        strcpy(genres[count++], token);
        token = strtok(NULL, ",");
    }
    return count;
}

void addUser(char username[]) {
    for (int i = 0; i < userCount; i++)
        if (!strcmp(users[i].name, username))
            return;
    strcpy(users[userCount].name, username);
    users[userCount].history = NULL;
    userCount++;
}

void addMovie(char username[], char title[], char genre[], float rating) {
    for (int i = 0; i < userCount; i++) {
        if (!strcmp(users[i].name, username)) {
            Movie* m = (Movie*)malloc(sizeof(Movie));
            strcpy(m->title, title);
            strcpy(m->genre, genre);
            m->rating = rating;
            m->next = users[i].history;
            users[i].history = m;
            return;
        }
    }
}

void addMultipleMovies(char username[]) {
    int n;
    char title[50], genre[100];
    float rating;
    printf("How many movies to add: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Title: ");
        scanf("%s", title);
        printf("Genre: ");
        scanf("%s", genre);
        printf("Rating: ");
        scanf("%f", &rating);
        addMovie(username, title, genre, rating);
    }
}

void listMovies(char username[]) {
    for (int i = 0; i < userCount; i++) {
        if (!strcmp(users[i].name, username)) {
            Movie* t = users[i].history;
            if (!t) {
                printf("No movies watched.\n");
                return;
            }
            while (t) {
                printf("%s (%s, %.1f/5)\n", t->title, t->genre, t->rating);
                t = t->next;
            }
            return;
        }
    }
    printf("User not found.\n");
}

void trackGenre(char username[]) {
    for (int i = 0; i < userCount; i++) {
        if (!strcmp(users[i].name, username)) {
            int count[100] = {0};
            char gList[100][20];
            int gCount = 0;
            Movie* t = users[i].history;
            while (t) {
                char split[10][20];
                int n = splitGenres(t->genre, split);
                for (int k = 0; k < n; k++) {
                    int exists = 0;
                    for (int x = 0; x < gCount; x++)
                        if (!strcmp(gList[x], split[k])) {
                            exists = 1;
                            count[x]++;
                        }
                    if (!exists) {
                        strcpy(gList[gCount], split[k]);
                        count[gCount]++;
                        gCount++;
                    }
                }
                t = t->next;
            }
            for (int j = 0; j < gCount; j++)
                printf("%s : %d\n", gList[j], count[j]);
            return;
        }
    }
}

void buildGraph() {
    for (int i = 0; i < userCount; i++) {
        for (int j = 0; j < userCount; j++) {
            if (i == j) {
                graph[i][j] = 0;
                continue;
            }
            int score = 0;
            Movie* a = users[i].history;
            while (a) {
                Movie* b = users[j].history;
                while (b) {
                    char gA[10][20], gB[10][20];
                    int nA = splitGenres(a->genre, gA);
                    int nB = splitGenres(b->genre, gB);
                    for (int x = 0; x < nA; x++)
                        for (int y = 0; y < nB; y++)
                            if (!strcmp(gA[x], gB[y]))
                                score++;
                    b = b->next;
                }
                a = a->next;
            }
            graph[i][j] = score;
        }
    }
}

void recommend(char username[]) {
    buildGraph();
    int idx = -1;
    for (int i = 0; i < userCount; i++)
        if (!strcmp(users[i].name, username))
            idx = i;
    if (idx == -1) {
        printf("User not found.\n");
        return;
    }
    char userGenres[50][20];
    int gCount = 0;
    Movie* t = users[idx].history;
    while (t) {
        char split[10][20];
        int n = splitGenres(t->genre, split);
        for (int i = 0; i < n; i++) {
            int exists = 0;
            for (int j = 0; j < gCount; j++)
                if (!strcmp(userGenres[j], split[i]))
                    exists = 1;
            if (!exists)
                strcpy(userGenres[gCount++], split[i]);
        }
        t = t->next;
    }
    int found = 0;
    for (int u = 0; u < userCount; u++) {
        if (u == idx) continue;
        Movie* mv = users[u].history;
        while (mv) {
            if (mv->rating < 2.5) {
                mv = mv->next;
                continue;
            }
            int watched = 0;
            Movie* chk = users[idx].history;
            while (chk) {
                if (!strcmp(chk->title, mv->title)) {
                    watched = 1;
                    break;
                }
                chk = chk->next;
            }
            if (watched) {
                mv = mv->next;
                continue;
            }
            char mvG[10][20];
            int mvC = splitGenres(mv->genre, mvG);
            int match = 0;
            for (int i = 0; i < gCount; i++)
                for (int j = 0; j < mvC; j++)
                    if (!strcmp(userGenres[i], mvG[j]))
                        match = 1;
            if (match) {
                printf("%s (%s, %.1f)\n", mv->title, mv->genre, mv->rating);
                found = 1;
            }
            mv = mv->next;
        }
    }
    if (!found)
        printf("No matching movies.\n");
}

void saveDataToFile() {
    FILE *fp = fopen(dataPath, "w");
    if (!fp) return;
    for (int i = 0; i < userCount; i++) {
        fprintf(fp, "USER %s\n", users[i].name);
        Movie *m = users[i].history;
        while (m) {
            fprintf(fp, "MOVIE %s|%s|%.1f\n", m->title, m->genre, m->rating);
            m = m->next;
        }
        fprintf(fp, "ENDUSER\n");
    }
    fclose(fp);
}

void loadDataFromFile() {
    FILE *fp = fopen(dataPath, "r");
    if (!fp) return;
    char line[200], currentUser[30];
    while (fgets(line, sizeof(line), fp)) {
        if (!strncmp(line, "USER", 4)) {
            sscanf(line, "USER %s", currentUser);
            addUser(currentUser);
        } else if (!strncmp(line, "MOVIE", 5)) {
            char title[50], genre[100];
            float rating;
            sscanf(line, "MOVIE %[^|]|%[^|]|%f", title, genre, &rating);
            addMovie(currentUser, title, genre, rating);
        }
    }
    fclose(fp);
}

int main() {
    initPath();
    loadDataFromFile();
    int choice;
    char name[30], title[50], genre[100];
    float rating;

    while (1) {
        printf("\n----------- MENU -----------\n");
        printf("1. Add User\n");
        printf("2. Add Single Movie\n");
        printf("3. Add Multiple Movies\n");
        printf("4. List Watched Movies\n");
        printf("5. Recommend Movies\n");
        printf("6. Track Genre Frequency\n");
        printf("7. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter username: ");
                scanf("%s", name);
                addUser(name);
                break;

            case 2:
                printf("Enter username: ");
                scanf("%s", name);
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter genre: ");
                scanf("%s", genre);
                printf("Enter rating: ");
                scanf("%f", &rating);
                addMovie(name, title, genre, rating);
                break;

            case 3:
                printf("Enter username: ");
                scanf("%s", name);
                addMultipleMovies(name);
                break;

            case 4:
                printf("Enter username: ");
                scanf("%s", name);
                listMovies(name);
                break;

            case 5:
                printf("Enter username: ");
                scanf("%s", name);
                recommend(name);
                break;

            case 6:
                printf("Enter username: ");
                scanf("%s", name);
                trackGenre(name);
                break;

            case 7:
                saveDataToFile();
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}
