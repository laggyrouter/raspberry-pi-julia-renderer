#include "julia_renderer.h"

#include <QColor>
#include <QImage>
#include <omp.h>
#include <cmath>
#include <vector>
#include <algorithm>
#include <initializer_list>

static int calculateIterations(
    double x,
    double y,
    double cReal,
    double cImag,
    int maxIterations)
{
    int iteration = 0;

    while (iteration < maxIterations) {
        double newX = x * x - y * y + cReal;
        double newY = 2.0 * x * y + cImag;

        x = newX;
        y = newY;

        if (x * x + y * y > 4.0) {
            break;
        }

        iteration++;
    }

    return iteration;
}

static QColor gradientColor(
    double t,
    std::initializer_list<QColor> stops)
{
    t = std::clamp(t, 0.0, 1.0);

    double position = t * (stops.size() - 1);
    int index = static_cast<int>(position);
    double blend = position - index;

    if (index >= static_cast<int>(stops.size()) - 1) {
        return *(stops.end() - 1);
    }

    const QColor &start = *(stops.begin() + index);
    const QColor &end = *(stops.begin() + index + 1);

    return QColor(
        static_cast<int>(start.red() +
            (end.red() - start.red())
*blend),
        static_cast<int>(start.green() +
        (end.green() -
start.green()) * blend),
        static_cast<int>(start.blue() +
        (end.blue() - start.blue())
* blend)
    );
}

QImage JuliaRenderer::render(const
JuliaParameters &params, int threadCount)
{
    QImage image(
        params.width,
        params.height,
        QImage::Format_RGB32
    );

    const double aspectRatio =
        static_cast<double>(params.width) /
    params.height;

    const double viewHeight = 2.7 / params.zoom;
    const double viewWidth = viewHeight * aspectRatio;

    const int threads = threadCount > 0
        ? threadCount
        : omp_get_max_threads();

    #pragma omp parallel for schedule(static) num_threads(threads)
    for (int y = 0; y < params.height; y++) {

        QRgb *row = reinterpret_cast<QRgb
        *>(image.scanLine(y));

        for (int x = 0; x < params.width; x++) {

            double real = params.centerX +
            (static_cast<double> (x) / params.width - 0.5)
            *viewWidth;

            double imag = params.centerY +
            (0.5 - static_cast<double>(y) / params.height)
            *viewHeight;

            int iterations = calculateIterations(
            real,
            imag,
            params.cReal,
            params.cImag,
            params.maxIterations
            );

            QRgb color;

            const int backgroundCutoff = 20;

            if (iterations == params.maxIterations ||
                iterations <= backgroundCutoff) {
                color = qRgb(3, 4, 12);
            }
            else {
                double t = static_cast<double>(iterations - backgroundCutoff) /
                   (params.maxIterations - backgroundCutoff);

                QColor paletteColor;

                switch (params.palette) {

                case ColorPalette::ElectricBlue:
                    paletteColor = gradientColor(t, {
                        QColor(2, 5, 25),
                        QColor(5, 35, 110),
                        QColor(0, 130, 255),
                        QColor(0, 230, 255),
                        QColor(210, 250, 255)
                    });
                    break;

                case ColorPalette::Emerald:
                    paletteColor = gradientColor(t, {
                        QColor(1, 12, 5),
                        QColor(0, 65, 25),
                        QColor(0, 150, 75),
                        QColor(0, 220, 130),
                        QColor(190, 255, 100)
                    });
                    break;

                case ColorPalette::Nebula:
                    paletteColor = gradientColor(t, {
                        QColor(12, 2, 30),
                        QColor(65, 15, 120),
                        QColor(150, 25, 190),
                        QColor(240, 55, 160),
                        QColor(255, 190, 240)
                    });
                    break;

                case ColorPalette::Inferno:
                    paletteColor = gradientColor(t, {
                        QColor(5, 2, 5),
                        QColor(65, 0, 10),
                        QColor(180, 5, 15),
                        QColor(255, 55, 5),
                        QColor(255, 145, 15),
                        QColor(255, 235, 100)
                    });
                    break;

                case ColorPalette::Galaxy:
                    paletteColor = gradientColor(t, {
                        QColor(15, 5, 50),
                        QColor(65, 15, 160),
                        QColor(180, 20, 210),
                        QColor(20, 110, 255),
                        QColor(0, 220, 210),
                        QColor(255, 70, 160),
                        QColor(255, 210, 100)
                    });
                    break;
                }

                color = paletteColor.rgb();
                }

                 row[x] = color;
            }
        }
    return image;
}
