// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "content/child/webkitplatformsupport_child_impl.h"

namespace content {
  class SimpleWebMimeRegistryImpl;
  class WebSocketStreamHandleBridge;
}

namespace extensions {
  class Dispatcher;
}

class FakeWebKitPlatformSupport
  : public content::WebKitPlatformSupportChildImpl {
 public:
  FakeWebKitPlatformSupport(extensions::Dispatcher* extension_dispatcher);
  virtual ~FakeWebKitPlatformSupport();

  virtual base::string16 GetLocalizedString(int) OVERRIDE;

  virtual base::StringPiece GetDataResource(int, ui::ScaleFactor) OVERRIDE;

  virtual webkit_glue::ResourceLoaderBridge* CreateResourceLoader(
      const webkit_glue::ResourceLoaderBridge::RequestInfo&) OVERRIDE;

  virtual content::WebSocketStreamHandleBridge* CreateWebSocketStreamBridge(
      blink::WebSocketStreamHandle* handle,
      content::WebSocketStreamHandleDelegate* delegate) OVERRIDE;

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
  extensions::Dispatcher* extension_dispatcher_;
  scoped_ptr<content::SimpleWebMimeRegistryImpl> mime_registry_;
};
