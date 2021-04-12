//////////////////////////////////////////////////////////////////////////////////
//// (file description)
////
//// Copyright 2021 Samuel Matthew Koesnadi
////
//// File path: helpers/websocket_helper.cpp
//// Project name: walet-mocksibawel
////
//// This code is intended for commercial use. All rights reserved to the owner listed here.
//// Redistribution and modification from third party are prohibited.
//////////////////////////////////////////////////////////////////////////////////
///*
// * (description of websocket)
// *
// * Copyright 2021 Samuel Matthew Koesnadi
// * Created on: Mar 16, 2021
// *
// */
//
//#include <websocketpp/config/asio_no_tls.hpp>
//#include <websocketpp/server.hpp>
//
//#include <functional>
//
//typedef websocketpp::server<websocketpp::config::asio> server;
//
//class utility_server {
//public:
//    utility_server() {
//         // Set logging settings
//        m_endpoint.set_error_channels(websocketpp::log::elevel::all);
//        m_endpoint.set_access_channels(websocketpp::log::alevel::all ^ websocketpp::log::alevel::frame_payload);
//
//        // Initialize Asio
//        m_endpoint.init_asio();
//    }
//
//    void run() {
//        // Listen on port 9002
//        m_endpoint.listen(9002);
//
//        // Queues a connection accept operation
//        m_endpoint.start_accept();
//
//        // Start the Asio io_service run loop
//        m_endpoint.run();
//    }
//private:
//    server m_endpoint;
//};
//
//int main() {
//    utility_server s;
//    s.run();
//    return 0;
//}
