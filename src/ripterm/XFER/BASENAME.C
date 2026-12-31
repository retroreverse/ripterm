/* Base name. */

extern long far strrchr();

long far BaseName(long path)
{
    char far *ptr;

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
