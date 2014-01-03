// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

//#include <cstdlib>
#include <iostream>

#include "base/command_line.h"
#include "base/strings/utf_string_conversions.h"
//#include "chrome/browser/extensions/test_extension_dir.h"
#include "chrome/common/chrome_switches.h"
#include "chrome/renderer/extensions/in_process_renderer_test.h"
#include "content/public/renderer/render_view.h"
#include "testing/gmock/include/gmock/gmock.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "third_party/WebKit/public/platform/WebURLRequest.h"
#include "third_party/WebKit/public/web/WebView.h"

using std::cout;
using std::endl;
using base::ASCIIToUTF16;

namespace extensions {

const char kManifest[] =
    "{\n"
    "  \"name\": \"Extension unit test test\",\n"
    "  \"version\": \"0.1\",\n"
    "  \"manifest_version\": 2,\n"
    "  \"description\": \"blah\",\n"
    "  \"background\": { \"scripts\": [\"background.js\"] },\n"
    "  \"page_action\": {}\n"
    "}\n";

const char kBackgroundJs[] =
    "chrome.runtime.getPlatformInfo(function(platformInfo) {"
    "  console.log(JSON.stringify(platformInfo));"
    "}";

class InProcessRendererTestTest : public InProcessRendererTest {
 public:
  InProcessRendererTestTest(); virtual ~InProcessRendererTestTest();

 protected:
  virtual void SetUp() OVERRIDE;
  virtual void TearDown() OVERRIDE;

  //TestExtensionDir ext_dir_;
};

InProcessRendererTestTest::InProcessRendererTestTest()
  : InProcessRendererTest() {
}

InProcessRendererTestTest::~InProcessRendererTestTest() {
}

void InProcessRendererTestTest::SetUp() {
  InProcessRendererTest::SetUp();
}

void InProcessRendererTestTest::TearDown() {
  InProcessRendererTest::TearDown();
}

TEST_F(InProcessRendererTestTest, TestLoadBlankPage) {
  GURL url("about:blank");
  GetMainFrame()->loadRequest(blink::WebURLRequest(url));
  ProcessPendingMessages();
}

TEST_F(InProcessRendererTestTest, TestLoadDataURL) {
  GURL url("data:text/html;charset=utf-8,<input type=\"text\" id=\"exists\"/>");
  GetMainFrame()->loadRequest(blink::WebURLRequest(url));
  ProcessPendingMessages();

  gfx::Rect exists = GetElementBounds("exists");
  EXPECT_FALSE(exists.IsEmpty());

  gfx::Rect doesnt_exist = GetElementBounds("doesnt_exist");
  EXPECT_TRUE(doesnt_exist.IsEmpty());
}

TEST_F(InProcessRendererTestTest, TestLoadGoogleHomePage) {
  GURL url("http://www.google.com");
  GetMainFrame()->loadRequest(blink::WebURLRequest(url));
  ProcessPendingMessages();
}

TEST_F(InProcessRendererTestTest, TestExecuteJavaScript) {
  int result = 0;
  EXPECT_TRUE(ExecuteJavaScriptAndReturnIntValue(ASCIIToUTF16("1 + 2"), &result));
  EXPECT_EQ(3, result);
}

/*
TEST_F(InProcessRendererTestTest, TestExtensionDispatcher) {
//  ext_dir_.WriteManifest(kManifest);
//  ext_dir_.WriteFile(FILE_PATH_LITERAL("background.js"), kBackgroundJs);
//  const Extension* extension = LoadExtension(ext_dir_.unpacked_path());
//  ASSERT_TRUE(extension != NULL);

  int result = 0;
  const string16& script = ASCIIToUTF16("chrome.app.window.current().getBounds().height");
  EXPECT_TRUE(ExecuteJavaScriptAndReturnIntValue(script, &result));
  std::cout << "=====> script = " << script << std::endl;
  std::cout << "=====> result = " << result << std::endl;
}
*/

}
