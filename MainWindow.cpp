#include "MainWindow.h"
#include "TransferFunction.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QtCharts/QLogValueAxis>
#include <QtCharts/QValueAxis>
#include <QPixmap>
#include <QFileDialog>
#include <QMessageBox>
#include <QRegularExpression> // <-- This was the missing piece!

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    auto *mainLayout = new QVBoxLayout(centralWidget);

    // Input Area
    auto *inputGroup = new QGroupBox("Transfer Function H(s)");
    auto *inputLayout = new QHBoxLayout(inputGroup);

    numeratorInput = new QLineEdit("1");
    denominatorInput = new QLineEdit("1 2 1");
    auto *calcButton = new QPushButton("Calculate Bode Plot");
    auto *exportButton = new QPushButton("Export to PNG");

    inputLayout->addWidget(new QLabel("Numerator:"));
    inputLayout->addWidget(numeratorInput);
    inputLayout->addWidget(new QLabel("Denominator:"));
    inputLayout->addWidget(denominatorInput);
    inputLayout->addWidget(calcButton);
    inputLayout->addWidget(exportButton);
    mainLayout->addWidget(inputGroup);

    // Charts Area
    magChart = new QChart();
    magChart->setTitle("Magnitude Plot (dB)");
    magChartView = new QChartView(magChart);
    magChartView->setRenderHint(QPainter::Antialiasing);

    phaseChart = new QChart();
    phaseChart->setTitle("Phase Plot (Degrees)");
    phaseChartView = new QChartView(phaseChart);
    phaseChartView->setRenderHint(QPainter::Antialiasing);

    marginsLabel = new QLabel("Stability Margins: Run calculation to assess.");
    marginsLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #2c3e50;");

    mainLayout->addWidget(magChartView);
    mainLayout->addWidget(phaseChartView);
    mainLayout->addWidget(marginsLabel);

    // Connect Buttons
    connect(calcButton, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::onExportClicked);
}

std::vector<double> MainWindow::parseCoefficients(const QString& text) {
    std::vector<double> coeffs;
    QStringList parts = text.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    for (const QString& part : parts) {
        coeffs.push_back(part.toDouble());
    }
    return coeffs;
}

void MainWindow::onCalculateClicked() {
    std::vector<double> num = parseCoefficients(numeratorInput->text());
    std::vector<double> den = parseCoefficients(denominatorInput->text());

    if (num.empty() || den.empty()) {
        QMessageBox::warning(this, "Input Error", "Please enter valid coefficients.");
        return;
    }

    TransferFunction tf(num, den);
    std::vector<BodePoint> data = tf.computeBodeData(0.1, 1000.0, 500);

    auto *magSeries = new QLineSeries();
    auto *phaseSeries = new QLineSeries();

    for (const auto& pt : data) {
        magSeries->append(pt.frequency, pt.magnitude_dB);
        phaseSeries->append(pt.frequency, pt.phase_deg);
    }

    // Update Magnitude Chart (Using Modern Qt6 standard)
    magChart->removeAllSeries();

    // Remove old axes safely
    const auto magAxes = magChart->axes();
    for (auto *axis : magAxes) { magChart->removeAxis(axis); }

    magChart->addSeries(magSeries);
    magChart->createDefaultAxes();

    auto *axisXMag = new QLogValueAxis();
    axisXMag->setTitleText("Frequency (rad/s)");
    axisXMag->setBase(10.0);
    axisXMag->setRange(0.1, 1000.0);

    magChart->addAxis(axisXMag, Qt::AlignBottom);
    magSeries->attachAxis(axisXMag);

    // Update Phase Chart (Using Modern Qt6 standard)
    phaseChart->removeAllSeries();

    const auto phaseAxes = phaseChart->axes();
    for (auto *axis : phaseAxes) { phaseChart->removeAxis(axis); }

    phaseChart->addSeries(phaseSeries);
    phaseChart->createDefaultAxes();

    auto *axisXPhase = new QLogValueAxis();
    axisXPhase->setTitleText("Frequency (rad/s)");
    axisXPhase->setBase(10.0);
    axisXPhase->setRange(0.1, 1000.0);

    phaseChart->addAxis(axisXPhase, Qt::AlignBottom);
    phaseSeries->attachAxis(axisXPhase);

    // Stability Margins
    StabilityMargins margins = tf.computeMargins(data);
    QString marginText = QString("Gain Margin: %1 dB | Phase Margin: %2 Deg")
                             .arg(margins.gainMargin_dB)
                             .arg(margins.phaseMargin_deg);
    marginsLabel->setText("Stability Margins: " + marginText);
}

void MainWindow::onExportClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Bode Plot", "", "Images (*.png *.jpg)");
    if (!fileName.isEmpty()) {
        QPixmap pixmap = this->centralWidget()->grab();
        pixmap.save(fileName);
        QMessageBox::information(this, "Success", "Diagrams exported successfully!");
    }
}