/* Toggle doorway. */

extern char Doorway;
extern char far *Setup;
extern char ToggleDoorwayFlag[];
extern char SwitchesFmtDoorwayModeNowSac[];
extern char SwitchesTxtText[];
extern int far Message();

void far ToggleDoorway(void)
{
    (*(int far *)(Setup + 32)) = (char)(Doorway = (char)(!Doorway));
    Message(-1, SwitchesFmtDoorwayModeNowSac, (Doorway != 0 ?
        ToggleDoorwayFlag : SwitchesTxtText));
}
