#include "listing.h"

#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <iostream>

Listing::Listing(QString charName, unsigned int inID) : characterName(charName), ID(inID)
{
    QHBoxLayout* newHLayout = new QHBoxLayout(this);
    newHLayout->setContentsMargins(0, 0, 0, 0); // Left, top, right, bottom spacing
    newHLayout->setAlignment(Qt::AlignTop);

    // Push button
    QCheckBox *checkBox = new QCheckBox();
    //pushButton->setFixedWidth(100);
    //pushButton->setText("Create");
    checkBox->setChecked(true);
    checkBox->setDisabled(true);
    //pushButton->setStyleSheet("background-color: green");
    newHLayout->addWidget(checkBox);

    // Character name label
    QLabel *labelName = new QLabel(charName);
    //labelName->setText(charName);
    newHLayout->addWidget(labelName);

    // Amont of times seen label
    txtAmount = new QLineEdit(QString::number(addSeenAmount));
    //txtAmount->setText(QString::number(0));
    txtAmount->setFixedWidth(100);
    txtAmount->setFixedHeight(25);
    newHLayout->addWidget(txtAmount);

    // Event filters for all of the elements. The signal should come everywhere from the widget
    checkBox->installEventFilter(this);
    labelName->installEventFilter(this);
    //txtAmount->installEventFilter(this);
}

// https://runebook.dev/en/docs/qt/qwidget/mousePressEvent
bool Listing::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if(mouseEvent->button() == Qt::LeftButton) {
            qDebug() << "Mouse press on a widget: " << characterName;
            emit sendListing(this);

            // Return false to let the event continue propagating to the child widget itself.
            // Return true to stop it here.
            return true;
        }
    }
    return QObject::eventFilter(obj, event);
}
