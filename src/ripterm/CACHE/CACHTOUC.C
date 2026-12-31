/* Keep the most recently used page at the head. */

extern int far CacheUnlink();
extern int far CacheFront();

void far CacheTouch(char far *cache, long page)
{
    if ((*(long far *)(cache + 8)) != page) {
        CacheUnlink(cache, page);
        CacheFront(cache, page);
    }
}
