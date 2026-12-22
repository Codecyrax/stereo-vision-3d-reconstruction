/*
 * Author: Zico (codecyrax)
 * Created: 2024 @ TUGraz
 */
#include <iostream>
#include <fstream>
#include <opencv2/opencv.hpp>

int main() {
    // Load the input images
    cv::Mat imgLeft = cv::imread("STEREO_DATA/stereo_data/left/picture_000001.png", cv::IMREAD_COLOR);
    cv::Mat imgRight = cv::imread("STEREO_DATA/stereo_data/right/picture_000001.png", cv::IMREAD_COLOR);

    if (imgLeft.empty() || imgRight.empty()) {
        std::cerr << "Error: Failed to load input images!" << std::endl;
        return -1;
    }

    // Load camera calibration parameters
    cv::FileStorage fs("camera_calibration_results.yaml", cv::FileStorage::READ);
    if (!fs.isOpened()) {
        std::cerr << "Error: Failed to open camera calibration parameter file!" << std::endl;
        return -1;
    }

    cv::Mat cameraMatrixLeft, distCoeffsLeft, cameraMatrixRight, distCoeffsRight;
    fs["left_camera_matrix"] >> cameraMatrixLeft;
    fs["left_distortion_coefficients"] >> distCoeffsLeft;
    fs["right_camera_matrix"] >> cameraMatrixRight;
    fs["right_distortion_coefficients"] >> distCoeffsRight;
    fs.release();

    // Load stereo calibration parameters for extrinsic parameters
    cv::FileStorage fs_stereo("stereo_calibration_results.yaml", cv::FileStorage::READ);
    if (!fs_stereo.isOpened()) {
        std::cerr << "Error: Failed to open stereo calibration parameter file!" << std::endl;
        return -1;
    }

    cv::Mat R, T;
    fs_stereo["R"] >> R;
    fs_stereo["T"] >> T;
    fs_stereo.release();

    // Perform stereo rectification
    cv::Mat R1, R2, P1, P2, Q;
    cv::Rect validROI[2];
    cv::stereoRectify(cameraMatrixLeft, distCoeffsLeft, cameraMatrixRight, distCoeffsRight,
                      imgLeft.size(), R, T, R1, R2, P1, P2, Q,
                      cv::CALIB_ZERO_DISPARITY, -1, imgLeft.size(), &validROI[0], &validROI[1]);

    // Remap the images to rectify them
    cv::Mat imgRectLeft, imgRectRight;
    cv::Mat mapLeftX, mapLeftY, mapRightX, mapRightY;
    cv::initUndistortRectifyMap(cameraMatrixLeft, distCoeffsLeft, R1, P1, imgLeft.size(), CV_32FC1, mapLeftX, mapLeftY);
    cv::initUndistortRectifyMap(cameraMatrixRight, distCoeffsRight, R2, P2, imgRight.size(), CV_32FC1, mapRightX, mapRightY);
    cv::remap(imgLeft, imgRectLeft, mapLeftX, mapLeftY, cv::INTER_LINEAR);
    cv::remap(imgRight, imgRectRight, mapRightX, mapRightY, cv::INTER_LINEAR);

    // Save rectified images
    cv::imwrite("rectified_left.png", imgRectLeft);
    cv::imwrite("rectified_right.png", imgRectRight);

    // Compute disparity map
    cv::Ptr<cv::StereoSGBM> matcher = cv::StereoSGBM::create(0, 64, 3);
    cv::Mat disparity;
    matcher->compute(imgRectLeft, imgRectRight, disparity);

    // Save disparity map
    cv::imwrite("disparity_image.png", disparity);

    // Compute 3D points from disparity image
    cv::Mat points3D;
    cv::reprojectImageTo3D(disparity, points3D, Q);

    // Write to PLY file with color information
    std::ofstream plyFile("point_cloud.ply");
    if (!plyFile.is_open()) {
        std::cerr << "Error: Failed to open PLY file for writing!" << std::endl;
        return -1;
    }

    // Write PLY header
    plyFile << "ply" << std::endl;
    plyFile << "format ascii 1.0" << std::endl;
    plyFile << "element vertex " << points3D.rows * points3D.cols << std::endl;
    plyFile << "property float x" << std::endl;
    plyFile << "property float y" << std::endl;
    plyFile << "property float z" << std::endl;
    plyFile << "property uchar red" << std::endl;
    plyFile << "property uchar green" << std::endl;
    plyFile << "property uchar blue" << std::endl;
    plyFile << "end_header" << std::endl;

    // Write vertex data with color
    for (int y = 0; y < points3D.rows; ++y) {
        for (int x = 0; x < points3D.cols; ++x) {
            const cv::Vec3f& point = points3D.at<cv::Vec3f>(y, x);
            const cv::Vec3b& color = imgRectLeft.at<cv::Vec3b>(y, x); // Use left image for color
            plyFile << point[0] << " " << point[1] << " " << point[2] << " ";
            plyFile << static_cast<int>(color[2]) << " " << static_cast<int>(color[1]) << " " << static_cast<int>(color[0]) << std::endl;
        }
    }

    plyFile.close();

    std::cout << "Point cloud with color saved successfully!" << std::endl;

    return 0;
}
