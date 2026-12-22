"""

Author: Zico (codecyrax)
Created: 2023 dec 19 @TUGraz
"""
    
#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    cv::Size patternSize(8, 5);
    float squareSize = 30.0f;

    std::vector<cv::Point3f> objPoints;
    for (int y = 0; y < patternSize.height; ++y) {
        for (int x = 0; x < patternSize.width; ++x) {
            objPoints.emplace_back(x * squareSize, y * squareSize, 0);
        }
    }

    std::vector<std::vector<cv::Point3f>> objectPoints;
    std::vector<std::vector<cv::Point2f>> imagePointsLeft;
    std::vector<std::vector<cv::Point2f>> imagePointsRight;

    std::vector<cv::String> leftImages, rightImages;
    cv::glob("CALIB_DATA/left/*.png", leftImages);
    cv::glob("CALIB_DATA/right/*.png", rightImages);

    cv::Mat imgLeft, imgRight;
    cv::Mat grayLeft, grayRight;
    for (size_t i = 0; i < leftImages.size(); ++i) {
        imgLeft = cv::imread(leftImages[i]);
        imgRight = cv::imread(rightImages[i]);

        cv::cvtColor(imgLeft, grayLeft, cv::COLOR_BGR2GRAY);
        cv::cvtColor(imgRight, grayRight, cv::COLOR_BGR2GRAY);

        std::vector<cv::Point2f> cornersLeft, cornersRight;
        bool foundLeft = cv::findChessboardCorners(grayLeft, patternSize, cornersLeft);
        bool foundRight = cv::findChessboardCorners(grayRight, patternSize, cornersRight);

        if (foundLeft && foundRight) {
            cv::cornerSubPix(grayLeft, cornersLeft, cv::Size(11, 11), cv::Size(-1, -1),
                             cv::TermCriteria(cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 30, 0.1));
            cv::cornerSubPix(grayRight, cornersRight, cv::Size(11, 11), cv::Size(-1, -1),
                             cv::TermCriteria(cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 30, 0.1));

            objectPoints.push_back(objPoints);
            imagePointsLeft.push_back(cornersLeft);
            imagePointsRight.push_back(cornersRight);

            cv::drawChessboardCorners(imgLeft, patternSize, cornersLeft, foundLeft);
            cv::drawChessboardCorners(imgRight, patternSize, cornersRight, foundRight);
            cv::imshow("Left", imgLeft);
            cv::imshow("Right", imgRight);
            cv::waitKey(500);
           
        } else {
            std::cerr << "Chessboard not found in image " << i << std::endl;
        }
    }

    cv::Mat cameraMatrixLeft, distCoeffsLeft;
    double rmsLeft = cv::calibrateCamera(objectPoints, imagePointsLeft, imgLeft.size(),
                                          cameraMatrixLeft, distCoeffsLeft, cv::noArray(), cv::noArray());

    cv::Mat cameraMatrixRight, distCoeffsRight;
    double rmsRight = cv::calibrateCamera(objectPoints, imagePointsRight, imgRight.size(),
                                           cameraMatrixRight, distCoeffsRight, cv::noArray(), cv::noArray());

    std::cout << "Left Camera Calibration Results:" << std::endl;
    std::cout << "Camera matrix:" << std::endl << cameraMatrixLeft << std::endl;
    std::cout << "Distortion coefficients:" << std::endl << distCoeffsLeft << std::endl;
    std::cout << "RMS error: " << rmsLeft << std::endl << std::endl;

    std::cout << "Right Camera Calibration Results:" << std::endl;
    std::cout << "Camera matrix:" << std::endl << cameraMatrixRight << std::endl;
    std::cout << "Distortion coefficients:" << std::endl << distCoeffsRight << std::endl;
    std::cout << "RMS error: " << rmsRight << std::endl;

std::cout << "Left Camera Calibration Parameters:" << std::endl;
std::cout << "fx: " << cameraMatrixLeft.at<double>(0, 0) << std::endl;
std::cout << "fy: " << cameraMatrixLeft.at<double>(1, 1) << std::endl;
std::cout << "cx: " << cameraMatrixLeft.at<double>(0, 2) << std::endl;
std::cout << "cy: " << cameraMatrixLeft.at<double>(1, 2) << std::endl;
std::cout << "k1: " << distCoeffsLeft.at<double>(0) << std::endl;
std::cout << "k2: " << distCoeffsLeft.at<double>(1) << std::endl;
std::cout << "p1: " << distCoeffsLeft.at<double>(2) << std::endl;
std::cout << "p2: " << distCoeffsLeft.at<double>(3) << std::endl;
std::cout << "k3: " << distCoeffsLeft.at<double>(4) << std::endl;

std::cout << "Right Camera Calibration Parameters:" << std::endl;
std::cout << "fx: " << cameraMatrixRight.at<double>(0, 0) << std::endl;
std::cout << "fy: " << cameraMatrixRight.at<double>(1, 1) << std::endl;
std::cout << "cx: " << cameraMatrixRight.at<double>(0, 2) << std::endl;
std::cout << "cy: " << cameraMatrixRight.at<double>(1, 2) << std::endl;
std::cout << "k1: " << distCoeffsRight.at<double>(0) << std::endl;
std::cout << "k2: " << distCoeffsRight.at<double>(1) << std::endl;
std::cout << "p1: " << distCoeffsRight.at<double>(2) << std::endl;
std::cout << "p2: " << distCoeffsRight.at<double>(3) << std::endl;
std::cout << "k3: " << distCoeffsRight.at<double>(4) << std::endl;

    cv::FileStorage fs("camera_calibration_results.yaml", cv::FileStorage::WRITE);
    fs << "left_camera_matrix" << cameraMatrixLeft;
    fs << "left_distortion_coefficients" << distCoeffsLeft;
    fs << "right_camera_matrix" << cameraMatrixRight;
    fs << "right_distortion_coefficients" << distCoeffsRight;
    fs << "left_rms_error" << rmsLeft;
    fs << "right_rms_error" << rmsRight;
    fs.release();

    std::cout << "Calibration results saved to: camera_calibration_results.yaml" << std::endl;

    return 0;
}

