#include "readfile.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

// https://qt.developpez.com/doc/5.15/qfile/
ReadFile::ReadFile(const QString& inFileName) : fileName(inFileName) {
    readCSV();
}

void ReadFile::readCSV() {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        std::pair<QString, int> data = entryPair(line);
        allLines.push_back(std::make_pair(data.first, data.second));
        //qDebug() << data.first << " - " << data.second;
    }
}

void ReadFile::writeCSV(std::vector<Entry*>& inEntries) {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    for(Entry* entry : inEntries) {
        out << entry->characterName << ',' << entry->seenAmount << '\n';
    }

    //out << "Anna,30,Tampere\n";
    file.close();
}

std::pair<QString, int> ReadFile::entryPair(QString& inStr) {
    QString out[2];
    int row = 0;
    for(int i = 0; i < inStr.length(); i++) {
        if(inStr[i] == ',') {
            row++;
            continue;
        }
        out[row] += inStr[i];
    }
    return std::make_pair(out[0], out[1].toInt());
}
