#include "opencv2/opencv.hpp"
#include <opencv2/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <sqlite3.h>
#include <boost/iostreams/filtering_streambuf.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/iostreams/filter/zlib.hpp>
#include "boost/date_time/posix_time/posix_time.hpp"
#include <boost/iostreams/filtering_stream.hpp>
#include "waletutils/utils.h"
#include "sqlite_helper.h"
#include <cpprest/http_listener.h>
#include <cpprest/json.h>
#include "sibawel.h"
#pragma comment(lib, "cpprest_2_10")

using namespace web;
using namespace web::http;
using namespace web::http::experimental::listener;
using namespace std;
using namespace cv;
using namespace boost::iostreams;


#define TRACE(msg)            wcout << msg
#define TRACE_ACTION(a, k, v) wcout << a << L" (" << k << L", " << v << L")\n"



static int callback(void *NotUsed, int argc, char **argv, char **azColName) {
   int i;
   for(i = 0; i<argc; i++) {
      printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
   }
   printf("\n");
   return 0;
}





int main(){
  // Create a VideoCapture object and open the input file
  // If the input is the web camera, pass 0 instead of the video file name
  VideoCapture cap("test_0.mp4");

  // Initiate SQL Object
  sqlite3 *metadata_db;
  char *zErrMsg = 0;
  int rc;

  // create directory if does not exist
  // Creating a directory
  if (mkdir(PARENT_DIR, FILE_PERMISSION) == -1) {
    if (errno != 17) {  // errno 17 means directory exists
      cerr << format("Error creating {} with errno: {}", PARENT_DIR, errno);
    }
  }
  if (mkdir(PARENT_DIR "/images", FILE_PERMISSION) == -1) {
    if (errno != 17) {  // errno 17 means directory exists
      cerr << format("Error creating {} with errno: {}", PARENT_DIR "/images", errno);

    }
  }

  // Open database
  rc = sqlite3_open(METADATA_DB_PATH, &metadata_db);

  if (rc) {
     fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(metadata_db));
     return(0);
  } else {
     fprintf(stdout, "Opened database successfully\n");
  }

  // Create table in case does not exist
  /* Execute SQL statement */
  rc = sqlite3_exec(metadata_db, METADATA_TABLE_SQL, callback, 0, &zErrMsg);

  if( rc != SQLITE_OK ){
     fprintf(stderr, "SQL error: %s\n", zErrMsg);
     sqlite3_free(zErrMsg);
  } else {
     fprintf(stdout, "Table created successfully\n");
  }

  // Check if camera opened successfully
  if(!cap.isOpened()){
    cout << "Error opening video stream or file" << endl;
    return(-1);
  }

  sqlite3_stmt* pInsertMetadataStmt = NULL;
  rc = sqlite3_prepare_v2(metadata_db, INSERT_METADATA_SQL, -1,
      &pInsertMetadataStmt, 0);
  if (rc != SQLITE_OK) {
    cerr << "Could not prepare statement. rc: " << rc << endl;
  }

  Mat frame_before = Mat::zeros(RES_HEIGHT, RES_WIDTH, CV_8U);
  while(1){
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
    Mat absolute_diff;
    absdiff(frame, frame_before, absolute_diff);
    absolute_diff /= 255;  // normalize
    double change_val = sum(absolute_diff)[0];
    frame_before = frame;

    // save the frame to file if motion is detected
    if (change_val >= MIN_THRESHOLD_TO_STORE) {
      string uuid = boost::posix_time::to_simple_string(
          boost::posix_time::microsec_clock::universal_time());

      ofstream output_file(PARENT_DIR "/images/" + uuid, ios_base::out|ios_base::binary);
      filtering_ostream out;
      out.push(zlib_compressor(zlib::best_speed));
      out.push(output_file);
      out.write(reinterpret_cast<const char*>(frame.data), RES_WIDTH * RES_HEIGHT);

      // store metadata of this event to sqlite3 db
      rc = sqlite3_bind_int(pInsertMetadataStmt, 1, change_val);
      rc &= sqlite3_bind_int(pInsertMetadataStmt, 2, 1);
      rc &= sqlite3_bind_text(pInsertMetadataStmt, 3, uuid.c_str(),
          uuid.length(), SQLITE_STATIC);

      if (rc != SQLITE_OK) {
        cerr << "Could not bind statement. rc: " << rc << endl;
      }

      rc = sqlite3_step(pInsertMetadataStmt);
      if (rc != SQLITE_DONE) {
        cerr << "Could not step (execute) stmt. rc: " << rc << endl;
      }

      sqlite3_reset(pInsertMetadataStmt);
    }
  }

  // When everything done, release the video capture object
  cap.release();
  sqlite3_close(metadata_db);

  return 0;
}
