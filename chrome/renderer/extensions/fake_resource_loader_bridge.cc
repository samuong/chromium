// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"
#include "content/child/request_extra_data.h"

using content::RequestExtraData;
using webkit_glue::ResourceLoaderBridge;
using webkit_glue::ResourceRequestBody;

// this class basically combines IPCResourceLoader and
// ResourceDispatcherHostImpl

FakeResourceLoaderBridge::FakeResourceLoaderBridge(
    const ResourceLoaderBridge::RequestInfo& request_info) {
  LOG(WARNING) << "samuong: FakeResourceLoaderBridge not yet implemented";
  method_ = request_info.method;
  url_ = request_info.url;
}

FakeResourceLoaderBridge::~FakeResourceLoaderBridge() {
  LOG(WARNING) << "samuong: ~FakeResourceLoaderBridge not yet implemented";
}

void FakeResourceLoaderBridge::SetRequestBody(
    ResourceRequestBody* request_body) {
  LOG(WARNING) << "samuong: SetRequestBody not yet implemented";
}

bool FakeResourceLoaderBridge::Start(ResourceLoaderBridge::Peer* peer) {
  LOG(WARNING) << "samuong: Start not yet implemented";
  peer_ = peer;
  LOG(INFO) << "url = " << url_;
  LOG(INFO) << "method = " << method_;

  if (url_.SchemeIs("data")) {
    LOG(INFO) << "scheme is data";
  } else if (url_.SchemeIsFile()) {
    LOG(INFO) << "scheme is file";
  } else {
    LOG(INFO) << "scheme is something else: " << url_.scheme();
  }
  return false;
}

void FakeResourceLoaderBridge::Cancel() {
  LOG(WARNING) << "samuong: Cancel not yet implemented";
}

void FakeResourceLoaderBridge::SetDefersLoading(bool value) {
  LOG(WARNING) << "samuong: SetDefersLoading not yet implemented";
}

void FakeResourceLoaderBridge::DidChangePriority(
    net::RequestPriority new_priority) {
  LOG(WARNING) << "samuong: DidChangePriority not yet implemented";
}

void FakeResourceLoaderBridge::SyncLoad(
    ResourceLoaderBridge::SyncLoadResponse* response) {
  LOG(WARNING) << "samuong: SyncLoad not yet implemented";
  // SyncLoadResponse extends ResourceResponseInfo
  // check out GetInfoFromDataURL in webkit/child/weburlloader_impl.cc for
  // example of how to fill this out
}
