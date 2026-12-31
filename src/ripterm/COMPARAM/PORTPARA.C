/* Port param. */

extern long far PortInfo();

/* Determine the port parameter. Calls PortInfo. */
int far PortParam(int number, char far *baud, char far *parity, char far
    *bits, char far *stops, char far *flags, char far *mask, char far *irq)
{
    int value;
    char far *info;  /* Result from PortInfo */

    info = (char far *)PortInfo(number);
    if (!info) {
        return -2;
    }
    if (baud) {
        value = (*(int far *)(info + 12));
        value <<= 8;
        value += (*(int far *)(info + 10));
        if (!value) {
            (*(long far *)baud) = -1L;
        } else {
            (*(long far *)baud) = (115200L / ((long)(unsigned)value));
        }
    }
    if (parity) {
        switch ((*(int far *)(info + 4)) & 56) {
        case 0:
            (*(char far *)parity) = 78;
            break;
        case 8:
            (*(char far *)parity) = 79;
            break;
        case 24:
            (*(char far *)parity) = 69;
            break;
        case 40:
            (*(char far *)parity) = 77;
            break;
        case 56:
            (*(char far *)parity) = 83;
            break;
        default:
            (*(char far *)parity) = 63;
            break;
        }
    }
    if (bits) {
        (*(int far *)bits) = ((*(int far *)(info + 4)) & 3) + 5;
    }
    if (stops) {
        (*(int far *)stops) = ((*(int far *)(info + 4)) & 4 ? 2 : 1);
    }
    if (flags) {
        (*(int far *)flags) = (((*(int far *)(info + 6)) & 1) != 0);
    }
    if (mask) {
        (*(int far *)mask) = (((*(int far *)(info + 6)) & 2) != 0);
    }
    if (irq) {
        switch ((*(int far *)(info + 6)) & 224) {
        case 224:
            (*(int far *)irq) = 14;
            break;
        case 160:
            (*(int far *)irq) = 9;
            break;
        case 96:
            (*(int far *)irq) = 4;
            break;
        case 32:
            (*(int far *)irq) = 1;
            break;
        default:
            (*(int far *)irq) = 0;
            break;
        }
    }
    return 0;
}
