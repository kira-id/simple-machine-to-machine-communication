/*
 * sqlite_helper.h
 *
 *  Created on: Mar 16, 2021
 *      Author: radoxpi
 */

#ifndef SQLITE_HELPER_H_
#define SQLITE_HELPER_H_

#define METADATA_TABLE_SQL "CREATE TABLE metadata ("\
  "id INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT UNIQUE,"\
  "motion_level MEDIUMINT NOT NULL,"\
  "storage_available BINARY NOT NULL,"\
  "file_path VARCHAR(255) NOT NULL,"\
  "insert_on DATETIME DEFAULT CURRENT_TIMESTAMP);"

#define INSERT_METADATA_SQL "INSERT INTO metadata "\
  "(motion_level, storage_available, file_path) "\
  "VALUES (?1, ?2, ?3);"


#endif /* SQLITE_HELPER_H_ */
