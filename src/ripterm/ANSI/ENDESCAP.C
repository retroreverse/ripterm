/* End escape. */

extern char far *EscapeText;
extern int EscapeLen;

void far EndEscape(int cancel)
{
    if (cancel) ;
    (*(char far *)EscapeText) = 0;
    EscapeLen = 0;
}
