/* Last leaf position. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern long far CacheRead();
extern int far CacheRelease();

/* Handle tail in the index tree. Calls CacheRead and CacheRelease. */
int far IxTail(char far *index)
{
    char far *file;  /* File reference */
    char far *page;  /* Result from CacheRead */

    file = (*(char far * far *)(index + 4));
    if (!(*(long far *)(file + 2))) {
        (*(int far *)(index + 12)) = -2;
        (*(long far *)(index + 14)) = -1L;
        (*(int far *)(index + 18)) = -1;
        return -2;
    }
    if (!(page = (char far *)CacheRead((*(long far *)(file + 32)), (*(long
        far *)(file + 14))))) {
        IxError = 6;
        IxErrorSite = 14;
        return -1;
    }
    (*(int far *)(index + 12)) = 1;
    (*(long far *)(index + 14)) = (*(long far *)(file + 14));
    (*(int far *)(index + 18)) = (*(int far *)(page + 12)) - 1;
    CacheRelease((*(long far *)(file + 32)), page);
    return 1;
}
