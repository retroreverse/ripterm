/* Rotating string buffers. */

char FormatBuf[320];                        /* four strings of 80 characters */
char FormatSlot[6] = {0};                   /* next string in the ring */
