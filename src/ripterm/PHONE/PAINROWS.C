/* Paint rows. */

extern char TermTxt250[];
extern int far ShowButton();

void far PaintRows(long entry)
{
    int i;

    i = 1;
    while (i <= 10) {
        ShowButton(entry, i, TermTxt250);
        i++;
    }
}
