#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QPixmap>
#include <QPushButton>
#include <QSlider>
#include <QAbstractSlider>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QFrame>
#include <QMouseEvent>
#include <functional>
#include <QCoreApplication>
#include <QFontDatabase>
#include <QTimer>

#include "julia_renderer.h"
#include "benchmark.h"

class ClickableLabel : public QLabel {
public:
    using QLabel::QLabel;

    std::function<void(QPoint)> onClick;

protected:
    void mousePressEvent(QMouseEvent *event)
override {
    if (onClick) {
        onClick(event->pos());
    }
}
};

class ClickOutsideOverlay : public QWidget {
    QFrame *panel = nullptr;

public:
    using QWidget::QWidget;

    void setPanel(QFrame *menuPanel) {
        panel = menuPanel;
    }

protected:
    void mousePressEvent(QMouseEvent *event) override {
        if (panel && !panel->geometry().contains(event->pos())) {
            hide();
        }
    }
};
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Julia Set Renderer");
    window.resize(800, 480);

    QWidget *central = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(central);

    ClickOutsideOverlay *menuOverlay = new ClickOutsideOverlay(central);
    menuOverlay->setStyleSheet(
        "background-color: rgba(10, 15, 30, 170);"
    );
    menuOverlay->setGeometry(central->rect());
    menuOverlay->raise();
    menuOverlay->hide();

    QVBoxLayout *menuLayout = new QVBoxLayout(menuOverlay);
    menuLayout->setAlignment(Qt::AlignCenter);

    //Menu panel
    QFrame *menuPanel = new QFrame(menuOverlay);
    menuOverlay->setPanel(menuPanel);
    menuPanel->setFixedWidth(300);
    menuPanel->setStyleSheet(
        "QFrame {"
        "background-color: #172235;"
        "border: 1px solid #00e5ff;"
        "border-radius: 12px;"
        "}"
    );

    QVBoxLayout *panelLayout = new QVBoxLayout(menuPanel);
    panelLayout->setSpacing(15);

    QStackedWidget *menuPages = new QStackedWidget(menuPanel);

    QWidget *mainMenuPage = new QWidget();
    QVBoxLayout *mainMenuLayout = new QVBoxLayout(mainMenuPage);

    QWidget *palettePage = new QWidget();
    QVBoxLayout *paletteLayout = new QVBoxLayout(palettePage);

    QWidget *benchmarkPage = new QWidget();
    QVBoxLayout *benchmarkLayout = new
    QVBoxLayout(benchmarkPage);

    QLabel *benchmarkTitle = new QLabel("THREAD PERFORMANCE TEST");
    benchmarkTitle->setAlignment(Qt::AlignCenter);
    benchmarkTitle->setStyleSheet(
        "color: #00e5ff;"
        "font-size: 14px;"
        "font-weight: bold;"
    );

    QLabel *benchmarkStatus = new QLabel(
        "Test rendering performance"
    );
    benchmarkStatus->setAlignment(Qt::AlignCenter);

    QPushButton *runBenchmarkButton = new
    QPushButton("Run Benchmark");

    QPushButton *benchmarkBackButton = new
    QPushButton("Back");

    QLabel *benchmarkResults = new QLabel(
        "No benchmark results yet."
    );
    benchmarkResults->setAlignment(Qt::AlignCenter);
    benchmarkResults->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    benchmarkResults->setStyleSheet(
        "color: white;"
        "font-size: 14px;"
    );

    benchmarkLayout->addWidget(benchmarkTitle);
    benchmarkLayout->addWidget(benchmarkStatus);
    benchmarkLayout->addWidget(runBenchmarkButton);
    benchmarkLayout->addWidget(benchmarkBackButton);
    benchmarkLayout->addWidget(benchmarkResults);

    QLabel *paletteTitle = new QLabel("SELECT COLOR PALETTE");
    paletteTitle->setAlignment(Qt::AlignCenter);
    paletteTitle->setStyleSheet(
        "color: #00e5ff;"
        "font-size: 18px;"
        "font-weight: bold;"
    );

    QPushButton *bluePaletteButton = new QPushButton("Electric Blue");
    QPushButton *emeraldPaletteButton = new QPushButton("Emerald");
    QPushButton *nebulaPaletteButton = new QPushButton("Nebula");
    QPushButton *infernoPaletteButton = new QPushButton("Inferno");
    QPushButton *galaxyPaletteButton = new QPushButton("Galaxy");
    QPushButton *paletteBackButton = new QPushButton("Back");

    paletteLayout->addWidget(paletteTitle);
    paletteLayout->addWidget(bluePaletteButton);
    paletteLayout->addWidget(emeraldPaletteButton);
    paletteLayout->addWidget(nebulaPaletteButton);
    paletteLayout->addWidget(infernoPaletteButton);
    paletteLayout->addWidget(galaxyPaletteButton);
    paletteLayout->addWidget(paletteBackButton);

    menuPages->addWidget(mainMenuPage);
    menuPages->addWidget(palettePage);
    menuPages->addWidget(benchmarkPage);

    panelLayout->addWidget(menuPages);

    QLabel *menuTitle = new QLabel("CONTROL CENTER");
    menuTitle->setAlignment(Qt::AlignCenter);
    menuTitle->setStyleSheet(
        "color: #00e5ff;"
        "font-size: 20px;"
        "font-weight: bold;"
    );

    panelLayout->addWidget(menuTitle);

    //Menu buttons
    QPushButton *paletteButton = new QPushButton("Color Palettes");
    QPushButton *benchmarkButton = new QPushButton("Benchmark Lab");
    QPushButton *exploreButton = new QPushButton("Discovery Mode");



    QObject::connect(paletteButton, &QPushButton::clicked,
        &window, [&]() {
            menuPages->setCurrentWidget(palettePage);
        }
    );

    QObject::connect(paletteBackButton, &QPushButton::clicked,
        &window, [&]() {
            menuPages->setCurrentWidget(mainMenuPage);
        }
    );

    QObject::connect(benchmarkButton,
    &QPushButton::clicked,
        &window, [&]() {
            menuPages->setCurrentWidget(benchmarkPage);
        }
    );

    QObject::connect(benchmarkBackButton,
    &QPushButton::clicked,
        &window, [&]() {
            menuPages->setCurrentWidget(mainMenuPage);
        }
    );

    QString menuButtonStyle =
        "QPushButton {"
        "background-color: #223148;"
        "color: #00e5ff;"
        "font-size: 16px;"
        "font-weight: bold;"
        "padding: 12px;"
        "border: 1px solid #34516b;"
        "border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "background-color: #304966;"
        "}";

    paletteButton->setStyleSheet(menuButtonStyle);
    benchmarkButton->setStyleSheet(menuButtonStyle);
    exploreButton->setStyleSheet(menuButtonStyle);

    mainMenuLayout->addWidget(paletteButton);
    mainMenuLayout->addWidget(benchmarkButton);
    mainMenuLayout->addWidget(exploreButton);

    menuLayout->addWidget(menuPanel);

    QLabel *title = new QLabel("JULIA SET RENDERER");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "color: #00e5ff;"
        "font-size: 24px;"
        "font-weight: bold;"
    );

    //Header with menu button
    QHBoxLayout *headerLayout = new QHBoxLayout();

    QPushButton *menuButton = new QPushButton("MENU");
    menuButton->setFixedSize(90, 40);
    menuButton->setStyleSheet(
        "QPushButton {"
        "background-color: #223148;"
        "color: #00e5ff;"
        "font-size: 24px;"
        "border: 1px solid #34516b;"
        "border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "background-color: #304966;"
        "}"
    );

    headerLayout->addStretch();
    headerLayout->addWidget(menuButton);

    QObject::connect(menuButton, &QPushButton::clicked,
        &window, [&]() {
            menuOverlay->setGeometry(central->rect());
            menuOverlay->raise();
            menuOverlay->show();
        }
    );

    ClickableLabel *imageLabel = new ClickableLabel();
    imageLabel->setMouseTracking(true);
    imageLabel->setAlignment(Qt::AlignCenter);

    JuliaParameters params;
    params.width = 800;
    params.height = 340;

    struct DiscoveryPreset {
        QString name;
        double cReal;
        double cImag;
    };

    std::vector<DiscoveryPreset> discoveryPresets = {
        {"Twin Vortex", -0.730, -0.181},
        {"Classic Spiral", -0.800, 0.156},
        {"Electric Bloom", 0.285, 0.010},
        {"Crystal Bloom", -0.54, 0.54},
        {"Starburst", -0.073, -0.653},
        {"Fractal Garden", -0.400, 0.600}
    };

        int discoveryIndex = 0;
        bool discoveryActive = false;
        bool discoveryPaused = false;

        JuliaParameters savedManualParams;

        QTimer *discoveryTimer = new QTimer(&window);
        discoveryTimer->setInterval(8000);

        std::vector<ColorPalette> discoveryPalettes = {
            ColorPalette::Galaxy,
            ColorPalette::Inferno,
            ColorPalette::Nebula,
            ColorPalette::ElectricBlue,
            ColorPalette::Emerald
        };

    QSlider *zoomSlider = new QSlider(Qt::Horizontal);
    zoomSlider->setRange(10, 250);
    zoomSlider->setValue(10);

    QPushButton *zoomInButton = new QPushButton("+");
    QPushButton *zoomOutButton = new QPushButton("-");
    QPushButton *resetButton = new QPushButton("Reset");

    QLabel *zoomLabel = new QLabel("Zoom: 1.0x");

    //morph controls
    QSlider *realSlider = new QSlider(Qt::Horizontal);
    realSlider->setRange(-1200, 1200);
    realSlider->setValue(-800);

    QSlider *imagSlider = new QSlider(Qt::Horizontal);
    imagSlider->setRange(-1200, 1200);
    imagSlider->setValue(156);

    QLabel *realLabel = new QLabel("C Real: -0.800");
    QLabel *imagLabel = new QLabel("C Imag: 0.156");

    realLabel->setStyleSheet(
    "color: #00e5ff; font-weight: bold;");
    imagLabel->setStyleSheet(
    "color: #00e5ff; font-weight: bold;");

    QHBoxLayout *controls = new QHBoxLayout();

    QHBoxLayout *realControls = new QHBoxLayout();
    realControls->addWidget(realLabel);
    realControls->addWidget(realSlider);

    QHBoxLayout *imagControls = new QHBoxLayout();
    imagControls->addWidget(imagLabel);
    imagControls->addWidget(imagSlider);

    //Discovery Mode controls
    QLabel *discoveryInfo = new QLabel();
    discoveryInfo->setAlignment(Qt::AlignCenter);
    discoveryInfo->setStyleSheet(
        "color: #00e5ff;"
        "font-size: 16px;"
        "font-weight: bold;"
    );

    QPushButton *previousButton = new
    QPushButton("Previous");
    QPushButton *pauseButton = new
    QPushButton("Pause");
    QPushButton *nextButton = new
    QPushButton("Next");

    QHBoxLayout *discoveryControls = new
    QHBoxLayout();

    discoveryControls->addWidget(previousButton);
    discoveryControls->addWidget(pauseButton);
    discoveryControls->addWidget(nextButton);

    discoveryInfo->hide();
    previousButton->hide();
    pauseButton->hide();
    nextButton->hide();

    controls->addWidget(zoomOutButton);
    controls->addWidget(zoomSlider);
    controls->addWidget(zoomInButton);
    controls->addWidget(resetButton);
    controls->addWidget(zoomLabel);

    auto updateFractal = [&]() {
        params.zoom = zoomSlider->value() / 10.0;

        QImage fractal = JuliaRenderer::render(params);

    imageLabel->setPixmap(QPixmap::fromImage(fractal));

        zoomLabel->setText(QString("Zoom: %1x").arg(params.zoom, 0, 'f', 1));
    };

    auto showDiscoveryPreset = [&]() {
        const auto &preset =
    discoveryPresets[discoveryIndex];

        params.cReal = preset.cReal;
        params.cImag = preset.cImag;

        realSlider->setValue(
            static_cast<int>(preset.cReal * 1000));

        imagSlider->setValue(
            static_cast<int>(preset.cImag * 1000));

        int paletteIndex =
            (discoveryIndex / 2) % discoveryPalettes.size();

        params.palette = discoveryPalettes[paletteIndex];

        QString paletteName;

        switch (params.palette) {
        case ColorPalette::ElectricBlue:
            paletteName = "Electric Blue";
            break;
        case ColorPalette::Emerald:
            paletteName = "Emerald";
            break;
        case ColorPalette::Nebula:
            paletteName = "Nebula";
            break;
        case ColorPalette::Inferno:
            paletteName = "Inferno";
            break;
        case ColorPalette::Galaxy:
            paletteName = "Galaxy";
            break;
        }

        realLabel->setText(QString("C Real: %1").arg(params.cReal, 0, 'f', 3));
        imagLabel->setText(QString("C Imag: %1").arg(params.cImag, 0, 'f', 3));

        discoveryInfo->setText(
            QString("%1 | %2 | %3 / %4")
            .arg(preset.name)
            .arg(paletteName)
            .arg(discoveryIndex + 1)
            .arg(discoveryPresets.size())
        );

        zoomSlider->setValue(10);
        params.centerX = 0.0;
        params.centerY = 0.0;

        updateFractal();
};

    //Move to next discovery preset
    QObject::connect(nextButton,
    &QPushButton::clicked,
        &window, [&]() {
            discoveryIndex =
                (discoveryIndex + 1) %
    discoveryPresets.size();
        showDiscoveryPreset();
        }
    );

    //Move to previous preset
    QObject::connect(previousButton,
    &QPushButton::clicked,
        &window, [&]() {
            discoveryIndex =
                (discoveryIndex - 1 + discoveryPresets.size())
                % discoveryPresets.size();
            showDiscoveryPreset();
        }
    );

    //Pause and resume slideshow
    QObject::connect(pauseButton,
    &QPushButton::clicked,
        &window, [&]() {
            if (discoveryTimer->isActive()) {
                discoveryTimer->stop();
                discoveryPaused = true;
                pauseButton->setText("Resume");
            } else {
                  discoveryTimer->start();
                  discoveryPaused = false;
                  pauseButton->setText("Pause");
              }
         }
    );

    //Automatically advance every 8 seconds
    QObject::connect(discoveryTimer, &QTimer::timeout,
        &window, [&]() {
            discoveryIndex =
                (discoveryIndex + 1) %
    discoveryPresets.size();
        showDiscoveryPreset();
        }
    );

    QObject::connect(exploreButton,
    &QPushButton::clicked,
        &window, [&]() {

            if (!discoveryActive) {
                savedManualParams = params;
                discoveryActive = true;
                discoveryIndex = 0;

                zoomOutButton->hide();
                zoomSlider->hide();
                zoomInButton->hide();
                resetButton->hide();
                zoomLabel->hide();

                realLabel->hide();
                realSlider->hide();
                imagLabel->hide();
                imagSlider->hide();

                discoveryInfo->show();
                previousButton->show();
                pauseButton->show();
                nextButton->show();

                showDiscoveryPreset();
                discoveryTimer->start();

                exploreButton->setText("Return to Manual Mode");
            } else {
                  discoveryTimer->stop();
                  discoveryActive = false;
                  discoveryPaused = false;

                  params = savedManualParams;

                  zoomSlider->setValue(
                      static_cast<int>(params.zoom * 10));

                  realSlider->setValue(
                      static_cast<int>(params.cReal * 1000));

                  imagSlider->setValue(
                      static_cast<int>(params.cImag * 1000));

                  zoomOutButton->show();
                  zoomSlider->show();
                  zoomInButton->show();
                  resetButton->show();
                  zoomLabel->show();

                  realLabel->show();
                  realSlider->show();
                  imagLabel->show();
                  imagSlider->show();

                  discoveryInfo->hide();
                  previousButton->hide();
                  pauseButton->hide();
                  nextButton->hide();

                  pauseButton->setText("Pause");
                  exploreButton->setText("Discovery Mode");

                  updateFractal();
             }

             menuOverlay->hide();
        }
);

    QObject::connect(runBenchmarkButton,
    &QPushButton::clicked,
           &window, [&]() {

            benchmarkStatus->setText("Benchmark running...");

            QCoreApplication::processEvents();

            auto results = Benchmark::run(params);

            QString output;

            output += "Threads Time(ms) Speedup "
            "Efficiency\n\n";

            for (const auto &result:results) {
                output += QString("\n%1    %2    %3    %4%\n")
                .arg(result.threadCount, 8)
                .arg(result.renderTime, 0, 'f', 4)
                .arg(result.speedup, 0, 'f', 2)
                .arg(result.efficiency, 0, 'f', 1);
            }

            benchmarkResults->setText(output);
            benchmarkStatus->setText("Benchmark complete!");
    }
);

    imageLabel->onClick = [&] (QPoint pos) {

        params.zoom = zoomSlider->value() / 10.0;

        double aspectRatio = static_cast<double>(params.width) / params.height;

        double viewHeight = 2.7 / params.zoom;
        double viewWidth = viewHeight * aspectRatio;

        params.centerX += (static_cast<double>(pos.x()) / params.width - 0.5)
        *viewWidth;

        params.centerY += (0.5 - static_cast<double>(pos.y()) / params.height)
        *viewHeight;

        updateFractal();
    };

    QObject::connect(bluePaletteButton, &QPushButton::clicked,
        &window, [&]() {
            params.palette = ColorPalette::ElectricBlue;
            updateFractal();
            menuOverlay->hide();
        }
    );

    QObject::connect(emeraldPaletteButton, &QPushButton::clicked,
        &window, [&]() {
            params.palette = ColorPalette::Emerald;
            updateFractal();
            menuOverlay->hide();
        }
    );

    QObject::connect(nebulaPaletteButton, &QPushButton::clicked,
        &window, [&]() {
            params.palette = ColorPalette::Nebula;
            updateFractal();
            menuOverlay->hide();
        }
    );

    QObject::connect(infernoPaletteButton, &QPushButton::clicked,
        &window, [&]() {
            params.palette = ColorPalette::Inferno;
            updateFractal();
            menuOverlay->hide();
        }
    );

    QObject::connect(galaxyPaletteButton, &QPushButton::clicked,
        &window, [&]() {
            params.palette = ColorPalette::Galaxy;
            updateFractal();
            menuOverlay->hide();
        }
    );

    QObject::connect(
        zoomSlider,
        &QSlider::valueChanged,
        &window,
        [&] (int) {
            updateFractal();
        }
    );

    QObject::connect(realSlider,
    &QSlider::valueChanged,
    &window, [&] (int value) {
        params.cReal = value / 1000.0;
        realLabel->setText(
            QString("C Real: %1").arg(params.cReal, 0, 
    'f', 3));
    }
    );

    QObject::connect(imagSlider,
    &QSlider::valueChanged,
    &window, [&] (int value) {
        params.cImag = value / 1000.0;
        imagLabel->setText(
            QString("C Imag: %1").arg(params.cImag, 0,
    'f', 3));
    }
    );

    QObject::connect(realSlider,
    &QAbstractSlider::sliderReleased,
    &window, [&] () {
        updateFractal();
    }
    );

    QObject::connect(imagSlider,
    &QAbstractSlider::sliderReleased,
    &window, [&] () {
        updateFractal();
    }
    );

    QObject::connect(
        zoomInButton,
        &QPushButton::clicked,
        zoomSlider,
        [zoomSlider]() {
            zoomSlider->setValue(zoomSlider->value() + 5);
        }
    );

    QObject::connect(
        zoomOutButton,
        &QPushButton::clicked,
        zoomSlider,
        [zoomSlider]() {
            zoomSlider->setValue(zoomSlider->value() - 5);
        }
    );

    QObject::connect(
        resetButton,
        &QPushButton::clicked,
        zoomSlider,
        [zoomSlider]() {
            zoomSlider->setValue(10);
        }
    );


    layout->addWidget(title);
    layout->addLayout(headerLayout);
    layout->addWidget(imageLabel);
    layout->addLayout(controls);
    layout->addLayout(realControls);
    layout->addLayout(imagControls);
    layout->addWidget(discoveryInfo);
    layout->addLayout(discoveryControls);

    updateFractal();

    central->setStyleSheet("background-color: #10121c;");

    window.setCentralWidget(central);
    window.show();

    return app.exec();
}
