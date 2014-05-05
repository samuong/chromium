// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "content/test/test_webkit_platform_support.h"

/*
 * TODO(samuong): go back and reevaluate this decision.
 *
 * We used to extend content::WebKitPlatformSupportChildImpl, but this was
 * deleted some time in early to mid April, so we need to find a replacement
 * base class.
 *
 * Here's what the class hierarchy for Platform looks like from
 * content::RenderViewTest's point of view:
 *
 * content::RendererWebKitPlatformSupportImplNoSandboxImpl
 * - defined in content/public/test/render_view_test.cc
 * - gets rid of sandbox
 * content::RendererWebKitPlatformSupportImpl
 * - defined in content/renderer/renderer_webkitplatformsupport_impl.h
 * - adds stuff like clipboards, mime registry
 * content::BlinkPlatformImpl
 * - defined in content/child/blink_platform_impl.h
 * - adds stuff like theme engine, database stuff
 * blink::Platform
 * - defined in third_party/WebKit/public/platform/Platform.h
 * - base class
 *
 * There's also a content::TestWebKitPlatformSupport class, in
 * content/test/test_webkit_platform_support.h, which might be useful. This
 * class extends content::BlinkPlatformImpl.
 *
 * I'm going to use content::TestWebKitPlatformSupport for now, and if this
 * doesn't work out I can go back and use another one of the classes in the
 * hierarchy.
 */

namespace content {
  class RequestInfo;
  class SimpleWebMimeRegistryImpl;
  class WebSocketStreamHandleBridge;
  class WebSocketStreamHandleDelegate;
}

namespace extensions {
  class Dispatcher;
}

namespace webkit_glue {
  class ResourceLoaderBridge;
}

class FakeWebKitPlatformSupport : public content::TestWebKitPlatformSupport {
 public:
  FakeWebKitPlatformSupport(extensions::Dispatcher* extension_dispatcher);
  virtual ~FakeWebKitPlatformSupport();

  virtual base::string16 GetLocalizedString(int) OVERRIDE;

  virtual base::StringPiece GetDataResource(int, ui::ScaleFactor) OVERRIDE;

  virtual webkit_glue::ResourceLoaderBridge* CreateResourceLoader(
      const content::RequestInfo&) OVERRIDE;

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
