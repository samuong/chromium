// Copyright (c) 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CONTENT_RENDERER_CHROMEDIRVER_ACTIONS_H_
#define CONTENT_RENDERER_CHROMEDIRVER_ACTIONS_H_

#include <vector>

#include "base/values.h"
#include "content/common/input/synthetic_pointer_action_list_params.h"

namespace content {

namespace chromedriver {

bool ReturnTrue();
#if 0
bool GetActionsByFrame(
    const base::ListValue& actions_by_input_source,
    std::vector<content::SyntheticPointerActionListParams>* actions_by_frame,
    std::string* error_message);
#endif

}  // namespace chromedriver

}  // namespace content

#endif  // CONTENT_RENDERER_CHROMEDIRVER_ACTIONS_H_
