/* Kermit init ack. */

extern int far KPutPacket(char far *, char, int, char far *);
extern int far KInitParams();

/* Handle the Kermit initialize acknowledgment step. Calls KInitParams and KPutPacket. */
int far KInitAck(char far *transfer)
{
    char params[10];  /* Parameters */
    int length;  /* Result from KInitParams */

    length = KInitParams(transfer, params);
    if (!(KPutPacket(transfer, (char)89, length, params))) {
        return 0;
    }
    (*(long far *)(transfer + 8)) += 1L;
    return 1;
}
