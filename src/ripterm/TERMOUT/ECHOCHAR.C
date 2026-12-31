/* Echo char. */

extern char far *EscapeText;  /* Escape text shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char TextRows;  /* Text rows shared across routines */
extern int far AddHistoryText();
extern int far SuspendMouse();

/* Local call target for BCC. The object joiner resolves CaptureChar in its own module. */
int far CaptureChar() { }
/* Local call target for BCC. The object joiner resolves DrawChar in its own module. */
int far DrawChar(char ch) { }

/* Handle echo character. Uses SuspendMouse and DrawChar. */
void far EchoChar(unsigned char ch)
{
    SuspendMouse();
    if (TextCols <= 0 || TextRows <= 0) {
        CaptureChar(ch);
        AddHistoryText(ch);
        return;
    }
    CaptureChar(ch);
    AddHistoryText(ch);
    (*(char far *)EscapeText) = 0;
    DrawChar(ch);
}
