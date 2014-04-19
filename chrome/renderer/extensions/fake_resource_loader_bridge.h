// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_RENDERER_EXTENSIONS_FAKE_RESOURCE_LOADER_BRIDGE_H_
#define CHROME_RENDERER_EXTENSIONS_FAKE_RESOURCE_LOADER_BRIDGE_H_

#include <string>

#include "content/common/resource_messages.h"
#include "url/gurl.h"
#include "webkit/child/resource_loader_bridge.h"

namespace content {
  class RequestInfo;
  class RequestPeer;
}

namespace extensions {
  class Dispatcher;
}

class FakeResourceLoaderBridge : public webkit_glue::ResourceLoaderBridge {
 public:
  FakeResourceLoaderBridge(extensions::Dispatcher* dispatcher,
                           const content::RequestInfo& request_info);

  virtual ~FakeResourceLoaderBridge();

  virtual void SetRequestBody(content::ResourceRequestBody* request_body)
      OVERRIDE;

  virtual bool Start(content::RequestPeer* peer) OVERRIDE;

  virtual void Cancel() OVERRIDE;

  virtual void SetDefersLoading(bool value) OVERRIDE;

  virtual void DidChangePriority(net::RequestPriority new_priority,
                                 int intra_priority_value) OVERRIDE;

  virtual void SyncLoad(content::SyncLoadResponse* response) OVERRIDE;

 private:
  extensions::Dispatcher* extension_dispatcher_;
  content::RequestPeer* peer_;

  // XXX: just hold on to the RequestInfo object instead?
  std::string method_;
  GURL url_;
};

#endif
