// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/in_process_renderer_test.h"

#include <vector>

#include "chrome/browser/extensions/extension_function_dispatcher.h"
#include "chrome/common/extensions/extension_file_util.h"
#include "chrome/common/extensions/extension_messages.h"
#include "chrome/common/chrome_version_info.h"
#include "chrome/renderer/extensions/dispatcher.h"
#include "chrome/renderer/extensions/fake_webkit_platform_support.h"
#include "content/public/renderer/render_thread.h"
#include "content/public/renderer/render_view.h"
#include "extensions/common/extension.h"
#include "extensions/common/manifest.h"
#include "third_party/WebKit/public/platform/Platform.h"
#include "third_party/WebKit/public/web/WebKit.h"
#include "ui/base/webui/web_ui_util.h"

using base::FilePath;
using content::RenderThread;
using chrome::VersionInfo;
using extensions::Dispatcher;
using extensions::Extension;
using extensions::Manifest;
using std::string;
using std::vector;

InProcessRendererTest::InProcessRendererTest() : ChromeRenderViewTest() {
}

InProcessRendererTest::~InProcessRendererTest() { }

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

  // After the browser launches the renderer process, the browser's
  // ExtensionService sends a set of IPC messages to the renderer's Dispatcher.
  // The following code makes the calls to the Dispatcher directly, and should
  // roughly match what is in ExtensionService::Observe(), under the switch case
  // for content::NOTIFICATION_RENDERER_PROCESS_CREATED.

  extension_dispatcher_->OnUsingWebRequestAPI(false, false, false);
  extension_dispatcher_->WebKitInitialized();
  extension_dispatcher_->OnSetChannel(VersionInfo::CHANNEL_UNKNOWN);

  scoped_ptr<base::DictionaryValue> fonts(new base::DictionaryValue);
  webui::SetFontAndTextDirection(fonts.get());
  std::string font_family, font_size;
  fonts->GetString("fontfamily", &font_family);
  fonts->GetString("fontsize", &font_size);
  extension_dispatcher_->OnSetSystemFont(font_family, font_size);

  std::vector<std::string> function_names;
  ExtensionFunctionDispatcher::GetAllFunctionNames(&function_names);
  extension_dispatcher_->OnSetFunctionNames(function_names);

  //extension_dispatcher_->OnSetScriptingWhiteList(?);

  Navigate(GURL("about:blank"));
}

Extension* InProcessRendererTest::LoadExtension(const FilePath& path) {
  LOG(INFO) << "LoadExtension(" << path.value() << ");";

  std::string error;

  // XXX: might also want the following flags:
  //  ALLOW_FILE_ACCESS = 1 << 2,
  //  FOLLOW_SYMLINKS_ANYWHERE = 1 << 5,
  extension_ = extension_file_util::LoadExtension(path,
                                                  Manifest::UNPACKED,
                                                  Extension::NO_FLAGS,
                                                  &error);

  if (!error.empty())
    LOG(INFO) << "error = " << error;

  LOG(INFO) << "samuong: url = " << extension_->url().spec();
  LOG(INFO) << "samuong: id = " << extension_->id();
  LOG(INFO) << "samuong: version = " << extension_->VersionString();
  LOG(INFO) << "samuong: short_name = " << extension_->short_name();
  LOG(INFO) << "samuong: description = " << extension_->description();

  ExtensionMsg_Loaded_Params params(extension_);

  vector<ExtensionMsg_Loaded_Params> extensions;
  extensions.push_back(params);

  extension_dispatcher_->OnLoaded(extensions);

  extension_dispatcher_->OnActivateExtension(extension_->id());

  // browse to the extension's background page
  string url("chrome-extension://");
  url.append(extension_->id());
  url.append("_generated_background_page.html");

  Navigate(GURL(url));

  return extension_.get();
}

void InProcessRendererTest::TearDown() {
  LOG(INFO) << "TearDown()";
  ChromeRenderViewTest::TearDown();
}
