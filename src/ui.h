#ifndef LIBRAMS_UI_H
#define LIBRAMS_UI_H

/*
 * Console and input helpers. This is a text-mode Windows app, so I drive the
 * screen directly with the console API (cursor positioning, colours) rather
 * than printing line by line.
 */

/* Move the console cursor to column x, row y. */
void gotoxy(int x, int y);

/* Repaint the whole console with the given foreground/background colours. */
void ClearConsoleToColors(int ForgC, int BackC);

/* Set the colours used for subsequent output without clearing the screen. */
void SetColorAndBackground(int ForgC, int BackC);

/* Wait for ENTER, then go back to the main menu. */
void returnfunc(void);

/* Read a password from the keyboard, echoing '*' and honouring backspace. */
void get_password(char *pass);

/* Draw the "select category" panel used when adding a book. */
void add_window(void);

/* Show the credits screen and exit the program. */
void credits(void);

#endif /* LIBRAMS_UI_H */
