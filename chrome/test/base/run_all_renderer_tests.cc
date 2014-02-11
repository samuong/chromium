// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base/bind.h"
#include "base/test/launcher/unit_test_launcher.h"
#include "chrome/renderer/extensions/fake_webkit_platform_support.h"
#include "chrome/test/base/chrome_unit_test_suite.h"
#include "chrome/test/base/renderer_test_test_suite.h"
#include "content/public/test/unittest_test_suite.h"
#include "third_party/WebKit/public/platform/Platform.h"
#include "third_party/WebKit/public/web/WebKit.h"

class RendererTestTestSuite {
 public:
  explicit RendererTestTestSuite(base::TestSuite* test_suite)
      : test_suite_(test_suite){
    DCHECK(test_suite);
    webkit_platform_support_.reset(new FakeWebKitPlatformSupport());
    blink::initialize(webkit_platform_support_.get());
  }

  virtual ~RendererTestTestSuite() {
    blink::shutdown();
  }

  int Run() {
    return test_suite_->Run();
  }

 private:
  scoped_ptr<base::TestSuite> test_suite_;
  scoped_ptr<FakeWebKitPlatformSupport> webkit_platform_support_;
};

int main(int argc, char **argv) {
  RendererTestTestSuite test_suite(new ChromeUnitTestSuite(argc, argv));

  return base::LaunchUnitTests(
      argc, argv, base::Bind(&RendererTestTestSuite::Run,
                             base::Unretained(&test_suite)));
}
