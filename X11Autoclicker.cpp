#include <iostream>
#include <unistd.h>
#include <X11/Xlib.h>
#include <X11/X.h>
#include <X11/Xatom.h>
#include <X11/keysym.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include <X11/extensions/XTest.h>
#include <thread>
#include <mutex>
#include <signal.h>
#include <chrono>
#include <cstring>

using namespace std;

char *getName(Display *disp, Window win)
{
    Atom prop = XInternAtom(disp, "WM_NAME", False), type;
    int form;
    unsigned long remain, len;
    unsigned char *list;

    if (XGetWindowProperty(disp, win, prop, 0, 1024, False, AnyPropertyType,
                           &type, &form, &len, &remain, &list) != Success)
    {

        return NULL;
    }

    return (char *)list;
}
/*
#define KEY_BUFF_SIZE 256
static char key_buff[KEY_BUFF_SIZE];

char *TranslateKeyCode(XEvent *ev)
{
    int count;
    char *tmp;
    KeySym ks;

    if (ev)
    {
        count = XLookupString((XKeyEvent *)ev, key_buff, KEY_BUFF_SIZE, &ks, NULL);
        key_buff[count] = '\0';

        if (count == 0)
        {
            tmp = XKeysymToString(ks);
            if (tmp)
                strcpy(key_buff, tmp);
            else
                strcpy(key_buff, "");
        }

        return key_buff;
    }
    else
        return NULL;
}

/*
//Interpreting return from TranslateKeyCode
if (string == NULL) 
  continue;

if (*string == '\r')
  printf("\n");
else if (strlen(string) == 1)
  printf("%s", string);
else
  printf("<<%s>>", string);
fflush(stdout);*/
*/

int SendKeypress(XKeyEvent XKE)
{
    // Key press
    XKE.type = KeyPress;
    int status = XSendEvent(XKE.display, XKE.window, True, KeyPressMask, (XEvent *)&XKE);
    if (status == 0)
    {
        std ::cout << "Key Press Failed " << status << " \n";
        return EXIT_FAILURE;
    }

    XFlush(XKE.display);

    // sleep a bit
    usleep(30000);

    // key release
    XKE.type = KeyRelease;
    status = XSendEvent(XKE.display, XKE.window, True, KeyReleaseMask, (XEvent *)&XKE);

    if (status == 0)
    {
        std ::cout << "Key Press Failed " << status << " \n";
        return EXIT_FAILURE;
    }
    XFlush(XKE.display);

    return EXIT_SUCCESS;
}
*/
static Bool predicate(Display *display, XEvent *ev, XPointer arg)
{
    return (ev->type == KeyPress && (ev->xkey.keycode == XKeysymToKeycode(display, XK_Alt_L) || ev->xkey.keycode == XKeysymToKeycode(display, XK_Control_L)));
}
/*
int simKeypress(Display *display)
{

    unsigned int last_event = 0;
    bool config = False;

    while (!do_shutdown)
    {
        if (mtx.try_lock())
        {
            std ::cout << "Event key found " << new_event << "\n";
            if (last_event != new_event)
            {
                last_event = new_event;
                config = True;
            }

            mtx.unlock();
        }
        if (config == True)
        {
            if (last_event == XKeysymToKeycode(display, XK_Alt_L))
            {
                if (key8 == True)
                {
                    std ::cout << "Changing key to è\n";
                    key2press = XKeysymToKeycode(display, XStringToKeysym("è"));
                    key8 = False;
                }
                else
                {
                    std ::cout << "Changing key to _\n";
                    key2press = XKeysymToKeycode(display, XStringToKeysym("_"));
                    key8 = True;
                }
            }
            else
            {
                std ::cout << "Changing State \n";
                initPress = !initPress;
            }

            config = False;
        }

        if (initPress == True)
        {
            std ::cout << " == Pressing Key \n";
            XTestFakeKeyEvent(display, key2press, True, CurrentTime);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            XTestFakeKeyEvent(display, key2press, False, CurrentTime);
            XFlush(display);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    return EXIT_SUCCESS;
}
    */

