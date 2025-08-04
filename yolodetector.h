#ifndef YOLODETECTOR_H
#define YOLODETECTOR_H

#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>

class YOLODetector {
public:
    YOLODetector(const std::string& cfgPath, const std::string& weightsPath, const std::string& namesPath);
    cv::Mat detect(cv::Mat& inputImage);

private:
    cv::dnn::Net net;
    std::vector<std::string> classNames;
    float confThreshold = 0.2;
    float nmsThreshold = 0.4;
    int inputWidth = 600;
    int inputHeight = 600;

    std::vector<std::string> getOutputsNames();
};

#endif // YOLODETECTOR_H
