/* Base name. */

extern long far strrchr();

/* Determine the base name. Calls strrchr. */
long far BaseName(long path)
{
    char far *ptr;  /* Result from strrchr */

    ptr = (char far *)strrchr(path, 92);
    if (ptr) {
        return ptr + 1;
    }
    ptr = (char far *)strrchr(path, 58);
    if (ptr) {
        return ptr + 1;
    }
    return path;
}
