// Copyright (c) 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_TEST_CHROMEDRIVER_SERVER_CHROMEDRIVER_SERVER_H_
#define CHROME_TEST_CHROMEDRIVER_SERVER_CHROMEDRIVER_SERVER_H_

#include "base/memory/scoped_ptr.h"


int ParseCommandLineAndRunServer(int argc, char *argv[],
                                 scoped_ptr<Driver> driver);


#endif  // CHROME_TEST_CHROMEDRIVER_SERVER_CHROMEDRIVER_SERVER_H_
