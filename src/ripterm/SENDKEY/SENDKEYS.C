/* Send keys. */

extern unsigned far strlen();
extern unsigned far SendChar(char);

/* Send keys. Calls SendChar. */
void far SendKeys(char far *text)
{
    int i;

    i = 0;
    while (((unsigned)(strlen(text))) > ((unsigned)i)) {
        SendChar((*(char far *)(text + i)));
        i++;
    }
}
