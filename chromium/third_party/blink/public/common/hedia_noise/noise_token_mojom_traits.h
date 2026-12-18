// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.
// -----------------------------------------------------------------------
// Copyright 2025 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef THIRD_PARTY_BLINK_PUBLIC_COMMON_HEDIA_NOISE_NOISE_TOKEN_MOJOM_TRAITS_H_
#define THIRD_PARTY_BLINK_PUBLIC_COMMON_HEDIA_NOISE_NOISE_TOKEN_MOJOM_TRAITS_H_

#include <cstdint>

#include "base/notreached.h"
#include "mojo/public/cpp/bindings/enum_traits.h"
#include "mojo/public/cpp/bindings/struct_traits.h"
#include "third_party/blink/public/common/common_export.h"
#include "third_party/blink/public/common/hedia_noise/noise_token.h"
#include "third_party/blink/public/mojom/hedia_noise/noise_token.mojom-shared.h"

namespace mojo {

template <>
struct BLINK_COMMON_EXPORT
    EnumTraits<blink::mojom::HediaNoiseFeature, blink::HediaNoiseFeature> {
  static blink::mojom::HediaNoiseFeature ToMojom(
      blink::HediaNoiseFeature feature) {
    switch (feature) {
      case blink::HediaNoiseFeature::kCanvas:
        return blink::mojom::HediaNoiseFeature::kCanvas;
      case blink::HediaNoiseFeature::kAudio:
        return blink::mojom::HediaNoiseFeature::kAudio;
      case blink::HediaNoiseFeature::kHardware:
        return blink::mojom::HediaNoiseFeature::kHardware;
    }
    NOTREACHED();
  }

  static blink::HediaNoiseFeature FromMojom(
      blink::mojom::HediaNoiseFeature input) {
    switch (input) {
      case blink::mojom::HediaNoiseFeature::kCanvas:
        return blink::HediaNoiseFeature::kCanvas;
      case blink::mojom::HediaNoiseFeature::kAudio:
        return blink::HediaNoiseFeature::kAudio;
      case blink::mojom::HediaNoiseFeature::kHardware:
        return blink::HediaNoiseFeature::kHardware;
    }

    NOTREACHED();
  }
};

template <>
struct BLINK_COMMON_EXPORT StructTraits<blink::mojom::HediaNoiseTokenDataView,
                                        blink::HediaNoiseToken> {
  static uint64_t value(const blink::HediaNoiseToken& token) {
    return token.Value();
  }

  static bool Read(blink::mojom::HediaNoiseTokenDataView data,
                   blink::HediaNoiseToken* out) {
    *out = blink::HediaNoiseToken(data.value());
    return true;
  }
};

}  // namespace mojo

#endif  // THIRD_PARTY_BLINK_PUBLIC_COMMON_HEDIA_NOISE_NOISE_TOKEN_MOJOM_TRAITS_H_
