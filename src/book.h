#ifndef LIBRAMS_BOOK_H
#define LIBRAMS_BOOK_H

#include <stdio.h>

/*
 * A single catalogue entry.
 *
 * Records are written to and read from Record.dat as raw fixed-size structs,
 * so this field layout is effectively the on-disk format. I kept the original
 * fixed-width buffers because changing them would make existing .dat files
 * unreadable.
 */
struct BOOK {
    int   id;
    char  name[20];
    char  author[20];
    int   quantity;
    float price;
    int   rackno;
    char *cat;          /* points into the categories[] table */
};

/*
 * Program-wide state shared across the modules. I keep the record buffer and
 * the open password-file handle global so the file helpers can stream records
 * through one struct without threading it through every call.
 */
extern struct BOOK book;
extern FILE       *login;          /* handle to password.dat */
extern char        password[10];   /* the admin password held in memory */
extern char        findBook;       /* "record found" flag for the delete flow */

/* The fixed set of shelf categories a book can be filed under. */
extern char categories[][15];

#endif /* LIBRAMS_BOOK_H */
