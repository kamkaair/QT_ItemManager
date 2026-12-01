#ifndef ENTRY_H
#define ENTRY_H
#include <QString>
#include <QHBoxLayout>

#include <QWidget>
#include <QMouseEvent>

class Entry : public QWidget
{
    Q_OBJECT
public:
    Entry(QString charName, int inAmountSeen);

    QString characterName;
    unsigned int seenAmount = 0;

signals:
    void sendEntry(Entry* inEntry);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif // ENTRY_H
