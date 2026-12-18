// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/hedia/hedia_layout_state_controller.h"

#include <utility>

#include "base/functional/bind.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"

DEFINE_USER_DATA(HediaLayoutStateController);

HediaLayoutStateController::HediaLayoutStateController(
    BrowserWindowInterface* browser_window,
    PrefService* pref_service)
    : pref_service_(pref_service),
      scoped_unowned_user_data_(browser_window->GetUnownedUserDataHost(),
                                *this) {
  pref_change_registrar_.Init(pref_service_);

  pref_change_registrar_.AddMultiple(
      {prefs::kHediaLayout, prefs::kHediaZenMode},
      base::BindRepeating(&HediaLayoutStateController::NotifyStateChanged,
                          base::Unretained(this)));
}

HediaLayoutStateController::~HediaLayoutStateController() = default;

// static
HediaLayoutStateController* HediaLayoutStateController::From(
    BrowserWindowInterface* browser_window) {
  return Get(browser_window->GetUnownedUserDataHost());
}

bool HediaLayoutStateController::IsClassicLayout() const {
  return GetBrowserLayout() == HediaLayoutType::kClassic;
}

bool HediaLayoutStateController::IsCompactLayout() const {
  return GetBrowserLayout() == HediaLayoutType::kCompact;
}

bool HediaLayoutStateController::IsVerticalLayout() const {
  return GetBrowserLayout() == HediaLayoutType::kVertical;
}

bool HediaLayoutStateController::IsDynamicLayout() const {
  return GetBrowserLayout() == HediaLayoutType::kDynamic;
}

bool HediaLayoutStateController::IsZenModeEnabled() const {
  return pref_service_->GetBoolean(prefs::kHediaZenMode);
}

void HediaLayoutStateController::SetBrowserLayout(HediaLayoutType layout) {
  pref_service_->SetInteger(prefs::kHediaLayout, std::to_underlying(layout));
}

HediaLayoutType HediaLayoutStateController::GetBrowserLayout() const {
  int layout_value = pref_service_->GetInteger(prefs::kHediaLayout);

  if (layout_value < std::to_underlying(HediaLayoutType::kClassic) ||
      layout_value > std::to_underlying(HediaLayoutType::kMaxValue)) {
    return HediaLayoutType::kClassic;
  }

  return static_cast<HediaLayoutType>(layout_value);
}

base::CallbackListSubscription
HediaLayoutStateController::RegisterOnStateChanged(
    StateChangedCallback callback) {
  return on_state_changed_callback_list_.Add(std::move(callback));
}

void HediaLayoutStateController::NotifyStateChanged() {
  on_state_changed_callback_list_.Notify(this);
}
