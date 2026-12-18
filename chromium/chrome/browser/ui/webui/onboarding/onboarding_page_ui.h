// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_WEBUI_ONBOARDING_ONBOARDING_PAGE_UI_H_
#define CHROME_BROWSER_UI_WEBUI_ONBOARDING_ONBOARDING_PAGE_UI_H_

#include "chrome/common/webui_url_constants.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/webui_config.h"

class HediaOnboardingPage;

class HediaOnboardingPageConfig
    : public content::DefaultWebUIConfig<HediaOnboardingPage> {
 public:
  HediaOnboardingPageConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, chrome::kHediaSetupHost) {
  }
};

class HediaOnboardingPage : public content::WebUIController {
 public:
  explicit HediaOnboardingPage(content::WebUI* web_ui);

  HediaOnboardingPage(const HediaOnboardingPage&) = delete;
  HediaOnboardingPage& operator=(const HediaOnboardingPage&) = delete;
  ~HediaOnboardingPage() override;
};

#endif  // CHROME_BROWSER_UI_WEBUI_ONBOARDING_ONBOARDING_PAGE_UI_H_
