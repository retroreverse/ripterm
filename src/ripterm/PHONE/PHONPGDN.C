/* Phone pg dn. */

extern int FirstEntry;
extern int far KeyClick();

int far LimitPage() { }
int far ShowRows() { }
int far LoadPage() { }

void far PhonePgDn(long entry)
{
    if (FirstEntry < 90) {
        FirstEntry += 10;
        LimitPage();
        LoadPage();
        ShowRows(entry);
    } else {
        KeyClick();
    }
}
