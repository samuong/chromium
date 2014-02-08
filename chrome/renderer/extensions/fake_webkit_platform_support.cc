// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_webkit_platform_support.h"

#include "base/command_line.h"
#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"
#include "content/child/child_thread.h"
#include "content/child/socket_stream_dispatcher.h"
#include "content/child/webkitplatformsupport_impl.h"
#include "content/child/websocket_bridge.h"
#include "content/public/common/content_client.h"

FakeWebKitPlatformSupport::FakeWebKitPlatformSupport() {
}

FakeWebKitPlatformSupport::~FakeWebKitPlatformSupport() {
}

base::string16 FakeWebKitPlatformSupport::GetLocalizedString(int message_id) {
  base::string16 empty_string;
  LOG(WARNING) << "samuong: " << __FILE__ << ":" << __LINE__
               << ": not yet implemented";
  return empty_string;
}

base::StringPiece FakeWebKitPlatformSupport::GetDataResource(
    int resource_id,
    ui::ScaleFactor scale_factor) {
  LOG(WARNING) << "samuong: " << __FILE__ << ":" << __LINE__
               << ": not yet implemented";
  return NULL;
}

webkit_glue::ResourceLoaderBridge*
FakeWebKitPlatformSupport::CreateResourceLoader(
    const webkit_glue::ResourceLoaderBridge::RequestInfo& request_info) {
  return new FakeResourceLoaderBridge(request_info);
}

webkit_glue::WebSocketStreamHandleBridge*
FakeWebKitPlatformSupport::CreateWebSocketStreamBridge(
    blink::WebSocketStreamHandle* handle,
    webkit_glue::WebSocketStreamHandleDelegate* delegate) {
  LOG(WARNING) << "samuong: " << __FILE__ << ":" << __LINE__
               << ": not yet implemented";
  return NULL;
}

// This is similar to RendererWebKitPlatformSupportImplNoSandboxImpl in
// content/public/test/render_view_test.cc.
blink::WebSandboxSupport* FakeWebKitPlatformSupport::sandboxSupport() {
  return NULL;
}
