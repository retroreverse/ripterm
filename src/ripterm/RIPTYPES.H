/* Dialog boxes, pull-down menus and terminal settings. */

#ifndef RIPTYPES_H
#define RIPTYPES_H

#pragma option -a-

/* A negative position counts from the right or bottom of the window. */
typedef struct {
    int x, y;  /* Horizontal and vertical position */
    int flags;                          /* label placement */
} ButtonPos;

typedef struct {
    ButtonPos pos;  /* Current position */
    void far *normal, *pressed;         /* BGI pictures */
    int face, size;                     /* -1 for plain lettering */
} ButtonHead;

typedef struct {
    ButtonHead head;  /* Queue head */
    char far *label;  /* Label */
    int limit;                          /* length of edit field */
} FieldHead;

typedef struct {
    unsigned char down, latch;          /* stay down after release */
    signed char color;                  /* -1 for no frame */
    unsigned char active;  /* Active */
    void (far *action)();  /* Action callback */
    unsigned char scan;                 /* BIOS scan code */
} ButtonKey;

typedef struct {
    int enter, edit;                    /* default button, text entry */
    int help;  /* Help */
    char spare[5];  /* Spare */
    int height, width;                  /* set by ShowButton */
    int (far *check)();                 /* edit routine */
} ButtonEdit;

typedef struct {
    ButtonKey key;  /* Key code */
    ButtonEdit edit;  /* Edit */
} ButtonStateRec;

typedef struct {
    int limit;  /* Upper bound */
    char far *text;  /* Text buffer */
    ButtonStateRec state;  /* State */
} ButtonStyle;

/* Each slot runs from the position through the edit routine. */
typedef struct {
    FieldHead field;  /* Field */
    char far *text;  /* Text buffer */
    ButtonStateRec state;  /* State */
} DialogButton;

typedef char CheckButtonSize[sizeof(DialogButton) == 56 ? 1 : -1];

/* Labels, edit buffers and pictures have separate names in the tables. */
typedef struct { ButtonStyle style; ButtonHead next; } LabelButton;
typedef struct { ButtonStyle style; FieldHead next; } LabelField;
typedef struct { ButtonStyle style; ButtonPos next; } LabelIcon;
typedef struct { ButtonStateRec state; ButtonHead next; } StateButton;
typedef struct { ButtonStateRec state; FieldHead next; } StateField;
typedef struct { ButtonStateRec state; ButtonPos next; } StateIcon;
typedef struct {
    char far *label;  /* Label */
    ButtonStyle style;  /* Style */
    ButtonHead next;  /* Link to the next entry */
} ListRow;

typedef struct {
    int face, size;  /* Face, Storage size */
    char far *label;  /* Label */
    ButtonStyle style;  /* Style */
} IconStyle;

typedef struct { IconStyle icon; ButtonPos next; } IconPair;
typedef struct { void far *pressed; IconPair pair; } ScrollIcon;
typedef struct {
    void far *pressed;  /* Pressed */
    IconStyle icon;  /* Icon */
    ButtonHead next;  /* Link to the next entry */
} ScrollButton;

#define BUTTON(x,y,f)   { {x,y,f}, 0, 0, 0, 1 }
#define PROMPT(x,y)     { {x,y,0}, 0, 0, -1, 2 }
#define FIELD(x,y,n)    { { {x,y,0}, 0, 0, -1, 0 }, 0, n }
#define PUSH(k,d)       { {0,0,-1,1,0,k}, {d,0,-1} }
#define ROW_KEY(k)      { {0,1,-1,1,0,k}, {0,0,-1} }
#define TOGGLE          ROW_KEY(0)
#define ENTRY(e,h)      { {0,1,-1,1,0,0}, {0,e,h} }
#define LABEL(k,d)      { 0, 0, PUSH(k,d) }
#define TEXT_ONLY       { 0, 0, { {0,0,0,0,0,0}, {0,0,-1} } }
#define PICTURE(k)      { -1, 0, 0, LABEL(k,0) }

typedef struct {
    int disabled, highlight, checked;  /* Disabled, Highlight, Checked */
    int help;  /* Help */
} MenuItemFlags;

typedef struct {
    char far *text;  /* Text buffer */
    MenuItemFlags choice;  /* Choice */
} MenuItem;

typedef struct {
    MenuItemFlags choice;  /* Choice */
    MenuItem rule;  /* Rule */
} MenuGroup;

typedef struct {
    MenuItemFlags choice;  /* Choice */
    MenuItem extra[5];  /* Extra */
} TransferMenu;

#define GROUP(h) { {0, 0, 0, h}, {0, {1, 1, 0, 0}} }

typedef struct {
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
} MenuRect;

typedef struct {
    int checkColumn;                    /* allow room for check marks */
    MenuRect title;  /* Title */
    int selection, open;  /* Selection, Open */
    MenuRect drop;  /* Drop */
    unsigned imageSize;  /* Image size */
} MenuLayout;

typedef struct {
    unsigned char width, height;  /* Horizontal extent, Vertical extent */
} CellSize;

typedef struct {
    unsigned char height;               /* first width precedes the table */
    CellSize other[4];  /* Other */
} ScreenSizes;

typedef struct {
    int statusLine;  /* Status line */
    char dialMode;                      /* tone or pulse */
} ModemDefaults;

#pragma option -a.
#endif
