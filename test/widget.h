#pragma once

#include <qwidget.h>
#include <qevent.h>
#include <qmenu.h>

#include "ui_widget.h"
#include "ui_widget2.h"
#include "ui_popupwidget.h"

class PopupWidget : public QWidget {
public:
    explicit PopupWidget(QWidget* parent = nullptr)
        : QWidget(parent, Qt::Popup | Qt::FramelessWindowHint)
    {
        ui.setupUi(this);
        connect(ui.popupConfirmButton, &QPushButton::clicked, this, &QWidget::close);
        connect(ui.popupCancelButton, &QPushButton::clicked, this, &QWidget::close);
    }

private:
    Ui::PopupWidget ui;
};

class MyWidget : public QWidget {
public:
    MyWidget() {
        ui.setupUi(this);
        ui.box_process->addItems({"AppMain", "WorkerA", "WorkerB"});
        ui.box_level->addItems({"Debug", "Info", "Warn", "Error"});
    }

private:
    Ui::QtLogFilterClass ui;
};

class MyWidget2 : public QWidget {
public:
    MyWidget2() {
        ui.setupUi(this);

        popupWidget = new PopupWidget(this);
        popupMenu = new QMenu(this);
        popupMenu->setObjectName("testPopupMenu");
        popupMenu->addAction("Action 1");
        popupMenu->addAction("Action 2");
        QMenu* subMenu = popupMenu->addMenu("Submenu");
        subMenu->setObjectName("testSubMenu");
        subMenu->addAction("Sub Action 1");
        subMenu->addAction("Sub Action 2");

        connect(ui.btn_open_popup, &QPushButton::clicked, this, [this]() {
            const QPoint pos = ui.btn_open_popup->mapToGlobal(QPoint(0, ui.btn_open_popup->height() + 4));
            popupWidget->move(pos);
            popupWidget->show();
        });
        connect(ui.btn_open_menu, &QPushButton::clicked, this, [this]() {
            const QPoint pos = ui.btn_open_menu->mapToGlobal(QPoint(0, ui.btn_open_menu->height() + 4));
            popupMenu->popup(pos);
        });
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            lastPos = event->pos();
            target = childAt(lastPos);
            if (target != nullptr) {
                lastPos -= target->pos();
            }
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (event->buttons() & Qt::LeftButton) {
            if (target != nullptr) {
                target->move(event->pos() - lastPos);
            }
        }
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        target = nullptr;
    }

private:
    Ui::Form ui;
    QPoint lastPos;
    QWidget* target = nullptr;
    PopupWidget* popupWidget = nullptr;
    QMenu* popupMenu = nullptr;
};