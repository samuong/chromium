// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "webkit/child/webkitplatformsupport_child_impl.h"

class FakeWebKitPlatformSupport
  : public webkit_glue::WebKitPlatformSupportChildImpl {
 public:
  FakeWebKitPlatformSupport();
  virtual ~FakeWebKitPlatformSupport();

  virtual base::string16 GetLocalizedString(int) OVERRIDE;

  virtual base::StringPiece GetDataResource(int, ui::ScaleFactor) OVERRIDE;

  virtual webkit_glue::ResourceLoaderBridge* CreateResourceLoader(
      const webkit_glue::ResourceLoaderBridge::RequestInfo&) OVERRIDE;

  virtual webkit_glue::WebSocketStreamHandleBridge* CreateWebSocketStreamBridge(
      blink::WebSocketStreamHandle*,
      webkit_glue::WebSocketStreamHandleDelegate*) OVERRIDE;

  virtual blink::WebSandboxSupport* sandboxSupport() OVERRIDE;

 protected:
 private:
};
