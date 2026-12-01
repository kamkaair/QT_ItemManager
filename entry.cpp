#include "entry.h"

#include <QLabel>
#include <QPushButton>
#include <iostream>

Entry::Entry(QString charName, int inAmountSeen)
    : characterName(charName), seenAmount(inAmountSeen)
{
    QHBoxLayout* newHLayout = new QHBoxLayout(this);
    newHLayout->setContentsMargins(0, 0, 0, 5); // Left, top, right, bottom spacing

    // Push button
    QPushButton *pushButton = new QPushButton();
    pushButton->setFixedWidth(100);
    pushButton->setText("Create");
    //pushButton->setStyleSheet("background-color: green");
    newHLayout->addWidget(pushButton);

    // Character name label
    QLabel *labelName = new QLabel();
    labelName->setText(charName);
    newHLayout->addWidget(labelName);

    // Amont of times seen label
    QLabel *labelNumber = new QLabel();
    labelNumber->setText(QString::number(seenAmount));
    labelNumber->setFixedWidth(100);
    newHLayout->addWidget(labelNumber);

    // Event filters for all of the elements. The signal should come everywhere from the widget
    pushButton->installEventFilter(this);
    labelName->installEventFilter(this);
    labelNumber->installEventFilter(this);
}

// https://runebook.dev/en/docs/qt/qwidget/mousePressEvent
bool Entry::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if(mouseEvent->button() == Qt::LeftButton) {
            qDebug() << "Mouse press on a widget: " << characterName;
            emit sendEntry(this);

            // Return false to let the event continue propagating to the child widget itself.
            // Return true to stop it here.
            return true;
        }
    }
    return QObject::eventFilter(obj, event);
}
