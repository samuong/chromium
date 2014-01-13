// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_
#define CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_

#include <string>

#include "base/memory/scoped_ptr.h"
#include "chrome/test/base/chrome_render_view_test.h"

class FakeWebKitPlatformSupport;

namespace extensions {
  class Extension;
}

// XXX: maybe this should be moved to chrome/test/base?

class InProcessRendererTest : public ChromeRenderViewTest {
public:
  InProcessRendererTest();
  virtual ~InProcessRendererTest();

  extensions::Extension* LoadExtension(const base::FilePath& path);

  std::string ExecuteScriptInBackgroundPage(const std::string& extension_id,
                                            const std::string& script);

protected:
  scoped_refptr<extensions::Extension> extension_;
  scoped_ptr<FakeWebKitPlatformSupport> fake_webkit_platform_support_;

  virtual void SetUp() OVERRIDE;
  virtual void TearDown() OVERRIDE;
};

#endif
