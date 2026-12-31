/* Check digits. */

/* Local call target for BCC. The object joiner resolves IsDigit36 in its own module. */
int far IsDigit36(char ch) { }

/* Check digits. Calls IsDigit36. */
long far CheckDigits(char far *text)
{
    int i;
    char far *ptr;

    for (; text && (*(char far *)text) != 0; (*(int *)(char *)&text)++) {
        if ((*(char far *)text) == 91) {
            if ((*(char far *)(text + 1)) == 93) {
                return text;
            }
            if (IsDigit36((*(char far *)(text + 1))) && (*(char far *)(text +
                2)) == 58 && (*(char far *)(text + 3)) == 93) {
                return text;
            }
            if (IsDigit36((*(char far *)(text + 1)))) {
                ptr = text + 1;
                i = 0;
                do {
                    if (!(IsDigit36((*(char far *)(ptr + i))))) {
                        if ((*(char far *)(ptr + i)) != 93) {
                            break;
                        }
                        return text;
                    }
                    i++;
                } while (i < 36);
            }
        }
    }
    return 0L;
}
