/*
Steps :- 
1. define a circle of radius = 3(16 pixels),
2. visit each pixel
3. if the pixel intensity is more than Ip + t or less than Ip - t, then store the pixel information and the position of the pixel oin the sequence of 16 pixels
*/

/*
#include <opencv>
#include <iostream>

int main()
{
  img = cv2::imRead("image_path");
  img_gray = cv2::Gray(img);
  
  // define circle
  int dx[16] = {0,1,2,3,3,3,2,1,0,-1,-2,-3,-3,-3,-2,-1};
  int dy[16] = {-3,-3,-2,-1,0,1,2,3,3,3,2,1,0,-1,-2,-3};
  
  int idx[4] = {1,3,5,9};
  
  for (int i = 0; i<width; i++) {
    for (int j = 0; j<height; j++) {
      Ip = img_gray[i][j];
      
      for (int k = 0; k<4; k++) {
        Ik = img_gray[dx[idx[k]]][dy[idx[k]]];
        diff = Ip - Ik;
        if (diff > thresh) counthigh++;
        else if (diff < thresh) countlow++;
        else continue;
      }
      if (counthigh >= 3 || countlow >= 3) {
        std::cout<<"corner point"<<std::endl;
      }
     }
   }
   return 0;
 }
 */
 
 /*
 #include <opencv2/opencv.hpp>
 #include <iostream>
 
 int main()
 {
   cv::Mat img = cv::imread("/home/abhilash/opencv_practice/fame_0.jpg", cv::IMREAD_GRAYSCALE);
   
   if (img.empty()) {
      std::cout << "Image not found" << std::endl;
      return -1;
    }
    
    int width = img.cols;
    int height = img.rows;
    
    int thresh = 20;
    
    // FAST circle offsets
    int dx[16] = {0,1,2,3,3,3,2,1,0,-1,-2,-3,-3,-3,-2,-1};
    int dy[16] = {-3,-3,-2,-1,0,1,2,3,3,3,2,1,0,-1,-2,-3};
    
    
    // FAST 4-point test indices
    int idx[4] = {0,4,8,12};
    
    for (int y = 3; y < height - 3; y++) {
      for (int x = 3; x < width - 3; x++) {
        int Ip = img.at<uchar>(y, x);
        int count_high = 0;
        int count_low = 0;
        
        for (int k = 0; k < 4; k++) {
        
          int nx = x + dx[idx[k]];
          int ny = y + dy[idx[k]];
          int Ik = img.at<uchar>(ny,nx);
          
          if (Ik > Ip + thresh)
            count_high++;
          else if (Ik < Ip - thresh) 
            count_low++;
        }
        
        if (count_high >= 3 || count_low >= 3) 
          std::cout << "Corner candidate at : (" << x << ", " << y << ")\n";
      }
    }
    
    return 0;
 }
 */
 
 
/* 
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

bool isFASTCorner(const cv::Mat& img, int x, int y, int thresh)
{
    int Ip = img.at<uchar>(y, x);

    int dx[16] = {0,1,2,3,3,3,2,1,0,-1,-2,-3,-3,-3,-2,-1};
    int dy[16] = {-3,-3,-2,-1,0,1,2,3,3,3,2,1,0,-1,-2,-3};

    int state[16];

    for (int i = 0; i < 16; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        int Ik = img.at<uchar>(ny, nx);

        if (Ik > Ip + thresh) state[i] = 1;
        else if (Ik < Ip - thresh) state[i] = -1;
        else state[i] = 0;
    }

    for (int i = 0; i < 16; i++) {

        int count_bright = 0;
        int count_dark = 0;

        for (int j = 0; j < 12; j++) {

            int idx = (i + j) % 16;

            if (state[idx] == 1) {
                count_bright++;
                count_dark = 0;
            }
            else if (state[idx] == -1) {
                count_dark++;
                count_bright = 0;
            }
            else {
                break;
            }

            if (count_bright == 12 || count_dark == 12)
                return true;
        }
    }

    return false;
}

int main()
{
    cv::Mat img_gray = cv::imread(
        "/home/abhilash/opencv_practice/fame_0.jpg",
        cv::IMREAD_GRAYSCALE
    );

    if (img_gray.empty()) {
        std::cout << "Image not found\n";
        return -1;
    }

    // Convert to color for visualization
    cv::Mat img_color;
    cv::cvtColor(img_gray, img_color, cv::COLOR_GRAY2BGR);

    int thresh = 20;

    std::vector<cv::Point> corners;

    for (int y = 3; y < img_gray.rows - 3; y++) {
        for (int x = 3; x < img_gray.cols - 3; x++) {

            // FAST 4-point pre-check
            int dx4[4] = {0, 3, 0, -3};
            int dy4[4] = {-3, 0, 3, 0};

            int Ip = img_gray.at<uchar>(y, x);
            int count_high = 0, count_low = 0;

            for (int k = 0; k < 4; k++) {
                int nx = x + dx4[k];
                int ny = y + dy4[k];

                int Ik = img_gray.at<uchar>(ny, nx);

                if (Ik > Ip + thresh) count_high++;
                else if (Ik < Ip - thresh) count_low++;
            }

            // If candidate → full FAST test
            if (count_high >= 3 || count_low >= 3) {
                if (isFASTCorner(img_gray, x, y, thresh)) {
                    corners.emplace_back(x, y);
                }
            }
        }
    }

    // 🔴 Draw corners
    for (const auto& pt : corners) {
        cv::circle(img_color, pt, 2, cv::Scalar(0, 0, 255), -1);
    }

    std::cout << "Total corners detected: " << corners.size() << std::endl;

    // Show image
    cv::imshow("FAST Corners", img_color);
    cv::waitKey(0);

    // Save output
    cv::imwrite("/home/abhilash/opencv_practice/fast_output.jpg", img_color);

    return 0;
} */

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

