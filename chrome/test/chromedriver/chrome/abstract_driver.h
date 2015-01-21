// Copyright (c) 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_TEST_CHROMEDRIVER_CHROME_ABSTRACT_DRIVER_H_
#define CHROME_TEST_CHROMEDRIVER_CHROME_ABSTRACT_DRIVER_H_

#include <memory>

#include "base/macros.h"

struct Capabilities;

class Driver {
 public:
  Driver() {}
  virtual ~Driver() {}

  virtual std::unique_ptr<Capabilities> CreateCapabilities() = 0;

  static const char* name;
  static const char* browser_name;  // Used before BrowserInfo is obtained

 private:
  DISALLOW_COPY_AND_ASSIGN(Driver);
};

#endif  // CHROME_TEST_CHROMEDRIVER_CHROME_ABSTRACT_DRIVER_H_

