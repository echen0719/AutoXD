// these are kernel based...so root
#include <linux/input.h>
#include <libudev.h>

#include <fcntl.h> // posix create/open a file

bool clicking = false;
int interval = 1;

void event() {
    // idk
}

void click() {
    event();
}

int initMouse() {
    int moose = open("/dev/uinput", O_WRONLY | O_NONBLOCK); // async write
    return moose;
}

int initKeyboard() { // should check every keyboard for hotkey
    int keyboard = open("/dev/input/event0", O_RDONLY | O_NONBLOCK); // async read
    return keyboard;
}

int main() {
    return 0;
}