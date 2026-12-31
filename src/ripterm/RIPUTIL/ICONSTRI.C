/* Allow for four color planes and the icon header. */

int far IconStride(int rows, int far *image)
{
    int width, groups;

    width = *image + 1;
    if (!(width % 8))
        groups = width >> 3;
    else
        groups = (width >> 3) + 1;
    return (groups << 2) * rows + 6;
}
