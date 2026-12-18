// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_CHANNEL_SELECTION_H_
#define CHROME_BROWSER_CHANNEL_SELECTION_H_

#include <string>
namespace hedia {

constexpr const char kChannelCommandLine[] = "hedia-update-channel";

constexpr const char kChannelStable[] = "stable";
constexpr const char kChannelBeta[] = "beta";

std::string GetSelectedChannel();

}  // namespace hedia
#endif  /* CHROME_BROWSER_CHANNEL_SELECTION_H_ */
