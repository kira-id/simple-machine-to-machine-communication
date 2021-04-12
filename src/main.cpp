////////////////////////////////////////////////////////////////////////////////
// The mock sibawel is just sibawel without real camera input.
// 
// Copyright 2021 Samuel Matthew Koesnadi
// 
// File path: main.cpp
// Project name: walet-mocksibawel
// 
// This code is intended for commercial use. All rights reserved to the owner listed here. 
// Redistribution and modification from third party are prohibited.
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <string>
#include <thread>

// opencv library
#include "opencv2/opencv.hpp"
#include <opencv2/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>

// boost library
#include <boost/iostreams/filtering_streambuf.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/iostreams/filter/zlib.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics/stats.hpp>
#include <boost/accumulators/statistics/mean.hpp>
#include <boost/accumulators/statistics/variance.hpp>

// local library
#include "waletutils/utils.h"
#include "helpers/sqlite_helper.h"
#include "helpers/http_helper.h"
#include "helpers/xmpp_helper.h"
#include "sibawel.h"

using namespace std;
using namespace cv;
using namespace boost::iostreams;
using namespace boost::accumulators;


void run_image(SQLHelper* sql_helper) {
  // Create a VideoCapture object and open the input file
  // If the input is the web camera, pass 0 instead of the video file name
  VideoCapture cap("test_0.mp4");

  // Check if camera opened successfully
  if(!cap.isOpened()){
    cout << "Error opening video stream or file" << endl;
  }

  // declare variables for the loop
  Mat prev_frame = Mat::zeros(RES_HEIGHT, RES_WIDTH, CV_8U);
  auto prev_time = boost::posix_time::microsec_clock::universal_time();
  accumulator_set<double, stats<tag::mean, tag::variance>> motion_level_acc;

  while (1) {
    Mat frame;
    // Capture frame-by-frame
    cap >> frame;

    // If the frame is empty, break immediately
    if (frame.empty())
      break;

    resize(frame, frame, Size(RES_WIDTH, RES_HEIGHT));

    // convert frame to grayscae
    cvtColor(frame, frame, cv::COLOR_BGR2GRAY);

    // detect motion to decide if the frame is to be stored
    Mat absolute_diff, binary_diff;
    absdiff(frame, prev_frame, absolute_diff);

    threshold(absolute_diff, binary_diff, 255 * 0.3, 1, 0);

    double change_val = cv::sum(binary_diff)[0] / (RES_WIDTH * RES_HEIGHT);
    prev_frame = frame;

    // check every minute to store to the database
    auto curr_time = boost::posix_time::microsec_clock::universal_time();
    motion_level_acc(change_val);

    if ((curr_time - prev_time).seconds() == 1) {  // store to DB every minute
      // store in database via SQL
      double _mean = boost::accumulators::mean(motion_level_acc);
      double _variance = boost::accumulators::variance(motion_level_acc);
      string prev_time_str = boost::posix_time::to_iso_extended_string(prev_time);
      string curr_time_str = boost::posix_time::to_iso_extended_string(curr_time);

      if (sql_helper->insert_metadata_db(_mean, _variance, prev_time_str.c_str(),
          curr_time_str.c_str(), prev_time_str.length(), curr_time_str.length())) {
        cerr << "Cannot insert metadata to db" << endl;
      }

      motion_level_acc = {};
      prev_time = curr_time;
    } else if ((curr_time - prev_time).seconds() > 1) {  // TODO: change this to minute
      // reset time if there is a lag (> 1 minute)
      prev_time = curr_time;
    }

//Some things to be done here are:
//- Process raw via sipintar API
//- Store metadata per minute
  }

  // When everything done, release the video capture object
  cap.release();
}


int main_sibawel(){
//Some things to be done here are:
//- Run XMPP concurrently with the main image recording to communicate with client
//- Run local HTTP Server for fallback

//  HttpServer server("http://0.0.0.0:15143/");

  SQLHelper* sql_helper = new SQLHelper(SIBAWEL_DB_PATH, XMPP_JID, XMPP_PASS,
      sizeof(XMPP_JID) - 1, sizeof(XMPP_PASS) - 1);

  // create directory if does not exist
    // Creating a directory
  if (mkdir(PARENT_DIR, FILE_PERMISSION) == -1) {
    if (errno != 17) {  // errno 17 means directory exists
      cerr << format("Error creating {} with errno: {}", PARENT_DIR, errno);
    }
  }

  thread xmpp_thread(initiate_xmpp_client, sql_helper);
  thread image_thread(run_image, sql_helper);
  xmpp_thread.join();
  image_thread.join();

  delete(sql_helper);
  return (0);
}


// global entry point
int main(int argc, char *argv[]) {
	(void) argc;
	(void) argv;

	return (main_sibawel());
}
