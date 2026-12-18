// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_TABS_HEDIA_PINS_NAVIGATION_THROTTLE_H_
#define CHROME_BROWSER_UI_TABS_HEDIA_PINS_NAVIGATION_THROTTLE_H_

#include "content/public/browser/navigation_throttle.h"

namespace content {
class NavigationThrottleRegistry;
}  // namespace content

namespace hedia_pins {

// Opens navigations from a persistent pin to other origins in a new tab;
// redirects stay in the pin. Also replaces the reload of a reactivated pin's
// last page with its pinned URL.
class HediaPinsNavigationThrottle : public content::NavigationThrottle {
 public:
  static void MaybeCreateAndAdd(content::NavigationThrottleRegistry& registry);

  explicit HediaPinsNavigationThrottle(
      content::NavigationThrottleRegistry& registry);
  HediaPinsNavigationThrottle(const HediaPinsNavigationThrottle&) = delete;
  HediaPinsNavigationThrottle& operator=(const HediaPinsNavigationThrottle&) =
      delete;
  ~HediaPinsNavigationThrottle() override;

  // content::NavigationThrottle:
  ThrottleCheckResult WillStartRequest() override;
  ThrottleCheckResult WillCommitWithoutUrlLoader() override;
  const char* GetNameForLogging() override;
};

}  // namespace hedia_pins

#endif  // CHROME_BROWSER_UI_TABS_HEDIA_PINS_NAVIGATION_THROTTLE_H_
