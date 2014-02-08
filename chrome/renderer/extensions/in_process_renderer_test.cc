// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/in_process_renderer_test.h"

InProcessRendererTest::InProcessRendererTest() : RenderViewTest() {
}

InProcessRendererTest::~InProcessRendererTest() {
}

void InProcessRendererTest::SetUp() {
  RenderViewTest::SetUp();
}

void InProcessRendererTest::TearDown() {
  RenderViewTest::TearDown();
}

