/* Unlink an item and clear its forward link. */

typedef struct link {
    struct link far *next;  /* Link to the next entry */
} Link;

/* Unlink an item and clear its forward link. */
int far ChainRemove(Link far **head, Link far *item)
{
    Link far *p;

    if (*head == item) {
        *head = item->next;
        item->next = 0;
        return 1;
    }
    for (p = *head; p; p = p->next) {
        if (p->next && p->next == item) {
            p->next = item->next;
            item->next = 0;
            return 1;
        }
    }
    return 0;
}
