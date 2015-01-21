// Copyright (c) 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_TEST_CHROMEDRIVER_CHROME_DRIVER_H_
#define CHROME_TEST_CHROMEDRIVER_CHROME_DRIVER_H_

#include "chrome/test/chromedriver/chrome/abstract_driver.h"

class ChromeDriver : public Driver {
 public:
  ChromeDriver() {}
  ~ChromeDriver() override {}

  std::unique_ptr<Capabilities> CreateCapabilities() override;

 private:
  DISALLOW_COPY_AND_ASSIGN(ChromeDriver);
};

#endif  // CHROME_TEST_CHROMEDRIVER_CHROME_DRIVER_H_
