/*
 * xmpp_helper.cpp
 *
 *  Created on: Mar 28, 2021
 *      Author: radoxpi
 */

#include <iostream>
#include <stdlib.h>     /* calloc, exit, free */
#include <string.h>
#include <functional>

#include <boost/format.hpp>

#include "xmpp_helper.h"
#include "exception_helper.h"

using namespace std;
using namespace boost;


int version_handler(xmpp_conn_t *const conn,
                    xmpp_stanza_t *const stanza,
                    void *const userdata)
{
    xmpp_stanza_t *reply, *query, *name, *version, *text;
    const char *ns;
    xmpp_ctx_t *ctx = (xmpp_ctx_t *) userdata;

    printf("Received version request from %s\n", xmpp_stanza_get_from(stanza));

    reply = xmpp_stanza_reply(stanza);
    xmpp_stanza_set_type(reply, "result");

    query = xmpp_stanza_new(ctx);
    xmpp_stanza_set_name(query, "query");
    ns = xmpp_stanza_get_ns(xmpp_stanza_get_children(stanza));
    if (ns) {
        xmpp_stanza_set_ns(query, ns);
    }

    name = xmpp_stanza_new(ctx);
    xmpp_stanza_set_name(name, "name");
    xmpp_stanza_add_child(query, name);
    xmpp_stanza_release(name);

    text = xmpp_stanza_new(ctx);
    xmpp_stanza_set_text(text, "libstrophe example bot");
    xmpp_stanza_add_child(name, text);
    xmpp_stanza_release(text);

    version = xmpp_stanza_new(ctx);
    xmpp_stanza_set_name(version, "version");
    xmpp_stanza_add_child(query, version);
    xmpp_stanza_release(version);

    text = xmpp_stanza_new(ctx);
    xmpp_stanza_set_text(text, "1.0");
    xmpp_stanza_add_child(version, text);
    xmpp_stanza_release(text);

    xmpp_stanza_add_child(reply, query);
    xmpp_stanza_release(query);

    xmpp_send(conn, reply);
    xmpp_stanza_release(reply);
    return (true);
}


vector<string> parse_data_from_json(vector<string> keys, nlohmann::json json_intext) {
  vector<string> parsed_data;
  for (string const& key: keys) {
    auto json_intext_iter = json_intext.find(key);
    // validate if the column exists in the json_intext
    if (json_intext_iter == json_intext.end()) {
      throw BadRequestException(exception_metainfo_args);
    } else {
      parsed_data.push_back(*json_intext_iter);
    }
  }
  return (parsed_data);
}


nlohmann::json reponse_post_get_main_data(nlohmann::json json_intext, SQLHelper* sql_helper) {
  nlohmann::json outputValue;

  vector<string> parsed_data = parse_data_from_json(
      {"start_datetime", "end_datetime"},
      json_intext
  );

  if (sql_helper->get_metadata_db_from_datetime(parsed_data[0].c_str(),
      parsed_data[1].c_str(), parsed_data[0].length(), parsed_data[1].length(), outputValue)) {
    cerr << "get_metadata_db_from_datetime fails" << endl;
  }

  outputValue["status"] = "200";

  return (outputValue);
}


int message_handler(xmpp_conn_t *const conn,
                    xmpp_stanza_t *const stanza,
                    void *const raw_userdata) {
  userdata_t *userdata = (userdata_t *) raw_userdata;
  xmpp_ctx_t *ctx = userdata->xmpp_ctx;
  SQLHelper* sql_helper = userdata->sql_helper;
  unordered_map<size_t, msg_handler_t> msg_handler_map =
      userdata->msg_handler_map;

  xmpp_stanza_t *reply;
  const char *type;
  char *intext;
  nlohmann::json reply_json;
  int quit = 0;
  bool err = false;

  type = xmpp_stanza_get_type(stanza);
  if (type != nullptr && strcmp(type, "error") == 0)
      return (false);

  intext = xmpp_message_get_body(stanza);
  if (intext == nullptr)
      return (false);

  printf("Incoming message from %s: %s\n", xmpp_stanza_get_from(stanza),
         intext);

  reply = xmpp_stanza_reply(stanza);
  if (xmpp_stanza_get_type(reply) == nullptr)
      xmpp_stanza_set_type(reply, "chat");

  try {
    nlohmann::json intext_json = nlohmann::json::parse(intext);

    size_t req_key = std::hash<string>{}(intext_json["method"].get<string>()
        + intext_json["path"].get<string>());
    reply_json = msg_handler_map[req_key](intext_json, sql_helper);
  } catch (const nlohmann::detail::parse_error& e) {
    cerr << "Intext is not JSON parseable. " << e.what() << endl;
    err = true;

    reply_json["status"] = 400;  // Bad request
  } catch (const nlohmann::detail::type_error& e) {
    cerr << "Intext has type error. " << e.what() << endl;
    err = true;

    reply_json["status"] = 400;  // Bad request
  } catch (const BadRequestException& e) {
    cerr << e.what() << endl;

    err = true;
    reply_json["status"] = 400;  // Bad request
  }
// TODO: we might not want exception for everything
//  catch (...) {
//    cerr << "Exception in processing message" << endl;
//
//    err = true;
//    reply_json["status"] = 400;  // Bad request
//  }

  xmpp_free(ctx, intext);
  xmpp_message_set_body(reply, reply_json.dump().c_str());

  xmpp_send(conn, reply);
  xmpp_stanza_release(reply);

  if (quit)
      xmpp_disconnect(conn);

  return (!err);
}

