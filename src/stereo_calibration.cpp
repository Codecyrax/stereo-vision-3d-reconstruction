/*
 * Author: Zico (codecyrax)
 * Created: 2024 @ TUGraz
 */

#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    cv::FileStorage fs("camera_calibration_results.yaml", cv::FileStorage::READ);
    if (!fs.isOpened()) {
        std::cerr << "Failed to open camera_calibration_results.yaml" << std::endl;
        return -1;
    }

    cv::Mat cameraMatrixLeft, distCoeffsLeft;
    fs["left_camera_matrix"] >> cameraMatrixLeft;
    fs["left_distortion_coefficients"] >> distCoeffsLeft;

    cv::Mat cameraMatrixRight, distCoeffsRight;
    fs["right_camera_matrix"] >> cameraMatrixRight;
    fs["right_distortion_coefficients"] >> distCoeffsRight;

    fs.release();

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

    cv::Mat R, T, E, F;
    double rms = cv::stereoCalibrate(objectPoints, imagePointsLeft, imagePointsRight,
                                     cameraMatrixLeft, distCoeffsLeft,
                                     cameraMatrixRight, distCoeffsRight,
                                     imgLeft.size(), R, T, E, F,
                                     cv::CALIB_FIX_INTRINSIC | cv::CALIB_USE_INTRINSIC_GUESS);

    std::cout << "Stereo Calibration RMS Error: " << rms << std::endl;
    std::cout << "Rotation Matrix:\n" << R << std::endl;
    std::cout << "Translation Vector:\n" << T << std::endl;
    std::cout << "Essential Matrix:\n" << E << std::endl;
    std::cout << "Fundamental Matrix:\n" << F << std::endl;

    cv::FileStorage fs_save("stereo_calibration_results.yaml", cv::FileStorage::WRITE);
    if (!fs_save.isOpened()) {
        std::cerr << "Failed to open stereo_calibration_results.yaml for writing" << std::endl;
        return -1;
    }
    fs_save << "R" << R;
    fs_save << "T" << T;
    fs_save << "RMS_error" << rms;
    fs_save.release();

    std::cout << "Stereo calibration results saved to: stereo_calibration_results.yaml" << std::endl;

    return 0;
}

