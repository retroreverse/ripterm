/* Decode a bracketed list of button numbers. */

#include <string.h>

int IsDigit36(char ch) { }
int Digit36(char ch) { }

int ReadBase36(char *text, int *buttons, char **tail)
{
    char *digits;
    int i, count;

    for (i = 0; i < 36; i++)
        buttons[i] = 0;
    *tail = text;
    for (; text && *text; text++) {
        if (*text == '[') {
            if (text[1] == ']') {
                count = 0;
                *tail = text + 2;
                return count;
            }
            if (IsDigit36(text[1]) && text[2] == ':' && text[3] == ']') {
                count = (Digit36(text[1]) + 1) * -1;
                *tail = text + 4;
                return count;
            }
            if (IsDigit36(text[1])) {
                digits = text + 1;
                for (i = 0; i < 36; i++) {
                    if (IsDigit36(digits[i]))
                        buttons[i] = Digit36(digits[i]);
                    else if (digits[i] == ']') {
                        *tail = digits + i + 1;
                        return i;
                    } else
                        break;
                }
            }
        }
    }
    return 0;
}