/* define a handler for connection events */
void conn_handler(xmpp_conn_t *const conn,
                  const xmpp_conn_event_t status,
                  const int error,
                  xmpp_stream_error_t *const stream_error,
                  void *const raw_userdata) {
    userdata_t *userdata = (userdata_t *) raw_userdata;
    xmpp_ctx_t *ctx = userdata->xmpp_ctx;

    (void) error;
    (void) stream_error;

    if (status == XMPP_CONN_CONNECT) {
        xmpp_stanza_t *pres;
        fprintf(stderr, "DEBUG: connected\n");
        xmpp_handler_add(conn, version_handler, "jabber:iq:version", "iq", nullptr,
                         ctx);

        xmpp_handler_add(conn, message_handler, nullptr, "message", nullptr, userdata);

        /* Send initial <presence/> so that we appear online to contacts */
        pres = xmpp_presence_new(ctx);
        xmpp_send(conn, pres);
        xmpp_stanza_release(pres);
    } else {
        fprintf(stderr, "DEBUG: disconnected\n");
        xmpp_stop(ctx);
    }
}

int initiate_xmpp_client(SQLHelper* sql_helper) {
    xmpp_ctx_t *ctx;
    xmpp_conn_t *conn;
    xmpp_log_t *log;

    // initiate XMPP jid
    char* jid = (char*) calloc(255, sizeof(char));
    char* pass = (char*) calloc(255, sizeof(char));
    sql_helper->get_property_db(XMPP_JID_TAG, sizeof(XMPP_JID_TAG) - 1, jid);
    sql_helper->get_property_db(XMPP_PASS_TAG, sizeof(XMPP_PASS_TAG) - 1, pass);

    if (jid == nullptr || pass == nullptr) {
      throw runtime_error("JID or pass is not recognized");
    }

    /* init library */
    xmpp_initialize();

    /* pass nullptr instead to silence output */
    log = xmpp_get_default_logger(XMPP_LEVEL_DEBUG);
    /* create a context */
    ctx = xmpp_ctx_new(nullptr, log);

    /* create a connection */
    conn = xmpp_conn_new(ctx);

    /* configure connection properties (optional) */
    xmpp_conn_set_flags(conn, XMPP_CONN_FLAG_TRUST_TLS);

    /*
     * also you can disable TLS support or force legacy SSL
     * connection without STARTTLS
     *
     * see xmpp_conn_set_flags() or examples/basic.c
     */

    /* setup authentication information */
    xmpp_conn_set_jid(conn, jid);
    xmpp_conn_set_pass(conn, pass);

    // define the message handler map
    unordered_map<size_t, msg_handler_t> msg_handler_map = {
        {std::hash<string>{}("POST/get_main_data"), reponse_post_get_main_data}
    };

    // define user data
    userdata_t userdata = {
        ctx,
        sql_helper,
        msg_handler_map
    };

    /* initiate connection */
    xmpp_connect_client(conn, nullptr, 0, conn_handler, &userdata);

    /* enter the event loop -
       our connect handler will trigger an exit */
    xmpp_run(ctx);

    /* release our connection and context */
    xmpp_conn_release(conn);
    xmpp_ctx_free(ctx);

    /* final shutdown of the library */
    xmpp_shutdown();

    return (0);
}
