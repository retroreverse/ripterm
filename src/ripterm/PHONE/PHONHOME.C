/* Phone home. */

extern int FirstEntry;
extern int far KeyClick();

int far ShowRows() { }
int far LoadPage() { }

void far PhoneHome(long entry)
{
    if (FirstEntry) {
        FirstEntry = 0;
        LoadPage();
        ShowRows(entry);
    } else {
        KeyClick();
    }
}
