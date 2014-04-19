// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base/files/scoped_temp_dir.h"
#include "base/strings/utf_string_conversions.h"
#include "chrome/browser/extensions/test_extension_dir.h"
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

  // Q - why isn't this trying to use fake resource loader?
  // A - broken because the url load request is sent to the browser process
  // (since it determines that we should fork a new renderer process)
  // see void RenderViewImpl::OpenURL(WebFrame* frame,
  // need to intercept Send(new ViewHostMsg_OpenURL(routing_id_, params));
  // will fix this later, as i'm not convinced this is needed for extensions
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

TEST_F(InProcessRendererTestTest, LoadExtension) {
  TestExtensionDir extension_dir;

  chrome::VersionInfo::Channel channel = extensions::GetCurrentChannel();
  LOG(INFO) << "samuong: channel = " << channel;

  const char kManifest[] =
    "{\n"
    "  \"name\": \"Extension unit test test\",\n"
    "  \"version\": \"0.1\",\n"
    "  \"manifest_version\": 2,\n"
    "  \"description\": \"blah\",\n"
    "  \"background\": { \"scripts\": [\"background.js\"] },\n"
    "  \"permissions\": [\"history\", \"app.window\"],\n"
    "  \"page_action\": {}\n"
    "}\n";

  const char kBackgroundJs[] =
    "chrome.runtime.getPlatformInfo(function(platformInfo) {"
    "  console.log(JSON.stringify(platformInfo));"
    "}";

  extension_dir.WriteManifest(kManifest);
  extension_dir.WriteFile(FILE_PATH_LITERAL("background.js"), kBackgroundJs);

  LoadExtension(extension_dir.unpacked_path());

  // XXX: somehow this doesn't get to RequestSender::StartRequest(), so need to
  // figure out how the renderer invokes the browser process extension code
  int result = 0;
  const string16& script = ASCIIToUTF16("chrome.app.window.current().getBounds().height");
  EXPECT_TRUE(ExecuteJavaScriptAndReturnIntValue(script, &result));
  std::cout << "=====> script = " << script << std::endl;
  std::cout << "=====> result = " << result << std::endl;
}

}
