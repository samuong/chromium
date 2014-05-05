// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/renderer/extensions/in_process_renderer_test.h"

#include <vector>

#include "chrome/browser/chrome_content_browser_client.h"
#include "chrome/common/chrome_content_client.h"
#include "chrome/common/chrome_version_info.h"
#include "chrome/renderer/chrome_content_renderer_client.h"
#include "chrome/renderer/chrome_mock_render_thread.h"
#include "chrome/renderer/extensions/chrome_extensions_dispatcher_delegate.h"
#include "chrome/renderer/extensions/fake_render_thread.h"
#include "chrome/renderer/extensions/fake_webkit_platform_support.h"
#include "chrome/renderer/spellchecker/spellcheck.h"
#include "content/public/common/url_constants.h"
#include "content/public/renderer/render_thread.h"
#include "content/public/renderer/render_view.h"
#include "content/test/mock_render_process.h"
#include "extensions/browser/extension_function_dispatcher.h"
#include "extensions/common/constants.h"
#include "extensions/common/extension.h"
#include "extensions/common/extension_messages.h"
#include "extensions/common/file_util.h"
#include "extensions/common/manifest.h"
#include "extensions/renderer/dispatcher.h"
#include "third_party/WebKit/public/platform/Platform.h"
#include "third_party/WebKit/public/web/WebKit.h"
#include "ui/base/webui/web_ui_util.h"

using base::DictionaryValue;
using base::FilePath;
using blink::initialize;
using blink::shutdown;
using chrome::ChromeContentBrowserClient;
using chrome::VersionInfo;
using content::ChildThread;
using content::kStandardSchemeSeparator;
using content::MockRenderProcess;
using content::RenderThread;
using content::RenderViewTest;
using extensions::Dispatcher;
using extensions::DispatcherDelegate;
using extensions::Extension;
using extensions::ExtensionFunctionDispatcher;
using extensions::kExtensionScheme;
using extensions::kGeneratedBackgroundPageFilename;
using extensions::Manifest;
using std::string;
using std::vector;
using webui::SetFontAndTextDirection;

InProcessRendererTest::InProcessRendererTest() : RenderViewTest() {
}

InProcessRendererTest::~InProcessRendererTest() { }

void InProcessRendererTest::SetUp() {
  LOG(INFO) << "SetUp()";

  mock_process_.reset(new MockRenderProcess());

  FakeRenderThread* render_thread = new FakeRenderThread();
  render_thread_.reset(render_thread);

  DispatcherDelegate* delegate = new ChromeExtensionsDispatcherDelegate();
  extension_dispatcher_ = new Dispatcher(delegate);
  render_thread->set_dispatcher(extension_dispatcher_);

  RenderViewTest::SetUp();

  // After the browser launches the renderer process, the browser's
  // ExtensionService sends a set of IPC messages to the renderer's Dispatcher.
  // The following code makes the calls to the Dispatcher directly, and should
  // roughly match what is in ExtensionService::Observe(), under the switch case
  // for content::NOTIFICATION_RENDERER_PROCESS_CREATED.

  extension_dispatcher_->OnUsingWebRequestAPI(false, false, false);

  extension_dispatcher_->OnSetChannel(VersionInfo::CHANNEL_UNKNOWN);

  scoped_ptr<DictionaryValue> fonts(new DictionaryValue);
  SetFontAndTextDirection(fonts.get());
  string font_family, font_size;
  fonts->GetString("fontfamily", &font_family);
  fonts->GetString("fontsize", &font_size);
  extension_dispatcher_->OnSetSystemFont(font_family, font_size);

  // XXX: For some reason we're a bit different from browser_tests. We're
  // missing the following functions:
  //
  // browserAction.*
  // commands.*
  // pageAction.*
  // pageActions.*
  // processes.*
  // tts.*
  // ttsEngine.*
  //
  // We're both using the same channel so that's not why, and I have no idea
  // what the reason is. Not sure if this really matters though...
  vector<string> function_names;
  ExtensionFunctionDispatcher::GetAllFunctionNames(&function_names);
  extension_dispatcher_->OnSetFunctionNames(function_names);

  // XXX: browser_tests loads a few extensions here, which we don't care about
  // (right?). They include:
  //
  // kgejglhpjiefppelpmljglcjbhoiplfn - ChromeVox
  // angkfkebojeancgemegoedelbnjgcgme - Discover DevTools Companion
  //extension_dispatcher_->OnSetScriptingWhiteList(...);

  //extension_dispatcher_->OnUpdateUserScripts(...);

  extension_dispatcher_->WebKitInitialized();

  extension_dispatcher_->UpdateActiveExtensions();
  //Navigate(GURL("about:blank"));
}

void InProcessRendererTest::TearDown() {
  LOG(INFO) << "TearDown()";

  extension_dispatcher_->OnRenderProcessShutdown();
  extension_dispatcher_ = NULL;

  RenderViewTest::TearDown();
}

Extension* InProcessRendererTest::LoadExtension(const FilePath& path) {
  LOG(INFO) << "LoadExtension(" << path.value() << ");";

  string error;

  // XXX: might also want the following flags:
  //  ALLOW_FILE_ACCESS = 1 << 2,
  //  FOLLOW_SYMLINKS_ANYWHERE = 1 << 5,
  //scoped_refptr<Extension> extension
  //Extension* extension
  scoped_refptr<Extension> extension = extensions::file_util::LoadExtension(
      path, Manifest::UNPACKED, Extension::NO_FLAGS, &error);

  if (!error.empty()) {
    LOG(WARNING) << "error = " << error;
    return NULL;
  }

  ExtensionMsg_Loaded_Params params(extension);
  vector<ExtensionMsg_Loaded_Params> extensions;
  extensions.push_back(params);
  extension_dispatcher_->OnLoaded(extensions);

  extension_dispatcher_->OnActivateExtension(extension->id());

  // XXX: load the chrome-extension:// url, or the file:// url?
  // the first requires the resource loader to have access to all extensions
  // the second might make it difficult to access generated pages
  // might not need to have a concept of loading extensions, so could just make
  // all pages load with the blessed webpage context?
  // - not possible without modifying extensions::Dispatcher
  //
  //Navigate(extension_->GetResourceURL("/_generated_background_page.html"));
  //LOG(INFO) << "samuong: path = " << extension->path().value();
  //Navigate(GURL(Extension->path().value()));

  string url;
  url.append(kExtensionScheme);
  url.append(kStandardSchemeSeparator);
  url.append(extension->id());
  url.append("/");
  url.append(kGeneratedBackgroundPageFilename);
  Navigate(GURL(url));

  return extension;
}

void InProcessRendererTest::InitializeBlink() {
  // XXX: TestWebKitPlatformSupport already calls blink::initialize()
  //initialize(new FakeWebKitPlatformSupport(extension_dispatcher_));
  fake_webkit_platform_support_.reset(new FakeWebKitPlatformSupport(
      extension_dispatcher_));
}

void InProcessRendererTest::ShutdownBlink() {
  //shutdown();
}

content::ContentClient* InProcessRendererTest::CreateContentClient() {
  return new ChromeContentClient();
}

content::ContentBrowserClient*
    InProcessRendererTest::CreateContentBrowserClient() {
  return new ChromeContentBrowserClient();
}

content::ContentRendererClient*
    InProcessRendererTest::CreateContentRendererClient() {
  ChromeContentRendererClient* client = new ChromeContentRendererClient();
  client->SetExtensionDispatcherForTest(extension_dispatcher_);
#if defined(ENABLE_SPELLCHECK)
  client->SetSpellcheck(new SpellCheck());
#endif
  return client;
}
