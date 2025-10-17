#include <opencv2/opencv.hpp>
#include <vector>
#include <algorithm>
#include <cmath>

int main()
{
    std::string video_path = "../imgs/video.avi"; 
    std::string output_path = "../imgs/output.avi"; 
    
    cv::VideoCapture cap(video_path);
    if (!cap.isOpened()) {
        std::cout << "无法打开视频文件！" << std::endl;
        return -1;
    }
    
    int frame_width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int frame_height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    double fps = cap.get(cv::CAP_PROP_FPS);
    
    cv::VideoWriter writer(output_path, cv::VideoWriter::fourcc('M','J','P','G'), 
                          fps, cv::Size(frame_width, frame_height));
    
    double max_x_gap = 110.0; 
    double max_y_gap = 50.0; 
    
    cv::Mat frame;
    while (true) {
        cap >> frame;
        if (frame.empty()) {
            break;
        }
        
        cv::Mat gray_img;
        cv::cvtColor(frame, gray_img, cv::COLOR_BGR2GRAY);
        cv::Mat binary_img;
        cv::threshold(gray_img, binary_img, 120, 255, cv::THRESH_BINARY);
        
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(binary_img, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE);
        
        std::vector<cv::RotatedRect> rotated_rects;
        for (const auto & contour : contours) {
            if (contour.size() < 5) continue;
            
            auto rotated_rect = cv::minAreaRect(contour);
            rotated_rects.emplace_back(rotated_rect);
        }
        
        cv::Mat result_frame = frame.clone();
        
        std::vector<cv::Point2f> all_avg_points;
        
        for (const auto & rotated_rect : rotated_rects) {
            std::vector<cv::Point2f> points(4);
            rotated_rect.points(points.data());

            std::sort(points.begin(), points.end(), 
                      [](const cv::Point2f& a, const cv::Point2f& b) {
                          return a.y < b.y;
                      });
            
            cv::Point2f top_avg = (points[0] + points[1]) * 0.5;
            
            cv::Point2f bottom_avg = (points[2] + points[3]) * 0.5;
            
            all_avg_points.push_back(top_avg);
            all_avg_points.push_back(bottom_avg);
            
            cv::circle(result_frame, top_avg, 4, cv::Scalar(255, 0, 0), -1); 
            cv::circle(result_frame, bottom_avg, 4, cv::Scalar(255, 0, 0), -1);
        }
        
        for (size_t i = 0; i < all_avg_points.size(); ++i) {
            for (size_t j = i + 1; j < all_avg_points.size(); ++j) {
                double x_gap = std::abs(all_avg_points[i].x - all_avg_points[j].x);
                double y_gap = std::abs(all_avg_points[i].y - all_avg_points[j].y);
                
                if (x_gap <= max_x_gap && y_gap <= max_y_gap) {
                    cv::line(result_frame, all_avg_points[i], all_avg_points[j], 
                             cv::Scalar(0, 0, 255), 2); 
                }
            }
        }
        
        writer.write(result_frame);
    
    cap.release();
    writer.release();
    cv::destroyAllWindows();
    
    std::cout << "视频处理完成！输出文件: " << output_path << std::endl;
    return 0;
}