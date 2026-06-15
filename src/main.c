#include "book.h"
#include "menu.h"
#include "ui.h"
#include "auth.h"
#include "books.h"

#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <windows.h>
#include <tchar.h>
#include <strsafe.h>

/*
 * Shared program state. These are defined here (declared extern in book.h)
 * so every module links against a single instance.
 */
struct BOOK book;
FILE       *login;
char        password[10];
char        findBook;
char        categories[][15] = { "Arts", "Economics", "Engineering",
                                 "History", "Humanities", "Science" };

int main(void)
{
    /* Give the console window a recognisable title on startup. */
    TCHAR old[MAX_PATH];
    TCHAR new[MAX_PATH];
    if (GetConsoleTitle(old, MAX_PATH)) {
        StringCchPrintf(new, MAX_PATH, TEXT("LIBRA 1.0"), old);
        if (!SetConsoleTitle(new))
            puts("\n");
        else
            puts("\n");
    }

    SetColorAndBackground(28, 55);   /* foreground colour */
    ClearConsoleToColors(55, 57);    /* background colour */

    time_t tictoc;
    time(&tictoc);
    printf("The time is %s\n", ctime(&tictoc));

    /* No password file yet means this is a first run: let the admin set one.
       Otherwise, ask them to sign in. */
    login = fopen("password.dat", "rb");
    if (login == NULL) {
        gotoxy(10, 9);
        puts("Be an administrator. Sign up");
        adminsignup();
    } else {
        adminsignin();
    }
    mainmenu();
    return 0;
}

void mainmenu(void)
{
    while (1) {
        system("cls");
        gotoxy(20, 3);
        puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2 MAIN MENU \xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
        gotoxy(20, 5);
        puts("\xDB\xDB\xDB\xDB\xB2 1. Add Book");
        gotoxy(20, 7);
        puts("\xDB\xDB\xDB\xDB\xB2 2. Delete Book");
        gotoxy(20, 9);
        puts("\xDB\xDB\xDB\xDB\xB2 3. Search Book");
        gotoxy(20, 11);
        puts("\xDB\xDB\xDB\xDB\xB2 4. View List");
        gotoxy(20, 13);
        puts("\xDB\xDB\xDB\xDB\xB2 5. Edit Book Record");
        gotoxy(20, 15);
        puts("\xDB\xDB\xDB\xDB\xB2 6. Change Password");
        gotoxy(20, 17);
        puts("\xDB\xDB\xDB\xDB\xB2 7. Close Application");
        gotoxy(20, 19);
        puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
        gotoxy(20, 21);
        puts("Enter your choice:");
        switch (getch()) {
            case '1':
                addbooks();
                break;
            case '2':
                deletebooks();
                break;
            case '3':
                searchbooks();
                break;
            case '4':
                viewbooks();
                break;
            case '5':
                editbooks();
                break;
            case '6':
                change_password();
                gotoxy(10, 13);
                puts("press any key to continue...");
                getch();
                break;
            case '7':
                credits();
            default:
                gotoxy(10, 23);
                puts("\aWrong Entry!\tPlease re-enter correct option");
                getch();   /* hold the screen until a key is pressed */
        }
    }
}
