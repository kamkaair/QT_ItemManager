#ifndef LISTING_H
#define LISTING_H
#include <QString>
#include <QHBoxLayout>

#include <QWidget>
#include <QMouseEvent>
#include <QLineEdit>

class Listing : public QWidget
{
    Q_OBJECT
public:
    Listing(const QString& charName, const unsigned int& inID);

    QString characterName;
    unsigned int addSeenAmount = 1;
    unsigned int ID = 0;

    QLineEdit* txtAmount;

signals:
    void sendListing(Listing* inList);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif // LISTING_H
