#include <iostream>
#include <string>

#include <opencv2/opencv.hpp>

/**
 * @brief Convert a TIFF image from one format to another.
 * @param input_file The path to the input TIFF file.
 * @param output_file The path to the output TIFF file.
 * @return true if conversion is successful, false otherwise.
 */
bool ConvertImage(const std::string& input_file, const std::string& output_file){
    cv::Mat image = cv::imread(input_file);

    if (image.empty()){
        std::cerr << "Error: Could not open or find the image!" << std::endl;
        return false;
    }

    std::cout << "Image loaded: " << input_file << std::endl;
    std::cout << "Image size: " << image.cols << " x " << image.rows << std::endl;
    std::cout << "Image channels: " << image.channels() << std::endl;

    bool success = cv::imwrite(output_file, image);
    if (!success)
    {
        std::cerr << "Error: Could not write the image!" << std::endl;
        return false;
    }

    std::cout << "Image saved: " << output_file << std::endl;
    return true;
}

int main(int argc, char* argv[]) {

    if (argc != 3) {
        std::cerr << "Usage: tiff_convert <input_file> <output_file>" << std::endl;
        return -1;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];

    if (!ConvertImage(input_file, output_file)) {
        return -1;
    }

    return 0;
}