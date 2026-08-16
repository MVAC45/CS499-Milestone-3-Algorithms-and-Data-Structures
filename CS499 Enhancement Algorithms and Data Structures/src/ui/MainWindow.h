#pragma once

#include <QMainWindow>

#include "CourseLoader.h"
#include "CourseTree.h"

class QLineEdit;
class QPushButton;
class QTableWidget;
class QTextEdit;

// Replaces the console menu loop from the original CS-300 artifact.
// Holds the same in-memory state (loaded courses / tree) the console
// version kept in main(); all business logic lives in CourseTree /
// CourseLoader, this class only wires user actions to it.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onLoadCsv();
    void onDisplayAll();
    void onSearch();

private:
    bool isDataLoaded() const;

    CourseTree courseTree;
    bool dataLoaded = false;

    QPushButton *loadButton;
    QPushButton *displayButton;
    QLineEdit *searchInput;
    QPushButton *searchButton;
    QTableWidget *courseTable;
    QTextEdit *resultText;
};
