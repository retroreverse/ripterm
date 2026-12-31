/* Fold a Kermit packet sum down to six bits. */

int far KChecksum(char far *packet)
{
    unsigned sum = 0, check;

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
