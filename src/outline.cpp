#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    string image_path = "/home/hyperlee/桌面/exit.jpg";
    
    Mat image = imread(image_path);
    if (image.empty()) {
        cout << "无法读取图片: " << image_path << endl;
        return -1;
    }
    
    Mat gray;
    cvtColor(image, gray, COLOR_BGR2GRAY);
    
    Mat blurred;
    GaussianBlur(gray, blurred, Size(5, 5), 0);
    
    Mat edges;
    Canny(blurred, edges, 50, 150);
    
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(edges, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    
    Mat contour_only = Mat(image.size(), CV_8UC3, Scalar(255, 255, 255));
    
    RNG rng(12345); 
    
    for(size_t i = 0; i < contours.size(); i++) {
        Scalar color = Scalar(rng.uniform(0, 256), rng.uniform(0, 256), rng.uniform(0, 256));
        drawContours(contour_only, contours, static_cast<int>(i), color, 2);
    }

    //black
    //Mat contour_only = Mat::zeros(image.size(), CV_8UC3);
    //drawContours(contour_only, contours, -1, Scalar(255, 255, 255), 2);
    
    namedWindow("Original Image", WINDOW_NORMAL);
    imshow("Original Image", image);
    
    namedWindow("Contours Only", WINDOW_NORMAL);
    imshow("Contours Only", contour_only);
    
    imwrite("/home/hyperlee/桌面/exit_contours_only_white.jpg", contour_only);
    
    cout << "找到 " << contours.size() << " 个轮廓" << endl;
    cout << "纯轮廓图像已保存为 exit_contours_only_white.jpg" << endl;
    
    waitKey(0);
    destroyAllWindows();
    
    return 0;
}