struct Corner {
    int x, y;
    int score;
};

int computeScore(const cv::Mat& img, int x, int y, int thresh)
{
    int Ip = img.at<uchar>(y, x);

    int dx[16] = {0,1,2,3,3,3,2,1,0,-1,-2,-3,-3,-3,-2,-1};
    int dy[16] = {-3,-3,-2,-1,0,1,2,3,3,3,2,1,0,-1,-2,-3};

    int max_diff = 0;

    for (int i = 0; i < 16; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        int Ik = img.at<uchar>(ny, nx);
        int diff = std::abs(Ik - Ip);

        if (diff > max_diff)
            max_diff = diff;
    }

    return max_diff;
}

bool isFASTCorner(const cv::Mat& img, int x, int y, int thresh)
{
    int Ip = img.at<uchar>(y, x);

    int dx[16] = {0,1,2,3,3,3,2,1,0,-1,-2,-3,-3,-3,-2,-1};
    int dy[16] = {-3,-3,-2,-1,0,1,2,3,3,3,2,1,0,-1,-2,-3};

    int state[16];

    for (int i = 0; i < 16; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        int Ik = img.at<uchar>(ny, nx);

        if (Ik > Ip + thresh) state[i] = 1;
        else if (Ik < Ip - thresh) state[i] = -1;
        else state[i] = 0;
    }

    for (int i = 0; i < 16; i++) {
        int count_bright = 0, count_dark = 0;

        for (int j = 0; j < 12; j++) {
            int idx = (i + j) % 16;

            if (state[idx] == 1) {
                count_bright++;
                count_dark = 0;
            }
            else if (state[idx] == -1) {
                count_dark++;
                count_bright = 0;
            }
            else break;

            if (count_bright == 12 || count_dark == 12)
                return true;
        }
    }

    return false;
}

int main()
{
    cv::Mat img_gray = cv::imread(
        "/home/abhilash/opencv_practice/fame_0.jpg",
        cv::IMREAD_GRAYSCALE
    );

    if (img_gray.empty()) {
        std::cout << "Image not found\n";
        return -1;
    }

    cv::Mat img_color;
    cv::cvtColor(img_gray, img_color, cv::COLOR_GRAY2BGR);

    int thresh = 20;

    std::vector<Corner> corners;

    // Detect corners + compute score
    for (int y = 3; y < img_gray.rows - 3; y++) {
        for (int x = 3; x < img_gray.cols - 3; x++) {

            int dx4[4] = {0, 3, 0, -3};
            int dy4[4] = {-3, 0, 3, 0};

            int Ip = img_gray.at<uchar>(y, x);
            int count_high = 0, count_low = 0;

            for (int k = 0; k < 4; k++) {
                int nx = x + dx4[k];
                int ny = y + dy4[k];

                int Ik = img_gray.at<uchar>(ny, nx);

                if (Ik > Ip + thresh) count_high++;
                else if (Ik < Ip - thresh) count_low++;
            }

            if (count_high >= 3 || count_low >= 3) {
                if (isFASTCorner(img_gray, x, y, thresh)) {
                    int score = computeScore(img_gray, x, y, thresh);
                    corners.push_back({x, y, score});
                }
            }
        }
    }

    // 🔴 Non-Max Suppression (3x3 window)
    std::vector<cv::Point> final_corners;

    for (const auto& c : corners) {
        bool is_max = true;

        for (const auto& other : corners) {
            if (abs(c.x - other.x) <= 1 &&
                abs(c.y - other.y) <= 1) {

                if (other.score > c.score) {
                    is_max = false;
                    break;
                }
            }
        }

        if (is_max)
            final_corners.emplace_back(c.x, c.y);
    }

    // Draw
    for (const auto& pt : final_corners) {
        cv::circle(img_color, pt, 2, cv::Scalar(0, 0, 255), -1);
    }

    std::cout << "Corners after NMS: " << final_corners.size() << std::endl;

    cv::imshow("FAST + NMS", img_color);
    cv::waitKey(0);

    cv::imwrite("/home/abhilash/opencv_practice/fast_nms.jpg", img_color);

    return 0;
}
