// these are kernel based...so root
#include <chrono>
#include <linux/input.h>
#include <linux/uinput.h>
#include <libudev.h>

#include <fcntl.h> // posix create/open a file
#include <unistd.h>
#include <string.h>
#include <iostream>

bool clicking = false;
int interval = 1;

bool sendEvent(int mouse, int type, int code, int value) {
    input_event ev{};
    ev.type = type;
    ev.code = code;
    ev.value = value;

    size_t written= write(mouse, &ev, sizeof(ev));
    return written >= 0 && written == sizeof(ev); // check if kernel accepted
}

void hotkeyToggle(input_event ev) {
    if (ev.type == EV_KEY && ev.code == KEY_F6 && ev.value == 1) {
        clicking = !clicking;
        std::cout << "Is it clicking right now? " << (clicking ? "yeah" : "no") << std::endl;
    }
}

void click(int mouse) {
    sendEvent(mouse, EV_KEY, BTN_LEFT, 1);
    sendEvent(mouse, EV_SYN, SYN_REPORT, 0);

    sendEvent(mouse, EV_KEY, BTN_LEFT, 0);
    sendEvent(mouse, EV_SYN, SYN_REPORT, 0);
}

int initMouse() {
    int moose = open("/dev/uinput", O_WRONLY | O_NONBLOCK); // async write

    if (moose < 0) { // failure is -1
        return -1;
    }

    // basic mouse events
    if (ioctl(moose, UI_SET_EVBIT, EV_KEY) < 0) {
        std::cout << "Something wrong with mouse event" << std::endl;
        return -1;
    }
    if (ioctl(moose, UI_SET_KEYBIT, BTN_LEFT) < 0) {
        std::cout << "Something wrong with mouse left click" << std::endl;
        return -1;
    }

    uinput_setup setup{};
    setup.id.bustype = BUS_USB;
    setup.id.vendor = 0x67;
    setup.id.product = 0x67;
    strcpy(setup.name, "Big Moosey");

    if (ioctl(moose, UI_DEV_SETUP, &setup) < 0 || ioctl(moose, UI_DEV_CREATE) < 0) {
        return -1;
    }

    return moose;
}

int initKeyboard() { // should check every keyboard for hotkey
    int keyboard = open("/dev/input/event0", O_RDONLY | O_NONBLOCK); // async read
    return keyboard;
}

#include <thread>

int main() {
    int mouse = initMouse();
    int keyboard = initKeyboard();

    if (mouse < 0 || keyboard < 0) {
        return 1;
    }

    input_event keyboardEV{};

    while (true) {
        while (read(keyboard, &keyboardEV, sizeof(keyboardEV)) == sizeof(keyboardEV)) {
            hotkeyToggle(keyboardEV);
        }

        if (clicking) {
            click(mouse);
            std::this_thread::sleep_for(std::chrono::milliseconds(interval));
        }
        else {
            std::this_thread::sleep_for(std::chrono::microseconds(100)); // so to not spam CPU
        }
    }

    // after done
    ioctl(mouse, UI_DEV_DESTROY);
    close(mouse);
    close(keyboard);

    return 0;
}