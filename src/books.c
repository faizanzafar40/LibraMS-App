#include "books.h"
#include "book.h"
#include "ui.h"
#include "menu.h"

#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

void addbooks(void)
{
    system("cls");
    FILE *fp;
    int choice;
    add_window();
    gotoxy(20, 22);
    puts("Enter your choice:");
    scanf("%d", &choice);
    if (choice == 7)
        mainmenu();
    system("cls");
    fp = fopen("Record.dat", "ab+");
    if (getdata(choice) == 1) {
        book.cat = categories[choice - 1];
        fseek(fp, 0, SEEK_END);
        fwrite(&book, sizeof(book), 1, fp);
        fclose(fp);
        gotoxy(21, 14);
        puts("The record is sucessfully saved");
        gotoxy(21, 15);
        puts("Save any more records? (Y/N):");
        if (getch() == 'n')
            mainmenu();
        else {
            system("cls");
            addbooks();
        }
    }
    fclose(fp);
}

void deletebooks(void)
{
    FILE *ft, *fp;
    system("cls");
    int d, findbook = 0;
    char another = 'y';
    while (another == 'y') {
        system("cls");
        gotoxy(10, 5);
        puts("Enter ID of book to delete:");
        scanf("%d", &d);
        fp = fopen("Record.dat", "rb+");
        while (fread(&book, sizeof(book), 1, fp) == 1) {
            if (book.id == d) {
                gotoxy(10, 7);
                puts("The book record is available");
                gotoxy(10, 8);
                printf("Book name:  %s", book.name);
                gotoxy(10, 9);
                printf("Rack No. : %d", book.rackno);
                findbook = 1;
                gotoxy(10, 10);
                printf("Do you want to delete it? (Y/N):\n");
                if (getch() == 'y') {
                    /* Copy every record except the one being deleted into a
                       temp file, then swap it in for the original. */
                    ft = fopen("test.dat", "wb");
                    rewind(fp);
                    while (fread(&book, sizeof(book), 1, fp) == 1) {
                        if (book.id != d) {
                            fwrite(&book, sizeof(book), 1, ft);
                        }
                    }
                    fclose(fp);
                    fclose(ft);
                    remove("Record.dat");
                    rename("test.dat", "Record.dat");
                    gotoxy(10, 11);
                    printf("The record is sucessfully deleted");
                }
            }
        }
        if (findBook == 0) {
            gotoxy(10, 10);
            puts("No record is found\n");
            getch();
        }
        gotoxy(10, 12);
        puts("Delete another record? (Y/N)");
        fflush(stdin);
        another = getch();
    }
}

void searchbooks(void)
{
    system("cls");
    puts("*****************************Search Books*********************************");
    gotoxy(20, 10);
    puts("\xDB\xDB\xDB\xB2 1. Search By ID");
    gotoxy(20, 14);
    puts("\xDB\xDB\xDB\xB2 2. Search By Name");
    gotoxy(15, 20);
    puts("Enter Your Choice");
    switch (getch()) {
        case '1':
            searchByID();
            break;
        break;
        case '2':
            searchByName();
            break;
        default:
            getch();
            searchbooks();
    }
}

void viewbooks(void)
{
    int j;
    FILE *fp;
    system("cls");
    gotoxy(1, 1);
    puts("*********************************Book List*****************************");
    gotoxy(2, 3);
    puts("        ID       BOOK NAME     AUTHOR      QUANTITY     PRICE       RACK ");
    j = 4;
    fp = fopen("Record.dat", "rb+");
    /* Walk the file record by record, printing each book on its own row. */
    while (fread(&book, sizeof(book), 1, fp) == 1) {
        gotoxy(10, j);
        printf("%d", book.id);
        gotoxy(22, j);
        printf("%s", book.name);
        gotoxy(36, j);
        printf("%s", book.author);
        gotoxy(50, j);
        printf("%d", book.quantity);
        gotoxy(57, j);
        printf("%.2f", book.price);
        gotoxy(69, j);
        printf("%d", book.rackno);
        printf("\n\n");
        j++;
    }
    fclose(fp);
    gotoxy(35, 25);
    returnfunc();
}

