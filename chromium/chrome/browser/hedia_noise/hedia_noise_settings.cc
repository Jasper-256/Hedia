// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/hedia_noise/hedia_noise_settings.h"

#include "base/feature_list.h"
#include "chrome/browser/content_settings/host_content_settings_map_factory.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/pref_names.h"
#include "components/content_settings/core/browser/host_content_settings_map.h"
#include "components/content_settings/core/common/content_settings.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "components/prefs/pref_service.h"
#include "third_party/blink/public/common/features.h"
#include "url/gurl.h"
#include "url/origin.h"

namespace hedia_noise {

namespace {

Profile* GetProfile(content::BrowserContext* browser_context) {
  if (!browser_context) {
    return nullptr;
  }
  return Profile::FromBrowserContext(browser_context);
}

}  // namespace

HediaNoiseState GetHediaNoiseState(
    content::BrowserContext* browser_context,
    const GURL& url) {
  if (!base::FeatureList::IsEnabled(blink::features::kHediaNoise)) {
    return HediaNoiseState::kUnavailable;
  }

  Profile* profile = GetProfile(browser_context);
  if (!profile) {
    return HediaNoiseState::kUnavailable;
  }

  if (!profile->GetPrefs()->GetBoolean(prefs::kHediaNoiseEnabled)) {
    return HediaNoiseState::kGloballyDisabled;
  }

  if (!CanSetHediaNoiseForOrigin(url)) {
    return HediaNoiseState::kEnabled;
  }

  HostContentSettingsMap* settings_map =
      HostContentSettingsMapFactory::GetForProfile(profile);
  if (!settings_map) {
    return HediaNoiseState::kEnabled;
  }

  const ContentSetting noise_setting = settings_map->GetContentSetting(
      url, GURL(), ContentSettingsType::HEDIA_NOISE);
  if (noise_setting == CONTENT_SETTING_BLOCK) {
    return HediaNoiseState::kDisabledForSite;
  }

  return HediaNoiseState::kEnabled;
}

bool IsHediaNoiseEnabled(content::BrowserContext* browser_context,
                          const GURL& url) {
  return GetHediaNoiseState(browser_context, url) ==
         HediaNoiseState::kEnabled;
}

bool CanSetHediaNoiseForOrigin(const GURL& url) {
  return url.is_valid() && url.SchemeIsHTTPOrHTTPS() &&
         !url::Origin::Create(url).opaque();
}

void SetHediaNoiseEnabledForOrigin(content::BrowserContext* browser_context,
                                    const GURL& url,
                                    bool enabled) {
  Profile* profile = GetProfile(browser_context);
  if (!profile || !CanSetHediaNoiseForOrigin(url)) {
    return;
  }

  HostContentSettingsMap* settings_map =
      HostContentSettingsMapFactory::GetForProfile(profile);
  if (!settings_map) {
    return;
  }

  if (!enabled) {
    settings_map->SetNarrowestContentSetting(
        url, GURL(), ContentSettingsType::HEDIA_NOISE,
        CONTENT_SETTING_BLOCK);
    return;
  }

  settings_map->SetNarrowestContentSetting(
      url, GURL(), ContentSettingsType::HEDIA_NOISE,
      CONTENT_SETTING_DEFAULT);

  // If a broader exception still applies, override it for this origin only.
  const ContentSetting noise_setting = settings_map->GetContentSetting(
      url, GURL(), ContentSettingsType::HEDIA_NOISE);
  if (noise_setting == CONTENT_SETTING_BLOCK) {
    settings_map->SetNarrowestContentSetting(
        url, GURL(), ContentSettingsType::HEDIA_NOISE,
        CONTENT_SETTING_ALLOW);
  }
}

}  // namespace hedia_noise
