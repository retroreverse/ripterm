/* Tone time. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Handle tone time. Calls SetRegister. */
void far ToneTime(long port, int value)
{
    SetRegister(port, 11, value);
}
