/* Build an ATS command with the register and value. */

extern char HayesTxtAts[];
extern char HayesTxtEqual[];
extern int far strcat();
extern int far strcpy();
extern int far AtCommand();

int far AppendNumber() { }

int far SetRegister(long port, int reg, int value)
{
    int result;
    char buf[12];

    strcpy(buf, HayesTxtAts);
    AppendNumber(buf, reg);
    strcat(buf, HayesTxtEqual);
    AppendNumber(buf, value);
    result = AtCommand(port, buf);
    if (result >= 0) {
        return 0;
    }
    return result;
}
