#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onCalculateClicked();
    void onExportClicked();

private:
    QLineEdit *numeratorInput;
    QLineEdit *denominatorInput;
    QLabel *marginsLabel;

    QChart *magChart;
    QChart *phaseChart;
    QChartView *magChartView;
    QChartView *phaseChartView;

    std::vector<double> parseCoefficients(const QString& text);
};

#endif // MAINWINDOW_H