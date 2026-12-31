/* Cache find. */

long far CacheFind(char far *cache, int file, long page)
{
    char far *pagePtr;

    pagePtr = (*(char far * far *)(cache + 8));
    while (pagePtr) {
        if ((*(int far *)(pagePtr + 10)) == file && (*(long far *)(pagePtr +
            12)) == page) {
            return pagePtr;
        }
        pagePtr = (*(char far * far *)(pagePtr + 4));
    }
    return 0L;
}
