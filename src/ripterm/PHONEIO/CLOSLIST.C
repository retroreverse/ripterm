/* Close listing. */

extern long ListingFile;  /* Listing file shared across routines */
extern int far fclose();

/* Close listing. Calls fclose. */
int far CloseListing(void)
{
    if (ListingFile) {
        fclose(ListingFile);
        ListingFile = 0L;
        return 1;
    }
    return 0;
}
