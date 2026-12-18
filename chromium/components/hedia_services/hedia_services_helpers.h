// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef COMPONENTS_HEDIA_SERVICES_HEDIA_SERVICES_HELPERS_H_
#define COMPONENTS_HEDIA_SERVICES_HEDIA_SERVICES_HELPERS_H_

#include "base/functional/bind.h"
#include "components/prefs/pref_change_registrar.h"
#include "components/prefs/pref_service.h"
#include "url/gurl.h"

namespace hedia {

const char kHediaDefaultOrigin[] =
    "https://services.helium.imput.net";

const char kHediaDummyOrigin[] =
    "https://hedia-services-are-disabled.qjz9zk";

const char kHediaDefaultPushServer[] = "wss://push.helium.computer/";

const char kHediaConnectivityCheckURL[] =
    "http://heliumconnectivitycheck.com/connectivitycheck";

bool ShouldAccessServices(const PrefService& prefs);

COMPONENT_EXPORT(HEDIA) bool ShouldFetchBangs(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool ShouldAccessExtensionService(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool ShouldAccessUpdateService(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool ShouldAccessComponentUpdateService(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool ShouldAccessUBlockAssets(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool ShouldAccessPushService(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool ShouldAccessConnectivityCheck(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) GURL GetServicesBaseURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) GURL GetDummyURL();
COMPONENT_EXPORT(HEDIA) GURL GetExtensionUpdateURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) GURL GetWebstoreSnippetURL(const PrefService& prefs, std::string_view id);
COMPONENT_EXPORT(HEDIA) GURL GetSpellcheckURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) GURL GetBrowserUpdateURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) bool IsHediaComponentServerURL(const GURL& url);
COMPONENT_EXPORT(HEDIA) GURL GetComponentUpdateURL(const PrefService* prefs);
COMPONENT_EXPORT(HEDIA) GURL GetUBlockAssetsURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) GURL GetPushServiceURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) GURL GetConnectivityCheckURL(const PrefService& prefs);
COMPONENT_EXPORT(HEDIA) std::optional<GURL> GetValidUserOverridenURL(std::string_view user_url_);
COMPONENT_EXPORT(HEDIA) void ConfigurePrefChangeRegistrarFor(std::string_view pref_name,
                            PrefChangeRegistrar& registrar, const base::RepeatingClosure& observer);
}  // namespace hedia

#endif  // COMPONENTS_HEDIA_SERVICES_HEDIA_SERVICES_HELPERS_H_
