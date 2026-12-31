/* Call the close routine for each open port. */

extern char far *PortList;

void far ClosePorts(void)
{
    while (PortList) {
        ((int (far *)())(*(long far *)(PortList + 30)))(PortList);
    }
}
