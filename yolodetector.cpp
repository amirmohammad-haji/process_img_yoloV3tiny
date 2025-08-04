#include "yolodetector.h"
#include <fstream>
#include <QDebug>

YOLODetector::YOLODetector(const std::string& cfgPath, const std::string& weightsPath, const std::string& namesPath) {
    net = cv::dnn::readNetFromDarknet(cfgPath, weightsPath);
    net.setPreferableBackend(cv::dnn::DNN_BACKEND_OPENCV);
    net.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);

    std::ifstream ifs(namesPath);
    std::string line;
    while (std::getline(ifs, line)) {
        classNames.push_back(line);
    }
    qDebug() << "Loaded" << classNames.size() << "class names";
}

cv::Mat YOLODetector::detect(cv::Mat& inputImage) {
    cv::Mat img = inputImage.clone();  // کپی تصویر برای پردازش

    cv::Mat blob;
    cv::dnn::blobFromImage(img, blob, 1 / 255.0, cv::Size(inputWidth, inputHeight), cv::Scalar(), true, false);
    net.setInput(blob);

    std::vector<cv::Mat> outputs;
    net.forward(outputs, getOutputsNames());

    std::vector<int> classIds;
    std::vector<float> confidences;
    std::vector<cv::Rect> boxes;

    for (auto& output : outputs) {
        float* data = (float*)output.data;
        for (int i = 0; i < output.rows; ++i, data += output.cols) {
            float score = data[4];
            if (score > confThreshold) {
                cv::Mat scores = output.row(i).colRange(5, output.cols);
                cv::Point classIdPoint;
                double confidence;
                minMaxLoc(scores, 0, &confidence, 0, &classIdPoint);
                if (confidence > confThreshold) {
                    int centerX = (int)(data[0] * img.cols);
                    int centerY = (int)(data[1] * img.rows);
                    int width = (int)(data[2] * img.cols);
                    int height = (int)(data[3] * img.rows);
                    int left = centerX - width / 2;
                    int top = centerY - height / 2;

                    classIds.push_back(classIdPoint.x);
                    confidences.push_back((float)confidence);
                    boxes.push_back(cv::Rect(left, top, width, height));
                }
            }
        }
    }

    std::vector<int> indices;
    cv::dnn::NMSBoxes(boxes, confidences, confThreshold, nmsThreshold, indices);

    for (int idx : indices) {
        cv::Rect box = boxes[idx];
        cv::rectangle(img, box, cv::Scalar(0, 255, 0), 2);
        std::string label = classNames[classIds[idx]] + ": " + cv::format("%.2f", confidences[idx]);
        cv::putText(img, label, box.tl(), cv::FONT_HERSHEY_SIMPLEX, 3, cv::Scalar(0, 0, 255), 4);
    }

    return img;
}

std::vector<std::string> YOLODetector::getOutputsNames() {
    std::vector<int> outLayers = net.getUnconnectedOutLayers();
    std::vector<std::string> layerNames = net.getLayerNames();
    std::vector<std::string> outputNames;
    for (int i : outLayers)
        outputNames.push_back(layerNames[i - 1]);
    return outputNames;
}
