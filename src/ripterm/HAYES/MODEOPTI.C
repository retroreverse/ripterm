/* Modem option. */

extern int far strcpy();
extern int far AtCommand();

/* Local call target for BCC. The object joiner resolves AppendNumber in its own module. */
int far AppendNumber() { }

/* Determine the modem option. Calls AppendNumber and AtCommand. */
int far ModemOption(long port, long command, int value)
{
    int result;  /* Result from AtCommand */
    char buf[40];  /* Passed to strcpy */

    strcpy(buf, command);
    AppendNumber(buf, value);
    result = AtCommand(port, buf);
    if (result >= 0) {
        return 0;
    }
    return result;
}
