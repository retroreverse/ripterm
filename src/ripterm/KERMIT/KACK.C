/* Kermit ack. */

extern char KEmpty[];  /* K empty shared across routines */
extern int far KPutPacket(char far *, char, int, char far *);

/* Handle the Kermit acknowledgment step. Calls KPutPacket. */
int far KAck(char far *transfer)
{
    if (!(KPutPacket(transfer, (char)89, 0, KEmpty))) {
        return 0;
    }
    (*(long far *)(transfer + 8)) += 1L;
    return 1;
}
