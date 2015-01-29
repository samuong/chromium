// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/test/chromedriver/chrome_capabilities.h"

#include <vector>

#include "chrome/test/chromedriver/chrome/device_manager.h"
#include "chrome/test/chromedriver/chrome/status.h"


Status CreateCapabilities(Capabilities** capabilities) {
    *capabilities = new ChromeCapabilities();
    return Status(kOk);
}

ChromeCapabilities::ChromeCapabilities() {
}

ChromeCapabilities::~ChromeCapabilities() {
}

Status ChromeCapabilities::DeduceBrowserOptions() {
  if (IsAndroid())
    return Status(kOk, "");

  std::string package = android_package;
  if (package.compare("org.chromium.content_shell_apk") == 0) {
    // Chromium content shell.
    android_known_activity = ".ContentShellActivity";
    if (android_device_socket.empty()) {
      android_device_socket = "content_shell_devtools_remote";
    }
    if (android_command_line_file.empty()) {
      android_command_line_file =
        "/data/local/tmp/content-shell-command-line";
    }
    if (android_exec_name.empty()) {
      android_exec_name = "content_shell";
    }
  } else if (package.compare("org.chromium.chrome.shell") == 0) {
    // ChromeShell
    android_known_activity = ".ChromeShellActivity";
    if (android_device_socket.empty()) {
      android_device_socket = "chrome_shell_devtools_remote";
    }
    if (android_command_line_file.empty()) {
      android_command_line_file =
        "/data/local/tmp/chrome-shell-command-line";
    }
    if (android_exec_name.empty()) {
      android_exec_name = "chrome_shell";
    }
  } else if (package.find("chrome") != std::string::npos &&
             package.find("webview") == std::string::npos) {
    // Chrome.
    android_known_activity =
      "com.google.android.apps.chrome.Main";
    if (android_device_socket.empty()) {
      android_device_socket = "chrome_devtools_remote";
    }
    if (android_command_line_file.empty()) {
      android_command_line_file = kChromeCmdLineFileBeforeM33;
    }
    if (android_exec_name.empty()) {
      android_exec_name = "chrome";
    }
  }

  browser = "Chrome";

  return Status(kOk, "");
}

Status ChromeCapabilities::ConfigCustomCapabilitiesParsing(
                 std::map<std::string, Parser>* parser_map,
                 bool is_android) {
  return Status(kOk);
}

const char* const ChromeCapabilities::GetBrowserOptionsName() {
  return "chromeOptions";
}
