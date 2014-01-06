// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_webkit_platform_support.h"
#include "chrome/renderer/extensions/in_process_renderer_test.h"
#include "third_party/WebKit/public/platform/Platform.h"
#include "third_party/WebKit/public/web/WebKit.h"

using extensions::Dispatcher;

InProcessRendererTest::InProcessRendererTest() : RenderViewTest() {
}

InProcessRendererTest::~InProcessRendererTest() {
}

void InProcessRendererTest::LoadUnpackedExtension(const base::FilePath& path) {
  LOG(INFO) << "LoadUnpackedExtension(" << path.value() << ");";
}

void InProcessRendererTest::SetUp() {
  // XXX: might need to set this up in a ContentRendererClient
  extension_dispatcher_.reset(new Dispatcher());

  LOG(INFO) << "SetUp()";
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
  LOG(INFO) << "TearDown()";
  RenderViewTest::TearDown();
}
