/* File open. */

extern int far fopen();

void far FileOpen(int context, int path, long mode, long source)
{
    fopen(mode, source);
}
