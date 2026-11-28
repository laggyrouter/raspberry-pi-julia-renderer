#include "julia_renderer.h"

#include <QColor>
#include <QImage>
#include <omp.h>
#include <cmath>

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

                int red = 0;
                int green = 0;
                int blue = 0;

                switch (params.palette) {

                case ColorPalette::ElectricBlue:
                    red = static_cast<int>(5 + 35 * t);
                    green = static_cast<int>(20 + 100 * t);
                    blue = static_cast<int>(55 + 200 * t);
                    break;

                case ColorPalette::Emerald:
                    red = static_cast<int>(3 + 35 * t);
                    green = static_cast<int>(35 + 200 * t);
                    blue = static_cast<int>(15 + 75 * t);
                    break;

                case ColorPalette::Nebula:
                    red = static_cast<int>(25 + 190 * t);
                    green = static_cast<int>(5 + 55 * t);
                    blue = static_cast<int>(45 + 205 * t);
                    break;

                case ColorPalette::Inferno:
                    red = static_cast<int>(70 + 185 * t);
                    green = static_cast<int>(5 + 155 * t);
                    blue = static_cast<int>(2 + 35 * t);
                    break;

                case ColorPalette::Galaxy:
                    int hue = static_cast<int>(t * 360) % 360;
                    QColor rainbow = QColor::fromHsv(hue, 255, 255);

                    red = rainbow.red();
                    green = rainbow.green();
                    blue = rainbow.blue();
                    break;
                }

                color = qRgb(red, green, blue);
                }

                 row[x] = color;
            }
        }
    return image;
}