int main()
{

    // -= Variables Initiation =-

    // Focused window Variables
    char *name;
    Window focused_window = 0;
    int revert_to_ret = 0;

    char target_window[] = "destructer@battlestation: ~/Desktop"; //"World of Warcraft";

    bool input_selected = false;
    XEvent event_return;

    bool key8 = True;

    bool initPress = False;

    // -= Main Function =-
    // 1) Get the main Display
    Display *main_display = XOpenDisplay(NULL);

    KeyCode key2press = XKeysymToKeycode(main_display, XStringToKeysym("è"));

    if (main_display == NULL)
    {
        std ::cerr << "Display acquisition failed\n";
        return EXIT_FAILURE;
    }
    std ::cout << "Display acquisition successful\n";

    // 2) Search for target window
    while (True)
    {
        // 2-1) Get focused window ID
        XGetInputFocus(main_display, &focused_window, &revert_to_ret);

        if (focused_window == 0)
        {
            std ::cerr << "Could not detect the window which has gotten input focus.\n";
            return 1;
        }
        else
        {
            name = getName(main_display, focused_window);

            if (strcmp(name, (char *)&target_window) == 0)
            {
                std::cout << "Target window found\n";

                if (input_selected == False)
                {

                    XSelectInput(main_display, focused_window, KeyPressMask);
                    input_selected = True;
                }

                XIfEvent(main_display, &event_return, predicate, NULL);

                std ::cout << "found " << event_return.xkey.keycode << " \n";

                if (event_return.xkey.keycode == XKeysymToKeycode(main_display, XK_Alt_L))
                {
                    if (key8 == True)
                    {
                        std ::cout << "Changing key to è\n";
                        key2press = XKeysymToKeycode(main_display, XStringToKeysym("è"));
                        key8 = False;
                    }
                    else
                    {
                        std ::cout << "Changing key to _\n";
                        key2press = XKeysymToKeycode(main_display, XStringToKeysym("_"));
                        key8 = True;
                    }
                }
                else
                {
                    std ::cout << "Changing State \n";
                    initPress = !initPress;
                }
            }

            if (initPress == True)
            {
                std ::cout << " == Pressing Key \n";
                XTestFakeKeyEvent(main_display, key2press, True, CurrentTime);
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                XTestFakeKeyEvent(main_display, key2press, False, CurrentTime);
                XFlush(main_display);
            }
            sleep(1);

            
        }
    }

    // Free variables
    XFree(name);

    // Closing display
    XCloseDisplay(main_display);

    return EXIT_SUCCESS;
}

// primitive Event sending
/*
XKeyEvent KeyEvent;

    KeyEvent.type = KeyPress;
    KeyEvent.send_event = true;
    KeyEvent.display = MainDisplay;
    KeyEvent.window = focused_window;
    KeyEvent.root = RootWindow(MainDisplay, DefaultScreen(MainDisplay));
    KeyEvent.subwindow = None;
    KeyEvent.time = CurrentTime;
    KeyEvent.x = 1;
    KeyEvent.y = 1;
    KeyEvent.x_root = 1;
    KeyEvent.y_root = 1;
    KeyEvent.keycode = XKeysymToKeycode(MainDisplay, XStringToKeysym("a"));
    KeyEvent.same_screen = True;

    // XTestFakeKeyEvent(MainDisplay, XKeysymToKeycode(MainDisplay, XStringToKeysym("a")), True, CurrentTime);
    // XTestFakeKeyEvent(MainDisplay, XKeysymToKeycode(MainDisplay, XStringToKeysym("a")), False, CurrentTime);
    for (i = 0; i < 10; i++)
    {
        /*XGetInputFocus(MainDisplay, &focused_window, &revert_to_ret);
        if (focused_window == 0)
        {
            std ::cerr << "Could not detect the window which has gotten input focus.\n";
            return 1;
        }

        KeyEvent.type = KeyPress;
        int status = XSendEvent(MainDisplay, KeyEvent.window, True, KeyPressMask, (XEvent *)&KeyEvent);
        if (status == 0)
        {
            std ::cout << "Key Press Failed " << status << " \n";
        }

        KeyEvent.type = KeyRelease;
        status = XSendEvent(MainDisplay, KeyEvent.window, True, KeyReleaseMask, (XEvent *)&KeyEvent);

        if (status == 0)
        {
            std ::cout << "Key Press Failed " << status << " \n";
        }
        XFlush(MainDisplay);
        sleep(1);*/

*/
