/* Ask number. */

extern char FirstuseFmtS[];  /* Format template for AskNumber */
extern char FirstuseFmtLd[];  /* Format template for AskNumber */
extern char FirstuseTxtMinus[];  /* Display text for AskNumber */
extern char FirstuseTxtText[];  /* Display text for AskNumber */
extern char AskNumberData[];  /* Referenced by AskNumber */
extern int far cprintf();
extern int far scanf();
extern int far textcolor();

/* Ask number. Uses textcolor and scanf. */
long far AskNumber(long data, long value, long target)
{
    int i;
    long result;  /* Value returned to the caller */

    i = 0;
    while (!i) {
        textcolor(7);
        cprintf(FirstuseFmtS, data);
        textcolor(14);
        cprintf(FirstuseFmtLd, value);
        textcolor(7);
        cprintf(FirstuseTxtMinus);
        textcolor(14);
        cprintf(FirstuseFmtLd, target);
        textcolor(7);
        cprintf(FirstuseTxtText);
        scanf(FirstuseFmtLd, (char far *)&result);
        if (result >= value && result <= target) {
            i = 1;
        } else {
            textcolor(12);
            cprintf(AskNumberData, value, target);
        }
    }
    return result;
}
