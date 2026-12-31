/* Macro text. */

extern char MacroLabel1Ptr[];
extern int far strcpy();
extern int far TrimRight();
extern int far TrimLeft();

int far MacroText(int macro)
{
    char buf[128];

    strcpy(buf, (*(long *)&MacroLabel1Ptr[macro * 56]));
    TrimLeft(buf);
    TrimRight(buf);
    if (!(*(signed char *)buf)) {
        return 1;
    }
    return 0;
}
