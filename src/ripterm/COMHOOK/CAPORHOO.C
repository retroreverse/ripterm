/* Look up a serial driver result after consulting the port hook. */

#include <dos.h>

extern char *(*PortHook)(int);

/* driver messages in the data segment */
#define PortMessage(n) ((char *)MK_FP(_DS, 0xba40 + (n)))

/* Look up a serial driver result after consulting the port hook. Called by TransferError
   and StartPort. */
char *CallPortHook(int code)
{
    char *message;  /* Result from PortHook */

    if ((message = PortHook(code)) != 0)
        return message;
    switch (code) {
    case 0:     return PortMessage(0);
    case -1:    return PortMessage(8);
    case -2:    return PortMessage(22);
    case -3:    return PortMessage(35);
    case -4:    return PortMessage(42);
    case -5:    return PortMessage(62);
    case -6:    return PortMessage(82);
    case -7:    return PortMessage(93);
    case -8:    return PortMessage(111);
    case -9:    return PortMessage(124);
    case -10:   return PortMessage(136);
    case -11:   return PortMessage(145);
    case -12:   return PortMessage(156);
    case -13:   return PortMessage(166);
    case -14:   return PortMessage(177);
    case -15:   return PortMessage(193);
    case -16:   return PortMessage(207);
    case -17:   return PortMessage(218);
    case -18:   return PortMessage(233);
    case -19:   return PortMessage(247);
    case -20:   return PortMessage(262);
    case -21:   return PortMessage(280);
    case -22:   return PortMessage(289);
    case -23:   return PortMessage(310);
    case -24:   return PortMessage(328);
    case -25:   return PortMessage(351);
    case -26:   return PortMessage(369);
    case -27:   return PortMessage(384);
    case -28:   return PortMessage(403);
    case -29:   return PortMessage(431);
    case -30:   return PortMessage(456);
    case -31:   return PortMessage(477);
    case -32:   return PortMessage(498);
    case -33:   return PortMessage(525);
    case -34:   return PortMessage(556);
    case -35:   return PortMessage(577);
    case -36:   return PortMessage(593);
    case -37:   return PortMessage(616);
    case -38:   return PortMessage(649);
    case -39:   return PortMessage(666);
    case -601:  return PortMessage(682);
    case -602:  return PortMessage(709);
    case -603:  return PortMessage(730);
    case -604:  return PortMessage(758);
    case -605:  return PortMessage(786);
    case -606:  return PortMessage(805);
    case -607:  return PortMessage(832);
    case -608:  return PortMessage(854);
    case -609:  return PortMessage(883);
    case -610:  return PortMessage(910);
    case -611:  return PortMessage(938);
    case -612:  return PortMessage(953);
    case -613:  return PortMessage(983);
    case -614:  return PortMessage(1011);
    case -615:  return PortMessage(1026);
    case -616:  return PortMessage(1055);
    case -617:  return PortMessage(1075);
    case -618:  return PortMessage(1106);
    case -619:  return PortMessage(1135);
    default:    return PortMessage(1154);
    }
}
