/* Kermit ack. */

extern char KEmpty[];
extern int far KPutPacket(char far *, char, int, char far *);

int far KAck(char far *transfer)
{
    if (!(KPutPacket(transfer, (char)89, 0, KEmpty))) {
        return 0;
    }
    (*(long far *)(transfer + 8)) += 1L;
    return 1;
}
