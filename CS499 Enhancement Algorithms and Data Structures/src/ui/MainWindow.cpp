#include "MainWindow.h"

#include <QAbstractItemView>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

#include <stdexcept>

namespace
{
    QString joinPrereqs(const std::vector<std::string> &prereqs)
    {
        if (prereqs.empty())
        {
            return QStringLiteral("None");
        }
        QString joined;
        for (size_t i = 0; i < prereqs.size(); ++i)
        {
            if (i > 0)
            {
                joined += ", ";
            }
            joined += QString::fromStdString(prereqs[i]);
        }
        return joined;
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("CS 300 Course Manager");
    resize(720, 480);

    auto *central = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(central);

    auto *topRow = new QHBoxLayout();
    loadButton = new QPushButton("Load CSV...", central);
    displayButton = new QPushButton("Display All Courses", central);
    displayButton->setEnabled(false);
    topRow->addWidget(loadButton);
    topRow->addWidget(displayButton);
    topRow->addStretch();
    mainLayout->addLayout(topRow);

    auto *searchRow = new QHBoxLayout();
    searchInput = new QLineEdit(central);
    searchInput->setPlaceholderText("Enter course number, e.g. CS300");
    searchInput->setEnabled(false);
    searchButton = new QPushButton("Search", central);
    searchButton->setEnabled(false);
    searchRow->addWidget(searchInput);
    searchRow->addWidget(searchButton);
    mainLayout->addLayout(searchRow);

    courseTable = new QTableWidget(0, 3, central);
    courseTable->setHorizontalHeaderLabels({"Course Number", "Course Name", "Prerequisites"});
    courseTable->horizontalHeader()->setStretchLastSection(true);
    courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(courseTable, /*stretch=*/2);

    resultText = new QTextEdit(central);
    resultText->setReadOnly(true);
    resultText->setPlaceholderText("Search results will appear here.");
    resultText->setMaximumHeight(100);
    mainLayout->addWidget(resultText);

    setCentralWidget(central);
    statusBar()->showMessage("No data loaded. Use \"Load CSV...\" to begin.");

    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadCsv);
    connect(displayButton, &QPushButton::clicked, this, &MainWindow::onDisplayAll);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(searchInput, &QLineEdit::returnPressed, this, &MainWindow::onSearch);
}

bool MainWindow::isDataLoaded() const
{
    return dataLoaded;
}

void MainWindow::onLoadCsv()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Load Course Data", "data", "CSV Files (*.csv);;All Files (*)");

    if (path.isEmpty())
    {
        return;
    }

    try
    {
        courseTree = CourseLoader::loadCoursesToTree(path.toStdString());
        dataLoaded = true;

        int count = static_cast<int>(courseTree.getAllInOrder().size());
        statusBar()->showMessage(QString("%1 courses loaded successfully.").arg(count));

        displayButton->setEnabled(true);
        searchInput->setEnabled(true);
        searchButton->setEnabled(true);
        courseTable->setRowCount(0);
        resultText->clear();
    }
    catch (const std::runtime_error &e)
    {
        QMessageBox::warning(this, "Load Failed", QString::fromStdString(e.what()));
    }
}

void MainWindow::onDisplayAll()
{
    if (!isDataLoaded())
    {
        QMessageBox::information(this, "No Data", "No data loaded. Please load the CSV file first.");
        return;
    }

    std::vector<Course> courses = courseTree.getAllInOrder();
    courseTable->setRowCount(static_cast<int>(courses.size()));

    for (int row = 0; row < static_cast<int>(courses.size()); ++row)
    {
        const Course &course = courses[static_cast<size_t>(row)];
        courseTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(course.courseNum)));
        courseTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(course.courseName)));
        courseTable->setItem(row, 2, new QTableWidgetItem(joinPrereqs(course.PreReqs)));
    }
}

void MainWindow::onSearch()
{
    if (!isDataLoaded())
    {
        QMessageBox::information(this, "No Data", "No data loaded. Please load the CSV file first.");
        return;
    }

    QString courseNum = searchInput->text().trimmed();
    if (courseNum.isEmpty())
    {
        QMessageBox::information(this, "Missing Input", "Please enter a course number to search.");
        return;
    }

    std::optional<Course> found = courseTree.findCourse(courseNum.toStdString());
    if (!found.has_value())
    {
        resultText->setPlainText("Course not found. Are you sure you entered the right course number?");
        return;
    }

    resultText->setPlainText(QString("Course Number: %1  Course Name: %2  Prerequisites: %3")
                                  .arg(QString::fromStdString(found->courseNum))
                                  .arg(QString::fromStdString(found->courseName))
                                  .arg(joinPrereqs(found->PreReqs)));
}
