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
    char phone_num[12];
    char time_date_added[18];
} Contact;

FILE *file;

static const char contactsfile[] = "contacts.dat";

void printLineSegments();
void printMessageBlock(char *msg);
void checkContactsFile();
void capitalizeLetter(char *word);

int getUserChoice();
void showMainMenu();
void showAddNewContact();
void addContactToFile(Contact new_contact);
void readContactsFile();
void searchContact();
void editContact();
void deleteContact();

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
            system("cls");
            searchContact();
            break;

        case 4:
            system("cls");
            editContact();
            break;

        case 5:
            system("cls");
            deleteContact();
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

void capitalizeLetter(char *word) {
    for (int i = 0; word[i]; i++) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            word[i] = word[i] - 32;
        }
    }
}

void showAddNewContact() {
    int i;
    char buffer[24];
    Contact new_contact;
    printf("ENTER CONTACT NAME: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    capitalizeLetter(buffer);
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
        file = fopen(contactsfile, "w");
        fclose(file);
    }
}

void addContactToFile(Contact new_contact) {
    file = fopen(contactsfile, "ab");
    fwrite(&new_contact, sizeof(Contact), 1, file);
    fclose(file);
}

void readContactsFile() {
    Contact contact;
    file = fopen(contactsfile, "rb");
    int i = 1;
    printf("     NAME                     CONTACT NUMBER\n");
    while (fread(&contact, sizeof(Contact), 1, file))
    {
        printf("[%2d] %-*s %s\n", i, 24, contact.name, contact.phone_num);
        i++;
    }
    fclose(file);
    printf("PRESS ENTER KEY TO RETURN TO MAIN MENU ");
    while ((getchar()) != '\n');
}

void searchContact() {
    Contact contact;
    static Contact matches[64];
    char buffer[24];
    int match_count = 0;

    printf("Enter a name or phone number: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    capitalizeLetter(buffer);
    int input_length = strlen(buffer);

    file = fopen(contactsfile, "rb");
    while (fread(&contact, sizeof(Contact), 1, file)) {
        bool name_match = false;
        bool phone_num_match = false;

        if (strncmp(buffer, contact.name, input_length) == 0) {
            name_match = true;
        }

        if (strncmp(buffer, contact.phone_num, input_length) == 0) {
            phone_num_match = true;
        }

        if (name_match || phone_num_match) {
            if (match_count < 64) {
                matches[match_count++] = contact;
            }
        }
    }
    fclose(file);

    if (match_count == 0) {
        printf("\n\nNO MATCHES FOUND!.\n");
    } else {
        printf("\n\nMATCHES FOUND!\n");
        for (int i = 0; i < match_count; i++) {
            printf("[%2d] %s - %s\n", i + 1, matches[i].name, matches[i].phone_num);
        }
    }

    printf("PRESS ENTER KEY TO RETURN TO MAIN MENU ");
    while ((getchar()) != '\n');
}

void editContact() {
    Contact contacts[128];
    int count = 0;
    file = fopen(contactsfile, "rb");

    while (fread(&contacts[count], sizeof(Contact), 1, file)) {
        if (count >= 128) break;
        count++;
    }
    fclose(file);

    if (count == 0) {
        printf("THERE ARE NO CONTACTS TO EDIT");
        return;
    }

    while (true) {
        char buffer[24];

        printf("     NAME                     CONTACT NUMBER\n");
        for (int i = 0; i < count; i++) {
            printf("[%2d] %-*s %s\n", i+1, 24, contacts[i].name, contacts[i].phone_num);
        }
        printf("[ 0] EXIT\n");

        printf("ENTER THE INDEX OF THE CONTACT TO EDIT: ");
        int choice = getUserChoice();

        if (choice == 0) {
            return;
        }

        system("cls");
        printf("[1] EDIT NAME\n");
        printf("[2] EDIT PHONE NUMBER\n");
        printf("[0] RETURN TO MAIN MENU\n");
        printf("SELECT A NUMBER ");
        int option = getUserChoice();

        system("cls");
        switch (option)
        {
        case 0:
            return;

        case 1:
            printf("LEAVE BLANK TO KEEP %s\n", contacts[choice-1].name);
            printf("ENTER A NEW NAME: ");
            fgets(buffer, sizeof(buffer), stdin);
            
            if ((strlen(buffer) - 1) > 0) {
                buffer[strcspn(buffer, "\n")] = '\0';
                capitalizeLetter(buffer);

                strncpy(contacts[choice-1].name, buffer, sizeof(contacts[choice-1].name));
            } else {
                return;
            }

            break;
        
        case 2:
            // printf("this is name edit");
            printf("LEAVE BLANK TO KEEP %s\n", contacts[choice-1].phone_num);
            printf("ENTER A NEW PHONE NUMBER: ");
            fgets(buffer, sizeof(buffer), stdin);

            if ((strlen(buffer) - 1) > 0) {
                strncpy(contacts[choice-1].phone_num, buffer, sizeof(contacts[choice-1].phone_num));
            } else {
                return;
            }

            break;

        default:
            printf("INVALID NUMBER");
            continue;
        }
        file = fopen(contactsfile, "wb");
        fwrite(contacts, sizeof(Contact), count, file);
        fclose(file);
    }
}

void deleteContact() {
    Contact contacts[128];
    int count = 0;
    file = fopen(contactsfile, "rb");

    while (fread(&contacts[count], sizeof(Contact), 1, file)) {
        if (count >= 128) break;
        count++;
    }
    fclose(file);

    if (count == 0) {
        printf("THERE ARE NO CONTACTS");
        return;
    }

    while (true) {
        system("cls");
        printf("     NAME                     CONTACT NUMBER\n");
        for (int i = 0; i < count; i++) {
            printf("[%2d] %-*s %s\n", i+1, 24, contacts[i].name, contacts[i].phone_num);
        }
        printf("[ 0] EXIT\n");

        printf("ENTER THE INDEX OF THE CONTACT TO EDIT: ");
        int choice = getUserChoice();
        if (choice == 0) {
            return;
        }

        for (int i = choice-1; i < count-1; i++) {
            contacts[i] = contacts[i+1];
        }
        count--;

        file = fopen(contactsfile, "wb");
        fwrite(contacts, sizeof(Contact), count, file);
        fclose(file);
    }
}