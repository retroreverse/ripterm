/* Read the script name following a dollar sign and greater sign. */

#include <ctype.h>
#include <string.h>

extern int VarValue2;  /* Shared by NextToken and ParseVar */
extern char VarBuf[], VarBuf2[];  /* Used together in NextToken */

extern void far ScriptName();

/* Read the script name following a dollar sign and greater sign. Called by SendGroup and
   ExpandHost. */
int far NextToken(char far *text, char far **name)
{
    int i;
    char far *end;  /* Result from strchr */
    char far *buffer;  /* Local copy of VarBuf2 */

    if (VarValue2)
        buffer = VarBuf2;
    else
        buffer = VarBuf;
    VarValue2 = !VarValue2;
    *name = buffer;
    *buffer = 0;
    if (text[0] == '$' && text[1] == '>') {
        text += 2;
        if (!(end = strchr(text, '$')))
            return 0;
        if (end <= text)
            return 0;
        if (end - text > 19)
            return 0;
        for (i = 0; i < end - text; i++) {
            if ((!i && !isalpha(text[i])) || text[i] == '<' ||
                text[i] == '>' || text[i] == '|' || text[i] == '+' ||
                text[i] == '\\' || text[i] == ':' || text[i] == '[' ||
                text[i] == ']' || text[i] == '*' || text[i] == ';')
                return 0;
        }
        *end = 0;
        strcpy(buffer, text);
        *end = '$';
        ScriptName(buffer);
        return 1;
    }
    return 0;
}
