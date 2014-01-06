// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_
#define CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_

#include "base/memory/scoped_ptr.h"
#include "chrome/renderer/extensions/dispatcher.h"
#include "content/public/test/render_view_test.h"

class FakeWebKitPlatformSupport;

// XXX: maybe this should be moved to chrome/test/base?

class InProcessRendererTest : public content::RenderViewTest {
public:
  InProcessRendererTest();
  virtual ~InProcessRendererTest();

  void LoadUnpackedExtension(const base::FilePath& path);

protected:
  scoped_ptr<FakeWebKitPlatformSupport> fake_webkit_platform_support_;
  scoped_ptr<extensions::Dispatcher> extension_dispatcher_;

  virtual void SetUp() OVERRIDE;
  virtual void TearDown() OVERRIDE;
};

#endif
