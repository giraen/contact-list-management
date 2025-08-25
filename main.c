#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <conio.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    char name[24];
    char phone_num[13];
    char time_date_added[18];
} Contact;

static const char contactsfile[] = "contacts.dat";

void showMainMenu();
int getUserChoice();
void showAddNewContact();
void printLineSegments();
void printMessageBlock(char *msg);
void checkContactsFile();
void addContactToFile(Contact new_contact);
void readContactsFile();

int main() {
    int user_choice;
    bool exit_program = false;

    checkContactsFile();

    do
    {
        system("cls");
        showMainMenu();

        user_choice = getUserChoice();

        switch (user_choice)
        {
        case 0:
            system("cls");
            printMessageBlock("THANK YOU FOR USING THE CONTACT MANAGEMENT SYSTEM");
            exit_program = true;
            break;
        
        case 1:
            system("cls");
            showAddNewContact();
            break;

        case 2:
            system("cls");
            readContactsFile();
            break;

        case 3:
            printf("This is search contacts");
            break;

        case 4:
            printf("This is edit contact info");
            break;

        case 5:
            printf("This is delete a contact");
            break;

        default:
            system("cls");
            printf("INVALID OPTION");
            break;
        }
    } while (!exit_program);
    
    return 0;
}

void showMainMenu() {
    printf("MAIN MENU\n");
    printf("\t[1] ADD CONTACT\n");
    printf("\t[2] VIEW CONTACTS\n");
    printf("\t[3] SEARCH CONTACT\n");
    printf("\t[4] EDIT CONTACT\n");
    printf("\t[5] DELETE CONTACT\n");
    printf("\t[0] EXIT\n\n");

    printf("\tSELECT A NUMBER: ");
}

int getUserChoice() {
    int choice;
    scanf("%d", &choice);
    while ((getchar()) != '\n');
    return choice;
}

void showAddNewContact() {
    int i;
    char buffer[24];
    Contact new_contact;
    printf("ENTER CONTACT NAME: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    for (i = 0; buffer[i]; i++) {
        if (buffer[i] >= 'a' && buffer[i] <= 'z') {
            buffer[i] = buffer[i] - 32;
        }
    }
    strncpy(new_contact.name, buffer, sizeof(new_contact.name));
    new_contact.name[sizeof(new_contact.name) - 1] = '\0';

    printf("ENTER CONTACT NUMBER: ");
    fgets(new_contact.phone_num, sizeof(new_contact.phone_num), stdin);
    new_contact.phone_num[strcspn(new_contact.phone_num, "\n")] = '\0';

    if (strlen(new_contact.phone_num) <11 || strlen(new_contact.phone_num) > 12) { 
        printf("\n\nINVALID CONTACT NUMBER. PRESS ANY KEY TO RETURN TO MAIN MENU  ");
        getch();
        return;
    }

    time_t time_added = time(NULL);
    struct tm *time_now = localtime(&time_added);

    strftime(new_contact.time_date_added, sizeof(new_contact.time_date_added), "%H:%M %d-%m-%Y", time_now);

    addContactToFile(new_contact);
    printf("\n\nNEW CONTACT HAS BEEN ADDED!\n");
    printf("\tNAME:            %s\n", new_contact.name);
    printf("\tCONTACT NUMBER:  %s\n", new_contact.phone_num);
    printf("\tDATE ADDED:      %s\n", new_contact.time_date_added);
    printf("PRESS ANY KEY TO CONTINUE  ");
    getch();
    return;
}

void printLineSegments() {
    for (size_t i = 0; i < 48; i++)
    {
        printf("=");
    }
    printf("\n");
}

void printMessageBlock(char *msg) {
    printf("\n");
    printLineSegments();
    printf(msg);
    printf("\n");
    printLineSegments();
    printf("\n");
}

void checkContactsFile() {
    if (access(contactsfile, F_OK) != 0)
    {
        FILE *file = fopen(contactsfile, "w");
        fclose(file);
    }
}

void addContactToFile(Contact new_contact) {
    FILE *file;
    file = fopen(contactsfile, "ab");
    fwrite(&new_contact, sizeof(Contact), 1, file);
    fclose(file);
}

void readContactsFile() {
    Contact contact;
    FILE *file = fopen(contactsfile, "rb");
    int i = 1;
    printf("    NAME                     CONTACT NUMBER\n");
    while (fread(&contact, sizeof(Contact), 1, file))
    {
        printf("%2d. %-*s %s\n", i, 24, contact.name, contact.phone_num);
        i++;
    }
    fclose(file);
    printf("PRESS ENTER KEY TO RETURN TO MAIN MENU ");
    while ((getchar()) != '\n');
}