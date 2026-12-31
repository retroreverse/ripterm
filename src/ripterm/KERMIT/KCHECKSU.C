/* Fold a Kermit packet sum down to six bits. */

/* Fold a Kermit packet sum down to six bits. Called by KGetPacket and KPutPacket. */
int far KChecksum(char far *packet)
{
    unsigned sum = 0, check;  /* Sum */

    while (*packet) {
        sum += *packet;
        packet++;
    }
    check = sum & 0xc0;
    check >>= 6;
    check += sum;
    check &= 63;
    return check;
}
