// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_TEST_CHROMEDRIVER_CHROME_CAPABILITIES_H_
#define CHROME_TEST_CHROMEDRIVER_CHROME_CAPABILITIES_H_

#include <map>
#include <string>

#include "chrome/test/chromedriver/capabilities.h"


class ChromeCapabilities : public Capabilities {
 public:
  ChromeCapabilities();
  ~ChromeCapabilities() override;

 protected:
  Status DeduceBrowserOptions() override;
  Status ConfigCustomCapabilitiesParsing(
                   std::map<std::string, Parser>* parser_map,
                   bool is_android) override;
  const char* const GetBrowserOptionsName() override;
};

#endif  // CHROME_TEST_CHROMEDRIVER_CHROME_CAPABILITIES_H_
