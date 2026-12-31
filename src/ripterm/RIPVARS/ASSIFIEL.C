/* Replace a field with the trimmed reply. */

extern char AssignFieldData[];  /* Referenced by AssignField */
extern int far farfree();
extern int far strcpy();
extern int far stricmp();
extern int far strlen();
extern char far *GetMemory();
extern int far KeyClick();
extern int far TrimRight();
extern int far TrimLeft();

/* Replace a field with the trimmed reply. Uses TrimRight and KeyClick. */
void far AssignField(char far **field, char far *volatile reply)
{
    if (!reply || !*reply)
        return;

    TrimRight(reply);
    TrimLeft(reply);
    if (!stricmp(reply, AssignFieldData)) {
        if (*field) {
            farfree(*field);
            *field = 0L;
        }
    } else {
        if (*field) {
            farfree(*field);
            *field = 0L;
        }
        if (!(*field = GetMemory(strlen(reply) + 1))) {
            KeyClick();
        } else {
            strcpy(*field, reply);
        }
    }
}
