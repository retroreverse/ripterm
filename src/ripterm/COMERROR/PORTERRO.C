/* Check a communications error or modem status flag. */

typedef struct {
    unsigned bit0 : 1;  /* Packed 1-bit field */
    unsigned bit1 : 1;  /* Packed 1-bit field */
    unsigned bit2 : 1;  /* Packed 1-bit field */
    unsigned bit3 : 1;  /* Packed 1-bit field */
    unsigned bit4 : 1;  /* Packed 1-bit field */
    unsigned bit5 : 1;  /* Packed 1-bit field */
    unsigned bit6 : 1;  /* Packed 1-bit field */
    unsigned bit7 : 1;  /* Packed 1-bit field */
} Flags;

extern int ComError;  /* Shared by PortError and PortInfo */
extern char far *PortInfo();

#define FLAG(n) (((Flags far *)(info + 58))->bit##n)
#define MASK(n) (((Flags far *)(info + 59))->bit##n)
#define STATE(n) (((Flags far *)(info + 60))->bit##n)
#define EVENT(n) (((Flags far *)(info + 61))->bit##n)
#define STATUS (*(unsigned far *)(info + 20))

/* Check a communications error or modem status flag. Calls PortInfo. */
int far PortError(int port, int error)
{
    char far *info;  /* Result from PortInfo */

    if (!(info = PortInfo(port)))
        return ComError;
    switch (error) {
    case 1:
        return FLAG(0) ? 1 : 0;
    case 2:
        return FLAG(1) ? 1 : 0;
    case 3:
        return FLAG(2) ? 1 : 0;
    case 4:
        return FLAG(3) ? 1 : 0;
    case 5:
        return FLAG(4) ? 1 : 0;
    case 6:
        return FLAG(5) ? 1 : 0;
    case 7:
        return FLAG(6) ? 1 : 0;
    case 8:
        return FLAG(7) ? 1 : 0;
    case 9:
        if (!STATE(0) || MASK(2) || MASK(3) || MASK(4))
            return 0;
        else
            return 1;
    case 10:
        return STATE(1) ? 1 : 0;
    case 11:
        if (STATE(6))
            return 1;
        return 0;
    case 12:
        if (STATE(5))
            return 1;
        return 0;
    case 13:
        if (STATE(7))
            return 1;
        return 0;
    case 14:
        if (EVENT(0))
            return 1;
        return 0;
    case 15:
        if (EVENT(1))
            return 1;
        return 0;
    case 16:
        if (EVENT(2))
            return 1;
        return 0;
    case 17:
        return STATUS & 0x1000 ? 1 : 0;
    case 18:
        return STATUS & 0x2000 ? 1 : 0;
    case 19:
        return STATUS & 0x8000 ? 1 : 0;
    case 20:
        return STATUS & 4 ? 1 : 0;
    case 21:
        return *(int far *)(info + 66) ? 1 : 0;
    case 22:
        return EVENT(7) && MASK(2) ? 1 : 0;
    case 23:
        return STATE(5) && MASK(3) ? 1 : 0;
    case 24:
        return EVENT(3) ? 1 : 0;
    default:
        return -7;
    }
    return 0;
}
