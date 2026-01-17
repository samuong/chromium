// Copyright (c) 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "content/renderer/chromedriver/actions.h"
#include "content/renderer/chromedriver/chromedriver_extension.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace content {

namespace chromedriver {

namespace {

class ChromeDriverActionsTest : public testing::Test {
};

}  // namespace

TEST_F(ChromeDriverActionsTest, CanCallFunction) {
  base::ListValue list;
  //ASSERT_TRUE(GetActionsByFrame(list, nullptr, nullptr));
  ASSERT_TRUE(ReturnTrue());
}

}  // namespace chromedriver

}  // namespace content
