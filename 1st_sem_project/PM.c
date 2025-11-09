#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "passwords.txt"
#define MASTER_PASSWORD "Suraj@$123"  


struct Password {
    char appName[50];
    char userName[50];
    char password[50];
};


void addPassword();
void viewPasswords();
void searchPassword();
void editPassword();
void deletePassword();
void encrypt(char *password);
void decrypt(char *password);

const char KEY = 5;

int main() {
    char master[50];

    printf("\n============================================\n");
    printf("          PASSWORD MANAGER - SECURE          ");
    printf("\n============================================\n");

    printf("\nEnter Master Password: ");
    scanf("%s", master);

    if (strcmp(master, MASTER_PASSWORD) != 0) {
        printf("\n Incorrect Master Password! Access Denied.\n");
        return 0;
    }

    int choice;
    do {
    printf("\n\n========= MENU =========\n");
    printf("1. Add New Password\n");
    printf("2. View All Passwords\n");
    printf("3. Search Password\n");
    printf("4. Edit Password\n");
    printf("5. Delete Password\n");
    printf("6. Exit\n");
    printf("========================\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: addPassword(); break;
        case 2: viewPasswords(); break;
        case 3: searchPassword(); break;
        case 4: editPassword(); break;
        case 5: deletePassword(); break;
        case 6: printf("\n Exiting... Bye!\n"); break;
        default: printf("\n⚠ Invalid choice, try again.\n");
    }

} while (choice != 6);

    return 0;
}


void addPassword() {
    struct Password p;
    FILE *fp = fopen(FILE_NAME, "a");

    if (!fp) {
        printf("Error opening file!");
        return;
    }

    printf("\nEnter App/Website Name : ");
    scanf("%s", p.appName);

    printf("Enter Username/Email   : ");
    scanf("%s", p.userName);

    printf("Enter Password         : ");
    scanf("%s", p.password);

    encrypt(p.password);

    fprintf(fp, "%s %s %s\n", p.appName, p.userName, p.password);
    fclose(fp);

    printf("\n Password Saved Successfully (Encrypted)\n");
}

void viewPasswords() {
    struct Password p;
    FILE *fp = fopen(FILE_NAME, "r");

    if (!fp) {
        printf("\n⚠ No records found!\n");
        return;
    }

    printf("\n================= SAVED PASSWORDS =================\n");
    printf("App/Website\tUsername\tPassword\n");
    printf("---------------------------------------------------\n");

    while (fscanf(fp, "%s %s %s", p.appName, p.userName, p.password) != EOF) {
        decrypt(p.password);
        printf("%-15s %-15s %-15s\n", p.appName, p.userName, p.password);
    }

    fclose(fp);
}

void searchPassword() {
    char app[50];
    struct Password p;
    int found = 0;

    FILE *fp = fopen(FILE_NAME, "r");

    if (!fp) {
        printf("\n⚠ No records found!\n");
        return;
    }

    printf("\nEnter App/Website Name to Search: ");
    scanf("%s", app);

    while (fscanf(fp, "%s %s %s", p.appName, p.userName, p.password) != EOF) {
        if (strcmp(app, p.appName) == 0) {
            decrypt(p.password);
            printf("\n Record Found!\n");
            printf("App/Website : %s\n", p.appName);
            printf("Username    : %s\n", p.userName);
            printf("Password    : %s\n", p.password);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n No such entry found.\n");

    fclose(fp);
}

void editPassword() {
    struct Password p;
    FILE *fp, *temp;
    char app[50];
    int found = 0;

    fp = fopen(FILE_NAME, "r");
    temp = fopen("temp.txt", "w");

    if (!fp) {
        printf("\n⚠ No records found!\n");
        return;
    }

    printf("\nEnter App/Website Name to EDIT: ");
    scanf("%s", app);

    while (fscanf(fp, "%s %s %s", p.appName, p.userName, p.password) != EOF) {
        if (strcmp(app, p.appName) == 0) {
            printf("\n Record Found! Enter new details:\n");

            printf("New Username/Email : ");
            scanf("%s", p.userName);

            printf("New Password       : ");
            scanf("%s", p.password);

            encrypt(p.password); 
            found = 1;
        }
        fprintf(temp, "%s %s %s\n", p.appName, p.userName, p.password);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("\n Record Updated Successfully.\n");
    else
        printf("\n No matching record found.\n");
}


void deletePassword() {
    struct Password p;
    FILE *fp, *temp;
    char app[50];
    int found = 0;

    fp = fopen(FILE_NAME, "r");
    temp = fopen("temp.txt", "w");

    if (!fp) {
        printf("\n⚠ No records found!\n");
        return;
    }

    printf("\nEnter App/Website Name to DELETE: ");
    scanf("%s", app);

    while (fscanf(fp, "%s %s %s", p.appName, p.userName, p.password) != EOF) {
        if (strcmp(app, p.appName) != 0) {
            fprintf(temp, "%s %s %s\n", p.appName, p.userName, p.password);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("\n Record Deleted Successfully.\n");
    else
        printf("\n No matching record found.\n");
}


// Encryption (XOR Cipher)
void encrypt(char *password) {
    for (int i = 0; password[i]; i++)
        password[i] ^= KEY;
}

// Decryption (same XOR logic)
void decrypt(char *password) {
    for (int i = 0; password[i]; i++)
        password[i] ^= KEY;
}

// Both encryption and decryption are required to show case in the local file password is not saved as it is