////////////////////////////////////////////////////////////////////////////////
// (file description)
// 
// Copyright 2021 Samuel Matthew Koesnadi
// 
// File path: helpers/http_helper.cpp
// Project name: walet-mocksibawel
// 
// This code is intended for commercial use. All rights reserved to the owner listed here. 
// Redistribution and modification from third party are prohibited.
////////////////////////////////////////////////////////////////////////////////
/*
 * http_helper.cpp
 *
 *  Created on: Mar 18, 2021
 *      Author: radoxpi
 */

#include "http_helper.h"

using namespace web;
using namespace web::http;
using namespace web::http::experimental::listener;
using namespace std;


void display_json(
   json::value const & jvalue,
   utility::string_t const & prefix)
{
   cout << prefix << jvalue.serialize() << endl;
}

map<utility::string_t, utility::string_t> dictionary;

HttpServer::HttpServer(std::string address) {
  listener = new http_listener(address);

  listener->support(methods::GET, this->handle_get);
  listener->support(methods::POST, this->handle_post);

  try
  {
    listener
       ->open()
       .then([]() {
          cout << "starting to listen" << endl;
    })
       .wait();

    while (true);
  }
  catch (exception const & e)
  {
    cout << e.what() << endl;
  }
}


void HttpServer::handle_get(web::http::http_request request) {
   json::value output;

   output["asdf"][0] = json::value("value1");

//   for (auto const & p : dictionary)
//   {
//      answer[p.first] = json::value::string(p.second);
//   }

   request.reply(status_codes::OK, output);
}


void HttpServer::handle_request(
   http_request request,
   function<void(json::value const &, json::value &)> action) {
   auto answer = json::value::object();

   request
      .extract_json()
      .then([&answer, &action](pplx::task<json::value> task) {
         try {
            auto const & jvalue = task.get();
            display_json(jvalue, "R: ");

            if (!jvalue.is_null())
            {
               action(jvalue, answer);
            }
         } catch (http_exception const &e) {
            cout << e.what() << endl;
         }
      })
      .wait();


   display_json(answer, "S: ");

   request.reply(status_codes::OK, answer);
}

void HttpServer::handle_post(http_request request) {
   handle_request(
      request,
      [](json::value const &jvalue, json::value &answer) {
        for (auto const &e : jvalue.as_array()) {
           if (e.is_string()) {
              auto key = e.as_string();
              auto pos = dictionary.find(key);

              if (pos == dictionary.end())
              {
                 answer[key] = json::value::string("<nil>");
              }
              else
              {
                 answer[pos->first] = json::value::string(pos->second);
              }
           }
        }});
}
