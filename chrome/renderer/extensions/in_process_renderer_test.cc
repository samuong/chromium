// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/in_process_renderer_test.h"

#include <vector>

#include "chrome/browser/extensions/extension_function_dispatcher.h"
#include "chrome/common/extensions/extension_file_util.h"
#include "chrome/common/extensions/extension_messages.h"
#include "chrome/renderer/extensions/fake_webkit_platform_support.h"
#include "content/public/renderer/render_thread.h"
#include "extensions/common/extension.h"
#include "extensions/common/manifest.h"
#include "third_party/WebKit/public/platform/Platform.h"
#include "third_party/WebKit/public/web/WebKit.h"

using base::FilePath;
using content::RenderThread;
using extension_file_util::LoadExtension;
using extensions::Dispatcher;
using extensions::Extension;
using extensions::Manifest;

using std::vector;

InProcessRendererTest::InProcessRendererTest() : ChromeRenderViewTest() {
}

InProcessRendererTest::~InProcessRendererTest() { }

void InProcessRendererTest::LoadUnpackedExtension(const base::FilePath& path) {
  LOG(INFO) << "LoadUnpackedExtension(" << path.value() << ");";

  std::string error;

  // XXX: might also want the following flags:
  //  ALLOW_FILE_ACCESS = 1 << 2,
  //  FOLLOW_SYMLINKS_ANYWHERE = 1 << 5,
  scoped_refptr<Extension> extension =
      LoadExtension(path, Manifest::UNPACKED, Extension::NO_FLAGS, &error);

  if (!error.empty())
    LOG(INFO) << "error = " << error;

  LOG(INFO) << "samuong: url = " << extension->url().spec();
  LOG(INFO) << "samuong: id = " << extension->id();
  LOG(INFO) << "samuong: version = " << extension->VersionString();
  LOG(INFO) << "samuong: short_name = " << extension->short_name();
  LOG(INFO) << "samuong: description = " << extension->description();

  ExtensionMsg_Loaded_Params params(extension);

  vector<ExtensionMsg_Loaded_Params> extensions;
  extensions.push_back(params);

  extension_dispatcher_->OnLoaded(extensions);

  std::vector<std::string> function_names;
  ExtensionFunctionDispatcher::GetAllFunctionNames(&function_names);
  extension_dispatcher_->OnSetFunctionNames(function_names);

  extension_dispatcher_->OnActivateExtension(extension->id());
}

void InProcessRendererTest::SetUp() {
  LOG(INFO) << "SetUp()";
  // Subclasses can initialize blink themselves, or inject their own
  // implementation of FakeWebKitPlatformSupport, before calling
  // InProcessRendererTest::SetUp().
  if (!blink::Platform::current()) {
    if (!fake_webkit_platform_support_)
      fake_webkit_platform_support_.reset(new FakeWebKitPlatformSupport());
    blink::initialize(fake_webkit_platform_support_.get());
  }

  ChromeRenderViewTest::SetUp();

  // XXX: might need to set this up in a ContentRendererClient
  // XXX: need to do this after RenderViewTest::SetUp(), since it uses the
  // RenderThread which is set up there
  //extension_dispatcher_ = new Dispatcher();
}

void InProcessRendererTest::TearDown() {
  LOG(INFO) << "TearDown()";
  ChromeRenderViewTest::TearDown();
}
