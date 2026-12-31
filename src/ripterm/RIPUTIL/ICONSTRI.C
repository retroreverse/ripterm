/* Allow for four color planes and the icon header. */

/* Allow for four color planes and the icon header. Called by ReadIcon. */
int far IconStride(int rows, int far *image)
{
    int width, groups;  /* Horizontal extent, Groups */

    width = *image + 1;
    if (!(width % 8))
        groups = width >> 3;
    else
        groups = (width >> 3) + 1;
    return (groups << 2) * rows + 6;
}
