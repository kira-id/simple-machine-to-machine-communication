/*******************************************************************************
 * (file description)
 * 
 * Copyright 2021 Samuel Matthew Koesnadi
 * 
 * File path: helpers/sqlite_helper.h
 * Project name: walet-mocksibawel
 * 
 * This code is intended for commercial use. All rights reserved to the owner listed here. 
 * Redistribution and modification from third party are prohibited.
 ******************************************************************************/
/*
 * sqlite_helper.h
 *
 *  Created on: Mar 16, 2021
 *      Author: radoxpi
 */

#ifndef SQLITE_HELPER_H_
#define SQLITE_HELPER_H_

#define CREATE_METADATA_TABLE_SQL "CREATE TABLE metadata ("\
  "id INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT UNIQUE,"\
  "avg_motion_level FLOAT NOT NULL,"\
  "var_motion_level FLOAT NOT NULL,"\
  "first_data_datetime DATETIME NOT NULL,"\
  "last_data_datetime DATETIME NOT NULL,"\
  "insert_on DATETIME DEFAULT CURRENT_TIMESTAMP);"

#define CREATE_PROPERTIES_TABLE_SQL "CREATE TABLE properties ("\
  "id INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT UNIQUE,"\
  "property VARCHAR(255) NOT NULL UNIQUE,"\
  "value VARCHAR(255) NOT NULL);"

#define INSERT_METADATA_SQL "INSERT INTO metadata "\
  "(avg_motion_level, var_motion_level, first_data_datetime, last_data_datetime) "\
  "VALUES (?1, ?2, ?3, ?4);"

#define INSERT_PROPERTY_SQL "INSERT INTO properties "\
  "(property, value) "\
  "VALUES (?1, ?2);"

#define SELECT_PROPERTY_SQL "SELECT value FROM properties "\
  "WHERE property=?1;"

#define SELECT_METADATA_SQL "SELECT id, avg_motion_level, var_motion_level, "\
  "first_data_datetime, last_data_datetime, insert_on FROM metadata "\
  "WHERE insert_on >= ?1 AND insert_on <= ?2"

#define SELECT_ALL_BY_DATE "SELECT * FROM metadata"\
  " WHERE insert_on BETWEEN ?1 AND ?2;"


/*
 * Class and function declaratikon
 */

#include <sqlite3.h>

#include "nlohmann/json.hpp"


#define XMPP_JID_TAG "xmpp_jid"
#define XMPP_PASS_TAG "xmpp_pass"


class SQLHelper {
private:
  sqlite3 *sibawel_db;
public:
  SQLHelper (const char* file_path, const char* xmpp_jid, const char* xmpp_pass, int xmpp_jid_len, int xmpp_pass_len);
  SQLHelper (SQLHelper& other);
  ~SQLHelper ();

  // insert value to the property in table `properties`
  int set_property_db(const char* property, const char* value, int property_len, int value_len);

  // get value to the property in table `properties`
  int get_property_db(const char* property, int property_len, char* outputValue);

  // insert metadata value
  int insert_metadata_db(double mean, double variance, const char* prev_time, const char* curr_time, int prev_time_len, int curr_time_len);

  int get_metadata_db_from_datetime(const char* start_datetime, const char* end_datetime, int start_datetime_len, int end_datetime_len, nlohmann::json& outputValue);
};

#endif /* SQLITE_HELPER_H_ */
