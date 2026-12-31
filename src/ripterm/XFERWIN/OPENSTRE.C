/* Open stream. */

extern int far fopen();

/* Open stream. Calls fopen. */
void far OpenStream(long transfer, long path, long mode)
{
    if (transfer) ;
    fopen(path, mode);
}
