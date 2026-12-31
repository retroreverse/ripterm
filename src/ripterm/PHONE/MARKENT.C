/* Clear all phone directory marks. */

extern char Marked[100];  /* Marked shared across routines */
extern char PhoneMark[];  /* Phone mark shared across routines */

/* Clear all phone directory marks. Called by EraseEntries and PrintDirectory. */
void far MarkEntry(void)
{
    int i;

    for (i = 0; i < 100; i++)
        Marked[i] = 0;
    for (i = 1; i <= 10; i++)
        PhoneMark[i * 56] = 0;
}
