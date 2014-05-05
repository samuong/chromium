// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_render_thread.h"

#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"
#include "content/child/request_info.h"
#include "extensions/renderer/dispatcher.h"
#include "webkit/child/resource_loader_bridge.h"

using content::RequestInfo;
using extensions::Dispatcher;
using webkit_glue::ResourceLoaderBridge;

FakeRenderThread::FakeRenderThread()
  : MockRenderThread(),
    ChildThread() {}

FakeRenderThread::~FakeRenderThread() {}

void FakeRenderThread::set_dispatcher(Dispatcher* extension_dispatcher) {
  extension_dispatcher_ = extension_dispatcher;
}

ResourceLoaderBridge* FakeRenderThread::CreateBridge(
    const RequestInfo& request_info) {
  return new FakeResourceLoaderBridge(extension_dispatcher_, request_info);
}
