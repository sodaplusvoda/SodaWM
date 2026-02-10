//Portions of this code are derived from TinyWM by Nick Welch.

#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

void setup_wm_names(Display *dpy, Window root) {
    Window check_win = XCreateSimpleWindow(dpy, root, 0, 0, 1, 1, 0, 0, 0);
    Atom net_wm_name = XInternAtom(dpy, "_NET_WM_NAME", False);
    Atom utf8_string = XInternAtom(dpy, "UTF8_STRING", False);
    Atom net_supporting_wm_check = XInternAtom(dpy, "_NET_SUPPORTING_WM_CHECK", False);
    XChangeProperty(dpy, check_win, net_wm_name, utf8_string, 8, PropModeReplace, (unsigned char *) "SodaWM", 7);
    XChangeProperty(dpy, check_win, net_supporting_wm_check, XA_WINDOW, 32, PropModeReplace, (unsigned char *) &check_win, 1);
    XChangeProperty(dpy, root, net_supporting_wm_check, XA_WINDOW, 32, PropModeReplace, (unsigned char *) &check_win, 1);
    XStoreName(dpy, root, "SodaWM");
}

int main(void)
{
    Display * dpy;
    XWindowAttributes attr;
    XButtonEvent start;
    XEvent ev;

    if(!(dpy = XOpenDisplay(0x0))) return 1;

    Window root = DefaultRootWindow(dpy);
    setup_wm_names(dpy, root);

    int screen = DefaultScreen(dpy);
    int width = DisplayWidth(dpy, screen) - 1;
    int height = DisplayHeight(dpy, screen) - 1;

    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("F1")), Mod4Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("F2")), Mod4Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("Escape")), Mod4Mask,
        DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("T")), Mod4Mask,
        DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("t")), Mod4Mask,
	DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("F")), Mod4Mask,
        DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("f")), Mod4Mask,
	DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabKey(dpy, XKeysymToKeycode(dpy, XStringToKeysym("space")), Mod4Mask,
        DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabButton(dpy, 1, Mod4Mask, DefaultRootWindow(dpy), True,
            ButtonPressMask|ButtonReleaseMask|PointerMotionMask, GrabModeAsync, GrabModeAsync, None, None);
    XGrabButton(dpy, 3, Mod4Mask, DefaultRootWindow(dpy), True,
            ButtonPressMask|ButtonReleaseMask|PointerMotionMask, GrabModeAsync, GrabModeAsync, None, None);

    start.subwindow = None;
    for(;;)
    {
        XNextEvent(dpy, &ev);
	if (ev.type == KeyPress) {
	    KeySym keysym = XLookupKeysym(&ev.xkey, 0);
	    if (keysym == XStringToKeysym("F1") && ev.xkey.subwindow != None) {
                XRaiseWindow(dpy, ev.xkey.subwindow);
            } else if (keysym == XStringToKeysym("F2") && ev.xkey.subwindow != None) {
		XLowerWindow(dpy, ev.xkey.subwindow);
	    } else if (keysym == XStringToKeysym("Escape") && ev.xkey.subwindow != None) {
	        XKillClient(dpy, ev.xkey.subwindow);
		printf("Esc\n");
	    } else if((keysym == XStringToKeysym("f") || keysym == XStringToKeysym("F")) && ev.xkey.subwindow != None) {
		XMoveResizeWindow(dpy, ev.xkey.subwindow, 0, 0, width, height);
	    } else if(keysym == XStringToKeysym("t") || keysym == XStringToKeysym("T")) {
	        system("kitty &");
		printf("Terminal\n");
	    } else if(keysym == XStringToKeysym("space")) {
	        system("rofi -show drun &");
		printf("Rofi\n");
	    }
	}
	
        else if(ev.type == ButtonPress && ev.xbutton.subwindow != None)
        {
            XGetWindowAttributes(dpy, ev.xbutton.subwindow, &attr);
            start = ev.xbutton;
        }
        else if(ev.type == MotionNotify && start.subwindow != None)
        {
            int xdiff = ev.xbutton.x_root - start.x_root;
            int ydiff = ev.xbutton.y_root - start.y_root;
            XMoveResizeWindow(dpy, start.subwindow,
                attr.x + (start.button==1 ? xdiff : 0),
                attr.y + (start.button==1 ? ydiff : 0),
                MAX(1, attr.width + (start.button==3 ? xdiff : 0)),
                MAX(1, attr.height + (start.button==3 ? ydiff : 0)));
        }
        else if(ev.type == ButtonRelease)
            start.subwindow = None;
    }
}