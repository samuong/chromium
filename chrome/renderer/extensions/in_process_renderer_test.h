// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_
#define CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_

#include "content/public/test/render_view_test.h"

// XXX: maybe this should be moved to chrome/test/base?

class InProcessRendererTest : public content::RenderViewTest {
public:
  InProcessRendererTest();
  virtual ~InProcessRendererTest();

protected:
  virtual void SetUp() OVERRIDE;
  virtual void TearDown() OVERRIDE;
};

#endif
