/* Test for characters that require a ZDLE prefix. */

/* Test for characters that require a ZDLE prefix. Called by ZPutBinary. */
int far ZQuote(char far *transfer, unsigned char ch)
{
    switch (ch) {
    case 13:
    case 16:
    case 17:
    case 19:
    case 24:
    case 141:
    case 144:
    case 145:
    case 147:
        (*(char far *)transfer) = 24;
        (*(int *)(char *)&transfer)++;
        (*(char far *)transfer) = ch ^ 64;
        return 2;
    }
    (*(char far *)transfer) = ch;
    return 1;
}
