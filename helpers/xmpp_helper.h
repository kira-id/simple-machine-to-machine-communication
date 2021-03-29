/*
 * xmpp_helper.h
 *
 *  Created on: Mar 28, 2021
 *      Author: radoxpi
 */

#ifndef XMPP_HELPER_H_
#define XMPP_HELPER_H_

#include <unordered_map>

#include "nlohmann/json.hpp"
#include <strophe.h>

#include "sqlite_helper.h"


typedef nlohmann::json (*msg_handler_t)(nlohmann::json json_intext, SQLHelper* sql_helper);

struct userdata_t {
  xmpp_ctx_t* xmpp_ctx;
  SQLHelper* sql_helper;
  std::unordered_map<size_t, msg_handler_t> msg_handler_map;
};

int initiate_xmpp_client(SQLHelper* sql_helper);



#endif /* XMPP_HELPER_H_ */
