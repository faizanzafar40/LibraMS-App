#include "ui.h"
#include "menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hConsole, coord);
}

void ClearConsoleToColors(int ForgC, int BackC)
{
    WORD wColor = ((BackC & 0x0F) << 4) + (ForgC & 0x0F);
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = { 0, 0 };
    DWORD count;
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    SetConsoleTextAttribute(hStdOut, wColor);
    if (GetConsoleScreenBufferInfo(hStdOut, &csbi)) {
        /* Flood the whole buffer with spaces in the chosen colours, then
           park the cursor at the top-left for the next print. */
        FillConsoleOutputCharacter(hStdOut, (TCHAR)32, csbi.dwSize.X * csbi.dwSize.Y, coord, &count);
        FillConsoleOutputAttribute(hStdOut, csbi.wAttributes, csbi.dwSize.X * csbi.dwSize.Y, coord, &count);
        SetConsoleCursorPosition(hStdOut, coord);
    }
}

void SetColorAndBackground(int ForgC, int BackC)
{
    WORD wColor = ((BackC & 0x0F) << 4) + (ForgC & 0x0F);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), wColor);
}

void returnfunc(void)
{
    puts(" \nPress ENTER to return to main menu");
    /* Ignore every key except ENTER (ASCII 13). */
a:
    if (getch() == 13)
        mainmenu();
    else
        goto a;
}

void get_password(char *pass)
{
    char temp_passP[25];
    int i = 0;
    while (1) {
        temp_passP[i] = getch();
        if (temp_passP[i] == 13) {          /* ENTER ends input */
            break;
        } else if (temp_passP[i] == 8) {    /* BACKSPACE erases a character */
            if (i != 0) {
                printf("\b \b");
                i--;
            } else {
                printf("\a");
            }
        } else {                            /* echo a mask, store the real char */
            printf("*");
            *(pass + i) = temp_passP[i];
            i++;
        }
        *(pass + i) = '\0';
    }
}

void add_window(void)
{
    gotoxy(20, 5);
    puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2SELECT CATEGORIES\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
    gotoxy(20, 7);
    puts("\xDB\xDB\xDB\xDB\xB2 1. Arts");
    gotoxy(20, 9);
    puts("\xDB\xDB\xDB\xDB\xB2 2. Economics");
    gotoxy(20, 11);
    puts("\xDB\xDB\xDB\xDB\xB2 3. Engineering");
    gotoxy(20, 13);
    puts("\xDB\xDB\xDB\xDB\xB2 4. History");
    gotoxy(20, 15);
    puts("\xDB\xDB\xDB\xDB\xB2 5. Humanities");
    gotoxy(20, 17);
    puts("\xDB\xDB\xDB\xDB\xB2 6. Science");
    gotoxy(20, 19);
    puts("\xDB\xDB\xDB\xDB\xB2 7. Back to main menu");
    gotoxy(20, 21);
    puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
}

void credits(void)
{
    system("cls");
    gotoxy(16, 3);
    puts("Programmers....");
    gotoxy(16, 6);
    puts("Mansoor Mubashir Faizan");
    gotoxy(16, 8);
    puts("E-mail: 14besefzafar@seecs.edu.pk");
    gotoxy(16, 10);
    puts("SEECS");
    gotoxy(16, 11);
    puts("NUST H12 Islamabad");
    gotoxy(10, 17);
    puts("Exit in 3 seconds...........>");
    Sleep(3000);
    exit(0);
}
