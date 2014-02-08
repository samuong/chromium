// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_webkit_platform_support.h"
#include "chrome/renderer/extensions/in_process_renderer_test.h"
#include "third_party/WebKit/public/platform/Platform.h"
#include "third_party/WebKit/public/web/WebKit.h"

InProcessRendererTest::InProcessRendererTest() : RenderViewTest() {
}

InProcessRendererTest::~InProcessRendererTest() {
}

void InProcessRendererTest::SetUp() {
  // Subclasses can initialize blink themselves, or inject their own
  // implementation of FakeWebKitPlatformSupport, before calling
  // InProcessRendererTest::SetUp().
  if (!blink::Platform::current()) {
    if (!fake_webkit_platform_support_)
      fake_webkit_platform_support_.reset(new FakeWebKitPlatformSupport());
    blink::initialize(fake_webkit_platform_support_.get());
  }

  RenderViewTest::SetUp();
}

void InProcessRendererTest::TearDown() {
  RenderViewTest::TearDown();
}
