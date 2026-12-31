/* Mark a list of phone book entries or ranges. */

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <mem.h>

extern char ButtonImagePart5[], Marked[], PhoneRowState[][56];  /* Used together in MarkRange */
extern char PhoneTxtSelectWhichEntries[], PhoneTxtYouCannotMarkEntri[];  /* Used together in MarkRange */
extern char PhoneTxtEnterNumbersFrom11[];  /* Display text for MarkRange */
extern int far Prompt();
extern void far TrimRight(), far TrimLeft(), far SwapInt();
extern void far Message(), far PositionEntry();

/* Mark a list of phone book entries or ranges. Uses Prompt and PositionEntry. */
void far MarkRange(void *book)
{
    char *p;
    int first, last, invert = 0;  /* Result from atol, Invert */
    char input[62], marks[100];  /* Passed to strupr, Passed to setmem */
    register int i, dashes;  /* Dashes */

    input[0] = 0;
prompt:
    setmem(marks, 100, 0);
    if (!Prompt(50, 40, input, 60, PhoneTxtSelectWhichEntries,
                (unsigned)ButtonImagePart5))
        return;
    strupr(input);
    TrimRight(input);
    TrimLeft(input);
    if (!strlen(input))
        return;

    p = input;
    i = 0;
    dashes = 0;
    if (*p == '+') {
        p++;
        movmem(Marked, marks, 100);
        if (*p == '!') {
            invert = 1;
            p++;
        }
    } else if (*p == '!') {
        invert = 1;
        p++;
        if (*p == '+') {
            p++;
            movmem(Marked, marks, 100);
        }
    }
    while (*p) {
        if (!isdigit(*p) && *p != '-' && *p != ' ' && *p != ';' &&
            *p != '/' && *p != '\\' && *p != ',') {
            Message(529, PhoneTxtYouCannotMarkEntri);
            goto prompt;
        }
        if (isdigit(*p))
            i++;
        else if (*p == '-')
            dashes++;
        p++;
    }
    if (!i && !dashes) {
        Message(529, PhoneTxtYouCannotMarkEntri);
        goto prompt;
    }

    p = input;
    while (*p) {
        if (isdigit(*p)) {
            first = atol(p);
            if (first < 1 || first > 100)
                goto rangeError;
            while (*p && isdigit(*p))
                p++;
            if (*p == '-') {
                p++;
                if (isdigit(*p))
                    last = atol(p);
                else
                    last = 100;
                if (last < 1 || first > 100)
                    goto rangeError;
                while (*p && isdigit(*p))
                    p++;
                if (last < first)
                    SwapInt(&last, &first);
                for (i = first - 1; i < last; i++)
                    marks[i] = 1;
            } else
                marks[first - 1] = 1;
        } else if (*p == '-') {
            p++;
            if (isdigit(*p)) {
                first = 1;
                last = atol(p);
                while (*p && isdigit(*p))
                    p++;
                if (last < 1 || last > 100) {
rangeError:
                    Message(530, PhoneTxtEnterNumbersFrom11);
                    goto prompt;
                }
            } else {
                first = 1;
                last = 100;
            }
            if (last < first)
                SwapInt(&first, &last);
            for (i = first - 1; i < last; i++)
                marks[i] = 1;
        } else
            p++;
    }
    if (invert)
        for (i = 0; i < 100; i++)
            marks[i] = !marks[i];
    movmem(marks, Marked, 100);
    for (i = 0; i < 10; i++)
        PhoneRowState[i][0] = 0;
    PositionEntry(book);
}
