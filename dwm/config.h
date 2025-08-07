/* See LICENSE file for copyright and license details. */

#include <X11/XF86keysym.h>

/* appearance */
static const unsigned int borderpx  = 1;        /* border pixel of windows */
static const unsigned int gappx     = 8;        /* gaps between windows */
static const unsigned int snap      = 9;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int vertpad            = 0;       /* vertical padding of bar */
static const int sidepad            = 0;       /* horizontal padding of bar */
//static const char *fonts[]          = { "CaskaydiaMonoNerdFontMono-Bold:size=10" };
//static const char dmenufont[]       = "CaskaydiaMonoNerdFontMono-Bold:size=10";
static const char *fonts[] = { "CaskaydiaCove Nerd Font Mono:style=Bold:size=10" };
static const char dmenufont[] = "CaskaydiaCove Nerd Font Mono:style=Bold:size=10";
static char normbgcolor[]           = "#222222";
static char normbordercolor[]       = "#444444";
static char normfgcolor[]           = "#bbbbbb";
static char selfgcolor[]            = "#eeeeee";
static char selbordercolor[]        = "#005577";
static char selbgcolor[]            = "#005577";
static char *colors[][3] = {
       /*               fg           bg           border   */
       [SchemeNorm] = { normfgcolor, normbgcolor, normbordercolor },
       [SchemeSel]  = { selfgcolor,  selbgcolor,  selbordercolor  },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title       tags mask     isfloating   monitor */
	{ NULL,     NULL,       NULL,       0,            0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "",      tile },    /* first entry is default */
	{ "",      NULL },    /* no layout function means floating behavior */
	{ "",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

#define STATUSBAR "dwmblocks"

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-fn", dmenufont, "-nb", normbgcolor, "-nf", normfgcolor, "-sb", selbordercolor, "-sf", selfgcolor, NULL };
static const char *termcmd[]  = { "st", NULL };
//static const char *volup[] = {"pactl", "set-sink-volume", "@DEFAULT_SINK@", "+5%", NULL};
//static const char *voldw[] = {"pactl", "set-sink-volume", "@DEFAULT_SINK@", "-5%", NULL};
//static const char *volmt[] = {"pactl", "set-sink-mute", "@DEFAULT_SINK@", "toggle", NULL};
/*static const char *volup[] = {
    "sh", "-c",
    "pactl set-sink-volume @DEFAULT_SINK@ +5% && ~/.local/bin/volume_notify.sh",
    NULL
};
static const char *voldw[] = {
    "sh", "-c",
    "pactl set-sink-volume @DEFAULT_SINK@ -5% && ~/.local/bin/volume_notify.sh",
    NULL
};
static const char *volmt[] = {
    "sh", "-c",
    "pactl set-sink-mute @DEFAULT_SINK@ toggle && ~/.local/bin/volume_notify.sh",
    NULL
};
static const char *brightnessup[] = {
    "sh", "-c",
    "sudo brightnessctl set +5% && ~/.local/bin/brightness_notify.sh",
    NULL
};

static const char *toggle_layoutcmd[] = {
    "bash", "-c",
    "current=$(setxkbmap -query | grep layout | awk '{print $2}'); "
    "if [ \"$current\" = \"us\" ]; then "
    "setxkbmap ara; "
    "else "
    "setxkbmap us; "
    "fi",
    NULL
};*/
static const char *toggle_layoutcmd[] = {
    "bash", "-c",
    "current=$(setxkbmap -query | grep layout | awk '{print $2}'); "
    "if [ \"$current\" = \"us\" ]; then "
    "setxkbmap ara; "
    "else "
    "setxkbmap us; "
    "fi; "
    "pkill -RTMIN+1 dwmblocks",
    NULL
};
/*static const char *brightnessdown[] = {
    "sh", "-c",
    "sudo brightnessctl set 5%- && ~/.local/bin/brightness_notify.sh",
    NULL
};*/
static const char *brightnessdown[] = {
    "sh", "-c",
    "sudo brightnessctl set 5%- && ~/.config/startup/brightness_notify.sh && pkill -RTMIN+11 dwmblocks",
    NULL
};

static const char *brightnessup[] = {
    "sh", "-c",
    "sudo brightnessctl set +5% && ~/.config/startup/brightness_notify.sh && pkill -RTMIN+11 dwmblocks",
    NULL
};

static const char *volup[] = {
    "sh", "-c",
    "pactl set-sink-volume @DEFAULT_SINK@ +5% && ~/.config/startup/volume_notify.sh && pkill -RTMIN+10 dwmblocks",
    NULL
};

static const char *voldw[] = {
    "sh", "-c",
    "pactl set-sink-volume @DEFAULT_SINK@ -5% && ~/.config/startup/volume_notify.sh && pkill -RTMIN+10 dwmblocks",
    NULL
};

static const char *volmt[] = {
    "sh", "-c",
    "pactl set-sink-mute @DEFAULT_SINK@ toggle && ~/.config/startup/volume_notify.sh && pkill -RTMIN+10 dwmblocks",
    NULL
};


static const Key keys[] = {
    /* modifier                     key        function        argument */
    { MODKEY,			    XK_w,      spawn,	       SHCMD("tcc -run /home/unknowen/.config/startup/wallpaper_selector.c") },
    { MODKEY|ShiftMask, 	    XK_w,      spawn, 	       SHCMD("tcc -run /home/unknowen/.config/startup/change_wallpaper.c") },
    { MODKEY|ShiftMask, 	    XK_p,      spawn, 	       SHCMD("tcc -run /home/unknowen/.config/startup/power-menu.c") },
    { 0,			    XF86XK_AudioRaiseVolume,   spawn,	{.v = volup} },
    { 0,			    XF86XK_AudioLowerVolume,   spawn,	{.v = voldw} },
    { 0,			    XF86XK_AudioMute, 	       spawn,	{.v = volmt} },
    { 0, 			    XF86XK_MonBrightnessUp,    spawn, {.v = brightnessup} },
    { 0, 			    XF86XK_MonBrightnessDown,  spawn, {.v = brightnessdown} },
    { 0,                            XK_Print,  spawn,          SHCMD("~/.config/startup/screenshot.sh") },
    { MODKEY,                       XK_f,      spawn,          SHCMD("st yazi ~/") },
    { MODKEY|ShiftMask,             XK_m,      spawn,          SHCMD("st rmpc") },
    { ShiftMask,                    XK_space,  spawn,          {.v = toggle_layoutcmd } },
    { MODKEY,                       XK_p,      spawn,          {.v = dmenucmd } },
    { MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
    { MODKEY,                       XK_b,      togglebar,      {0} },
    { MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
    { MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
    { MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
    { MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
    { MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
    { MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
    { MODKEY|ShiftMask,             XK_Return, zoom,           {0} },
    { MODKEY,                       XK_Tab,    view,           {0} },
    { MODKEY,                       XK_q,      killclient,     {0} },
    { MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
    { MODKEY|ShiftMask,             XK_f,      setlayout,      {.v = &layouts[1]} },
    { MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
    { MODKEY,                       XK_space,  setlayout,      {0} },
    { MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
    { MODKEY,                       XK_0,      view,           {.ui = ~0 } },
    { MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
    { MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
    { MODKEY,                       XK_period, focusmon,       {.i = +1 } },
    { MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
    { MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
    { MODKEY,                       XK_n,     xrdb,           {.v = NULL } },
    TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
	{ MODKEY|ControlMask|ShiftMask, XK_q,      quit,           {1} }, 
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button1,        sigstatusbar,   {.i = 1} },
	{ ClkStatusText,        0,              Button2,        sigstatusbar,   {.i = 2} },
	{ ClkStatusText,        0,              Button3,        sigstatusbar,   {.i = 3} },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

