// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base/files/memory_mapped_file.h"
#include "base/time/time.h"
#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"
#include "content/child/request_extra_data.h"
#include "net/base/mime_util.h"
#include "webkit/common/appcache/appcache_interfaces.h"

using base::MemoryMappedFile;
using base::Time;
using base::TimeTicks;
using content::RequestExtraData;
using webkit_glue::ResourceLoaderBridge;
using webkit_glue::ResourceRequestBody;

// this class basically combines IPCResourceLoader and
// ResourceDispatcherHostImpl

using webkit_glue::ResourceResponseInfo;

FakeResourceLoaderBridge::FakeResourceLoaderBridge(
    const ResourceLoaderBridge::RequestInfo& request_info)
    : peer_(NULL) {
  LOG(WARNING) << "samuong: FakeResourceLoaderBridge()";
  method_ = request_info.method;
  url_ = request_info.url;
}

FakeResourceLoaderBridge::~FakeResourceLoaderBridge() {
  LOG(WARNING) << "samuong: ~FakeResourceLoaderBridge()";
}

void FakeResourceLoaderBridge::SetRequestBody(
    ResourceRequestBody* request_body) {
  LOG(WARNING) << "samuong: SetRequestBody()";
}

bool FakeResourceLoaderBridge::Start(ResourceLoaderBridge::Peer* peer) {
  LOG(WARNING) << "samuong: Start()";
  peer_ = peer;
  LOG(INFO) << "url = " << url_;
  LOG(INFO) << "url.path = " << url_.path();
  LOG(INFO) << "method = " << method_;

  if (url_.SchemeIs("chrome-extension")) {
    // need to convert url to file path
  } else if (!url_.SchemeIsFile()) {
  }

  if (url_.SchemeIs("data")) {
    LOG(INFO) << "scheme is data";
  } else if (url_.SchemeIsFile()) {
    LOG(INFO) << "scheme is file";
  } else {
    LOG(INFO) << "scheme is something else";
  }

  ResourceResponseInfo info;
  info.request_time = Time::Now();
  info.response_time = Time::Now();
  //net::GetMimeTypeFromFile(file_path, &info.mime_type); // XXX: check return
  //info.charset = ???

  /*
  peer->OnReceivedResponse(info);
  peer->OnReceivedData(data, data_length, -1);
  peer->OnCompletedRequest(0, 0, std::string(), TimeTicks::Now());
  */

  return false;
}

void FakeResourceLoaderBridge::Cancel() {
  LOG(WARNING) << "samuong: Cancel()";
}

void FakeResourceLoaderBridge::SetDefersLoading(bool value) {
  LOG(WARNING) << "samuong: SetDefersLoading()";
}

void FakeResourceLoaderBridge::DidChangePriority(
    net::RequestPriority new_priority) {
  LOG(WARNING) << "samuong: DidChangePriority()";
}

void FakeResourceLoaderBridge::SyncLoad(
    ResourceLoaderBridge::SyncLoadResponse* response) {
  LOG(WARNING) << "samuong: SyncLoad()";
  // SyncLoadResponse extends ResourceResponseInfo
  // check out GetInfoFromDataURL in webkit/child/weburlloader_impl.cc for
  // example of how to fill this out
}
