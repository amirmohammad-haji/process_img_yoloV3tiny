#ifndef PROCESS_IMAGE_H
#define PROCESS_IMAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QString>
#include <QImage>
#include <QPixmap>

#include "yolodetector.h"

class process_image : public QWidget {
    Q_OBJECT

public:
    process_image(QWidget *parent = nullptr);

private slots:
    void loadImage();
    void processImage();

private:
    QPushButton *select_image;
    QPushButton *process;
    QLabel *imageLabel;

    QString imagePath;
    cv::Mat image;

    YOLODetector* yolo;
};

#endif // PROCESS_IMAGE_H
