/* Modem option. */

extern int far strcpy();
extern int far AtCommand();

int far AppendNumber() { }

int far ModemOption(long port, long command, int value)
{
    int result;
    char buf[40];

    strcpy(buf, command);
    AppendNumber(buf, value);
    result = AtCommand(port, buf);
    if (result >= 0) {
        return 0;
    }
    return result;
}
