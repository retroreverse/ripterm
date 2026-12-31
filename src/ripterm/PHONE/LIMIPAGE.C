/* Limit page. */

extern int FirstEntry;

void far LimitPage(void)
{
    if (FirstEntry > 90) {
        FirstEntry = 90;
    }
}