void editbooks(void)
{
    system("cls");
    FILE *fp;
    int c = 0, d;
    gotoxy(20, 4);
    printf("****Edit Books Section****");
    char another = 'y';
    while (another == 'y') {
        system("cls");
        gotoxy(15, 6);
        puts("Enter ID of Book to be edited:");
        scanf("%d", &d);
        fp = fopen("Record.dat", "rb+");
        while (fread(&book, sizeof(book), 1, fp) == 1) {
            if (checkid(d) == 0) {
                gotoxy(15, 7);
                puts("The book is availble");
                gotoxy(15, 8);
                printf("The Book ID:%d", book.id);
                gotoxy(15, 9);
                printf("Enter new name:");
                scanf("%s", book.name);
                gotoxy(15, 10);
                printf("Enter new Author:");
                scanf("%s", book.author);
                gotoxy(15, 11);
                printf("Enter new quantity:");
                scanf("%d", &book.quantity);
                gotoxy(15, 12);
                printf("Enter new price:");
                scanf("%f", &book.price);
                gotoxy(15, 13);
                printf("Enter new rackno:");
                scanf("%d", &book.rackno);
                gotoxy(15, 14);
                puts("The record is successfully modified");
                /* Rewind one record and overwrite it with the edited copy. */
                fseek(fp, ftell(fp) - sizeof(book), 0);
                fwrite(&book, sizeof(book), 1, fp);
                fclose(fp);
                c = 1;
            }
            if (c == 0) {
                gotoxy(15, 9);
                puts("No record found");
            }
        }
        gotoxy(15, 16);
        puts("Modify another record? (Y/N)");
        fflush(stdin);
        another = getch();
    }
    returnfunc();
}

int getdata(int choice)
{
    int bookID;
    gotoxy(20, 3);
    puts("Enter the Information Below");
    gotoxy(20, 4);
    puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
    gotoxy(20, 5);
    puts("\xB2");
    gotoxy(46, 5);
    puts("\xB2");
    gotoxy(20, 6);
    puts("\xB2");
    gotoxy(46, 6);
    puts("\xB2");
    gotoxy(20, 7);
    puts("\xB2");
    gotoxy(46, 7);
    puts("\xB2");
    gotoxy(20, 8);
    puts("\xB2");
    gotoxy(46, 8);
    puts("\xB2");
    gotoxy(20, 9);
    puts("\xB2");
    gotoxy(46, 9);
    puts("\xB2");
    gotoxy(20, 10);
    puts("\xB2");
    gotoxy(46, 10);
    puts("\xB2");
    gotoxy(20, 11);
    puts("\xB2");
    gotoxy(46, 11);
    puts("\xB2");
    gotoxy(20, 12);
    puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
    gotoxy(21, 5);
    puts("Category:");
    gotoxy(31, 5);
    printf("%s", categories[choice - 1]);
    gotoxy(21, 6);
    puts("Book ID:");
    gotoxy(30, 6);
    scanf("%d", &bookID);
    if (checkid(bookID) == 0) {
        gotoxy(21, 13);
        puts("The book ID already exists");
        getch();
        addbooks();
        return 0;
    }
    book.id = bookID;
    gotoxy(21, 7);
    puts("Book Name:");
    gotoxy(33, 7);
    scanf("%s", book.name);
    gotoxy(21, 8);
    puts("Author:");
    gotoxy(30, 8);
    scanf("%s", book.author);
    gotoxy(21, 9);
    puts("Quantity:");
    gotoxy(31, 9);
    scanf("%d", &book.quantity);
    gotoxy(21, 10);
    puts("Price:");
    gotoxy(28, 10);
    scanf("%f", &book.price);
    gotoxy(21, 11);
    puts("Rack No:");
    gotoxy(30, 11);
    scanf("%d", &book.rackno);
    return 1;
}

int checkid(int t)
{
    FILE *temp;
    temp = fopen("Record.dat", "rb+");
    while (fread(&book, sizeof(book), 1, temp) == 1)
        if (book.id == t) {
            fclose(temp);
            return 0;
        }
    fclose(temp);
    return 1;
}

