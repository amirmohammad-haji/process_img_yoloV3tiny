#include "process_image.h"
#include <QFileDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDebug>
#include <fstream>
#include <string>

// تابع کمکی برای خواندن آدرس فایل‌ها از فایل متنی
std::vector<std::string> readModelPaths(const std::string& filename) {
    std::vector<std::string> paths;
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            paths.push_back(line);
        }
    }
    return paths;
}

process_image::process_image(QWidget *parent)
    : QWidget(parent), yolo(nullptr)
{
    select_image = new QPushButton("Select Image", this);
    process = new QPushButton("Process", this);

    imageLabel = new QLabel();
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setFixedSize(600, 600);
    imageLabel->setStyleSheet("border: 2px dashed gray;");

    QHBoxLayout *hbox = new QHBoxLayout();
    QVBoxLayout *vbox = new QVBoxLayout(this);

    hbox->addWidget(select_image);
    hbox->addWidget(process);

    vbox->addWidget(imageLabel);
    vbox->addLayout(hbox);

    connect(select_image, &QPushButton::clicked, this, &process_image::loadImage);
    connect(process, &QPushButton::clicked, this, &process_image::processImage);

    // خواندن آدرس مدل‌ها از فایل متنی
    std::vector<std::string> modelPaths = readModelPaths("model_paths.txt");

    if (modelPaths.size() < 3) {
        QMessageBox::critical(this, "Error", "model_paths.txt must contain at least 3 lines:\n1. cfg path\n2. weights path\n3. names path");
        return;
    }

    qDebug() << "YOLO model paths:";
    for (const auto& p : modelPaths) {
        qDebug() << QString::fromStdString(p);
    }

    yolo = new YOLODetector(
        modelPaths[0],
        modelPaths[1],
        modelPaths[2]
        );
}

void process_image::loadImage() {
    imagePath = QFileDialog::getOpenFileName(this, "Select Image", "", "Images (*.png *.jpg *.jpeg)");
    if (imagePath.isEmpty()) return;

    image = cv::imread(imagePath.toStdString());
    if (image.empty()) {
        QMessageBox::warning(this, "Error", "Failed to load image");
        return;
    }

    cv::Mat resized;
    cv::resize(image, resized, cv::Size(600, 600));
    cv::Mat rgb;
    cv::cvtColor(resized, rgb, cv::COLOR_BGR2RGB);
    QImage qimg(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888);
    imageLabel->setPixmap(QPixmap::fromImage(qimg.copy()));
}

void process_image::processImage() {
    if (image.empty()) {
        QMessageBox::warning(this, "Error", "Load an image first.");
        return;
    }

    qDebug() << "Start detection";
    cv::Mat result = yolo->detect(image);
    qDebug() << "Detection finished";

    cv::Mat resized;
    cv::resize(result, resized, cv::Size(600, 600));
    cv::Mat rgb;
    cv::cvtColor(resized, rgb, cv::COLOR_BGR2RGB);
    QImage qimg(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888);
    imageLabel->setPixmap(QPixmap::fromImage(qimg.copy()));
}
