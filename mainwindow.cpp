#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <array>

void MainWindow::AddEntry(Entry* inEntry) {
    Listing* newListing = findListing(inEntry);
    if(newListing != nullptr) {
        QLineEdit* editPtr = newListing->txtAmount;
        int newNumber = editPtr->text().toInt() + 1;
        editPtr->setText(QString::number(newNumber));

        return;
    }

    newListing = new Listing(inEntry->characterName, inEntry->ID);
    QObject::connect(newListing, &Listing::sendListing, this, &MainWindow::deleteListing);

    selectFormlayout->addRow(newListing);
    listingVec.push_back(newListing);
}

void MainWindow::MinusEntry(Entry* inEntry) {
    Listing* foundListing = findListing(inEntry);
    if(foundListing != nullptr) {
        QLineEdit* editPtr = foundListing->txtAmount;
        int newNumber = editPtr->text().toInt();
        if(newNumber <= 0)
            return;

        newNumber--;
        editPtr->setText(QString::number(newNumber));
    }
}

void MainWindow::deleteListing(Listing* inList) {
    selectFormlayout->removeRow(inList);
    auto find = std::find(listingVec.begin(), listingVec.end(), inList);
    if(find != listingVec.end())
        listingVec.erase(find);
}

void MainWindow::sortEntries(std::function<bool(const Entry* a, const Entry* b)> sortFunc) {
    for(int i = 0; i < entryVec.size(); i++) // Deconstruct, sort and reconstruct
        mainFormlayout->takeRow(0); // takeRow, so the Entry pointers are not touched

    std::sort(entryVec.begin(), entryVec.end(), sortFunc);

    for(int i = 0; i < entryVec.size(); i++)
        mainFormlayout->addRow(entryVec[i]);
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mainFormlayout = new QFormLayout(ui->scrollAreaWidgetContent);
    selectFormlayout = new QFormLayout(ui->scrollAreaWidgetContentSelect);

    const QString fileName = QCoreApplication::applicationDirPath() + "/items/characters.csv";
    newFile = new ReadFile(fileName); // Read lines from the csv file and construct entries from them
    std::vector<std::pair<QString, int>> readLines = newFile->getLines();

    for(int i = 0; i < readLines.size(); i++) {
        Entry* newEntry = new Entry(readLines[i].first, readLines[i].second, i);
        //QObject::connect(newEntry, &Entry::sendEntry, this, &MainWindow::receiveEntry);

        // Plus and minus button signals
        QObject::connect(newEntry->plusButton, &QPushButton::clicked, this, [this, newEntry]() {
            MainWindow::AddEntry(newEntry);
        });

        QObject::connect(newEntry->minusButton, &QPushButton::clicked, this, [this, newEntry]() {
            MainWindow::MinusEntry(newEntry);
        });

        entryVec.push_back(newEntry);
        mainFormlayout->addRow(newEntry);
    }
}

void MainWindow::on_pushButton_clicked()
{
    for(auto& l : listingVec) { // Update the seen amount into the Entires
        Entry* foundEntry = findEntry(l);
        if(foundEntry == nullptr)
            continue;

        foundEntry->updateSeenAmount(foundEntry->seenAmount + l->txtAmount->text().toInt());
        selectFormlayout->removeRow(l);
    }
    listingVec.clear();

    // Write the changes
    newFile->writeCSV(entryVec);
}

auto greaterNumeric = [](const Entry* a, const Entry* b) {return a->seenAmount > b->seenAmount;};
auto lesserNumeric = [](const Entry* a, const Entry* b) {return a->seenAmount < b->seenAmount;};
auto greaterAlphabetic = [](const Entry* a, const Entry* b) {return a->characterName > b->characterName;};
auto lesserAlphabetic = [](const Entry* a, const Entry* b) {return a->characterName < b->characterName;};

void MainWindow::on_sortNumeric_clicked() {
    ui->radioInvert->isChecked() ? sortEntries(greaterNumeric) : sortEntries(lesserNumeric);
}

void MainWindow::on_SortAlphabetic_clicked() {
    ui->radioInvert->isChecked() ? sortEntries(greaterAlphabetic) : sortEntries(lesserAlphabetic);
}

void MainWindow::on_SearchBar_textEdited(const QString &arg1)
{
    for(Entry* entry : entryVec)
        entry->characterName.contains(arg1, Qt::CaseInsensitive) ? entry->setVisible(true) : entry->setVisible(false);
}

MainWindow::~MainWindow()
{
    delete mainFormlayout;
    delete selectFormlayout;
    delete newFile;
    for(Entry* entry : entryVec)
        delete entry;
    for(Listing* listing : listingVec)
        delete listing;
    delete ui;
}
