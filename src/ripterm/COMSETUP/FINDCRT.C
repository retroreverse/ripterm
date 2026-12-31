/* Find crt. */

extern int CrtStatus;

void far FindCrt(void)
{
    char far *crt;

    crt = (char far *)4194403L;
    if ((*(int far *)crt) == 980) {
        CrtStatus = 986;
    } else {
        CrtStatus = 954;
    }
}
