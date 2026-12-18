// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef COMPONENTS_HEDIA_SERVICES_PREF_NAMES_H_
#define COMPONENTS_HEDIA_SERVICES_PREF_NAMES_H_

namespace prefs {

inline constexpr char kHediaSchemaVersion[] =
    "hedia.services.schema_version";

inline constexpr char kHediaDisableSchemaAlerts[] =
    "hedia.services.disable_schema_alerts";

inline constexpr char kHediaPrefPrefix[] = "hedia.";

inline constexpr char kHediaServicesEnabled[] =
    "hedia.services.enabled";

inline constexpr char kHediaServicesOrigin[] =
    "hedia.services.origin_override";

inline constexpr char kHediaServicesConsented[] =
    "hedia.services.user_consented";

inline constexpr char kHediaDidOnboarding[] =
    "hedia.completed_onboarding";

inline constexpr char kHediaExtProxyEnabled[] =
    "hedia.services.ext_proxy";

inline constexpr char kHediaBangsEnabled[] =
    "hedia.services.bangs";

inline constexpr char kHediaUpdateFetchingEnabled[] =
    "hedia.services.browser_updates";

inline constexpr char kHediaSpellcheckEnabled[] =
    "hedia.services.spellcheck_files";

inline constexpr char kHediaUBlockAssetsEnabled[] =
    "hedia.services.ublock_assets";

inline constexpr char kHediaWebPushEnabled[] = "hedia.services.web_push";

inline constexpr char kHediaPushServer[] = "hedia.services.push_server";

inline constexpr char kHediaConnectivityCheckEnabled[] =
    "hedia.services.connectivity_check";
}  // namespace prefs

#endif  // COMPONENTS_HEDIA_SERVICES_PREF_NAMES_H_
