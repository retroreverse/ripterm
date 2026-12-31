/* See if an item belongs to the chain. */

typedef struct link {
    struct link far *next;  /* Link to the next entry */
} Link;

/* See if an item belongs to the chain. */
int far ChainFind(Link far **head, Link far *item)
{
    Link far *p;

    for (p = *head; p; p = p->next)
        if (p == item)
            return 1;
    return 0;
}
