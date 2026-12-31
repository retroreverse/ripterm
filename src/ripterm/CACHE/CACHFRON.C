/* Cache front. */

/* Handle cache front. Called by CacheTouch. */
void far CacheFront(char far *cache, char far *page)
{
    if ((*(long far *)(cache + 8))) {
        (*(long far *)(*(char far * far *)(cache + 8))) = (*(long *)&page);
    }
    (*(long far *)(page + 4)) = (*(long far *)(cache + 8));
    (*(long far *)page) = 0L;
    (*(long far *)(cache + 8)) = (*(long *)&page);
}
