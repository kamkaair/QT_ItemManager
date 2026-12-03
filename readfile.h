#ifndef READFILE_H
#define READFILE_H
#include <QString>

class ReadFile
{
public:
    ReadFile(const QString& inFileName);

    void readCSV();
    void writeCSV();

private:
    std::pair<QString, int> entryPair(QString& inStr);

    QString fileName;
    std::vector<std::pair<QString, int>> allLines;
};

#endif // READFILE_H
