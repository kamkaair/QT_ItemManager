#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QHBoxLayout>
#include <QFormLayout>

#include <vector>

#include <entry.h>
#include <readfile.h>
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
    void deleteListing(Listing* inList);
    void AddEntry(Entry* inEntry);
    void MinusEntry(Entry* inEntry);

    void on_pushButton_clicked();

    void on_sortNumeric_clicked();

    void on_SortAlphabetic_clicked();

    void on_SearchBar_textEdited(const QString &arg1);

private:
    QFormLayout* mainFormlayout;
    QFormLayout* selectFormlayout;

    std::vector<Entry*> entryVec;
    std::vector<Listing*> listingVec;

    ReadFile* newFile;

    void sortEntries(std::function<bool(const Entry* a, const Entry* b)> sortFunc);

    Listing* findListing(Entry* matEntry) {
        auto find = std::find_if(listingVec.begin(), listingVec.end(), [this, matEntry](Listing* inListing) {
            return inListing->ID == matEntry->ID;
        });
        if(find != listingVec.end())
            return *find;
        return nullptr;
    }
    Entry* findEntry(Listing* matListing) {
        auto find = std::find_if(entryVec.begin(), entryVec.end(), [this, matListing](Entry* inEntry) {
            return inEntry->ID == matListing->ID;
        });
        if(find != entryVec.end())
            return *find;
        return nullptr;
    }

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
