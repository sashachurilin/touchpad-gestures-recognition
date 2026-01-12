#include "input.h"
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <vector>
#include <QDir>

Input::Input(QObject* parent)
    : QThread(parent), dev(nullptr), running(false)
{
}

Input::~Input() {
    stop();
    wait();
    if (dev) {
        libevdev_free(dev);
        dev = nullptr;
    }
}

QString Input::findTouchpadEvent() {
    for (int i = 0; i < 64; ++i) {
        QString path = QString("/dev/input/event%1").arg(i);

        int tmpFd = open(path.toUtf8().constData(), O_RDONLY | O_NONBLOCK);
        if (tmpFd < 0)
            continue;

        libevdev* tmpDev = nullptr;
        if (libevdev_new_from_fd(tmpFd, &tmpDev) < 0) {
            close(tmpFd);
            continue;
        }

        const bool isTouchpad =
            libevdev_has_event_type(tmpDev, EV_ABS) &&
            libevdev_has_event_code(tmpDev, EV_ABS, ABS_MT_POSITION_X) &&
            libevdev_has_event_code(tmpDev, EV_ABS, ABS_MT_POSITION_Y) &&
            libevdev_has_event_code(tmpDev, EV_ABS, ABS_MT_SLOT) &&
            libevdev_has_event_code(tmpDev, EV_ABS, ABS_MT_TRACKING_ID) &&
            libevdev_has_event_code(tmpDev, EV_KEY, BTN_LEFT) &&
            !libevdev_has_event_code(tmpDev, EV_KEY, BTN_STYLUS);

        libevdev_free(tmpDev);
        close(tmpFd);

        if (isTouchpad)
            return path;
    }

    return QString();
}

void Input::stop() {
    running = false;
}

void Input::run() {
    running = true;

    const QString eventPath = Input::findTouchpadEvent();

    int fd = open(eventPath.toUtf8().constData(), O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        std::cerr << "Failed to open device\n";
        return;
    }

    if (libevdev_new_from_fd(fd, &dev) < 0) {
        std::cerr << "Failed to init libevdev\n";
        close(fd);
        return;
    }

    std::cerr << "Input thread started for " << eventPath.toUtf8().constData() << "\n";

    std::vector<int> fingers(20, -1);
    std::vector<int> lastX(20, 0);
    std::vector<int> lastY(20, 0);
    int currentSlot = 0;

    while (running) {
        struct input_event ev;
        int rc = libevdev_next_event(dev, LIBEVDEV_READ_FLAG_NORMAL, &ev);

        if (rc == -EAGAIN) {
            msleep(1);
            continue;
        }

        if (rc < 0)
            continue;

        if (ev.type == EV_ABS) {

            if (ev.code == ABS_MT_SLOT) {
                currentSlot = ev.value;
                if (currentSlot > fingers.size()) currentSlot = fingers.size() - 1;
            }
            else if (ev.code == ABS_MT_POSITION_X) {
                fingers[currentSlot] = 1;
                lastX[currentSlot] = ev.value;
                emit fingerUpdate(currentSlot, ev.value, lastY[currentSlot]);
            }
            else if (ev.code == ABS_MT_POSITION_Y) {
                fingers[currentSlot] = 1;
                lastY[currentSlot] = ev.value;
                emit fingerUpdate(currentSlot, lastX[currentSlot], ev.value);
            }
            else if (ev.code == ABS_MT_TRACKING_ID && ev.value == -1) {
                fingers[currentSlot] = -1;
                emit fingerRemove(currentSlot);
            }
        }
    }

    std::cerr << "Input thread finished";

    close(fd);
}

int Input::getMaxX() const {
    const input_absinfo* abs = libevdev_get_abs_info(dev, ABS_MT_POSITION_X);
    return abs ? abs->maximum : 1;
}

int Input::getMaxY() const {
    const input_absinfo* abs = libevdev_get_abs_info(dev, ABS_MT_POSITION_Y);
    return abs ? abs->maximum : 1;
}
