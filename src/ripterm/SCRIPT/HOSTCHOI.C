/* Display the host choices and send the selected reply. */

#include <dos.h>
#include <mem.h>
#include <string.h>

typedef struct {
    char info[26];
    int (far *send)();
} Port;

extern unsigned ComPort, ComPortSeg;
extern char *FieldList[];
extern char ScriptTxtChooseOneFollowing[], ScriptTxtText[], ScriptTxtText2[];
extern int far AllocFields(void), far Choose();
extern void far FreeFields(void), far CopyField(int, char *);
extern char *far SkipField(char *);

int far HostChoice(char *text, char **next, int pause)
{
    int required = 0;
    char *after, *start, *sep, *end, *label;
    int length[20];
    char prompt[62], *reply[20];
    int count = 0, choice;

    if (!text || !*text)
        return 0;
    if (*text != '(' || text[1] != '(')
        return 0;
    strcpy(prompt, ScriptTxtChooseOneFollowing);
    if (!(end = strstr(text + 2, ScriptTxtText)) || !AllocFields())
        return 0;
    text += 2;
    after = end + 2;
    if (*text == '*') {
        text++;
        required = 1;
    }
    if (start = strstr(text, ScriptTxtText2)) {
        if ((choice = start - text) > 0) {
            if (choice > 60)
                choice = 60;
            setmem(prompt, 61, 0);
            strncpy(prompt, text, choice);
        }
        start += 2;
    } else
        start = text;
    while (start < after && count < 20) {
        if (!(sep = SkipField(start))) {
            reply[count] = start;
            length[count] = end - start;
            *end = 0;
            CopyField(count, start);
            *end = ')';
            start = after;
            count++;
            break;
        }
        if (*sep == ',') {
            reply[count] = start;
            length[count] = sep - start;
            *sep = 0;
            CopyField(count, start);
            *sep = ',';
            start = sep + 1;
            count++;
        } else {
            reply[count] = start;
            length[count] = sep - start;
            label = sep + 1;
            if (!(sep = SkipField(sep + 1))) {
                *end = 0;
                CopyField(count, label);
                *end = ')';
                count++;
                break;
            }
            if (*sep == ',') {
                *sep = 0;
                CopyField(count, label);
                *sep = ',';
                count++;
            } else {
                FreeFields();
                return 0;
            }
            start = sep + 1;
        }
    }
    do {
        choice = Choose(-2, -2, count, FieldList, prompt, -1, -1);
        if (choice >= 0) {
            start = reply[choice];
            for (count = 0; count < length[choice]; count++) {
                if (start[count] != '~' && start[count] != '_') {
                    if ((*(Port **)&ComPort)->send(ComPort, ComPortSeg,
                                                  start[count]) < 0)
                        break;
                    delay(pause);
                }
            }
            break;
        }
    } while (required);
    *next = after;
    FreeFields();
    return 1;
}
