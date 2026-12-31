/* Error port. */

extern char BadPort[];
extern int BadPortNo;
extern long BadPortError;

int far LinkPort() { }

long far ErrorPort(void)
{
    LinkPort(BadPort);
    BadPortNo = -1;
    (*(long *)BadPort) = 0L;
    BadPortError = -5L;
    return BadPort;
}
