// Copyright (c) 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "content/renderer/chromedriver/chromedriver_extension.h"

#include "base/values.h"
#include "content/public/child/v8_value_converter.h"
#include "content/public/renderer/chrome_object_extensions_utils.h"
#include "gin/handle.h"
#include "gin/object_template_builder.h"
#include "third_party/WebKit/public/web/WebFrame.h"
#include "third_party/WebKit/public/web/WebKit.h"
#include "third_party/WebKit/public/web/WebLocalFrame.h"

namespace content {

gin::WrapperInfo ChromeDriverExtension::kWrapperInfo = {
    gin::kEmbedderNativeGin};

// static
void ChromeDriverExtension::Install(blink::WebFrame* frame) {
  v8::Isolate* isolate = blink::mainThreadIsolate();
  v8::HandleScope handle_scope(isolate);
  v8::Local<v8::Context> context = frame->mainWorldScriptContext();
  if (context.IsEmpty())
    return;

  v8::Context::Scope context_scope(context);

  gin::Handle<ChromeDriverExtension> controller =
      gin::CreateHandle(isolate, new ChromeDriverExtension());
  if (controller.IsEmpty())
    return;

  v8::Local<v8::Object> chrome =
      GetOrCreateChromeObject(isolate, context->Global());
  chrome->Set(gin::StringToV8(isolate, "chromedriver"), controller.ToV8());
}

ChromeDriverExtension::ChromeDriverExtension() {}

ChromeDriverExtension::~ChromeDriverExtension() {}

gin::ObjectTemplateBuilder ChromeDriverExtension::GetObjectTemplateBuilder(
    v8::Isolate* isolate) {
  return gin::Wrappable<ChromeDriverExtension>::GetObjectTemplateBuilder(
             isolate);
}

}  // namespace content

