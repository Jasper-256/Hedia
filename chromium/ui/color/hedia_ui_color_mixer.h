// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_COLOR_HEDIA_UI_COLOR_MIXER_H_
#define UI_COLOR_HEDIA_UI_COLOR_MIXER_H_

#include "ui/color/color_provider_key.h"

namespace ui {

class ColorProvider;

// Adds a color mixer to `provider` with the colors of Hedia's UI components.
// It overrides colors from AddMaterialUiColorMixer(), so it has to be added
// after it.
void AddHediaUiColorMixer(ColorProvider* provider,
                           const ColorProviderKey& key);

}  // namespace ui

#endif  // UI_COLOR_HEDIA_UI_COLOR_MIXER_H_
