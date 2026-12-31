/* Index key size. */

/* Handle key size in the index tree. */
int far IxKeySize(char far *index, char far *page, char far *key, int slot)
{
    if ((*(long far *)key) == (-1L)) {
        if (!(((int (far *)())(*(long far *)(index + 8)))((*(long far *)page),
            (*(int far *)(page + 4)), key + (*(int far *)(key + (slot << 3) +
            16)), (*(int far *)(key + (slot << 3) + 18))))) {
            return 1;
        }
        return 0;
    }
    if (!(((int (far *)())(*(long far *)(index + 8)))((*(long far *)page),
        (*(int far *)(page + 4)), key + (*(int far *)(key + (slot * 12) +
        16)), (*(int far *)(key + (slot * 12) + 18))))) {
        return 1;
    }
    return 0;
}
