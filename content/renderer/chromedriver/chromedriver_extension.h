// Copyright (c) 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CONTENT_RENDERER_CHROMEDRIVER_EXTENSION_H_
#define CONTENT_RENDERER_CHROMEDRIVER_EXTENSION_H_

#include "base/macros.h"
#include "gin/wrappable.h"

namespace blink {
class WebFrame;
}

namespace content {

class ChromeDriverExtension : public gin::Wrappable<ChromeDriverExtension> {
 public:
  static gin::WrapperInfo kWrapperInfo;
  static void Install(blink::WebFrame* frame);

 private:
  ChromeDriverExtension();
  ~ChromeDriverExtension() override;

  // gin::Wrappable.
  gin::ObjectTemplateBuilder GetObjectTemplateBuilder(
      v8::Isolate* isolate) override;

  DISALLOW_COPY_AND_ASSIGN(ChromeDriverExtension);
};

}  // namespace content

#endif  // CONTENT_RENDERER_CHROMEDRIVER_EXTENSION_H_
