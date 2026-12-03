#ifndef READFILE_H
#define READFILE_H
#include <QString>
#include <entry.h>

class ReadFile
{
public:
    ReadFile(const QString& inFileName);

    std::vector<std::pair<QString, int>> getLines() { return allLines; }
    void readCSV();
    void writeCSV(std::vector<Entry*>& inEntries);

private:
    std::pair<QString, int> entryPair(QString& inStr);

    QString fileName;
    std::vector<std::pair<QString, int>> allLines;
};

#endif // READFILE_H
