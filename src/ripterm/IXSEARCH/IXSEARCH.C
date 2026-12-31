/* Follow the index down to the leaf containing the requested key. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxScanPage();
extern long far CacheRead();
extern int far CacheRelease();

/* Handle search in the index tree. Uses CacheRead and CacheRelease. */
int far IxSearch(char far *index, long key, long record, int mode)
{
    int result;  /* Result from IxScanPage */
    long number;  /* Entry number */
    char far *page;  /* Result from CacheRead */
    char far *file;  /* File reference */
    int slot;  /* Slot number */
    long cache;  /* Passed to CacheRead */

    file = (*(char far **)(index + 4));
    cache = (*(long far *)(file + 32));
    number = (*(long far *)(file + 2));
    if (!number) {
        (*(int far *)(index + 12)) = -3;
        (*(long far *)(index + 14)) = -1L;
        (*(int far *)(index + 18)) = -1;
        return -3;
    } else {
        for (;;) {
            if (!(page = (char far *)CacheRead(cache, number))) {
                IxError = 6;
                IxErrorSite = 20;
                return -1;
            }
            result =
                IxScanPage(index, key, record, mode, page, (char far *)&slot);
            if ((*(long far *)page) == -1L) {
                if (result == 1) {
                    if (!(*(long far *)(page + 8))) {
                        (*(int far *)(index + 12)) = -3;
                        (*(long far *)(index + 14)) = -1L;
                        (*(int far *)(index + 18)) = -1;
                        CacheRelease(cache, page);
                        return -3;
                    }
                    (*(int far *)(index + 12)) = 1;
                    (*(long far *)(index + 14)) = (*(long far *)(page + 8));
                    (*(int far *)(index + 18)) = 0;
                } else {
                    (*(int far *)(index + 12)) = 1;
                    (*(long far *)(index + 14)) = number;
                    (*(int far *)(index + 18)) = slot;
                }
                CacheRelease(cache, page);
                return 1;
            }
            if (!result) {
                number = (*(long far *)(page + (slot * 12) + 24));
            } else {
                if (!slot) {
                    number = (*(long far *)page);
                } else {
                    number = (*(long far *)(page + ((slot - 1) * 12) + 24));
                }
            }
            CacheRelease(cache, page);
        }
    }
}
