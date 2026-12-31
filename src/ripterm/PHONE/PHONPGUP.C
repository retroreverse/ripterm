/* Phone pg up. */

extern int FirstEntry;  /* First entry shared across routines */
extern int far KeyClick();

/* Local call target for BCC. The object joiner resolves ShowRows in its own module. */
int far ShowRows() { }
/* Local call target for BCC. The object joiner resolves LoadPage in its own module. */
int far LoadPage() { }

/* Handle phone pg up. Uses LoadPage and KeyClick. */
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
