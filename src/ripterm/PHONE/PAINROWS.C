/* Paint rows. */

extern char TermTxt250[];  /* Display text for EditEntries */
extern int far ShowButton();

/* Paint rows. Calls ShowButton. */
void far PaintRows(long entry)
{
    int i;

    i = 1;
    while (i <= 10) {
        ShowButton(entry, i, TermTxt250);
        i++;
    }
}
