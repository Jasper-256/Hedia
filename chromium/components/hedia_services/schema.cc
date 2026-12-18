// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "components/hedia_services/schema.h"

#include "components/hedia_services/hedia_services_helpers.h"
#include "components/hedia_services/pref_names.h"
#include "components/prefs/pref_service.h"

namespace hedia {

bool HasAcceptedSchema(const PrefService& prefs, int version) {
  return prefs.GetBoolean(prefs::kHediaDisableSchemaAlerts) ||
         prefs.GetInteger(prefs::kHediaSchemaVersion) >= version;
}

void AcceptCurrentSchema(PrefService& prefs) {
  prefs.SetInteger(prefs::kHediaSchemaVersion, kHediaCurrentSchemaVersion);
}

bool ShouldShowSchemaNotification(const PrefService& prefs) {
  return ShouldAccessServices(prefs) &&
         !HasAcceptedSchema(prefs, kHediaCurrentSchemaVersion);
}

ServicesChangelog& GetChangelog() {
  static constexpr auto kHediaSchemaChangelog =
      base::MakeFixedFlatMap<int, std::string_view>({
          {
            1,
            "Automatic component updates are now available. They're managed by the same toggle that enables automatic browser updates.\n"
            "From now on, you'll be notified about major changes to Hedia services. Even though these notifications are extremely rare, you can choose to ignore them and accept all future changes automatically."
          },
          {
            2,
            "Hedia can now detect network sign-in pages, like the ones on hotel or airport Wi-Fi. When a secure website fails to load, Hedia sends an empty request to its connectivity check server to see whether the network wants you to sign in first. It has its own toggle in Hedia services settings."
          },
          {
            3,
            "Push notifications are now available. When a website you've allowed to send notifications subscribes to them, Hedia keeps a connection to the Hedia push server to receive them."
          }
      });

  return kHediaSchemaChangelog;
}

}  // namespace hedia
