// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "webkit/child/webkitplatformsupport_child_impl.h"

namespace webkit_glue {
  class SimpleWebMimeRegistryImpl;
}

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

  // Must return non-null.
  virtual blink::WebClipboard* clipboard() OVERRIDE;

  // Must return non-null.
  virtual blink::WebFileUtilities* fileUtilities() OVERRIDE;

  // Must return non-null.
  virtual blink::WebMimeRegistry* mimeRegistry() OVERRIDE;

  // Must return non-null.
  virtual blink::WebBlobRegistry* blobRegistry() OVERRIDE;

  // Must return non-null.
  virtual blink::WebFileSystem* fileSystem() OVERRIDE;

  // Must return non-null.
  virtual blink::WebIDBFactory* idbFactory() OVERRIDE;

 protected:
 private:
  scoped_ptr<webkit_glue::SimpleWebMimeRegistryImpl> mime_registry_;
};
