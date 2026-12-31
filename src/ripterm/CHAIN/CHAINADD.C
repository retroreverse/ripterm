/* Chain add. */

/* Add chain. */
void far ChainAdd(char far *head, char far *item)
{
    (*(long far *)item) = (*(long far *)head);
    (*(long far *)head) = (*(long *)&item);
}
