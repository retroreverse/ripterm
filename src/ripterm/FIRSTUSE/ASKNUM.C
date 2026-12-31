/* Ask number. */

extern char FirstuseFmtS[];
extern char FirstuseFmtLd[];
extern char FirstuseTxtMinus[];
extern char FirstuseTxtText[];
extern char AskNumberData[];
extern int far cprintf();
extern int far scanf();
extern int far textcolor();

long far AskNumber(long data, long value, long target)
{
    int i;
    long result;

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
