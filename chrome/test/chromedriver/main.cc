// Copyright (c) 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/test/chromedriver/chrome_driver.h"

#include "chrome/test/chromedriver/server/chromedriver_server.h"

int main(int argc, char *argv[]) {
  scoped_ptr<Driver> driver(new ChromeDriver());
  ParseCommandLineAndRunServer(argc, argv, driver.Pass());
}

