// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_HEDIA_NOISE_HEDIA_NOISE_SETTINGS_H_
#define CHROME_BROWSER_HEDIA_NOISE_HEDIA_NOISE_SETTINGS_H_

class GURL;

namespace content {
class BrowserContext;
}

namespace hedia_noise {

enum class HediaNoiseState {
  kUnavailable,
  kGloballyDisabled,
  kDisabledForSite,
  kEnabled,
};

HediaNoiseState GetHediaNoiseState(
    content::BrowserContext* browser_context,
    const GURL& url);

bool IsHediaNoiseEnabled(content::BrowserContext* browser_context,
                          const GURL& url);

bool CanSetHediaNoiseForOrigin(const GURL& url);

void SetHediaNoiseEnabledForOrigin(content::BrowserContext* browser_context,
                                    const GURL& url,
                                    bool enabled);

}  // namespace hedia_noise

#endif  // CHROME_BROWSER_HEDIA_NOISE_HEDIA_NOISE_SETTINGS_H_
