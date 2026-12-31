/* Error port. */

extern char BadPort[];  /* Referenced by ErrorPort */
extern int BadPortNo;  /* Referenced by ErrorPort */
extern long BadPortError;  /* Referenced by ErrorPort */

/* Local call target for BCC. The object joiner resolves LinkPort in its own module. */
int far LinkPort() { }

/* Error port. Return BadPort. */
long far ErrorPort(void)
{
    LinkPort(BadPort);
    BadPortNo = -1;
    (*(long *)BadPort) = 0L;
    BadPortError = -5L;
    return BadPort;
}
