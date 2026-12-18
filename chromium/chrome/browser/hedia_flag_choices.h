// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_HEDIA_FLAG_CHOICES_H_
#define CHROME_BROWSER_HEDIA_FLAG_CHOICES_H_

#include "chrome/browser/channel_selection.h"
#include "components/webui/flags/feature_entry.h"

namespace hedia {
using namespace ::hedia;

constexpr const char kEnergySaverFrameRateCommandLine[] =
    "energy-saver-fps-limit";
constexpr const FeatureEntry::Choice kEnergySaverFrameRateChoices[] = {
    {flags_ui::kGenericExperimentChoiceAutomatic, "", ""},
    {"30", kEnergySaverFrameRateCommandLine, "30"},
    {"60", kEnergySaverFrameRateCommandLine, "60"},
    {"120", kEnergySaverFrameRateCommandLine, "120"},
    {"Disabled", kEnergySaverFrameRateCommandLine, "9001"},
};

constexpr const FeatureEntry::Choice kChannelChoices[] = {
    {flags_ui::kGenericExperimentChoiceAutomatic, "", ""},
    {kChannelStable, kChannelCommandLine, kChannelStable},
    {kChannelBeta, kChannelCommandLine, kChannelBeta},
};

constexpr const char kUpdateServerUrlCommandLine[] = "custom-update-server-url";

constexpr const char kComponentServerUrlCommandLine[] =
    "custom-component-server-url";

constexpr const char kMiddleClickAutoscrollCommandLine[] =
    "middle-click-autoscroll";

constexpr const char kEnableCacheEncryptionCommandLine[] =
    "enable-cache-encryption";

constexpr const char kHediaNoiseCommandLine[] = "hedia-noise";
constexpr const char kHediaNoiseCanvasCommandLine[] = "hedia-noise-canvas";
constexpr const char kHediaNoiseAudioCommandLine[] = "hedia-noise-audio";
constexpr const char kHediaNoiseCpuCoresCommandLine[] =
    "hedia-noise-hw-concurrency";

constexpr const char kDisableEchCommandLine[] = "disable-ech";
constexpr const char kHediaSplitClientHelloCommandLine[] =
    "hedia-split-clienthello";

constexpr const char kHediaUnifiedTabStripCommandLine[] = "unified-tab-strip";

constexpr const char kHediaNativeFrameMaterialsCommandLine[] =
    "hedia-native-frame-materials";
constexpr const char kHediaHidePageActionsCommandLine[] =
    "hedia-hide-page-actions";

constexpr const char kMiddleClickPasteEnabledCommandLine[] =
    "hedia-middle-click-paste-enabled";
}  // namespace hedia

#endif /* CHROME_BROWSER_HEDIA_FLAG_CHOICES_H_ */
