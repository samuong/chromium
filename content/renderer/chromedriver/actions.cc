// Copyright (c) 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "content/renderer/chromedriver/actions.h"

namespace content {

namespace chromedriver {

bool ReturnTrue() { return true; }

#if 0
bool GetActionsByFrame(
    const base::ListValue& actions_by_input_source,
    std::vector<content::SyntheticPointerActionListParams>* actions_by_frame,
    std::string* error_message) {
  /*
  for (size_t i = 0; i < actions_by_input_source.GetSize(); i++) {
    const base::DictionaryValue* input_source;
    if (!actions_by_input_source.GetDictionary(i, &input_source)) {
      error_message =
          base::StringPrintf("actions[%" PRIuS "] is missing or invalid", i);
    }
    
  }
  */
  return true;
}
#endif

}  // namespace chromedriver

}  // namespace content
