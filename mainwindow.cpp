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
    Listing* newEntry = new Listing(inEntry->characterName);
    QObject::connect(newEntry, &Listing::sendListing, this, &MainWindow::deleteListing);
    selectFormlayout->addRow(newEntry); // Testing with index 0
    listingVec.push_back(newEntry);
}

void MainWindow::deleteListing(Listing* inList) {
    qDebug() << "Deleted listing: " << inList->characterName;
    selectFormlayout->removeRow(inList);
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mainFormlayout = new QFormLayout(ui->scrollAreaWidgetContent);
    selectFormlayout = new QFormLayout(ui->scrollAreaWidgetContentSelect);

    for(int i = 0; i < characters.size(); i++) {
        Entry* newEntry = new Entry(characters[i].first, characters[i].second);
        QObject::connect(newEntry, &Entry::sendEntry, this, &MainWindow::receiveEntry);

        entryMap.insert({characters[i].first, newEntry});
        mainFormlayout->addRow(newEntry);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
    for(auto& l : listingVec) {
        //auto found = std::find()
        auto find = entryMap.find(l->characterName);
        if(find == entryMap.end()) {
            std::cout << "Entry not found" << std::endl;
            continue;
        }

        Entry* foundEntry = find->second;
        foundEntry->updateSeenAmount(foundEntry->seenAmount + l->txtAmount->text().toInt());
        std::cout << "Debug: " << foundEntry->seenAmount + l->addSeenAmount << std::endl;


        //auto findl = std::find(listingVec.begin(), listingVec.end(), l);
        //if(findl != listingVec.end())
            //listingVec.erase(findl);
        selectFormlayout->removeRow(l);
        listingVec.clear();
    }
}

