#include "auth.h"
#include "book.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>
#include <conio.h>

void adminsignup(void)
{
    char temp[10];
    login = fopen("password.dat", "wb");
    gotoxy(10, 10);
    puts("Enter password: ");
    get_password(password);
    gotoxy(10, 11);
    puts("Re Enter Password: ");
    get_password(temp);
    /* Keep asking until both entries match, then store the password. */
    while (strcmp(password, temp) != 0) {
        gotoxy(10, 10);
        puts("Password did not match! Enter again");
        gotoxy(10, 11);
        puts("Enter password: ");
        get_password(password);
        gotoxy(10, 12);
        puts("Re Enter Password: ");
        get_password(temp);
        system("cls");
    }
    fwrite(&password, sizeof(password), 1, login);
    fclose(login);
}

void adminsignin(void)
{
    char temp[10];
    login = fopen("password.dat", "rb");
    gotoxy(10, 10);
    puts("Enter password: ");
    get_password(temp);
    while (fread(&password, sizeof(password), 1, login) == 1) {
        /* Re-prompt until the entry matches the stored password. */
        while (strcmp(temp, password) != 0) {
            system("cls");
            gotoxy(10, 10);
            puts("Password did not match! ");
            puts("Enter Again: ");
            get_password(temp);
        }
        gotoxy(10, 11);
        puts("Password Matched");
        break;
    }
    fclose(login);
    gotoxy(10, 12);
    puts("Press any key...");
    getch();
}

int change_password(void)
{
    system("cls");
    FILE *login;
    char old_pass[10], new_pass[10];
    gotoxy(10, 10);
    puts("Enter Old password: ");
    get_password(old_pass);
    gotoxy(10, 11);
    puts("Enter New password: ");
    get_password(new_pass);
    login = fopen("password.dat", "rb+");
    while (fread(&password, sizeof(password), 1, login) == 1) {
        if (strcmp(old_pass, password) == 0) {
            /* Old password verified: overwrite the record in place. */
            strcpy(password, new_pass);
            fseek(login, -sizeof(password), SEEK_CUR);
            fwrite(&password, sizeof(password), 1, login);
            fclose(login);
            gotoxy(10, 12);
            puts("Password sucessfully changed! ");
            return 1;
        } else {
            gotoxy(10, 12);
            puts("Password changing process failed!");
            return 0;
        }
    }
    return 0;
}
