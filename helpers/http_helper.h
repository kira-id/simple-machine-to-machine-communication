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
