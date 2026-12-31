/* End escape. */

extern char far *EscapeText;  /* Escape text shared across routines */
extern int EscapeLen;  /* Escape length shared across routines */

/* End escape. Called by DoEscape. */
void far EndEscape(int cancel)
{
    if (cancel) ;
    (*(char far *)EscapeText) = 0;
    EscapeLen = 0;
}
