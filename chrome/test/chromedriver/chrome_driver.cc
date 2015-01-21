// Copyright (c) 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/test/chromedriver/chrome_driver.h"

#include "chrome/test/chromedriver/capabilities.h"
#include "chrome/test/chromedriver/chrome_capabilities.h"
#include "chrome/test/chromedriver/server/chromedriver_server.h"

const char* Driver::name = "ChromeDriver";
const char* Driver::browser_name = "Chrome";

std::unique_ptr<Capabilities> ChromeDriver::CreateCapabilities() {
    std::unique_ptr<Capabilities> capabilities(new ChromeCapabilities);
    return std::move(capabilities);
}

