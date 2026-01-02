#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char currentUser[50];
char dataFile[100];

// User ka data file set karna jo bhi user enter kary ga wo idhar save ho ga
void setUserFile() {
    sprintf(dataFile, "%s.dat", currentUser);
}

// jab new pasword add ho ga 
void addPassword() {
    char app[50], username[50], password[50];
    FILE *file = fopen(dataFile, "a");

    if (file == NULL) {
        printf("Data file open nahi ho rahi!\n");
        return;
    }

    printf("App / Website ka naam: ");
    scanf("%s", app);

    printf("Username / Email: ");
    scanf("%s", username);

    printf("Password: ");
    scanf("%s", password);

    fprintf(file, "%s | %s | %s\n", app, username, password);
    fclose(file);

    printf("Password successfully save ho gaya!\n");
}

// jab Passwords dekhna hoga 
void viewPasswords() {
    char line[200];
    FILE *file = fopen(dataFile, "r");

    if (file == NULL) {
        printf("Abhi tak koi password save nahi hua.\n");
        return;
    }

    printf("\n===== %s ke Saved Passwords =====\n", currentUser);

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

// is code ma login or register ka data save ho ga
int loginSystem() {
    char password[50], storedPass[50];
    char passFile[100];
    FILE *file;

    printf("Username enter karein: ");
    scanf("%s", currentUser);

    sprintf(passFile, "%s_pass.dat", currentUser);

    printf("Master Password enter karein: ");
    scanf("%s", password);

    file = fopen(passFile, "r");

    // Agar user pehle se mojood hai to check kary ga 
    if (file != NULL) {
        fscanf(file, "%s", storedPass);
        fclose(file);

        if (strcmp(password, storedPass) != 0) {
            printf("Galat Master Password!\n");
            return 0;
        }
    }
    // New user registration warna new user login o jie  ga 
    else {
        file = fopen(passFile, "w");
        fprintf(file, "%s", password);
        fclose(file);
        printf("New user register ho gaya!\n");
    }

    setUserFile();
    return 1;
}

int main() {
    int choice;

    printf("===== Multi-User Offline Password Manager =====\n");

    if (!loginSystem()) {
        return 0;
    }

    printf("Login successful!\n");

    while (1) {
        printf("\n1. New Password Add Karein\n");
        printf("2. Saved Passwords Dekhein\n");
        printf("3. Exit\n");
        printf("Choice enter karein: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPassword();
                break;
            case 2:
                viewPasswords();
                break;
            case 3:
                printf("Application band ho rahi hai...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

