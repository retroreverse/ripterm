/* Close listing. */

extern long ListingFile;
extern int far fclose();

int far CloseListing(void)
{
    if (ListingFile) {
        fclose(ListingFile);
        ListingFile = 0L;
        return 1;
    }
    return 0;
}
