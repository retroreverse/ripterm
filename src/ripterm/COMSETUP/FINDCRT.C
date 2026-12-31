/* Find crt. */

extern int CrtStatus;  /* Crt status shared across routines */

/* Find crt. Called by InitTerminal. */
void far FindCrt(void)
{
    char far *crt;  /* Crt */

    crt = (char far *)4194403L;
    if ((*(int far *)crt) == 980) {
        CrtStatus = 986;
    } else {
        CrtStatus = 954;
    }
}
