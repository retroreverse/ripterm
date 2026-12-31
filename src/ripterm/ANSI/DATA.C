/* ANSI escape sequences and text attributes. */

char AnsiParams[10] = {0};
typedef struct {
    char unused[30];                        /* ink starts at SGR 30 */
    char ink[8];                            /* EGA colors in ANSI order */
} AnsiPalette;

AnsiPalette AnsiColors = { {0}, {0, 4, 2, 6, 1, 5, 3, 7} };
char RipId[15] = "RIPSCRIP015410";
char StatusReply[5] = "\033[0n";
char CursorReply[9] = "\033[%d;%dR";
char DeviceReply[14] = "\033[?6;128;1;2c";
char AnsiReply[12] = "\033[?6;128;1c";
char QueryReply[8] = "\033[?\14013n";
char TypeReply[7] = "\033[?6c";
