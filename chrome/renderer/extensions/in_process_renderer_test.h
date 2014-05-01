// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_
#define CHROME_RENDERER_EXTENSIONS_IN_PROCESS_RENDERER_TEST_

#include <string>

#include "base/memory/scoped_ptr.h"
#include "content/public/test/render_view_test.h"

class ChromeMockRenderThread;
class FakeWebKitPlatformSupport;

namespace extensions {
  class Dispatcher;
  class DispatcherDelegate;
  class Extension;
}

// XXX: maybe this should be moved to chrome/test/base?

class InProcessRendererTest : public content::RenderViewTest {
public:
  InProcessRendererTest();
  virtual ~InProcessRendererTest();

  extensions::Extension* LoadExtension(const base::FilePath& path);

protected:
  scoped_ptr<extensions::DispatcherDelegate> extension_dispatcher_delegate_;
  extensions::Dispatcher* extension_dispatcher_;
  ChromeMockRenderThread* chrome_render_thread_;

  scoped_ptr<FakeWebKitPlatformSupport> fake_webkit_platform_support_;
  scoped_ptr<std::map<std::string, extensions::Extension*> > extensions_;

  virtual void SetUp() OVERRIDE;
  virtual void TearDown() OVERRIDE;
  virtual void InitializeBlink() OVERRIDE;
  virtual void ShutdownBlink() OVERRIDE;
  virtual content::ContentClient* CreateContentClient() OVERRIDE;
  virtual content::ContentBrowserClient* CreateContentBrowserClient() OVERRIDE;
  virtual content::ContentRendererClient*
      CreateContentRendererClient() OVERRIDE;
};

#endif
