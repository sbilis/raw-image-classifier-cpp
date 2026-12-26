#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <limits>

struct Image {
    int rows;
    int cols;
    int channels;
    std::vector<uchar> pixeldata;
    std::string imagepath;
};

struct Sample {
    Image image;
    std::string label;
};

Image loadImage(const std::string& path) {
    cv::Mat img = cv::imread(path, cv::IMREAD_COLOR);

    if (img.empty()) {
        return {0, 0, 0, {}, path};
    }
    cv::resize(img, img, cv::Size(32, 32));
    if (!img.isContinuous()) {
        img = img.clone();
    }

    std::vector<uchar> pixels(img.data, img.data + img.total() * img.elemSize());
    return {img.rows, img.cols, img.channels(), std::move(pixels), path};
}

double distance(const std::vector<uchar>& a, const std::vector<uchar>& b) {
    double total = 0;
    for (std::size_t i = 0; i < a.size(); i++) {
        int diff = static_cast<int>(a[i]) - static_cast<int>(b[i]);
        total += diff * diff;
    }
    return total;
}

std::string predict(const std::vector<Sample>& samples, const Image& mystery) {
    double best = std::numeric_limits<double>::max();
    std::string label = "unknown";

    for (const Sample& s : samples) {
        double d = distance(s.image.pixeldata, mystery.pixeldata);

        if (d < best) {
            best = d;
            label = s.label;
        }   std::cout << "  " << s.image.imagepath << ": " << d << "\n";

    }
    return label;
}

int main() {
    std::string dir = "images/";

    std::vector<Sample> samples = {
        {loadImage(dir + "apple1.jpg"), "apple"},
        {loadImage(dir + "apple2.jpg"), "apple"},
        {loadImage(dir + "apple3.jpg"), "apple"},
        {loadImage(dir + "banana1.jpg"), "banana"},
        {loadImage(dir + "banana2.jpg"), "banana"},
        {loadImage(dir + "banana3.jpg"), "banana"},
        {loadImage(dir + "grape1.jpg"), "grape"},
        {loadImage(dir + "grape2.jpg"), "grape"},
        {loadImage(dir + "grape3.jpg"), "grape"}
    };

    for (const Sample& s : samples) {
        if (s.image.pixeldata.empty()) {
            std::cerr << "Failed to load " << s.image.imagepath << "\n";
            return 1;
        }
    }

    for (const std::string name : {"mysterypear", "mysterystrawberry"}) {
        Image mystery = loadImage(dir + name + ".jpg");
        if (mystery.pixeldata.empty()) {
            std::cerr << "Failed to load " << name << "\n";
            return 1;
        }
        std::cout << name << " -> \n" << predict(samples, mystery) << "\n";
    }

    return 0;
}
