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
JuliaParameters &params)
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

    #pragma omp parallel for schedule(static)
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

            QRbg color;

            if (iterations == params.maxIterations) {
                row[x] = qRgb(5, 8, 20);
            }
            else {
                double t = static_cast<double>(iterations) /
                    params.maxIterations;

                int red = 0;
                int green = 0;
                int blue = 0;

                switch (params.palette) {

                case ColorPalette::ElectricBlue:
                    red = static_cast<int>(20 + 30 * t);
                    green = static_cast<int>(100 + 155 * t);
                    blue = 255;
                    break;

                case ColorPalette::Emerald:
                    red = static_cast<int>(10 + 40 * t);
                    green = static_cast<int>(120 + 135 * t);
                    blue = static_cast<int>(50 + 100 * t);
                    break;

                case ColorPalette::Nebula:
                    red = static_cast<int>(100 + 155 * t);
                    green = static_cast<int>(20 + 80 * t);
                    blue = static_cast<int>(150 + 105 * t);
                    break;

                case ColorPalette::Inferno:
                    red = 255;
                    green = static_cast<int>(30 + 180 * t);
                    blue = static_cast<int>(10 + 40 * t);
                    break;
                }

                color = qRbg(red, green, blue);
        }

        row[x] = color;
            }
        }
    }

    return image;
}
