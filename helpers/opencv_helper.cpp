/*
 * opencv_helper.cpp
 *
 *  Created on: Mar 20, 2021
 *      Author: radoxpi
 */

#include <iostream>
#include <string>

#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;



//int main() {
//  VideoWriter outputVideo;
//  string output_video_name = "temporary_output.avi";
//  outputVideo.open(output_video_name, VideoWriter::fourcc('X', '2', '6', '4'), 60., Size(320, 240), true);
//
//  for (int i=0; i<240; i++) {
//    Mat img = Mat::zeros(Size(640,480), CV_8UC3);
//
//    resize(img, img, Size(320, 240));
//
//    outputVideo << img;
//  }
//  outputVideo.release();
//
//
//  return 0;
//}
