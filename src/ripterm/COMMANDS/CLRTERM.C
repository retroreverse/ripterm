/* Clear the graphics window and restore the full screen. */

#include <graphics.h>

extern int ViewLeft, ViewTop, ViewRight, ViewBottom;  /* Used together in AutoZmodem */
extern int GraphLeft, GraphTop, GraphRight, GraphBottom;  /* Used together in ClearTerminal */
extern int MaxX, MaxY;  /* Used together in AsciiStatus */
extern void far HideMouse(void), far ShowMouse(void);
extern void far DrawStatus(void), far BlinkCaret(void);

/* Clear the graphics window and restore the full screen. Uses HideMouse and ShowMouse. */
void far ClearTerminal(void)
{
    HideMouse();
    if (ViewBottom != GraphBottom || ViewTop != GraphTop ||
        ViewLeft != GraphLeft || ViewRight != GraphRight)
        setviewport(ViewLeft = GraphLeft, ViewTop = GraphTop,
                    ViewRight = GraphRight, ViewBottom = GraphBottom, 1);
    clearviewport();
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX)
        setviewport(ViewLeft = 0, ViewTop = 0,
                    ViewRight = MaxX, ViewBottom = MaxY, 1);
    DrawStatus();
    BlinkCaret();
    ShowMouse();
}
