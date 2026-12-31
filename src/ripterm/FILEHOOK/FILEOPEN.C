/* File open. */

extern int far fopen();

/* Open file. Calls fopen. */
void far FileOpen(int context, int path, long mode, long source)
{
    fopen(mode, source);
}
