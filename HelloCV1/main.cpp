#include "opencv2/opencv.hpp"
#include <iostream>
#include <vector>
#include <string>

// OpenCV 및 표준 네임스페이스 사용
using namespace cv;
using namespace std;

int main() {
    cout << "Starting image processing for circle detection... OpenCV Version: " << CV_VERSION << endl;

    // 1. 이미지 파일 경로 입력받기
    string image_path;
    cout << "Enter the path to the image file: ";
    cin >> image_path;

    // 2. 이미지 로드
    Mat frame = imread(image_path, IMREAD_COLOR);

    // 이미지를 성공적으로 읽었는지 확인
    if (frame.empty()) {
        cerr << "ERROR: Cannot open or read the image file at: " << image_path << endl;
        return -1;
    }

    // 3. 전처리 (Grayscale & Blur)
    Mat gray;
    cvtColor(frame, gray, COLOR_BGR2GRAY); // 흑백으로 변환
    // 가우시안 블러로 노이즈를 줄여 원 검출 정확도 향상
    GaussianBlur(gray, gray, Size(9, 9), 2, 2);

    // 4. 원형 객체 검출 (Hough Circle Transform)
    vector<Vec3f> circles; // 검출된 원 정보(x, y, radius)를 저장할 벡터
    HoughCircles(gray, circles, HOUGH_GRADIENT,
                 1,                // dp: 입력 이미지와 동일한 해상도 사용
                 gray.rows / 16,   // minDist: 원 중심 간의 최소 거리
                 100,              // param1: Canny Edge 검출기의 상위 임계값
                 30,               // param2: 원 검출을 위한 임계값 (작을수록 많은 원 검출)
                 10,               // minRadius: 검출할 원의 최소 반지름
                 300               // maxRadius: 검출할 원의 최대 반지름
    );

    // 5. 가장 큰 원 찾기 및 시각화
    int largest_radius = 0;
    Point largest_center;

    // 검출된 모든 원에 대해 반복
    for (size_t i = 0; i < circles.size(); i++) {
        Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
        int radius = cvRound(circles[i][2]);

        // 일반 원은 초록색으로 그리기
        circle(frame, center, radius, Scalar(0, 255, 0), 2, LINE_AA);

        // 현재 원이 이전에 찾은 가장 큰 원보다 크면 정보 업데이트
        if (radius > largest_radius) {
            largest_radius = radius;
            largest_center = center;
        }
    }

    // 가장 큰 원을 찾았다면, 빨간색으로 굵게 다시 그리기
    if (largest_radius > 0) {
        circle(frame, largest_center, largest_radius, Scalar(0, 0, 255), 3, LINE_AA);
        cout << "Largest circle found at (" << largest_center.x << ", " << largest_center.y
             << ") with radius " << largest_radius << endl;
    } else {
        cout << "No circles were found in the image." << endl;
    }

    // 6. 결과 창 표시
    string window_name = "Circle Detection Result";
    namedWindow(window_name, WINDOW_AUTOSIZE);
    imshow(window_name, frame);

    // 7. 사용자가 키를 누를 때까지 대기
    cout << "Press any key to exit." << endl;
    waitKey(0);

    // 모든 창 닫기
    destroyAllWindows();

    return 0;
}