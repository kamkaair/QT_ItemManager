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

signals:
    void sendEntry(Entry* inEntry);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:   
    QString characterName;
    unsigned int seenAmount = 0;
};

#endif // ENTRY_H
