#ifndef LIBRAMS_MENU_H
#define LIBRAMS_MENU_H

/*
 * The main menu loop. It is the hub of the program: every feature returns
 * here, and several features call back into it directly, so it lives in its
 * own header to keep that dependency explicit.
 */
void mainmenu(void);

#endif /* LIBRAMS_MENU_H */
