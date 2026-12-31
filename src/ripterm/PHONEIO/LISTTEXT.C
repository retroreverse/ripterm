/* Listing text. */

extern long ListingFile;
extern int far fprintf();
extern int far PrintLine();

int far ListingText(long entry, int slot)
{
    if (slot) {
        return PrintLine(entry);
    }
    if ((fprintf(ListingFile, entry)) == (-1)) {
        return 0;
    }
    return 1;
}
