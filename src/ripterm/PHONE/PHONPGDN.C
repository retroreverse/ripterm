/* Phone pg dn. */

extern int FirstEntry;  /* First entry shared across routines */
extern int far KeyClick();

/* Local call target for BCC. The object joiner resolves LimitPage in its own module. */
int far LimitPage() { }
/* Local call target for BCC. The object joiner resolves ShowRows in its own module. */
int far ShowRows() { }
/* Local call target for BCC. The object joiner resolves LoadPage in its own module. */
int far LoadPage() { }

/* Handle phone pg dn. Uses LimitPage and KeyClick. */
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
