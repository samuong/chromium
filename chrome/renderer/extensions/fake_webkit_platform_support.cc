// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_webkit_platform_support.h"

#include "base/command_line.h"
#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"
#include "content/child/child_thread.h"
#include "content/child/simple_webmimeregistry_impl.h"
#include "content/child/socket_stream_dispatcher.h"
#include "content/child/websocket_bridge.h"
#include "content/child/web_socket_stream_handle_delegate.h"
#include "content/public/common/content_client.h"
#include "webkit/child/resource_loader_bridge.h"

using content::SimpleWebMimeRegistryImpl;
using extensions::Dispatcher;

FakeWebKitPlatformSupport::FakeWebKitPlatformSupport(
    Dispatcher* extension_dispatcher)
    : extension_dispatcher_(extension_dispatcher),
      mime_registry_(new SimpleWebMimeRegistryImpl()) {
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
    const content::RequestInfo& request_info) {
  LOG(INFO) << "samuong: FakeWebKitPlatformSupport::CreateResourceLoader";
  return new FakeResourceLoaderBridge(extension_dispatcher_, request_info);
}

content::WebSocketStreamHandleBridge*
FakeWebKitPlatformSupport::CreateWebSocketStreamBridge(
    blink::WebSocketStreamHandle* handle,
    content::WebSocketStreamHandleDelegate* delegate) {
  LOG(WARNING) << "samuong: " << __FILE__ << ":" << __LINE__
               << ": not yet implemented";
  return NULL;
}

// This is similar to RendererWebKitPlatformSupportImplNoSandboxImpl in
// content/public/test/render_view_test.cc.
blink::WebSandboxSupport* FakeWebKitPlatformSupport::sandboxSupport() {
  return NULL;
}

blink::WebClipboard* FakeWebKitPlatformSupport::clipboard() {
  LOG(WARNING) << "samuong: " << "clipboard() returning null";
  return NULL;
}

blink::WebFileUtilities* FakeWebKitPlatformSupport::fileUtilities() {
  LOG(WARNING) << "samuong: " << "fileUtilities() returning null";
  return NULL;
}

blink::WebMimeRegistry* FakeWebKitPlatformSupport::mimeRegistry() {
  LOG(WARNING) << "samuong: " << "mimeRegistry() returning mime_registry_";
  return mime_registry_.get();
}

blink::WebBlobRegistry* FakeWebKitPlatformSupport::blobRegistry() {
  LOG(WARNING) << "samuong: " << "blobRegistry() returning null";
  return NULL;
}

blink::WebFileSystem* FakeWebKitPlatformSupport::fileSystem() {
  LOG(WARNING) << "samuong: " << "fileSystem() returning null";
  return NULL;
}

blink::WebIDBFactory* FakeWebKitPlatformSupport::idbFactory() {
  LOG(WARNING) << "samuong: " << "idbFactory() returning null";
  return NULL;
}
