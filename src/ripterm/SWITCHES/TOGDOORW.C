/* Toggle doorway. */

extern char Doorway;  /* Doorway shared across routines */
extern char far *Setup;  /* Setup shared across routines */
extern char ToggleDoorwayFlag[];  /* Referenced by ToggleDoorway */
extern char SwitchesFmtDoorwayModeNowSac[];  /* Format template for ToggleDoorway */
extern char SwitchesTxtText[];  /* Display text for ToggleDoorway */
extern int far Message();

/* Toggle doorway. Calls Message. */
void far ToggleDoorway(void)
{
    (*(int far *)(Setup + 32)) = (char)(Doorway = (char)(!Doorway));
    Message(-1, SwitchesFmtDoorwayModeNowSac, (Doorway != 0 ?
        ToggleDoorwayFlag : SwitchesTxtText));
}
