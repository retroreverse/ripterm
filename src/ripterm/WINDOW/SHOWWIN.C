/* Show window. */

extern int far bar();
extern int far line();
extern int far rectangle();
extern int far setcolor();
extern int far setfillstyle();
extern int far RaiseEdge();
extern int far ZoomBox();
extern int far RaisedCorners();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far SavePanes();

/* Show window. Uses HideMouse and ShowMouse. */
void far ShowWindow(char far *window)
{
    int value;
    int temp;
    int temp2;
    int temp3;

    value = ((temp = (*(int far *)window)) + (*(int far *)(window + 4))) - 1;
    temp3 = ((temp2 = (*(int far *)(window + 2))) + (*(int far *)(window +
        6))) - 1;
    HideMouse();
    if (!((*(int far *)(window + 60)) & 2)) {
        SavePanes(window);
    }
    GetMouse(window + 56, window + 58);
    if ((*(int far *)(window + 60)) & 1) {
        ZoomBox((*(long far *)(window + 56)), (*(long far *)(window + 56)),
            (*(long far *)window), value, temp3, 1);
    }
    setfillstyle(1, (*(int far *)(window + 10)));
    bar(temp, temp2, value, temp3);
    if ((*(int far *)(window + 60)) & 8) {
        if ((*(int far *)(window + 60)) & 4) {
            RaiseEdge(temp + 9, temp2 + 7, value - 9, temp3 - 7, 7, 6);
        } else {
            RaiseEdge(temp + 7, temp2 + 6, value - 7, temp3 - 6, 7, 6);
        }
        if ((*(int far *)(window + 60)) & 32) {
            RaisedCorners((*(int far *)window) + 18, (*(int far *)(window +
                2)) + 13, ((*(int far *)window) + (*(int far *)(window + 4)))
                - 18, ((*(int far *)(window + 2)) + (*(int far *)(window +
                6))) - 14);
        }
    } else {
        if ((*(int far *)(window + 60)) & 32) {
            RaisedCorners((*(int far *)window) + 10, (*(int far *)(window +
                2)) + 7, ((*(int far *)window) + (*(int far *)(window + 4)))
                - 11, ((*(int far *)(window + 2)) + (*(int far *)(window +
                6))) - 8);
        }
    }
    if ((*(int far *)(window + 60)) & 4) {
        setcolor(0);
        rectangle(temp, temp2, value, temp3);
        line(temp + 1, temp2, temp + 1, temp3);
        line(value - 1, temp2, value - 1, temp3);
    }
    ShowMouse();
}
