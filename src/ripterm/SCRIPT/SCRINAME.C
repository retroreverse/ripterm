/* Script name. */

extern char ScriptList[];
extern char ScriptTxtDot[];
extern char ScriptTxtRip[];
extern int far farfree();
extern int far setmem(char far *, int, char);
extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern int far strncpy();
extern long far strstr();
extern int far strupr();
extern long far GetMemory();
extern long far ListAdd();

int far ScriptName(long path)
{
    long length;
    char buf[32];

    setmem(buf, 31, (char)0);
    strncpy(buf, path, 30);
    strupr(buf);
    if (!(strstr(buf, ScriptTxtDot))) {
        strcat(buf, ScriptTxtRip);
    }
    if (!(length = GetMemory((strlen(buf)) + 1))) {
        return 0;
    }
    strcpy(length, buf);
    if (!(ListAdd(ScriptList, length))) {
        farfree(length);
        return 0;
    }
    return 1;
}
