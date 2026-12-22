<img width="2208" height="1242" alt="disparity_image" src="https://github.com/user-attachments/assets/91575860-6697-4bf9-937c-6e13543fcb66" />
<img width="2208" height="1242" alt="disparity_image" src="https://github.com/user-attachments/assets/87fc9814-e1c2-40ac-9b87-7995c15fa3fe" />
# Stereo Vision Calibration & 3D Reconstruction

A C++ and OpenCV pipeline for single-camera intrinsic calibration, stereo extrinsic calibration, epipolar rectification, disparity estimation (StereoSGBM), and dense 3D point cloud reconstruction.

## Repository Structure

```text
stereo-vision-3d-reconstruction/
├── README.md
├── data/
│   ├── CALIB_data/                  # Stereo chessboard calibration & target image pairs
│   └── STEREO_data/
│ 
├── src/
   ├── camera_calibration.cpp       # Task 1: Intrinsic calibration for left & right cameras
   ├── stereo_calibration.cpp       # Task 2: Extrinsic stereo calibration (R, T)
   ├── stereo_matching.cpp          # Task 3: Stereo rectification, SGBM disparity & PLY export
   └── point_cloud.py               # Point cloud processing/visualization script

```
> Run this script on your terminal to download the `CALIB` and `STEREO` dataset needed to run this.
```bash
#!/bin/bash
curl -L -o ~/Downloads/stereo-vision-3d-reconstruction-dataset.zip\
  https://www.kaggle.com/api/v1/datasets/download/codecyrax/stereo-vision-3d-reconstruction-dataset
```

> **Note on Generated Files:** Calibration matrices (`.yaml`), disparity maps (`.png`), and 3D point clouds (`.ply`) are not stored as static inputs—they are generated dynamically in the working directory as you run each step of the pipeline below.

## Prerequisites

* **C++ Compiler:** `g++` (C++11 or later)
* **OpenCV:** OpenCV 4.x (`core`, `imgproc`, `imgcodecs`, `calib3d`, `highgui`)
* **Python 3** *(optional, for `point_cloud.py`)*: `numpy`, `open3d` / `matplotlib`
* **MeshLab** *(optional)*: For inspecting `.ply` point clouds and measuring 3D dimensions

## Build Instructions

Compile each one after the other since they are interdependable C++ executables using `pkg-config`:

```bash
g++ -std=c++11 src/camera_calibration.cpp -o camera_calibration \$(pkg-config --cflags --libs opencv4)
g++ -std=c++11 src/stereo_calibration.cpp -o stereo_calibration \$(pkg-config --cflags --libs opencv4)
g++ -std=c++11 src/stereo_matching.cpp -o stereo_matching \$(pkg-config --cflags --libs opencv4)
```

## Usage

Run the pipeline sequentially from the repository root:

### 1. Single-Camera Calibration
Detects the $8 \times 5$ chessboard corners ($30\text{ mm}$ square size) across left and right calibration image pairs and saves camera matrices ($K$) and distortion coefficients.
```bash
./camera_calibration
```
* **Output:** `camera_calibration_results.yaml`
%YAML:1.0
---
left_camera_matrix: !!opencv-matrix
   rows: 3
   cols: 3
   dt: d
   data: [ 1.3924147798973522e+03, 0., 1.0391263614452346e+03, 0.,
       1.3995415954244670e+03, 6.5109008425845627e+02, 0., 0., 1. ]
left_distortion_coefficients: !!opencv-matrix
   rows: 1
   cols: 5
   dt: d
   data: [ -1.6598706955237555e-01, 9.7395990591319648e-03,
       5.2655037508130128e-04, 7.5584451815990537e-04,
       1.1176657285001385e-02 ]
right_camera_matrix: !!opencv-matrix
   rows: 3
   cols: 3
   dt: d
   data: [ 1.3791419066282272e+03, 0., 1.1400021983961960e+03, 0.,
       1.3851042290090177e+03, 5.6906507618099749e+02, 0., 0., 1. ]
right_distortion_coefficients: !!opencv-matrix
   rows: 1
   cols: 5
   dt: d
   data: [ -1.5702484856043294e-01, -1.3697497833447550e-02,
       4.4269580124188683e-05, -2.5391231241262465e-04,
       2.5751474678561460e-02 ]
left_rms_error: 4.2695400557674701e-01
right_rms_error: 3.3736979583010401e-01

### 2. Stereo Calibration
Loads fixed intrinsics from Step 1 and computes the rotation ($R$) and translation ($T$) between the left and right cameras.
```bash
./stereo_calibration
```
* **Output:** `stereo_calibration_results.yaml`
[camera_calibration_results.yaml](https://github.com/user-attachments/files/36689932/camera_calibration_results.yaml)
### 3. Stereo Rectification & 3D Reconstruction
Reads both generated `.yaml` files, rectifies a target stereo image pair, computes disparity using `cv::StereoSGBM`, reprojects pixels into 3D space via the $Q$ matrix, and exports a colored point cloud.
```bash
./stereo_matching
```
* **Outputs:** `disparity_image.png`, `point_cloud.ply`
  <img width="2208" height="1242" alt="disparity_image" src="https://github.com/user-attachments/assets/6ca74351-ad02-4020-b2e0-70d8cdd783a2" />
  Disparity-image
  
<img width="958" height="672" alt="point_cloud" src="https://github.com/user-attachments/assets/ef2f7e87-a2f3-4f62-a525-bd71de8036d6" />
Point-cloud[stereo_calibration_results.yaml](https://github.com/user-attachments/files/36689929/stereo_calibration_results.yaml)



### 4. Point Cloud Inspection
Run the Python helper script or open `point_cloud.ply` in [MeshLab](https://meshlab.net) to visualize the reconstructed scene and verify object dimensions in millimeters.
```bash
python3 src/point_cloud.py
```

## Calibration Summary

| Parameter | Value |
| :--- | :--- |
| Chessboard Pattern | $8 \times 5$ inner corners ($30.0\text{ mm}$ squares) |
| Left Camera RMS Error | $0.427\text{ px}$ |
| Right Camera RMS Error | $0.337\text{ px}$ |
| Stereo Calibration RMS Error | $0.526\text{ px}$ |
| Stereo Baseline ($\|T\|$) | $\approx 120.4\text{ mm}$ |


(c)Codecyrax
