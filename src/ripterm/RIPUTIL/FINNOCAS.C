/* Find a string without regard to case. */

extern int far toupper(int);

/* Find a string without regard to case. Calls toupper. */
char *far FindNoCase(char *text, char *key)
{
    int different;  /* Different */
    char *p, *q;

    if (text && key) {
        if (!*text && !*key)
            return text;
        while (*text) {
            different = 0;
            if (toupper(*text) == toupper(*key)) {
                p = text + 1;
                q = key + 1;
                while (*q) {
                    if (toupper(*p) != toupper(*q)) {
                        text++;
                        different = 1;
                        break;
                    }
                    p++;
                    q++;
                }
                if (!different)
                    return text;
            } else
                text++;
        }
    }
    return 0;
}
