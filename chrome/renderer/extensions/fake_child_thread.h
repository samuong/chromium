// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_CHILD_FAKE_CHILD_THREAD_H_
#define CHROME_CHILD_FAKE_CHILD_THREAD_H_

#include "content/public/test/mock_render_thread.h"
#include "content/child/child_thread.h"

namespace content {
  class RequestInfo;
}

namespace extensions {
  class Dispatcher;
}

namespace webkit_glue {
  class ResourceLoaderBridge;
}

class FakeChildThread : public content::MockRenderThread,
                        public content::ChildThread {
 public:
  FakeChildThread();
  virtual ~FakeChildThread();
  void set_dispatcher(extensions::Dispatcher* extension_dispatcher);
  virtual webkit_glue::ResourceLoaderBridge* CreateBridge(
      const content::RequestInfo& request_info);

 private:
  extensions::Dispatcher* extension_dispatcher_;
};

#endif  // CHROME_CHILD_FAKE_CHILD_THREAD_H_
