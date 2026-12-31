/* Clear all phone directory marks. */

extern char Marked[100];
extern char PhoneMark[];

void far MarkEntry(void)
{
    int i;

    for (i = 0; i < 100; i++)
        Marked[i] = 0;
    for (i = 1; i <= 10; i++)
        PhoneMark[i * 56] = 0;
}
