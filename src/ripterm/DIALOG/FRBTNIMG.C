/* Free button image. */

extern long ButtonImage;
extern int far farfree();

void far FreeButtonImage(void)
{
    if (ButtonImage) {
        farfree(ButtonImage);
        ButtonImage = 0L;
    }
}
