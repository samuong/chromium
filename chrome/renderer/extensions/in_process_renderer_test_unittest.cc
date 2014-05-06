// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base/files/scoped_temp_dir.h"
#include "base/strings/utf_string_conversions.h"
#include "chrome/common/chrome_version_info.h"
#include "chrome/common/extensions/features/feature_channel.h"
#include "chrome/renderer/extensions/in_process_renderer_test.h"
#include "extensions/common/extension.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "third_party/WebKit/public/platform/WebURLRequest.h"
#include "third_party/WebKit/public/web/WebLocalFrame.h"

using base::ASCIIToUTF16;
using base::string16;
using std::string;

namespace extensions {

class InProcessRendererTestTest : public InProcessRendererTest {
 public:
  InProcessRendererTestTest();
  virtual ~InProcessRendererTestTest();
};

InProcessRendererTestTest::InProcessRendererTestTest()
  : InProcessRendererTest() {
}

InProcessRendererTestTest::~InProcessRendererTestTest() {
}

TEST_F(InProcessRendererTestTest, DoNothing) {
}

TEST_F(InProcessRendererTestTest, DoNothingAgain) {
}

TEST_F(InProcessRendererTestTest, ExecuteJavaScriptAndReturnIntValue) {
  int result = 0;
  string16 script = ASCIIToUTF16("1+2");

  EXPECT_TRUE(ExecuteJavaScriptAndReturnIntValue(script, &result));
  EXPECT_EQ(3, result);
}

TEST_F(InProcessRendererTestTest, ExecuteJavaScriptAndReturnStringValue) {
  string result;
  const string16 script = ASCIIToUTF16("(function() { return \"x\"; }).call()");

  EXPECT_TRUE(ExecuteJavaScriptAndReturnStringValue(script, &result));
  EXPECT_EQ("x", result);
}

TEST_F(InProcessRendererTestTest, LoadDataURL) {
  GURL url("data:text/html;charset=utf-8,<input type=\"text\" id=\"exists\"/>");
  GetMainFrame()->loadRequest(blink::WebURLRequest(url));
  ProcessPendingMessages();

  gfx::Rect exists = GetElementBounds("exists");
  EXPECT_FALSE(exists.IsEmpty());

  gfx::Rect doesnt_exist = GetElementBounds("doesnt_exist");
  EXPECT_TRUE(doesnt_exist.IsEmpty());
}

TEST_F(InProcessRendererTestTest, LoadFileURL) {
  base::ScopedTempDir dir;
  EXPECT_TRUE(dir.CreateUniqueTempDir());

  std::string kTestHtml("<input type=\"text\" id=\"exists\"/>");
  base::FilePath path = dir.path().Append("test.html");
  base::WriteFile(path, kTestHtml.c_str(), kTestHtml.size());

  // we need to load about:blank here because
  // content::RenderViewImpl::DecidePolicyForNavigation does a
  // DCHECK(!source_url.is_empty())
  GetMainFrame()->loadRequest(blink::WebURLRequest(GURL("about:blank")));
  ProcessPendingMessages();
  GURL url(string("file://").append(path.value()));
  LOG(INFO) << "loading " << url.spec();
  GetMainFrame()->loadRequest(blink::WebURLRequest(url));
  ProcessPendingMessages();

  gfx::Rect exists = GetElementBounds("exists");
  EXPECT_FALSE(exists.IsEmpty());

  gfx::Rect doesnt_exist = GetElementBounds("doesnt_exist");
  EXPECT_TRUE(doesnt_exist.IsEmpty());
}

}
