/* Phone pg up. */

extern int FirstEntry;
extern int far KeyClick();

int far ShowRows() { }
int far LoadPage() { }

void far PhonePgUp(long entry)
{
    if (FirstEntry) {
        FirstEntry -= 10;
        if (FirstEntry < 0) {
            FirstEntry = 0;
        }
        LoadPage();
        ShowRows(entry);
    } else {
        KeyClick();
    }
}
