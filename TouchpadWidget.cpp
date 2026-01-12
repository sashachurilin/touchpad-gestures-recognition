#include "TouchpadWidget.h"
#include <QMenu>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QPainter>
#include <QGuiApplication>
#include <QRect>
#include <QString>

TouchpadWidget::TouchpadWidget(QWidget *parent) : QWidget(parent), monitoringEnabled(false) {
    setupUI();
    setupTrayIcon();
    startGestureMonitoring();

    show();
}

void TouchpadWidget::setupUI() {
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);

    setWindowIcon(QIcon::fromTheme("input-touchpad"));

    QScreen* screen = QGuiApplication::primaryScreen();
    QRect geometry = screen->geometry();
    resize(geometry.width() * 0.4, geometry.height() * 0.4);
}

void TouchpadWidget::setupTrayIcon() {
    QMenu* trayMenu = new QMenu(this);

    QAction* quitAction = new QAction("Exit", this);
    connect(quitAction, &QAction::triggered, this, &TouchpadWidget::close);
    trayMenu->addAction(quitAction);

    trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(QIcon::fromTheme("input-touchpad"));
    trayIcon->setContextMenu(trayMenu);
    trayIcon->show();
}

void TouchpadWidget::paintEvent(QPaintEvent* event) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.setBrush(QColor(0x1a, 0x1d, 0x1f, 200));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(rect(), 0, 0);

    p.setPen(QPen(QColor(0x40, 0x44, 0x48), 2));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 0, 0);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xA4, 0xAF, 0xB8, 85));

    for (auto& point : touchPoints) {
        int drawX = point.x() * width() / touchpadMaxX;
        int drawY = point.y() * height() / touchpadMaxY;
        p.drawEllipse(QPoint(drawX, drawY), 15, 15);
    }
}

void TouchpadWidget::closeEvent(QCloseEvent* event) {
    if (trayIcon) {
        trayIcon->hide();
        delete trayIcon;
        trayIcon = nullptr;
        monitoringEnabled = false;
    }
    QWidget::closeEvent(event);
}

void TouchpadWidget::startGestureMonitoring() {
    monitoringEnabled = true;

    Input* inputThread = new Input(this);

    connect(inputThread, &QThread::started, this, [this, inputThread]() {
        setTouchpadMaxSize(inputThread->getMaxX(),
                           inputThread->getMaxY());
    });

    connect(inputThread, &Input::fingerUpdate, this, &TouchpadWidget::updateFinger);
    connect(inputThread, &Input::fingerRemove, this, &TouchpadWidget::removeFinger);

    inputThread->start();
}

void TouchpadWidget::updateFinger(int slot, int x, int y) {
    touchPoints[slot] = QPoint(x, y);
    update();
}

void TouchpadWidget::removeFinger(int slot) {
    touchPoints.remove(slot);
    update();
}

void TouchpadWidget::setTouchpadMaxSize(int maxX, int maxY) {
    touchpadMaxX = maxX;
    touchpadMaxY = maxY;
}
