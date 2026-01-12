#pragma once

#include <QObject>
#include <QThread>
#include <QString>
#include <libevdev/libevdev.h>
#include <vector>
#include <QString>
#include <libudev.h>

class Input : public QThread {

    Q_OBJECT

public:
    explicit Input(QObject* parent = nullptr);
    ~Input();

    int getMaxX() const;
    int getMaxY() const;

    QString findTouchpadEvent();

public slots:
    void stop();

signals:
    void fingerUpdate(int slot, int x, int y);
    void fingerRemove(int slot);

protected:
    void run() override;

private:
    QString eventPath;
    struct libevdev* dev = nullptr;
    bool running = false;
};

struct udev* udev = udev_new();
