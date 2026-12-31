/* ANSI escape sequences and text attributes. */

char AnsiParams[10] = {0};  /* Referenced by DoEscape */
typedef struct {
    char unused[30];                        /* ink starts at SGR 30 */
    char ink[8];                            /* EGA colors in ANSI order */
} AnsiPalette;

AnsiPalette AnsiColors = { {0}, {0, 4, 2, 6, 1, 5, 3, 7} };  /* Referenced by DoEscape */
char RipId[15] = "RIPSCRIP015410";  /* Referenced by DoEscape */
char StatusReply[5] = "\033[0n";  /* Referenced by DoEscape */
char CursorReply[9] = "\033[%d;%dR";  /* Referenced by DoEscape */
char DeviceReply[14] = "\033[?6;128;1;2c";  /* Referenced by DoEscape */
char AnsiReply[12] = "\033[?6;128;1c";  /* Referenced by DoEscape */
char QueryReply[8] = "\033[?\14013n";  /* Referenced by DoEscape */
char TypeReply[7] = "\033[?6c";  /* Referenced by DoEscape */
