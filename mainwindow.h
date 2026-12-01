#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QHBoxLayout>
#include <QFormLayout>

#include <vector>
#include <entry.h>
#include <listing.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void receiveEntry(Entry* inEntry);
    void deleteListing(Listing* inList);

    void on_pushButton_clicked();

private:
    QFormLayout* mainFormlayout;
    QFormLayout* selectFormlayout;

    std::vector<Listing*> listingVec;
    std::map<QString, Entry*> entryMap;

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
