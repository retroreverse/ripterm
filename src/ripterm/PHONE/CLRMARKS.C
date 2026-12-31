/* Clear marks. */

extern int far ShowMarks();

int far CountMarked() { }
int far PaintMarks() { }

void far ClearMarks(long entry)
{
    if (CountMarked()) {
        PaintMarks(entry);
        ShowMarks(entry, 0);
    }
}
