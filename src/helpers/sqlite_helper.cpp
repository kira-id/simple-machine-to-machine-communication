/*
 * Helper for SQLite
 *
 * Copyright 2021 Samuel Matthew Koesnadi
 * Created on: Mar 16, 2021
 *
 */

#include <iostream>
#include <string.h>
#include <stdexcept>
#include <list>

#include <boost/format.hpp>

#include "sqlite_helper.h"

using namespace std;
using namespace boost;


SQLHelper::SQLHelper (const char* file_path, const char* xmpp_jid, const char* xmpp_pass, int xmpp_jid_len, int xmpp_pass_len) {
  char *zErrMsg = 0;

  // Open metadata database
  if (sqlite3_open(file_path, &sibawel_db)) {
     cerr <<  "sibawel_db database cannot be opened: " << sqlite3_errmsg(sibawel_db);
     // TODO: a proper error handling if needed
  } else {
     cout << "Opened sibawel_db database successfully" << endl;
  }


  // prepare the database if not created (ready)

    // Create metadata SQL table
  if( sqlite3_exec(sibawel_db, CREATE_METADATA_TABLE_SQL, 0, 0, &zErrMsg) != SQLITE_OK ){
     fprintf(stderr, "SQL error: %s\n", zErrMsg);
     sqlite3_free(zErrMsg);
  } else {
     fprintf(stdout, "Metadata table created successfully\n");
  }

    // Create camera property SQL table
  if( sqlite3_exec(sibawel_db, CREATE_PROPERTIES_TABLE_SQL, 0, 0, &zErrMsg) != SQLITE_OK ){
     fprintf(stderr, "SQL error: %s\n", zErrMsg);
     sqlite3_free(zErrMsg);
  } else {
     fprintf(stdout, "Properties table created successfully\n");
  }


    // Insert sibawel default property
      // XMPP properties
  set_property_db(XMPP_JID_TAG, xmpp_jid, sizeof(XMPP_JID_TAG) - 1, xmpp_jid_len);
  set_property_db(XMPP_PASS_TAG, xmpp_pass, sizeof(XMPP_PASS_TAG) - 1, xmpp_pass_len);
}

SQLHelper::SQLHelper (SQLHelper& other) {
  sibawel_db = other.sibawel_db;
}

SQLHelper::~SQLHelper () {
  sqlite3_close(sibawel_db);
}

int SQLHelper::set_property_db(const char* property, const char* value, int property_len, int value_len) {
  sqlite3_stmt* pInsertSQLStmt = nullptr;
  int rc = SQLITE_OK;

  if ((rc = sqlite3_prepare_v2(sibawel_db, INSERT_PROPERTY_SQL, -1,
	  &pInsertSQLStmt, 0)) != SQLITE_OK) {
    cerr << "Could not prepare statement. rc: " << rc << endl;
    return (-1);
  }

  rc = sqlite3_bind_text(pInsertSQLStmt, 1, property, property_len, SQLITE_STATIC);
  rc |= sqlite3_bind_text(pInsertSQLStmt, 2, value, value_len, SQLITE_STATIC);

  if (rc != SQLITE_OK) {
    cerr << format("Could not bind SQL statement to set up property %1% and value %2%. rc: %3%") % property % value % rc << endl;
    return (-1);
  }

  if ((rc = sqlite3_step(pInsertSQLStmt)) != SQLITE_DONE) {
    cerr << format("Could not step (execute) SQL statement to set up property %1% and value %2%. rc: %3%") % property % value % rc << endl;
    return (-1);
  }

  sqlite3_finalize(pInsertSQLStmt);
  return (0);
}

int SQLHelper::get_property_db(const char* property, int property_len, char* outputValue) {
  sqlite3_stmt* pSelectSQLStmt = nullptr;
  int rc = SQLITE_OK;

  if (outputValue == nullptr) {
    throw runtime_error("OutputValue is not allocated");
  }

  if ((rc = sqlite3_prepare_v2(sibawel_db, SELECT_PROPERTY_SQL, -1,
      &pSelectSQLStmt, 0)) != SQLITE_OK) {
    cerr << "Could not prepare statement. rc: " << rc << endl;
    return (-1);
  }

  if ((rc = sqlite3_bind_text(pSelectSQLStmt, 1, property, property_len, SQLITE_STATIC)) != SQLITE_OK) {
    cerr << format("Could not bind SQL statement to get property %1%. rc: %2%") % property % rc << endl;
    return (-1);
  }

  if (sqlite3_step(pSelectSQLStmt) == SQLITE_ROW) {
    const char *tempValue = reinterpret_cast<const char*>(sqlite3_column_text(pSelectSQLStmt, 0));

    // copy the string to the placeholder
    strncpy (outputValue, tempValue, 255);
  } else {
    cerr << format("There is no property %1%") % property << endl;

    return (-1);
  }

  sqlite3_finalize(pSelectSQLStmt);

  return (0);
}

