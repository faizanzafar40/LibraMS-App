#ifndef LIBRAMS_AUTH_H
#define LIBRAMS_AUTH_H

/*
 * Admin authentication. The password is stored in password.dat next to the
 * executable; on first run there is no file, so the app asks the user to set
 * one (sign up), and on later runs it asks them to enter it (sign in).
 */

/* First-run flow: prompt twice for a new password and persist it. */
void adminsignup(void);

/* Returning-user flow: keep prompting until the stored password is entered. */
void adminsignin(void);

/* Replace the stored password after verifying the old one. */
int change_password(void);

#endif /* LIBRAMS_AUTH_H */
