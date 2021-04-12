/*******************************************************************************
 * (file description)
 * 
 * Copyright 2021 Samuel Matthew Koesnadi
 * 
 * File path: helpers/exception_helper.h
 * Project name: walet-mocksibawel
 * 
 * This code is intended for commercial use. All rights reserved to the owner listed here. 
 * Redistribution and modification from third party are prohibited.
 ******************************************************************************/
/*
 * exception_helper.h
 *
 *  Created on: Mar 29, 2021
 *      Author: radoxpi
 */

#include <iostream>
#include <exception>
#include <sstream>

#define exception_metainfo_args __FILE__, __LINE__, __FUNCTION__


class MyException : public std::runtime_error {
private:
  std::string msg;
  const char* file;
  int line;
  const char* func;
  const char* info;

public:
  MyException(const std::string &arg, const char* file_,
      int line_, const char* func_, const char* info_ = "")
  : std::runtime_error(arg),
      file (file_),
      line (line_),
      func (func_),
      info (info_) {
    std::ostringstream ostring;
    ostring << "[ERROR] " << "File " << file << ": " << "Line " << line << ": "
        << "Func " << func << ": " << "Info " << info << ": " << "Error " << arg;
    msg = ostring.str();
  }
~MyException() throw() {}

const char *what() const throw() {
  return (msg.c_str());
}
const char* get_file() const { return (file); }
int get_line() const { return (line); }
const char* get_func() const { return (func); }
const char* get_info() const { return (info); }
};

class BadRequestException : public MyException {
public:
  BadRequestException(const char* file_,
      int line_, const char* func_, const char* info_ = "")
  : MyException("400 Bad request", file_, line_, func_, info_) {}
};
