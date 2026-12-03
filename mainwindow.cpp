#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <array>
#include <iostream>

// Double-braces required in C++11 prior to (seemed to be needed in this case)
// https://en.cppreference.com/cpp/container/array
std::array<std::pair<QString, int>, 54> characters = {{
    {"Ana", 0},
    {"Anran", 0},
    {"Ashe", 4},
    {"Baptiste", 0},
    {"Bastion", 6},
    {"Brigitte", 0},
    {"Cassidy", 0},
    {"D.MON", 0},
    {"D.VA", 2},
    {"Doctrine", 0},
    {"Domina", 0},
    {"Doomfist", 0},
    {"Echo", 0},
    {"Emre", 7},
    {"Freja", 0},
    {"Genji", 0},
    {"Hanzo", 0},
    {"Hazard", 0},
    {"Illari", 0},
    {"Jetpack Cat", 0},
    {"Junker Queen", 0},
    {"Junkrat", 0},
    {"Juno", 0},
    {"Kiriko", 0},
    {"Lifeweaver", 0},
    {"Lucio", 0},
    {"Mauga", 0},
    {"Mei", 0},
    {"Mercy", 0},
    {"Mizuki", 0},
    {"Moira", 0},
    {"Orisa", 0},
    {"Pharah", 0},
    {"Ramattra", 0},
    {"Reaper", 0},
    {"Reinhardt", 0},
    {"Roadhog", 0},
    {"Shion", 0},
    {"Sierra", 0},
    {"Sigma", 0},
    {"Sojourn", 0},
    {"Soldier: 76", 0},
    {"Sombra", 0},
    {"Symmetra", 0},
    {"Torbjörn", 0},
    {"Tracer", 0},
    {"Vendetta", 0},
    {"Venture", 0},
    {"Widowmaker", 0},
    {"Winston", 0},
    {"Wrecking Ball", 0},
    {"Wuyang", 0},
    {"Zarya", 0},
    {"Zenyatta", 0},
}};

void MainWindow::receiveEntry(Entry* inEntry) {
    /*auto find = listingMap.find(inEntry);
    if(find != listingMap.end())
        return;

    Listing* newEntry = new Listing(inEntry->characterName);
    QObject::connect(newEntry, &Listing::sendListing, this, &MainWindow::deleteListing);

    listingMap.insert({inEntry, newEntry});
    selectFormlayout->addRow(newEntry); // Testing with index 0
    listingVec.push_back(newEntry);*/
}

void MainWindow::AddEntry(Entry* inEntry) {
    /*auto find = listingMap.find(inEntry);
    if(find != listingMap.end()) {
        QLineEdit* editPtr = find->second->txtAmount;
        int newNumber = editPtr->text().toInt() + 1;
        editPtr->setText(QString::number(newNumber));

        return;
    }*/

    Listing* foundListing = findListing(inEntry);
    if(foundListing != nullptr) {
        QLineEdit* editPtr = foundListing->txtAmount;
        int newNumber = editPtr->text().toInt() + 1;
        editPtr->setText(QString::number(newNumber));

        return;
    }


    Listing* newListing = new Listing(inEntry->characterName, inEntry->ID);
    QObject::connect(newListing, &Listing::sendListing, this, &MainWindow::deleteListing);

    //listingMap.insert({inEntry, newEntry});
    selectFormlayout->addRow(newListing); // Testing with index 0
    listingVec.push_back(newListing);
    std::cout << "Plus pressed: " << inEntry->characterName.toStdString() << std::endl;
}

void MainWindow::MinusEntry(Entry* inEntry) {
    /*auto find = listingMap.find(inEntry);
    if(find != listingMap.end()){
        QLineEdit* editPtr = find->second->txtAmount;
        int newNumber = editPtr->text().toInt();
        if(newNumber <= 0)
            return;

        newNumber--;
        editPtr->setText(QString::number(newNumber));
    }*/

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
    qDebug() << "Deleted listing: " << inList->characterName;
    selectFormlayout->removeRow(inList);
    auto find = std::find(listingVec.begin(), listingVec.end(), inList);
    if(find != listingVec.end())
        listingVec.erase(find);
    //Entry* foundEntry = findEntry(inList);
    //if(foundEntry != nullptr)

    //listingMap.erase(listingMap.find(inList));
    //auto find = it->find(listingMap.begin(), listingMap.end(), )
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mainFormlayout = new QFormLayout(ui->scrollAreaWidgetContent);
    selectFormlayout = new QFormLayout(ui->scrollAreaWidgetContentSelect);

    for(int i = 0; i < characters.size(); i++) {
        Entry* newEntry = new Entry(characters[i].first, characters[i].second, i);
        QObject::connect(newEntry, &Entry::sendEntry, this, &MainWindow::receiveEntry);

        // Plus and minus button signals
        QObject::connect(newEntry->plusButton, &QPushButton::clicked, this, [this, newEntry]() {
            MainWindow::AddEntry(newEntry);
        });

        QObject::connect(newEntry->minusButton, &QPushButton::clicked, this, [this, newEntry]() {
            MainWindow::MinusEntry(newEntry);
        });
        //QObject::connect(newEntry->plusButton, &QPushButton::clicked, this, &MainWindow::AddEntry);
        //QObject::connect(newEntry->minusButton, &QPushButton::clicked, this, &MainWindow::MinusEntry);

        //entryMap.insert({characters[i].first, newEntry});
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
    /*for(auto& l : listingVec) {
        auto find = entryMap.find(l->characterName);
        if(find == entryMap.end()) {
            std::cout << "Entry not found" << std::endl;
            continue;
        }

        find->second->updateSeenAmount(find->second->seenAmount + l->txtAmount->text().toInt());
        //std::cout << "Debug: " << foundEntry->seenAmount + l->addSeenAmount << std::endl;

        selectFormlayout->removeRow(l);
        listingVec.clear();
    }*/
}