void searchByID(void)
{
    system("cls");
    int id;
    FILE *fp;
    gotoxy(25, 4);
    puts("****Search Books By Id****");
    gotoxy(20, 5);
    puts("Enter the book id:");
    scanf("%d", &id);
    int findBook = 0;
    fp = fopen("Record.dat", "rb");
    while (fread(&book, sizeof(book), 1, fp) == 1) {
        if (book.id == id) {
            Sleep(2);
            gotoxy(20, 7);
            puts("The Book is available");
            gotoxy(20, 8);
            puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
            gotoxy(20, 9);
            printf("\xB2 ID:%d", book.id);
            gotoxy(47, 9);
            puts("\xB2");
            gotoxy(20, 10);
            printf("\xB2 Name:%s", book.name);
            gotoxy(47, 10);
            puts("\xB2");
            gotoxy(20, 11);
            printf("\xB2 Author:%s ", book.author);
            gotoxy(47, 11);
            puts("\xB2");
            gotoxy(20, 12);
            printf("\xB2 Qantity:%d ", book.quantity);
            gotoxy(47, 12);
            puts("\xB2");
            gotoxy(47, 11);
            puts("\xB2");
            gotoxy(20, 13);
            printf("\xB2 Price:Rs.%.2f", book.price);
            gotoxy(47, 13);
            puts("\xB2");
            gotoxy(20, 14);
            printf("\xB2 Rack No:%d ", book.rackno);
            gotoxy(47, 14);
            puts("\xB2");
            gotoxy(20, 15);
            puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
            findBook = 1;
        }
    }
    if (findBook == 0) {   /* never matched: draw the "not found" box */
        gotoxy(20, 8);
        puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
        gotoxy(20, 9);
        puts("\xB2");
        gotoxy(38, 9);
        puts("\xB2");
        gotoxy(20, 10);
        puts("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
        gotoxy(22, 9);
        printf("\aNo Record Found");
    }
    fclose(fp);
    gotoxy(20, 17);
    printf("Try another search? (Y/N)");
    if (getch() == 'y')
        searchByID();
    else
        mainmenu();
}

void searchByName(void)
{
    system("cls");
    char s[15];
    int d = 0;
    FILE *fp;
    gotoxy(25, 4);
    printf("****Search Book By Name****");
    gotoxy(20, 5);
    printf("Enter Book Name:");
    scanf("%s", s);
    fp = fopen("Record.dat", "rb");
    while (fread(&book, sizeof(book), 1, fp) == 1) {
        if (strcmp(book.name, (s)) == 0) {
            gotoxy(20, 7);
            printf("The Book is available");
            gotoxy(20, 8);
            printf("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
            gotoxy(20, 9);
            printf("\xB2 ID:%d", book.id);
            gotoxy(47, 9);
            printf("\xB2");
            gotoxy(20, 10);
            printf("\xB2 Name:%s", book.name);
            gotoxy(47, 10);
            printf("\xB2");
            gotoxy(20, 11);
            printf("\xB2 Author:%s", book.author);
            gotoxy(47, 11);
            printf("\xB2");
            gotoxy(20, 12);
            printf("\xB2 Quantity:%d", book.quantity);
            gotoxy(47, 12);
            printf("\xB2");
            gotoxy(20, 13);
            printf("\xB2 Price:Rs.%.2f", book.price);
            gotoxy(47, 13);
            printf("\xB2");
            gotoxy(20, 14);
            printf("\xB2 Rack No:%d ", book.rackno);
            gotoxy(47, 14);
            printf("\xB2");
            gotoxy(20, 15);
            printf("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
            d++;
        }
    }
    if (d == 0) {
        gotoxy(20, 8);
        printf("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
        gotoxy(20, 9);
        printf("\xB2");
        gotoxy(38, 9);
        printf("\xB2");
        gotoxy(20, 10);
        printf("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
        gotoxy(22, 9);
        printf("\aNo Record Found");
    }
    fclose(fp);
    gotoxy(20, 17);
    printf("Try another search? (Y/N)");
    if (getch() == 'y')
        searchByName();
    else
        mainmenu();
}
