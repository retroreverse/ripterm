/* Echo char. */

extern char far *EscapeText;
extern char TextCols;
extern char TextRows;
extern int far AddHistoryText();
extern int far SuspendMouse();

int far CaptureChar() { }
int far DrawChar(char ch) { }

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
