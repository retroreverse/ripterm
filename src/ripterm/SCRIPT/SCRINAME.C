/* Script name. */

extern char ScriptList[];  /* Referenced by ScriptName */
extern char ScriptTxtDot[];  /* Display text for ScriptName */
extern char ScriptTxtRip[];  /* Display text for ScriptName */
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

/* Handle the script name operation. Calls GetMemory and ListAdd. */
int far ScriptName(long path)
{
    long length;  /* Result from GetMemory */
    char buf[32];  /* Passed to setmem */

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
