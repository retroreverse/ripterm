/* Apply the requested line settings to the port registers. */

extern int far toupper();
typedef struct {
    int info[2], line, control, status;  /* Info, Current line, Control, Operation status */
    unsigned low, high;  /* Low, High */
} Settings;

extern Settings far * far PortInfo();

/* Apply the requested line settings to the port registers. Called by ResetPortMode and
   SetPortMode. */
int far ParseLine(int port, long baud, char parity, int bits, int stops,
                  int dtr, int rts, int trigger)
{
    Settings far *settings;  /* Result from PortInfo */
    unsigned divisor;  /* Divisor */

    settings = PortInfo(port);
    if (!settings)
        return -2;
    if (baud != -1L) {
        if (baud <= 0)
            return -25;
        divisor = 115200L / baud;
        settings->high = divisor >> 8;
        settings->low = divisor & 255;
    }
    if (parity != -1) {
        settings->line &= -57;
        switch (toupper(parity)) {
        case 'O':
            settings->line |= 8;
            break;
        case 'E':
            settings->line |= 24;
            break;
        case 'S':
            settings->line |= 56;
            break;
        case 'M':
            settings->line |= 40;
            break;
        default:
            return -26;
        case 'N':
            break;
        }
    }
    if (bits != -1) {
        settings->line &= -4;
        switch (bits) {
        case 6:
            settings->line |= 1;
            break;
        case 7:
            settings->line |= 2;
            break;
        case 8:
            settings->line |= 3;
            break;
        default:
            return -27;
        case 5:
            break;
        }
    }
    if (stops != -1) {
        settings->line &= -5;
        if (stops == 2) {
            settings->line |= 4;
        } else {
            if (stops != 1) {
                return -28;
            }
        }
    }
    if (dtr != -1) {
        if (dtr) {
            settings->control |= 1;
        } else {
            settings->control &= -2;
        }
    }
    if (rts != -1) {
        if (rts) {
            settings->control |= 2;
        } else {
            settings->control &= -3;
        }
    }
    if (trigger != -1) {
        settings->control &= -225;
        switch (trigger) {
        case 1:
            settings->control |= 32;
            break;
        case 4:
            settings->control |= 96;
            break;
        case 8:
            settings->control |= 160;
            break;
        case 14:
            settings->control |= 224;
            break;
        default:
            return -7;
        case 0:
            break;
        }
    }
    return 0;
}
