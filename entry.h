#ifndef ENTRY_H
#define ENTRY_H
#include <QString>
#include <QWidget>

#include <QHBoxLayout>
#include <QMouseEvent>

#include <QLabel>
#include <QPushButton>

class Entry : public QWidget
{
    Q_OBJECT
public:
    Entry(QString charName, unsigned int inAmountSeen, unsigned int inID);

    QString characterName;
    unsigned int seenAmount = 0;
    unsigned int ID = 0;

    QPushButton* minusButton;
    QPushButton* plusButton;

    void updateSeenAmount(int newAmount) {
        seenAmount = newAmount;
        labelNumber->setText(QString::number(seenAmount));
    }

signals:
    void sendEntry(Entry* inEntry);
    void plusEntry(Entry* inEntry);
    void minusEntry(Entry* inEntry);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QLabel* labelNumber;
};

#endif // ENTRY_H
