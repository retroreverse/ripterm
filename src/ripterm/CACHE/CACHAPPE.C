/* Cache append. */

/* Append cache. Called by CacheGrow. */
void far CacheAppend(char far *cache, char far *page)
{
    if ((*(long far *)(cache + 4))) {
        (*(long far *)((*(char far * far *)(cache + 4)) + 4)) = (*(long
            *)&page);
    }
    (*(long far *)page) = (*(long far *)(cache + 4));
    (*(long far *)(page + 4)) = 0L;
    (*(long far *)(cache + 4)) = (*(long *)&page);
    if (!(*(long far *)(cache + 8))) {
        (*(long far *)(cache + 8)) = (*(long *)&page);
    }
}
