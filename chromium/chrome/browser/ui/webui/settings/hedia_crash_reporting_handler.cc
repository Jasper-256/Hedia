// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/webui/settings/hedia_crash_reporting_handler.h"

#include "base/functional/bind.h"
#include "base/values.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/crash_upload_list/hedia_crash_reporting.h"
#include "chrome/common/pref_names.h"
#include "components/metrics/metrics_pref_names.h"
#include "content/public/browser/web_ui.h"

namespace settings {

HediaCrashReportingHandler::HediaCrashReportingHandler() = default;
HediaCrashReportingHandler::~HediaCrashReportingHandler() = default;

void HediaCrashReportingHandler::RegisterMessages() {
  web_ui()->RegisterMessageCallback(
      "getHediaCrashReporting",
      base::BindRepeating(&HediaCrashReportingHandler::HandleGetState,
                          base::Unretained(this)));
  web_ui()->RegisterMessageCallback(
      "setHediaCrashReportingMode",
      base::BindRepeating(&HediaCrashReportingHandler::HandleSetMode,
                          base::Unretained(this)));
}

void HediaCrashReportingHandler::OnJavascriptAllowed() {
  pref_member_ = std::make_unique<IntegerPrefMember>();
  pref_member_->Init(
      prefs::kHediaCrashReportingMode, g_browser_process->local_state(),
      base::BindRepeating(&HediaCrashReportingHandler::OnPrefChanged,
                          base::Unretained(this)));
  policy_pref_member_ = std::make_unique<BooleanPrefMember>();
  policy_pref_member_->Init(
      metrics::prefs::kMetricsReportingEnabled,
      g_browser_process->local_state(),
      base::BindRepeating(&HediaCrashReportingHandler::OnPrefChanged,
                          base::Unretained(this)));
}

void HediaCrashReportingHandler::OnJavascriptDisallowed() {
  policy_pref_member_.reset();
  pref_member_.reset();
}

base::DictValue HediaCrashReportingHandler::CreateState() const {
  CHECK(pref_member_);
  const bool managed = hedia::UploadsDisabledByPolicy();
  const hedia::CrashReportingMode mode =
      managed ? hedia::CrashReportingMode::kDisabled
              : hedia::GetCrashReportingMode();

  return base::DictValue()
      .Set("mode", static_cast<int>(mode))
      .Set("managed", managed);
}

void HediaCrashReportingHandler::HandleGetState(const base::ListValue& args) {
  AllowJavascript();
  CHECK_EQ(args.size(), 1u);
  ResolveJavascriptCallback(args[0], CreateState());
}

void HediaCrashReportingHandler::HandleSetMode(const base::ListValue& args) {
  CHECK_EQ(args.size(), 1u);

  const int mode = args[0].GetInt();
  if (!hedia::IsValidCrashReportingMode(mode)) {
    return;
  }
  hedia::SetCrashReportingMode(
      static_cast<hedia::CrashReportingMode>(mode));
}

void HediaCrashReportingHandler::OnPrefChanged() {
  FireWebUIListener("hedia-crash-reporting-change", CreateState());
}

}  // namespace settings
