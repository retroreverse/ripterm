/* Clear marks. */

extern int far ShowMarks();

/* Local call target for BCC. The object joiner resolves CountMarked in its own module. */
int far CountMarked() { }
/* Local call target for BCC. The object joiner resolves PaintMarks in its own module. */
int far PaintMarks() { }

/* Clear marks. Uses CountMarked and ShowMarks. */
void far ClearMarks(long entry)
{
    if (CountMarked()) {
        PaintMarks(entry);
        ShowMarks(entry, 0);
    }
}
