/* Exchange integers. */

/* Swap int. */
void far SwapInt(char far *left, char far *right)
{
    int temp;

    temp = (*(int far *)left);
    (*(int far *)left) = (*(int far *)right);
    (*(int far *)right) = temp;
}