int SQLHelper::insert_metadata_db(double mean, double variance, const char* prev_time, const char* curr_time, int prev_time_len, int curr_time_len) {
  sqlite3_stmt* pInsertSQLStmt = nullptr;
  int rc = SQLITE_OK;

  if ((rc = sqlite3_prepare_v2(sibawel_db, INSERT_METADATA_SQL, -1,
      &pInsertSQLStmt, 0)) != SQLITE_OK) {
    cerr << "Could not prepare statement. rc: " << rc << endl;
    return (-1);
  }

  rc = sqlite3_bind_double(pInsertSQLStmt, 1, mean);
  rc |= sqlite3_bind_double(pInsertSQLStmt, 2, variance);
  rc |= sqlite3_bind_text(pInsertSQLStmt, 3, prev_time, prev_time_len, SQLITE_STATIC);
  rc |= sqlite3_bind_text(pInsertSQLStmt, 4, curr_time, curr_time_len, SQLITE_STATIC);


  if (rc != SQLITE_OK) {
    cerr << format("Could not bind SQL statement to insert metadata. rc: %1%") % rc << endl;
    return (-1);
  }

  if ((rc = sqlite3_step(pInsertSQLStmt)) != SQLITE_DONE) {
    cerr << format("Could not step (execute) SQL statement to insert metadata. rc: %1%") % rc << endl;
    return (-1);
  }

  sqlite3_finalize(pInsertSQLStmt);
  return (0);
}

int SQLHelper::get_metadata_db_from_datetime(const char* start_datetime, const char* end_datetime, int start_datetime_len, int end_datetime_len, nlohmann::json& outputValue) {
  sqlite3_stmt* pSelectSQLStmt = nullptr;
  int rc = SQLITE_OK;

  if ((rc = sqlite3_prepare_v2(sibawel_db, SELECT_METADATA_SQL, -1,
      &pSelectSQLStmt, 0)) != SQLITE_OK) {
    cerr << "Could not prepare statement to get metadata. rc: " << rc << endl;
    return (-1);
  }

  rc = sqlite3_bind_text(pSelectSQLStmt, 1, start_datetime, start_datetime_len, SQLITE_STATIC);
  rc |= sqlite3_bind_text(pSelectSQLStmt, 2, end_datetime, end_datetime_len, SQLITE_STATIC);

  if (rc != SQLITE_OK) {
    cerr << format("Could not bind SQL statement to get metadata. rc: %1%") % rc << endl;
    return (-1);
  }

  list<int> ids;
  list<double> avg_motion_levels;
  list<double> var_motion_levels;
  list<string> first_data_datetimes;
  list<string> last_data_datetimes;
  list<string> insert_ons;
  while ((rc = sqlite3_step(pSelectSQLStmt)) == SQLITE_ROW) {
    // push back
    ids.push_back(sqlite3_column_int(pSelectSQLStmt, 0));
    avg_motion_levels.push_back(sqlite3_column_double(pSelectSQLStmt, 1));
    var_motion_levels.push_back(sqlite3_column_double(pSelectSQLStmt, 2));
    first_data_datetimes.push_back(reinterpret_cast<const char*>(sqlite3_column_text(pSelectSQLStmt, 3)));
    last_data_datetimes.push_back(reinterpret_cast<const char*>(sqlite3_column_text(pSelectSQLStmt, 4)));
    insert_ons.push_back(reinterpret_cast<const char*>(sqlite3_column_text(pSelectSQLStmt, 5)));
  }

  outputValue["id"] = ids;
  outputValue["avg_motion_level"] = avg_motion_levels;
  outputValue["var_motion_level"] = var_motion_levels;
  outputValue["first_data_datetime"] = first_data_datetimes;
  outputValue["last_data_datetime"] = last_data_datetimes;
  outputValue["insert_on"] = insert_ons;

  sqlite3_finalize(pSelectSQLStmt);

  return (0);
}

