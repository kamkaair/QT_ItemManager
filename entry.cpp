#include "entry.h"

#include <iostream>

Entry::Entry(const QString& charName, const unsigned int& inAmountSeen, const unsigned int& inID)
    : characterName(charName), seenAmount(inAmountSeen), ID(inID)
{
    QHBoxLayout* newHLayout = new QHBoxLayout(this);
    newHLayout->setContentsMargins(0, 0, 0, 5); // Left, top, right, bottom spacing

    // Push button (-)
    minusButton = new QPushButton("-");
    minusButton->setFixedWidth(30);
    minusButton->setFixedHeight(30);
    //pushButton->setStyleSheet("background-color: green");
    newHLayout->addWidget(minusButton);

    // Push button (+)
    plusButton = new QPushButton("+");
    plusButton->setFixedWidth(30);
    plusButton->setFixedHeight(30);
    //pushButton->setStyleSheet("background-color: green");
    newHLayout->addWidget(plusButton);

    // Character name label
    QLabel *labelName = new QLabel(charName);
    newHLayout->addWidget(labelName);

    // Amont of times seen label
    labelNumber = new QLabel(QString::number(seenAmount));
    labelNumber->setFixedWidth(100);
    newHLayout->addWidget(labelNumber);

    // Event filters for all of the elements. The signal should come everywhere from the widget
    //pushButton->installEventFilter(this);
    //labelName->installEventFilter(this);
    //labelNumber->installEventFilter(this);
}

// https://runebook.dev/en/docs/qt/qwidget/mousePressEvent
/*bool Entry::eventFilter(QObject *obj, QEvent *event)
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
}*/
