// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"

using webkit_glue::ResourceLoaderBridge;
using webkit_glue::ResourceRequestBody;

FakeResourceLoaderBridge::FakeResourceLoaderBridge(
    const ResourceLoaderBridge::RequestInfo& request_info) {
}

FakeResourceLoaderBridge::~FakeResourceLoaderBridge() {
}

void FakeResourceLoaderBridge::SetRequestBody(
    ResourceRequestBody* request_body) {
}

bool FakeResourceLoaderBridge::Start(ResourceLoaderBridge::Peer* peer) {
  return false;
}

void FakeResourceLoaderBridge::Cancel() {
}

void FakeResourceLoaderBridge::SetDefersLoading(bool value) {
}

void FakeResourceLoaderBridge::DidChangePriority(
    net::RequestPriority new_priority) {
}

void FakeResourceLoaderBridge::SyncLoad(
    ResourceLoaderBridge::SyncLoadResponse* response) {
}

