// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base/files/file_path.h"
#include "base/file_util.h"
#include "base/time/time.h"
#include "chrome/renderer/extensions/dispatcher.h"
#include "chrome/renderer/extensions/fake_resource_loader_bridge.h"
#include "content/child/request_extra_data.h"
#include "content/child/request_info.h"
#include "content/public/child/request_peer.h"
#include "extensions/common/constants.h"
#include "extensions/common/extension.h"
#include "extensions/common/extension_set.h"
#include "extensions/common/manifest_handlers/background_info.h"
#include "net/base/mime_util.h"
#include "webkit/common/appcache/appcache_interfaces.h"

using base::FilePath;
using base::ReadFileToString;
using base::Time;
using base::TimeTicks;
using content::ResourceRequestBody;
using content::RequestPeer;
using extensions::Dispatcher;
using extensions::Extension;
using extensions::ExtensionSet;
using extensions::kGeneratedBackgroundPageFilename;
using std::string;
using webkit_glue::ResourceLoaderBridge;
using webkit_glue::ResourceResponseInfo;

// this class basically combines IPCResourceLoader and
// ResourceDispatcherHostImpl

FakeResourceLoaderBridge::FakeResourceLoaderBridge(
    Dispatcher* extension_dispatcher,
    const content::RequestInfo& request_info)
    : extension_dispatcher_(extension_dispatcher),
      peer_(NULL) {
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

bool FakeResourceLoaderBridge::Start(RequestPeer* peer) {
  LOG(WARNING) << "samuong: Start()";

  string url_path = url_.path();
  FilePath file_path;
  string data;

  ResourceResponseInfo info;
  info.request_time = Time::Now();
  info.response_time = Time::Now();

  peer_ = peer;

  if (url_.SchemeIs("chrome-extension")) {
    LOG(INFO) << "samuong: scheme is chrome-extension";
    if (url_path.size() > 1 &&
        url_path.substr(1) == kGeneratedBackgroundPageFilename) {
      LOG(INFO) << "samuong: looking for the background page...";
      string id = url_.host();
      const ExtensionSet* extension_set = extension_dispatcher_->extensions();
      const Extension* extension = extension_set->GetByID(id);
      const std::vector<std::string>& background_scripts =
          extensions::BackgroundInfo::GetBackgroundScripts(extension);

      info.mime_type = "text/html";
      info.charset = "utf-8";

      // this is copied from GeneratedBackgroundPageJob in
      // chrome/browser/extensions/extension_protocols.cc
      data = "<!DOCTYPE html>\n<body>\n";

      for (size_t i = 0; i < background_scripts.size(); ++i) {
        data += "<script src=\"";
        data += background_scripts[i];
        data += "\"></script>\n";
      }

      LOG(INFO) << "chrome-extension: data = " << data;

      return true;
    } else {
      /*
      string extension_id = url_.host();
      Extension* extension;// = ...
      file_path = extension->path();
      LOG(INFO) << "extension->path() == " << extension->path().MaybeAsASCII();
      file_path.Append(url_path);
      // XXX: make sure that Append didn't clobber extension->path() (i.e. the
      // above and below logs should be the same)
      LOG(INFO) << "extension->path() == " << extension->path().MaybeAsASCII();
      */
    }
  } else if (url_.SchemeIs("file")) {
    //file_path = url_path;
  } else {
    // unsupported url scheme
    return false;
  }

  net::GetMimeTypeFromFile(file_path, &info.mime_type); // XXX: check return
  info.charset = "utf-8"; // XXX: do this properly
  ReadFileToString(file_path, &data); // XXX: check return

  peer->OnReceivedResponse(info);
  //peer->OnReceivedData(data, data.length, -1);
  //peer->OnCompletedRequest(0, 0, std::string(), TimeTicks::Now());

  return false;
}

void FakeResourceLoaderBridge::Cancel() {
  LOG(WARNING) << "samuong: Cancel()";
}

void FakeResourceLoaderBridge::SetDefersLoading(bool value) {
  LOG(WARNING) << "samuong: SetDefersLoading()";
}

void FakeResourceLoaderBridge::DidChangePriority(
    net::RequestPriority new_priority, int intra_priority_value) {
  LOG(WARNING) << "samuong: DidChangePriority()";
}

void FakeResourceLoaderBridge::SyncLoad(content::SyncLoadResponse* response) {
  LOG(WARNING) << "samuong: SyncLoad()";
  // SyncLoadResponse extends ResourceResponseInfo
  // check out GetInfoFromDataURL in webkit/child/weburlloader_impl.cc for
  // example of how to fill this out
}
