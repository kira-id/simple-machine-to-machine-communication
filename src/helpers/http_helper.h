/*******************************************************************************
 * (file description)
 * 
 * Copyright 2021 Samuel Matthew Koesnadi
 * 
 * File path: helpers/http_helper.h
 * Project name: walet-mocksibawel
 * 
 * This code is intended for commercial use. All rights reserved to the owner listed here. 
 * Redistribution and modification from third party are prohibited.
 ******************************************************************************/
/*
 * http_helper.h
 *
 *  Created on: Mar 18, 2021
 *      Author: radoxpi
 */

#ifndef HTTP_HELPER_H_
#define HTTP_HELPER_H_

#include <iostream>
#include <map>
#include <set>
#include <string>

#define _TURN_OFF_PLATFORM_STRING
#include <cpprest/http_listener.h>
#include <cpprest/json.h>

class HttpServer {
  web::http::experimental::listener::http_listener* listener;

  static void handle_request(web::http::http_request,
      std::function<void(web::json::value const &, web::json::value &)>);
  static void handle_get(web::http::http_request request);
  static void handle_post(web::http::http_request request);
public:
  HttpServer(std::string address);
};



#endif /* HTTP_HELPER_H_ */
