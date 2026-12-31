/* Keep the most recently used page at the head. */

extern int far CacheUnlink();
extern int far CacheFront();

/* Keep the most recently used page at the head. Calls CacheUnlink and CacheFront. */
void far CacheTouch(char far *cache, long page)
{
    if ((*(long far *)(cache + 8)) != page) {
        CacheUnlink(cache, page);
        CacheFront(cache, page);
    }
}
