/* Cache unlink. */

/* Handle cache unlink. Called by CacheShrink and CacheTouch. */
void far CacheUnlink(char far *cache, char far *page)
{
    if ((*(long far *)(page + 4))) {
        (*(long far *)(*(char far * far *)(page + 4))) = (*(long far *)page);
    }
    if ((*(long far *)page)) {
        (*(long far *)((*(char far * far *)page) + 4)) = (*(long far *)(page
            + 4));
    }
    if ((*(long far *)(cache + 4)) == (*(long *)&page)) {
        (*(long far *)(cache + 4)) = (*(long far *)page);
    }
}
