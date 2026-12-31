/* Read a variable name between dollar signs. */

#include <ctype.h>
#include <string.h>

extern int VarValue2;  /* Shared by NextToken and ParseVar */
extern char VarBuf[], VarBuf2[];  /* Used together in NextToken */

/* Read a variable name between dollar signs. Uses strchr and strupr. */
int far ParseVar(char far *text, char far **name)
{
    int i;
    char far *end;  /* Result from strchr */
    char far *buffer;  /* Local copy of VarBuf2 */

    if (VarValue2)
        buffer = VarBuf2;
    else
        buffer = VarBuf;
    VarValue2 = !VarValue2;
    *buffer = 0;
    *name = buffer;
    if (*text == '$') {
        text++;
        if (!(end = strchr(text, '$')))
            return 0;
        if (end <= text)
            return 0;
        if (end - text > 19)
            return 0;
        for (i = 0; i < end - text; i++) {
            if ((!i && !isalpha(text[i])) ||
                (!isalnum(text[i]) && text[i] != '_'))
                return 0;
        }
        *end = 0;
        strcpy(buffer, text);
        *end = '$';
        strupr(buffer);
        return 1;
    }
    return 0;
}
