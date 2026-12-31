/* Build an ATS command with the register and value. */

extern char HayesTxtAts[];  /* Display text for SetRegister */
extern char HayesTxtEqual[];  /* Display text for SetRegister */
extern int far strcat();
extern int far strcpy();
extern int far AtCommand();

/* Local call target for BCC. The object joiner resolves AppendNumber in its own module. */
int far AppendNumber() { }

/* Build an ATS command with the register and value. Calls AppendNumber and AtCommand. */
int far SetRegister(long port, int reg, int value)
{
    int result;  /* Result from AtCommand */
    char buf[12];  /* Passed to strcpy */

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
