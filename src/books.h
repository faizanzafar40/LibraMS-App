#ifndef LIBRAMS_BOOKS_H
#define LIBRAMS_BOOKS_H

/*
 * The catalogue operations. Every book lives as a fixed-size struct inside
 * Record.dat, so these functions all work by streaming that file one record
 * at a time and rewriting it when something changes.
 */

/* Add one or more new books to the catalogue. */
void addbooks(void);

/* Remove a book by ID (rewrites the file without the matching record). */
void deletebooks(void);

/* Edit the fields of an existing book in place. */
void editbooks(void);

/* Sub-menu: search by ID or by name. */
void searchbooks(void);

/* Print every book in the catalogue as a table. */
void viewbooks(void);

/* Prompt for a new book's fields; returns 1 on success, 0 if rejected. */
int getdata(int choice);

/* Return 0 if a book with this ID already exists, 1 otherwise. */
int checkid(int t);

/* Look up and display a book by its ID. */
void searchByID(void);

/* Look up and display a book by its name. */
void searchByName(void);

#endif /* LIBRAMS_BOOKS_H */
