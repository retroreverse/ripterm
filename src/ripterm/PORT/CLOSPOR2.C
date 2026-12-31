/* Call the close routine for each open port. */

extern char far *PortList;  /* Port list shared across routines */

/* Call the close routine for each open port. Called by ReleaseIrqs. */
void far ClosePorts(void)
{
    while (PortList) {
        ((int (far *)())(*(long far *)(PortList + 30)))(PortList);
    }
}
