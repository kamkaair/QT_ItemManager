#ifndef LISTING_H
#define LISTING_H
#include <QString>
#include <QHBoxLayout>

#include <QWidget>
#include <QMouseEvent>

class Listing : public QWidget
{
    Q_OBJECT
public:
    Listing(QString charName, int inAmountSeen);

    QString characterName;
    unsigned int seenAmount = 0;

signals:
    void sendListing(Listing* inList);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif // LISTING_H
