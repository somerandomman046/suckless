static char *font = "mono:pixelsize=16:antialias=true:autohint=true";
static int borderpx = 2;
static char *shell = "/bin/sh";
char *utmp = NULL;
char *scroll = NULL;
char *stty_args = "stty raw pass8 nl -echo -iexten -cstopb 38400";
char *vtiden = "\033[?6c";
static float cwscale = 1.0;
static float chscale = 1.0;
wchar_t *worddelimiters = L" ";
static unsigned int doubleclicktimeout = 300;
static unsigned int tripleclicktimeout = 600;
int allowaltscreen = 1;
int allowwindowops = 0;
static double minlatency = 2;
static double maxlatency = 33;
static unsigned int blinktimeout = 800;
static unsigned int cursorthickness = 2;
static int bellvolume = 0;
char *termname = "st-256color";
unsigned int tabspaces = 8;
float alpha = 0.8;
float alpha_def;
static const char *colorname[] = {
	/* 8 normal colors */
	"black",
	"red3",
	"green3",
	"yellow3",
	"blue2",
	"magenta3",
	"cyan3",
	"gray90",

	/* 8 bright colors */
	"gray50",
	"red",
	"green",
	"yellow",
	"#5c5cff",
	"magenta",
	"cyan",
	"white",

	[255] = 0,

	/* more colors can be added after 255 to use with DefaultXX */
	"#cccccc",
	"#555555",
	"gray90", /* default foreground colour */
	"black", /* default background colour */
};;
unsigned int defaultfg = 256;
unsigned int defaultbg = 257;
unsigned int defaultcs = 256;
static unsigned int defaultrcs = 257;
static unsigned int cursorshape = 6;
static unsigned int cols = 80;
static unsigned int rows = 24;
static unsigned int mouseshape = XC_xterm;
static unsigned int mousefg = 7;
static unsigned int mousebg = 0;
static unsigned int defaultattr = 11;
static uint forcemousemod = ShiftMask;
static MouseShortcut mshortcuts[] = {
    { XK_NO_MOD, Button4, kscrollup, {.i=1} },
    { XK_NO_MOD, Button5, kscrolldown, {.i=1} },
    { XK_ANY_MOD, Button2, selpaste, {.i=0}, 1 },
    { ShiftMask, Button4, ttysend, {.s="\033[5;2~"} },
    { XK_ANY_MOD, Button4, ttysend, {.s="\031"} },
    { ShiftMask, Button5, ttysend, {.s="\033[6;2~"} },
    { XK_ANY_MOD, Button5, ttysend, {.s="\005"} },
};
#define MODKEY Mod4Mask
#define TERMMOD (Mod4Mask|ShiftMask)
static Shortcut shortcuts[] = {
    { XK_ANY_MOD, XK_Break, sendbreak, {.i=0} },
    { ControlMask, XK_Print, toggleprinter, {.i=0} },
    { ShiftMask, XK_Print, printscreen, {.i=0} },
    { XK_ANY_MOD, XK_Print, printsel, {.i=0} },
    { TERMMOD, XK_equal, zoom, {.f=+1} },
    { TERMMOD, XK_minus, zoom, {.f=-1} },
    { TERMMOD, XK_Home, zoomreset, {.f=0} },
    { MODKEY, XK_c, clipcopy, {.i=0} },
    { MODKEY, XK_v, clippaste, {.i=0} },
    { TERMMOD, XK_Y, selpaste, {.i=0} },
    { ShiftMask, XK_Insert, selpaste, {.i=0} },
    { TERMMOD, XK_Num_Lock, numlock, {.i=0} },
    { MODKEY, XK_k, kscrollup, {.i=1} },
    { MODKEY, XK_j, kscrolldown, {.i=1} },
    { MODKEY, XK_a, chgalpha, {.f=-1} },
    { MODKEY, XK_s, chgalpha, {.f=+1} },
    { MODKEY, XK_d, chgalpha, {.f=0} },
};
static KeySym mappedkeys[] = { -1 };
static uint ignoremod = Mod2Mask|XK_SWITCH_MOD;
static Key key[] = {
    // (key mappings omitted for brevity; leave unchanged)
};
static uint selmasks[] = {
    [SEL_RECTANGULAR] = Mod1Mask,
};
static char ascii_printable[] =
    " !\"#$%&'()*+,-./0123456789:;<=>?"
    "@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_"
    "`abcdefghijklmnopqrstuvwxyz{|}~";
