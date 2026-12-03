#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <array>
#include <iostream>

// Double-braces required in C++11 prior to (seemed to be needed in this case)
// https://en.cppreference.com/cpp/container/array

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
    //std::cout << "Plus pressed: " << inEntry->characterName.toStdString() << std::endl;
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
    //qDebug() << "Deleted listing: " << inList->characterName;
    selectFormlayout->removeRow(inList);
    auto find = std::find(listingVec.begin(), listingVec.end(), inList);
    if(find != listingVec.end())
        listingVec.erase(find);
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mainFormlayout = new QFormLayout(ui->scrollAreaWidgetContent);
    selectFormlayout = new QFormLayout(ui->scrollAreaWidgetContentSelect);

    const QString fileName = QCoreApplication::applicationDirPath() + "/items/charactersTest.csv";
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

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
    for(auto& l : listingVec) { // Update the seen amount into the Entires
        Entry* foundEntry = findEntry(l);
        if(foundEntry == nullptr) {
            std::cout << "Not found" << std::endl;
            continue;
        }

        foundEntry->updateSeenAmount(foundEntry->seenAmount + l->txtAmount->text().toInt());
        selectFormlayout->removeRow(l);
    }
    listingVec.clear();

    // Write the changes
    newFile->writeCSV(entryVec);
}

