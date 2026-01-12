#pragma once

#include "input.h"
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QSystemTrayIcon>
#include <QPaintEvent>
#include <QMap>
#include <QPoint>

class TouchpadWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TouchpadWidget(QWidget *parent = nullptr);
    void setTouchpadMaxSize(int maxX, int maxY);

protected:
    void paintEvent(QPaintEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

signals:
    void gestureDetected(const QString* gestureName);
    void touchPointsUpdated(const QVector<QPoint>& points);

public slots:
    void updateFinger(int slot, int x, int y);
    void removeFinger(int slot);

private slots:
    void startGestureMonitoring();

private:
    void setupUI();
    void setupTrayIcon();

    QMap<int, QPoint> touchPoints;
    bool monitoringEnabled;

    QSystemTrayIcon* trayIcon = nullptr;

    int touchpadMaxX = 1;
    int touchpadMaxY = 1;
};
